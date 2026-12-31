# Sight

[![Windows build and tests](https://github.com/Yek-H/Sight/actions/workflows/windows.yml/badge.svg)](https://github.com/Yek-H/Sight/actions/workflows/windows.yml)
[![License MIT](https://img.shields.io/badge/license-MIT-18744a)](LICENSE)

![Marker enlarged 16 times](docs/marker.svg)

Sight draws a round crosshair with an antialiased edge at the center of the primary Windows display.
Its diameter is **4 physical pixels**. A bright green 2 × 2 center (`#00FF00`)
has a black outline with 91% opacity along the sides and 31% at the corners.
The preview above shows the exact pixel pattern enlarged 16 times.

Prefer the [square marker from v0.1.3](https://github.com/Yek-H/Sight/releases/tag/v0.1.3)? Close the running version before opening the other one.

**[Download for Windows x64](https://github.com/Yek-H/Sight/releases/latest)** · [Español](docs/es.md)

## Quick start

1. Download the Windows x64 ZIP and `SHA256SUMS.txt` from the same release. Extract the archive.
2. Use `Get-FileHash .\Sight.exe -Algorithm SHA256` in PowerShell from the extracted folder. Compare the result with the `Sight.exe` entry in the checksum file.
3. Open `Sight.exe`. The marker appears immediately. There is no settings window or tray icon.

**Open Sight.exe again to close it.** No keys are reserved. To uninstall, exit and delete the extracted files.

## How it works

Sight uses a click-through Win32 window and a blocking message loop.
It runs without administrator rights. It does not read game memory, intercept rendering or move the pointer.
It reads the current primary display size and recenters automatically. It never changes the resolution or refresh rate. On an odd-sized display the marker
rounds toward the top left by half a pixel. The center of a window on a secondary display may differ.

True exclusive fullscreen can hide desktop overlays. Check the rules of each application before use.
Compatibility with any particular game or anti-cheat is unverified.

## Build and test

Use an **x64 Native Tools Command Prompt for Visual Studio 2022** with the C++ desktop workload and Windows SDK.
Run `build.cmd` from the repository root on an interactive Windows desktop with Sight closed.
The script builds `build\Sight.exe`, checks the centering arithmetic and launches a short window test.
The pixel test compares all 16 alpha and color values with a sampled circle. The window test checks size, placement and click-through styles, then launches Sight a second time to verify clean shutdown.

## Privacy and maintenance

The application performs no network requests, telemetry, file writes or registry changes.
See [security reports](SECURITY.md) and the [MIT license](LICENSE).
