# Pokémon Emerald

This is a portable C port of Pokémon Emerald based on the [pret decompilation](https://github.com/pret/pokeemerald). It builds native executables for Linux, Windows, and Nintendo Switch; it does not build GBA ROMs.

Supported platforms:
- **Linux** (32-bit and 64-bit, SDL2 + Vulkan)
- **Windows** (32-bit and 64-bit MinGW with SDL2 + Vulkan, built from Linux or WSL)
- **Nintendo Switch** (`Botis.nro` via devkitA64, SDL2 + Vulkan)

Port highlights include 16:9 widescreen rendering (`320×180` via `RENDERER_LARGE_DRAW`), a hardware-accelerated Vulkan compute renderer (`gba_render.comp`), and Vulkan presentation with embedded `librashader` shader support (`shader.slangp` / `shader.slang`).

To set up the repository and build all targets, see [INSTALL.md](INSTALL.md).

PokePorts Discord server: https://discord.gg/MSdkaXGT8e
