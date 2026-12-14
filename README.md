# Botis
<img width="255" height="255" alt="Botis" src="https://raw.githubusercontent.com/SaKaD666/pokeemerald-sdl2pc/refs/heads/main/icon.jpg" />

This is a portable C port of Emerald based on the [pret decompilation](https://github.com/pret/pokeemerald). It builds native executables for Linux, Windows, and Switch; it does not build GBA ROMs.

## Supported Platforms
- **Linux** (32-bit and 64-bit, SDL2 + Vulkan)
- **Windows** (32-bit and 64-bit MinGW with SDL2 + Vulkan, built from Linux or WSL)
- **Switch** (devkitA64, SDL2 + Vulkan)

## Highlights
- **16:9 Widescreen Rendering:** Native `320×180` output via a hardware-accelerated Vulkan compute PPU renderer (`gba_render.comp`) and native `lcd_perfect` Vulkan presentation pipeline (`lcd_perfect.vert` / `lcd_perfect.frag`).
- **Audio:** Integrated `agbplay` sound engine.
- **ROM Assets:** Loads graphics and audio from a US Emerald ROM (`pokeemerald.gba` placed next to the executable).
- **Gameplay Updates:** Physical/Special split, Fairy type and modernized type chart, Gen 4–9 hold items and abilities, expanded bag pockets, and a lot of QoL improvements.

To set up the repository and build all targets, see [INSTALL.md](INSTALL.md).

PokePorts Discord server: https://discord.gg/MSdkaXGT8e
