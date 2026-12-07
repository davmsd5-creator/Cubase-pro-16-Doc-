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
    setAudioChannels(2, 2);

    formatManager.registerBasicFormats();

    titleLabel.setText("DOC ART STUDIO PRO", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(19.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(text));
    addAndMakeVisible(titleLabel);

    for (auto* button : { &playButton, &stopButton, &recordButton,
                          &addTrackButton, &importButton })
    {
        button->setColour(juce::TextButton::buttonColourId, juce::Colour(panelRaised));
        button->setColour(juce::TextButton::textColourOffId, juce::Colour(text));
        addAndMakeVisible(button);
    }

    playButton.onClick = [this]
    {
        if (! transportSource.isPlaying())
            transportSource.startPlaying();
    };

    stopButton.onClick = [this]
    {
        transportSource.stop();
        transportSource.setPosition(0.0);
    };

    recordButton.setColour(juce::TextButton::textColourOffId,
                           juce::Colour(0xffff6b72));

    addTrackButton.onClick = [this] { addTrack(); };
    importButton.onClick = [this] { importAudio(); };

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

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::prepareToPlay(int, double sampleRate)
{
    transportSource.prepareToPlay(juce::jmax(256, getDeviceManager()
                                           .getAudioDeviceSetup()
                                           .bufferSize),
                                 sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    transportSource.getNextAudioBlock(bufferToFill);
}

void MainComponent::releaseResources()
{
    transportSource.releaseResources();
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
    g.drawHorizontalLine(59.0f, 0.0f, static_cast<float>(area.getWidth()));
    g.drawHorizontalLine(117.0f, 0.0f, static_cast<float>(area.getWidth()));
    g.drawHorizontalLine(static_cast<float>(area.getHeight() - 151), 0.0f,
                         static_cast<float>(area.getWidth()));

    g.setColour(juce::Colour(0xff19212a));
    g.fillRect(230, 118, area.getWidth() - 230, 30);

    g.setColour(juce::Colour(muted));
    g.setFont(12.0f);
    for (int bar = 0; bar < 16; ++bar)
    {
        const int x = 230 + bar * 80;
        g.drawVerticalLine(static_cast<float>(x), 148.0f,
                           static_cast<float>(area.getHeight() - 150));
        g.drawText(juce::String(bar + 1), x + 5, 124, 32, 18,
                   juce::Justification::centredLeft);
    }

    g.setColour(juce::Colour(text));
    g.setFont(13.0f);
    g.drawText("MIXER  ·  Audio engine connected",
               20, area.getHeight() - 140, 320, 24,
               juce::Justification::centredLeft);
}

void MainComponent::resized()
{
    auto area = getLocalBounds();

    titleLabel.setBounds(20, 10, 300, 38);
    playButton.setBounds(345, 72, 42, 34);
    stopButton.setBounds(391, 72, 42, 34);
    recordButton.setBounds(437, 72, 42, 34);
    importButton.setBounds(530, 72, 76, 34);
    timeLabel.setBounds(620, 70, 180, 38);
    tempoLabel.setBounds(area.getWidth() - 205, 72, 185, 34);
    addTrackButton.setBounds(20, 126, 112, 30);

    trackViewport.setBounds(0, 158, 230, area.getHeight() - 308);
    refreshTrackArea();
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
}

void MainComponent::refreshTrackArea()
{
    const int height = juce::jmax(1, trackLabels.size() * 64);
    trackContent.setSize(230, height);

    for (int i = 0; i < trackLabels.size(); ++i)
        trackLabels[i]->setBounds(8, i * 64 + 4, 210, 54);
}

void MainComponent::importAudio()
{
    chooser = std::make_unique<juce::FileChooser>(
        "Importer un fichier audio",
        juce::File{},
        formatManager.getWildcardForAllFormats());

    auto flags = juce::FileBrowserComponent::openMode
               | juce::FileBrowserComponent::canSelectFiles;

    chooser->launchAsync(flags, [this](const juce::FileChooser& fc)
    {
        const auto file = fc.getResult();
        if (! file.existsAsFile())
            return;

        std::unique_ptr<juce::AudioFormatReader> reader(
            formatManager.createReaderFor(file));

        if (reader != nullptr)
        {
            auto* source = new juce::AudioFormatReaderSource(reader.release(), true);
            transportSource.setSource(source,
                                      0,
                                      nullptr,
                                      reader->sampleRate);
            transportSource.setPosition(0.0);
            timeLabel.setText("Imported: " + file.getFileName(),
                              juce::dontSendNotification);
        }
    });
}
