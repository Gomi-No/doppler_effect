/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
DopplerEffectAudioProcessorEditor::DopplerEffectAudioProcessorEditor (DopplerEffectAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    auto setup = [this](juce::Slider& slider, juce::Label& label,
        const juce::String& name, const juce::String& suffix,
        int decimals)
        {
            slider.setSliderStyle(juce::Slider::LinearHorizontal);
            slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 20);
            slider.setTextValueSuffix(suffix);
            slider.setNumDecimalPlacesToDisplay(decimals);
            addAndMakeVisible(slider);

            label.setText(name, juce::dontSendNotification);
            label.attachToComponent(&slider, true);   // etykieta po lewej od slidera
            addAndMakeVisible(label);
        };

    setup(velocitySlider, velocityLabel, "Velocity", " m/s", 1);
    setup(peakGainSlider, peakGainLabel, "Peak gain", " dB", 1);
    setup(distanceSlider, distanceLabel, "Distance", " m", 1);
	setup(airDumpSlider, airDumpLabel, "Air dumping", "", 2);

    velocityAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "velocity", velocitySlider);
    peakGainAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "peakGain", peakGainSlider);
    distanceAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "distance", distanceSlider);
	airDumpAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "airDumping", airDumpSlider);

    setSize (400, 300);
}

DopplerEffectAudioProcessorEditor::~DopplerEffectAudioProcessorEditor()
{
}

//==============================================================================
void DopplerEffectAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void DopplerEffectAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(10);
    area.removeFromLeft(80);   // miejsce na etykiety

    const int rowH = 30;
    velocitySlider.setBounds(area.removeFromTop(rowH));
    area.removeFromTop(10);
    peakGainSlider.setBounds(area.removeFromTop(rowH));
    area.removeFromTop(10);
    distanceSlider.setBounds(area.removeFromTop(rowH));
    area.removeFromTop(10);
    airDumpSlider.setBounds(area.removeFromTop(rowH));
}
