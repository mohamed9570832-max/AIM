# AimMark — Crosshair Studio

Lightweight native Windows crosshair overlay written in C (Win32 API).

## Features
- Five reticle styles: Classic Cross, Dot, Circle, T, Diamond
- Six preset colors, size, thickness and opacity controls
- Always-on-top, transparent and click-through overlay
- F8 global hotkey to show/hide
- No frameworks or runtime installation required

## Build locally
Install Visual Studio 2022 Build Tools with the **Desktop development with C++** workload and CMake.
```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```
Output: `build/Release/AimMark.exe`

## Build with GitHub Actions
Push this folder to a GitHub repository. The workflow builds a 64-bit Release EXE and uploads it as an artifact.
Open **Actions → Build AimMark → latest run → Artifacts**.

## Notes
The overlay is a visual aid only. It does not interact with, inject into, or modify games.
