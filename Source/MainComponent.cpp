#include "MainComponent.h"

namespace
{
constexpr auto background = 0xff11151b;
constexpr auto panel = 0xff1a2029;
constexpr auto panelRaised = 0xff222a35;
constexpr auto border = 0xff303a48;
constexpr auto text = 0xffe6ebf2;
constexpr auto muted = 0xff8e9aaa;
constexpr auto accent = 0xff48c7a2;
}

MainComponent::MainComponent()
{
    setLookAndFeel(nullptr);
    titleLabel.setText("DOC ART STUDIO PRO", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(19.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(text));
    addAndMakeVisible(titleLabel);

    for (auto* button : { &playButton, &stopButton, &recordButton, &addTrackButton })
    {
        button->setColour(juce::TextButton::buttonColourId, juce::Colour(panelRaised));
        button->setColour(juce::TextButton::textColourOffId, juce::Colour(text));
        addAndMakeVisible(button);
    }
    playButton.setTooltip("Play (prototype control)");
    stopButton.setTooltip("Stop (prototype control)");
    recordButton.setTooltip("Record arm (prototype control)");
    recordButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffff6b72));
    addTrackButton.onClick = [this] { addTrack(); };

    timeLabel.setText("00:00:00:00", juce::dontSendNotification);
    timeLabel.setJustificationType(juce::Justification::centred);
    timeLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    timeLabel.setColour(juce::Label::textColourId, juce::Colour(text));
    addAndMakeVisible(timeLabel);

    tempoLabel.setText("120 BPM  |  4/4", juce::dontSendNotification);
    tempoLabel.setJustificationType(juce::Justification::centred);
    tempoLabel.setColour(juce::Label::textColourId, juce::Colour(muted));
    addAndMakeVisible(tempoLabel);

    trackViewport.setViewedComponent(&trackContent, false);
    trackViewport.setScrollBarsShown(true, false);
    trackViewport.setColour(juce::ScrollBar::thumbColourId, juce::Colour(border));
    addAndMakeVisible(trackViewport);
    refreshTrackArea();
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(background));
    const auto area = getLocalBounds();
    g.setColour(juce::Colour(panel));
    g.fillRect(0, 60, area.getWidth(), 58);
    g.fillRect(0, 118, 230, area.getHeight() - 268);
    g.fillRect(0, area.getHeight() - 150, area.getWidth(), 150);

    g.setColour(juce::Colour(border));
    g.drawHorizontalLine(59, 0.0f, static_cast<float>(area.getWidth()));
    g.drawHorizontalLine(117, 0.0f, static_cast<float>(area.getWidth()));
    g.drawHorizontalLine(static_cast<float>(area.getHeight() - 151), 0.0f,
                         static_cast<float>(area.getWidth()));

    const auto timeline = juce::Rectangle<int>(230, 118, area.getWidth() - 230,
                                                area.getHeight() - 268);
    g.setColour(juce::Colour(0xff19212a));
    g.fillRect(timeline.removeFromTop(30));
    g.setColour(juce::Colour(muted));
    g.setFont(12.0f);
    for (int bar = 0; bar < 16; ++bar)
    {
        const int x = 230 + bar * 80;
        g.drawVerticalLine(x, 148.0f, static_cast<float>(area.getHeight() - 150));
        g.drawText(juce::String(bar + 1), x + 5, 124, 32, 18, juce::Justification::centredLeft);
    }

    g.setColour(juce::Colour(text));
    g.setFont(13.0f);
    g.drawText("MIXER  ·  Prototype overview", 20, area.getHeight() - 140, 320, 24,
               juce::Justification::centredLeft);
    g.setColour(juce::Colour(muted));
    g.setFont(12.0f);
    g.drawText("Audio engine not connected yet", 20, area.getHeight() - 108, 300, 22,
               juce::Justification::centredLeft);

    g.setColour(juce::Colour(accent));
    g.fillRoundedRectangle(350.0f, static_cast<float>(area.getHeight() - 113), 34.0f, 50.0f, 4.0f);
    g.setColour(juce::Colour(muted));
    g.drawRoundedRectangle(394.0f, static_cast<float>(area.getHeight() - 113), 34.0f, 50.0f, 4.0f, 1.0f);
}

void MainComponent::resized()
{
    auto area = getLocalBounds();
    titleLabel.setBounds(20, 10, 300, 38);

    playButton.setBounds(345, 72, 42, 34);
    stopButton.setBounds(391, 72, 42, 34);
    recordButton.setBounds(437, 72, 42, 34);
    timeLabel.setBounds(500, 70, 180, 38);
    tempoLabel.setBounds(area.getWidth() - 205, 72, 185, 34);
    addTrackButton.setBounds(20, 126, 112, 30);
    trackViewport.setBounds(0, 158, 230, area.getHeight() - 308);
    trackContent.setSize(230, juce::jmax(1, trackLabels.size() * 64));
}

void MainComponent::addTrack()
{
    auto* label = trackLabels.add(new juce::Label());
    const auto index = trackLabels.size();
    label->setText("Audio " + juce::String(index), juce::dontSendNotification);
    label->setFont(juce::Font(13.0f));
    label->setColour(juce::Label::textColourId, juce::Colour(text));
    label->setColour(juce::Label::backgroundColourId, juce::Colour(panelRaised));
    label->setJustificationType(juce::Justification::centredLeft);
    trackContent.addAndMakeVisible(label);
    refreshTrackArea();
    resized();
    repaint();
}

void MainComponent::refreshTrackArea()
{
    for (int i = 0; i < trackLabels.size(); ++i)
        trackLabels[i]->setBounds(8, i * 64 + 4, 210, 54);
}
