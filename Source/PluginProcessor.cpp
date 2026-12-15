/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
DopplerEffectAudioProcessor::DopplerEffectAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ), apvts(*this, nullptr, "PARAMS", createLayout())
#endif
{
    airdumpParam = apvts.getRawParameterValue("airDumping");
    velocityParam = apvts.getRawParameterValue("velocity");
    peakGainParam = apvts.getRawParameterValue("peakGain");
    distanceParam = apvts.getRawParameterValue("distance");
}

DopplerEffectAudioProcessor::~DopplerEffectAudioProcessor()
{
}

//==============================================================================
const juce::String DopplerEffectAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool DopplerEffectAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool DopplerEffectAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool DopplerEffectAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double DopplerEffectAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DopplerEffectAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int DopplerEffectAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DopplerEffectAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String DopplerEffectAudioProcessor::getProgramName (int index)
{
    return {};
}

void DopplerEffectAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void DopplerEffectAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
	sr = sampleRate;
    xMax = v * juce::jmax(peakTime, duration - peakTime);
    rMax = sqrt(pow(distance, 2) + pow(xMax, 2));
    tauMax = (rMax - distance) / c;
    maxDelaySamples = (int)ceil(tauMax * sampleRate) + 4;

    delayLine.prepare(maxDelaySamples);
    totalSamples = (int64_t)(duration * sampleRate);
    n = 0;

    fMax = juce::jmin(20000.0f, 0.45f * (float)sampleRate);
    lpState = 0.0f;
}

void DopplerEffectAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool DopplerEffectAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void DopplerEffectAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
	const int numSamples = buffer.getNumSamples();

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

	auto* left = buffer.getWritePointer(0);
	auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

	for (int i = 0; i < numSamples; ++i)
	{
        float in = 0.0f;
		for (int channel = 0; channel < totalNumInputChannels; ++channel)
		{
			in += buffer.getReadPointer(channel)[i];
		}
		in /= (float)totalNumInputChannels;
        
        delayLine.push(in);

        const float velocity = velocityParam->load();
        const float air = airdumpParam->load();
        const float gPeakLin = juce::Decibels::decibelsToGain(peakGainParam->load());

		float t = juce::jlimit(0.0f, duration, (float)n / (float)sr); // Current time in seconds
        float x = velocity * (t - peakTime); // Distance traveled by the source at peak time
        float r = sqrt(pow(distance, 2) + pow(x, 2)); // Distance from the source to the listener at peak time
        float relDelay = (r - distance) / c; // Time delay due to the Doppler effect
        float delayedSamples = relDelay * sr + 4; // Number of delayed samples

		float out = delayLine.read(delayedSamples);

		float fc = fMax / (1 + air * (r / distance - 1)); // Center frequency of the source at peak time
        fc = juce::jlimit(100.0f, fMax, fc);
		float a = 1.0f - std::exp(-2.0f * juce::MathConstants<float>::pi * fc / sr); // Low-pass filter coefficient
		lpState += a * (out - lpState); // Low-pass filter state update
		out = lpState;
		float g = gPeakLin * (float)(distance / r); // Gain factor based on distance
		float p = juce::jlimit(-1.0f, 1.0f, (float)(x / r)); // Panning factor based on position
		float angle = (p + 1.0f) * juce::MathConstants<float>::pi / 4.0f; // Angle for panning

		left[i] = out * g * cos(angle);
		if (right) right[i] = out * g * sin(angle);

		if (++n >= totalSamples)
			n = 0;
	}

}

//==============================================================================
bool DopplerEffectAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* DopplerEffectAudioProcessor::createEditor()
{
    return new DopplerEffectAudioProcessorEditor (*this);
}

//==============================================================================
void DopplerEffectAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void DopplerEffectAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DopplerEffectAudioProcessor();
}

juce::AudioProcessorValueTreeState::ParameterLayout DopplerEffectAudioProcessor::createLayout()
{
	juce::AudioProcessorValueTreeState::ParameterLayout layout;

	layout.add(std::make_unique<juce::AudioParameterFloat>("airDumping", "Air Dumping", juce::NormalisableRange<float>(0.0f, 1.0f, 1.0f), 1.0f));
	layout.add(std::make_unique<juce::AudioParameterFloat>("peakGain", "Peak Gain", juce::NormalisableRange<float>(-24.0f, 12.0f, 1.0f), 1.0f));
	layout.add(std::make_unique<juce::AudioParameterFloat>("velocity", "Velocity", juce::NormalisableRange<float>(1.0f, 100.0f, 1.0f), 30.0f));
	layout.add(std::make_unique<juce::AudioParameterFloat>("distance", "Distance", juce::NormalisableRange<float>(1.0f, 50.0f, 1.0f), 3.0f));

    return layout;

}
