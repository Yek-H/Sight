# Sight

[![Windows build and tests](https://github.com/Yek-H/Sight/actions/workflows/windows.yml/badge.svg)](https://github.com/Yek-H/Sight/actions/workflows/windows.yml)
[![License MIT](https://img.shields.io/badge/license-MIT-18744a)](LICENSE)

![Marker enlarged 16 times](docs/marker.svg)

Sight puts a small, stationary square at the center of the primary Windows display.
The square is **4 × 4 physical pixels**. Its four middle pixels are bright green
(`#00FF00`) and its outer twelve pixels are black. The preview above is enlarged 16 times.

**[Download for Windows x64](https://github.com/Yek-H/Sight/releases/latest)** · [Español](docs/es.md) · [Code signing policy](SIGNING.md)

## Quick start

1. Download the Windows x64 ZIP and the adjacent SHA-256 checksum file. Release v0.1.2 is unsigned. Check the release notes for the signing status of later versions.
2. In PowerShell, run `Get-FileHash .\Sight-v0.1.2-win-x64.zip -Algorithm SHA256` using the downloaded filename. Compare the result with the published checksum.
3. Extract the archive and open `Sight.exe`. The marker appears immediately. There is no settings window or tray icon.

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
The test checks all 16 rendered pixels and launches Sight a second time to verify clean shutdown.

## Privacy and maintenance

The application performs no network requests, telemetry, file writes or registry changes.
See [Code signing policy](SIGNING.md), [security reports](SECURITY.md) and the [MIT license](LICENSE).
