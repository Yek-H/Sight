# Sight

[![Windows build and tests](https://github.com/Yek-H/Sight/actions/workflows/windows.yml/badge.svg)](https://github.com/Yek-H/Sight/actions/workflows/windows.yml)
[![License MIT](https://img.shields.io/badge/license-MIT-18744a)](LICENSE)

![Marker enlarged 16 times](docs/marker.svg)

Sight draws a round marker at the center of the primary Windows display.
Its diameter is **4 physical pixels**. A bright green 2 × 2 center (`#00FF00`)
is surrounded by eight black pixels. The four corners are transparent.
The preview above shows the exact pixel pattern enlarged 16 times.

Prefer the [square marker from v0.1.3](https://github.com/Yek-H/Sight/releases/tag/v0.1.3)? Close the running version before opening the other one.

**[Download for Windows x64](https://github.com/Yek-H/Sight/releases/latest)** · [Español](docs/es.md) · [Code signing policy](SIGNING.md)

## Quick start

1. Download `Sight-v0.1.4-win-x64.zip` from GitHub Releases. The ZIP and `Sight.exe` have GitHub build attestations and separate Sigstore signatures. Windows may show an unknown publisher warning because v0.1.4 has no Authenticode signature.
2. With [GitHub CLI](https://cli.github.com/) installed and authenticated, run `gh attestation verify .\Sight-v0.1.4-win-x64.zip -R Yek-H/Sight --signer-workflow Yek-H/Sight/.github/workflows/windows.yml --source-ref refs/heads/main` in PowerShell. See [verification instructions](SIGNING.md) for Cosign and exact commit checks.
3. Extract the verified archive and open `Sight.exe`. The marker appears immediately. There is no settings window or tray icon.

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
The test checks all 16 positions for visibility and color and launches Sight a second time to verify clean shutdown.

## Privacy and maintenance

The application performs no network requests, telemetry, file writes or registry changes.
See [Code signing policy](SIGNING.md), [security reports](SECURITY.md) and the [MIT license](LICENSE).
