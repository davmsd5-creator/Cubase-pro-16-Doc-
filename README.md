# DOC ART STUDIO PRO

A macOS-first digital audio workstation project. This first milestone establishes a native JUCE application shell and an original dark studio workspace; it is not yet a full audio engine or a Cubase/Studio One replacement.

## Current prototype

- Native macOS application window built with C++20 and JUCE 8.
- Original dark interface with a transport bar, arrangement grid, track headers, and mixer overview.
- Play/stop, record-arm, tempo, and add-track controls are visual prototype interactions. Audio recording, playback, MIDI, plug-ins, and project persistence are not implemented yet.

## Build on macOS

Requirements: Xcode Command Line Tools, CMake 3.22+, and Git. CMake fetches JUCE 8.0.6 on the first configure, so an internet connection is required.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
open build/DOC\ ART\ STUDIO\ PRO.app
```

JUCE is incorporated as an external dependency; review JUCE's current licensing terms before distributing or using the application commercially.

## Direction

The product will take workflow inspiration from modern DAWs while developing its own name, visual design, and implementation. Planned milestones include real audio-device setup, project save/load, audio import and playback, editing, then recording and mixing.
