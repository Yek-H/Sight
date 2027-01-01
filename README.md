# Sight

[![Windows build and tests](https://github.com/Yek-H/Sight/actions/workflows/windows.yml/badge.svg)](https://github.com/Yek-H/Sight/actions/workflows/windows.yml)
[![License MIT](https://img.shields.io/badge/license-MIT-18744a)](LICENSE)

![Marker enlarged 16 times](docs/marker.svg)

Sight draws a green marker **3 pixels wide and 5 pixels tall** with an antialiased black outline at the center of the primary Windows display.
The preview above shows the marker enlarged 16 times. If the entire desktop is stretched horizontally by 1.6×, the marker appears nearly round (4.8 × 5 pixels). Sight itself does no scaling.

For a 4 × 4 circle, use [v0.1.5](https://github.com/Yek-H/Sight/releases/tag/v0.1.5). The [square marker from v0.1.3](https://github.com/Yek-H/Sight/releases/tag/v0.1.3) is also available. Close the running version before switching.

**[Windows x64 builds](https://github.com/Yek-H/Sight/actions/workflows/windows.yml?query=branch%3Amarker-3x5)** · [Español](docs/es.md)

## Quick start

1. Open a successful 3×5 build and download the `Sight-v0.1.6-files` artifact while signed in to GitHub. Extract it to find the executable, checksums and portable ZIP.
2. Use `Get-FileHash .\Sight.exe -Algorithm SHA256` in PowerShell from the extracted folder. Compare the result with the `Sight.exe` entry in the checksum file.
3. Open `Sight.exe`. The marker appears immediately. There is no settings window or tray icon.

**Open Sight.exe again to close it.** No keys are reserved. To uninstall, exit and delete the extracted files.

## How it works

Sight uses a click-through Win32 window and a blocking message loop.
It runs without administrator rights. It does not read game memory, intercept rendering or move the pointer.
It reads the current primary display size and recenters automatically. It never changes the resolution or refresh rate. On each even-sized axis the marker sits half a pixel left of or above the exact center. The center of a window on a secondary display may differ.

True exclusive fullscreen can hide desktop overlays. Check the rules of each application before use.
Compatibility with any particular game or anti-cheat is unverified.

## Build and test

Use an **x64 Native Tools Command Prompt for Visual Studio 2022** with the C++ desktop workload and Windows SDK.
Run `build.cmd` from the repository root on an interactive Windows desktop with Sight closed.
The script builds `build\Sight.exe`, checks the centering arithmetic and launches a short window test.
The pixel test compares all 15 pixels against an independently sampled ellipse and green center. The window test checks size, placement and click-through styles, then launches Sight a second time to verify clean shutdown.

## Privacy and maintenance

The application performs no network requests, telemetry, file writes or registry changes.
See [security reports](SECURITY.md) and the [MIT license](LICENSE).
