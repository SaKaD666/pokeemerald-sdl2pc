# Build & Installation

This repository builds native executables for Linux (32/64-bit), Windows (32/64-bit via MinGW from Linux or WSL), and Nintendo Switch (`Botis.nro`). Running `make` without arguments builds Linux 64-bit.

## Linux

On Debian or Ubuntu, install the required tools and libraries:

```sh
sudo apt update
sudo apt install build-essential git make zstd xxd libpng-dev libsdl2-dev libvulkan-dev
```

(`xxd` is used at build time to embed the default shader; `zstd` is used by `./build-all.sh` and `./build-switch.sh` to extract the staged `librashader` static libraries from `deps/librashader/`.)

Build and run the 64-bit Linux version:

```sh
make -j"$(nproc)"
./Botis64
```

The equivalent explicit target is `make linux`. For 32-bit Linux, also install multilib support and SDL2 for i386:

```sh
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install gcc-multilib g++-multilib libsdl2-dev:i386 libpng-dev:i386 libvulkan-dev:i386
make linux IS64BIT=0 -j"$(nproc)"
./Botis32
```

Linux 32-bit requires the matching 32-bit Vulkan loader and a 32-bit Vulkan driver/ICD for the installed GPU. Linux 32-bit and 64-bit both use Vulkan for 
presentation.

## Windows with WSL and MinGW

In a Debian or Ubuntu distribution under WSL, install MinGW tools for both architectures:

```sh
sudo apt update
sudo apt install build-essential git make curl zstd libpng-dev \
  gcc-mingw-w64-i686 g++-mingw-w64-i686 binutils-mingw-w64-i686 \
  gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 binutils-mingw-w64-x86-64
```

Download the MinGW development libraries from [SDL2 2.0.16](https://archive.org/download/sdl-2-2.0.16/SDL2-devel-2.0.16-mingw.tar.gz). Extract the archive under `build/deps/SDL2/`, so it contains `build/deps/SDL2/i686-w64-mingw32/` and `build/deps/SDL2/x86_64-w64-mingw32/`. Both `make` and `build-all.sh` accept `SDL2_DIR` to use another location.

`./build-all.sh` downloads the pinned MSYS2 Vulkan-Headers and Vulkan-Loader packages when the local dependencies are missing, verifies their SHA-256 checksums, and extracts only the headers and MinGW import libraries under `build/deps/Vulkan/`. The same command prepares these dependencies in CI after CI downloads SDL2. It requires `curl`, `sha256sum`, `zstd`, and `tar`. The Vulkan loader DLL is not bundled with the game; Windows provides it with a Vulkan-capable graphics driver. Direct `make winwsl` builds use the already prepared files under `build/deps/Vulkan/`.

Build the 64-bit Windows executable:

```sh
make winwsl -j"$(nproc)"
```

For 32-bit Windows:

```sh
make winwsl IS64BIT=0 -j"$(nproc)"
```

The output executables are `Botis64.exe` and `Botis32.exe`. SDL2 is linked statically, so you do not need to copy `SDL2.dll` beside the executable.

## Nintendo Switch

`./build-switch.sh` builds `Botis.nro` (using devkitA64, `libnx`, `switch-sdl2`, `deps/switch-vulkan/`, and `deps/librashader/`). It automatically stages the Switch SDK/dependencies under `build/deps/switch/` and extracts `liblibrashader_capi.a` into `build/deps/librashader/lib/switch/` before invoking `make switch`.

```sh
./build-switch.sh
```

## Single-target builds

For faster iteration on a single platform, use `./build-linux.sh` or `./build-windows.sh` (each defaults to `BITS=64`, and accepts `BITS=32`, `BITS=all`, and `--clean`):

```sh
./build-linux.sh          # builds Botis64
BITS=32 ./build-linux.sh  # builds Botis32
./build-windows.sh        # builds Botis64.exe (requires SDL2/Vulkan in build/deps/)
BITS=32 ./build-windows.sh
```

## Build all supported targets

After installing the Linux 32/64-bit dependencies and MinGW tools for both architectures, and preparing the SDL2 SDK above, build all five targets (`Botis64`, `Botis64.exe`, `Botis32`, `Botis32.exe`, and `Botis.nro`) from the repository root with:

```sh
./build-all.sh
```

The script automatically extracts `deps/librashader/` into `build/deps/librashader/`, uses all available CPU cores by default (set `JOBS` to override, e.g. `JOBS=8 ./build-all.sh`), and checks that the Linux i386 libraries, i686 MinGW tools, and SDL2 SDK are present before starting.

By default, `build-all.sh` keeps separate object caches for Linux, Windows, and Switch, each architecture, renderer, and debug/release mode. Make recompiles changed sources and their dependents; the script invalidates a target's cache if its compiler, build options, SDK libraries, or Makefile rules change. Use `./build-all.sh --clean` to clear all caches and executables and force a full rebuild. `make tidy` also clears all portable caches. CI continues to build Linux and Windows 64-bit only.

## Cleaning

`make tidy` removes build executables and all portable object caches, including older ROM artifacts, while preserving the SDL2 SDK and Vulkan development files. `make clean-sdl2` and `make clean-vulkan` remove those dependencies separately; `make clean` removes both along with tools and generated resources. Check `git status` before using `make clean`.

For help, see the [README](README.md) and the project Discord server.
