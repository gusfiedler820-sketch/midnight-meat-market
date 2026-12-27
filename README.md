# THE MIDNIGHT MEAT MARKET: FLOOR ZERO

A first playable New Nintendo 3DS homebrew prototype.

## Current prototype
- Barry moves left/right with the Circle Pad or D-pad.
- Press A to jump.
- Platforms, hazards, collectibles, camera scrolling and respawning.
- Top screen draws the game; bottom screen shows a basic control panel.

## Build in GitHub Actions (no Mac toolchain installation)
This repository includes `.github/workflows/build.yml`. Push the project to GitHub, then:
1. Open the repository's **Actions** tab.
2. Select **Build Nintendo 3DS homebrew**.
3. Choose **Run workflow** (or push a commit to trigger it automatically).
4. When the run finishes, open it and download the `meat-market-3dsx` artifact.

The workflow uses the official `devkitpro/devkitarm` container image, so devkitPro does not need to be installed on your Mac.

## Run on the New Nintendo 3DS
Extract the downloaded artifact. Copy `meat_market.3dsx` to:
`/3ds/meat_market/meat_market.3dsx`
on the SD card, then launch it from Homebrew Launcher.

This first workflow builds a `.3dsx` for Homebrew Launcher. It does not yet create a `.cia` for FBI installation.

## Local build requirements
For a local build, install devkitPro with the 3DS development group (devkitARM, libctru, citro3d and citro2d), then run `make` from this project directory.

## Development note
This is an early source prototype and has not yet been compiled or tested on hardware. If the GitHub Actions build fails, share the build log so the source or build configuration can be corrected.
