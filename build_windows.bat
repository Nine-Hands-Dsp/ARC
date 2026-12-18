@echo off
rem ARC v3.3.0 (NINE HANDS | DSP) - compilation VST3 Windows
rem Prerequis : Visual Studio 2022 (charge de travail "Developpement Desktop en C++"), CMake 3.22+, Git
cd /d "%~dp0"
cmake -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 goto err
cmake --build build --config Release --parallel
if errorlevel 1 goto err
echo.
echo Done : build\Arc_artefacts\Release\VST3\Arc.vst3
pause
exit /b 0
:err
echo ECHEC de la compilation
pause
exit /b 1
