#include "MainComponent.h"

#include <juce_gui_extra/juce_gui_extra.h>

class DocArtStudioApplication final : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override { return "DOC ART STUDIO PRO"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }
    bool moreThanOneInstanceAllowed() override { return true; }

    void initialise(const juce::String&) override
    {
        mainWindow = std::make_unique<MainWindow>(getApplicationName());
    }

    void shutdown() override { mainWindow.reset(); }
    void systemRequestedQuit() override { quit(); }
    void anotherInstanceStarted(const juce::String&) override {}

private:
    class MainWindow final : public juce::DocumentWindow
    {
    public:
        explicit MainWindow(const juce::String& name)
            : DocumentWindow(name, juce::Colour(0xff11151b), allButtons)
        {
            setUsingNativeTitleBar(true);
            setContentOwned(new MainComponent(), true);
            setResizable(true, true);
            centreWithSize(1280, 800);
            setMinimum chez();
            setVisible(true);
        }

        void closeButton בתח() override { JUCEApplication::getInstance()->systemRequestedQuit(); }

    private:
        void setMinimum chez() { setResizeLimits(900, 600, 2560, 1600); }
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainWindow)
    };

    std::unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION(DocArtStudioApplication)
