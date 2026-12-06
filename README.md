# Botis
<img width="255" height="255" alt="Botis" src="https://raw.githubusercontent.com/SaKaD666/pokeemerald-sdl2pc/refs/heads/main/icon.jpg" />
This is a portable C port of Emerald based on the [pret decompilation] (https://github.com/pret/pokeemerald). It builds native executables for Linux, Windows, and Switch; it does not build GBA ROMs.

Supported platforms:
- **Linux** (32-bit and 64-bit, SDL2 + Vulkan)
- **Windows** (32-bit and 64-bit MinGW with SDL2 + Vulkan, built from Linux or WSL)
- **Switch** (devkitA64, SDL2 + Vulkan)

Port highlights include 16:9 widescreen rendering (`320×180` via `RENDERER_LARGE_DRAW`), a hardware-accelerated Vulkan compute renderer (`gba_render.comp`), and Vulkan presentation with a modified `lcd-perfect` shader (`botis_lcd_perfect.vert` / `botis_lcd_perfect.frag`).

To set up the repository and build all targets, see [INSTALL.md](INSTALL.md).

PokePorts Discord server: https://discord.gg/MSdkaXGT8e
