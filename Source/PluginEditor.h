/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class DopplerEffectAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    DopplerEffectAudioProcessorEditor (DopplerEffectAudioProcessor&);
    ~DopplerEffectAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:

    DopplerEffectAudioProcessor& audioProcessor;

	juce::Slider velocitySlider;
	juce::Label velocityLabel;
	juce::Slider peakGainSlider;
	juce::Label peakGainLabel;
	juce::Slider distanceSlider;
	juce::Label distanceLabel;
	juce::Slider airDumpSlider;
	juce::Label airDumpLabel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
	std::unique_ptr<SliderAttachment> velocityAttachment;
	std::unique_ptr<SliderAttachment> peakGainAttachment;
	std::unique_ptr<SliderAttachment> distanceAttachment;
	std::unique_ptr<SliderAttachment> airDumpAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DopplerEffectAudioProcessorEditor)
};
