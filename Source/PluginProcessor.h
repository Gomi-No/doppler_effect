/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "DelayLine.h"

//==============================================================================
/**
*/
class DopplerEffectAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    DopplerEffectAudioProcessor();
    ~DopplerEffectAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
	juce::AudioProcessorValueTreeState apvts;

private:

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout(); 

    double sr = 48000;
	float c = 343.0f; // Speed of sound in m/s
	float v = 30.0f; // Velocity of the source in m/s
	float duration = 1.0f; // Duration of the effect in seconds
	float peakTime = 0.5f; // Time at which the peak frequency occurs in seconds
	float distance = 3.0f; // Distance from the source to the listener in meters
	float gPeak = 1.0f; // Peak gain factor

	float airDumping = 1; // Air damping factor
    float fMax = 20000.0f;
    float lpState;

	float xMax; // Maximum distance traveled by the source
    float rMax; // Maximum distance from the source to the listener
    float tauMax; // Maximum time delay due to the Doppler effect
	int maxDelaySamples; // Maximum number of delayed samples

	DelayLine delayLine; // Delay line for the Doppler effect
    int64_t totalSamples = 0;
    int n;

	std::atomic<float>* airdumpParam = nullptr;
	std::atomic<float>* velocityParam = nullptr;
	std::atomic<float>* peakGainParam = nullptr;
	std::atomic<float>* distanceParam = nullptr;


    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DopplerEffectAudioProcessor)
};
