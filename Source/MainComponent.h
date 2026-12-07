#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>

class MainComponent final : public juce::Component
{
public:
    MainComponent();
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void addTrack();
    void refreshTrackArea();

    juce::TextButton playButton { "▶" };
    juce::TextButton stopButton { "■" };
    juce::TextButton recordButton { "●" };
    juce::TextButton addTrackButton { "+ Track" };
    juce::Label titleLabel;
    juce::Label timeLabel;
    juce::Label tempoLabel;
    juce::Viewport trackViewport;
    juce::Component trackContent;
    juce::OwnedArray<juce::Label> trackLabels;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
