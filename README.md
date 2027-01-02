# Nerve Source

This is Nerve Source, named after the nerve to even create this repository/pseudo fork of the Source Engine.

Nerve aims to provide the following:
1. The upgrade to 64-bit platforms
2. The modernisation of the codebase
3. The clean up of the Portal 2 code leak.
4. The removal of pre-compiled blobs.

Nerve Source implements code snippets from quite frankly too many places. Affectionately, this Source engine has been called 'Portal Strike: Global Offensive Fortress 2' while in development internally. This is because we've had to lift code from TF2 and CS:GO's engines in order to lessen the need to reimplement everything.

## DISCLAIMER

Nerve Source, and its developers are in no way affiliated with, endorsed by or developed by Valve Corporation. "Valve Hammer Editor", "Source", "Counter-Strike", "Counter-Strike: Global Offensive", "CS:GO", "DOTA", "DOTA2" "Half-Life 2", "Portal", "Portal 2", "Steam" and "Steamworks" are the intellectual property and are registered trademarks of Valve Corporation.

## How To Build

### Build Customisation

The build system can be indirectly changed through variables passed to the CMake command invoked in the build process.

The `NERVE_ENABLE_PROJECTS` variable controls what Source projects are enabled. This will eventually expand to the following options:
- `game`, The actual Source games.
- `dedicated`, The Source dedicated server.
- `hammer`, The Hammer editor
- `tests`, The unit tests for Source.

The `NERVE_ENABLE_GAMES` variable controls what Source games are enabled. As of now, these are the available options:
- `portal2`, Portal 2.

### Windows

> [!WARNING]
> The Windows build is currently untested. You will be entirely on your own. Good luck.

A Windows 64-bit build requires Microsoft Visual Studio (tested on 2026), alongside the CMake for Windows distribution, which can be found [here](https://cmake.org/download/), you'll want the MSI installer under 'Binary Distribution'.

You will also need a copy of Perl, see [this page](https://strawberryperl.com)

To build a debug build; it is as easy as the following commands:
1. `cmake -S . -B build`
2. `cmake --build build`
3. `cmake --install build --prefix </path/to/game/>`

The Windows build will only compile under MSVC, and not LLVM/clang-cl.

### macOS

Source for macOS (under 64-bit) targets a minimum of macOS 10.15 Catalina and higher, and requries either the Command Line Tools for Xcode, or the full Xcode installation.

CMake can be installed either via [Homebrew](https://brew.sh/) or [MacPorts](https://www.macports.org/).

Homebrew:
- `brew install cmake`

MacPorts:
- `sudo port install cmake`

To build a debug build; it is as easy as the following commands:
1. `cmake -S . -B build`
2. `cmake --build build`
3. `cmake --install build --prefix </path/to/game/>`

### Linux

On Fedora Linux, the following packages are required:
- libXcursor-devel
- libXi-devel
- libXrandr-devel
- libXScrnSaver-devel
- libXtst-devel
- wayland-devel
- vulkan-devel (is this really necessary? SDL2 can build w/o VK...)
- pipewire-devel
- libGL-devel
- freetype2-devel
- libxkbcommon-devel
- libuuid-devel

To build a debug build; it is as easy as the following commands:
1. `cmake -S . -B build`
2. `cmake --build build`
3. `cmake --install build --prefix </path/to/game/>`
