#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>

class MainComponent final : public juce::AudioAppComponent
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo&) override;
    void releaseResources() override;

private:
    juce::TextButton playButton { "▶" };
    juce::TextButton stopButton { "■" };
    juce::TextButton recordButton { "●" };
    juce::TextButton addTrackButton { "+ Track" };
    juce::TextButton importButton { "Import" };

    juce::Label titleLabel;
    juce::Label timeLabel;
    juce::Label tempoLabel;

    juce::Viewport trackViewport;
    juce::Component trackContent;
    juce::OwnedArray<juce::Label> trackLabels;

    juce::AudioFormatManager formatManager;
    juce::AudioTransportSource transportSource;

    void addTrack();
    void importAudio();
    void refreshTrackArea();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
