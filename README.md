# DOC ART STUDIO PRO

Prototype macOS de station de travail audio, développé en C++20 avec JUCE.

## Fonctionnalités du prototype

- Interface native sombre inspirée des DAW modernes, sans copier une interface existante.
- Transport : lecture, arrêt, bouclage, enregistrement armé.
- Timeline avec barres temporelles.
- Pistes audio ajoutables.
- Import WAV/AIFF en préparation.
- Export projet JSON en préparation.

## Prérequis macOS

- macOS 11 ou plus récent
- Xcode Command Line Tools
- CMake 3.22 ou plus récent
- Connexion internet pour récupérer JUCE lors du premier build

## Compilation

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
open build/DOC\ ART\ STUDIO\ PRO.app
```
