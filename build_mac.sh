#!/bin/bash
# ARC v3.3.0 (NINE HANDS | DSP) - compilation VST3 + AU macOS (universel)
# Prerequis : Xcode (outils en ligne de commande), CMake 3.22+, Git
cd "$(dirname "$0")" || exit 1
cmake -B build -G Xcode && cmake --build build --config Release -- -quiet || { echo "ECHEC de la compilation"; exit 1; }
echo "Done : build/Arc_artefacts/Release/VST3/Arc.vst3 et build/Arc_artefacts/Release/AU/Arc.component"
