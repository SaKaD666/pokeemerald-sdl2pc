# Couche SDL2 et plateforme

Abstraction SDL2, rendu Vulkan, audio plateforme, entrées, fichiers et stubs GBA (`src/platform/`, `include/platform/`, `include/gba/`, `asm/`).

Total : **53 audités**, **0 restants**, **0 hors périmètre** (53 entrées).

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `asm/macros.inc` | Modifié (fork) | Audité | — | [asm_macros.inc](asm_macros.inc.md) |
| `asm/macros/asm.inc` | Modifié (fork) | Audité | — | [asm_macros_asm.inc](asm_macros_asm.inc.md) |
| `asm/macros/battle_ai_script.inc` | Modifié (fork) | Audité | — | [asm_macros_battle_ai_script.inc](asm_macros_battle_ai_script.inc.md) |
| `asm/macros/battle_anim_script.inc` | Modifié (fork) | Audité | — | [asm_macros_battle_anim_script.inc](asm_macros_battle_anim_script.inc.md) |
| `asm/macros/battle_frontier/apprentice.inc` | Modifié (fork) | Audité | — | [apprentice.inc](apprentice.inc.md) |
| `asm/macros/battle_frontier/battle_arena.inc` | Modifié (fork) | Audité | — | [battle_arena.inc](battle_arena.inc.md) |
| `asm/macros/battle_frontier/battle_dome.inc` | Modifié (fork) | Audité | — | [battle_dome.inc](battle_dome.inc.md) |
| `asm/macros/battle_frontier/battle_factory.inc` | Modifié (fork) | Audité | — | [battle_factory.inc](battle_factory.inc.md) |
| `asm/macros/battle_frontier/battle_palace.inc` | Modifié (fork) | Audité | — | [battle_palace.inc](battle_palace.inc.md) |
| `asm/macros/battle_frontier/battle_pike.inc` | Modifié (fork) | Audité | — | [battle_pike.inc](battle_pike.inc.md) |
| `asm/macros/battle_frontier/battle_pyramid.inc` | Modifié (fork) | Audité | — | [battle_pyramid.inc](battle_pyramid.inc.md) |
| `asm/macros/battle_frontier/battle_tower.inc` | Modifié (fork) | Audité | — | [battle_tower.inc](battle_tower.inc.md) |
| `asm/macros/battle_frontier/frontier_util.inc` | Modifié (fork) | Audité | — | [frontier_util.inc](frontier_util.inc.md) |
| `asm/macros/battle_script.inc` | Modifié (fork) + battle | Audité | Haute | [asm_macros_battle_script.inc](asm_macros_battle_script.inc.md) |
| `asm/macros/battle_tent.inc` | Modifié (fork) | Audité | — | [battle_tent.inc](battle_tent.inc.md) |
| `asm/macros/bit_width.inc` | Ajouté (fork) | Audité | — | [asm_macros_bit_width.inc](asm_macros_bit_width.inc.md) |
| `asm/macros/contest_ai_script.inc` | Modifié (fork) | Audité | À revoir | [asm_macros_contest_ai_script.inc](asm_macros_contest_ai_script.inc.md) |
| `asm/macros/event.inc` | Modifié (fork) | Audité | — | [asm_macros_event.inc](asm_macros_event.inc.md) |
| `asm/macros/field_effect_script.inc` | Modifié (fork) | Audité | — | [asm_macros_field_effect_script.inc](asm_macros_field_effect_script.inc.md) |
| `asm/macros/function.inc` | Modifié (fork) | Audité | — | [asm_macros_function.inc](asm_macros_function.inc.md) |
| `asm/macros/m4a.inc` | Modifié (fork) | Audité | — | [asm_macros_m4a.inc](asm_macros_m4a.inc.md) |
| `asm/macros/map.inc` | Modifié (fork) | Audité | — | [asm_macros_map.inc](asm_macros_map.inc.md) |
| `asm/macros/movement.inc` | Modifié (fork) | Audité | — | [asm_macros_movement.inc](asm_macros_movement.inc.md) |
| `asm/macros/music_voice.inc` | Modifié (fork) | Audité | — | [asm_macros_music_voice.inc](asm_macros_music_voice.inc.md) |
| `asm/macros/trainer_hill.inc` | Modifié (fork) | Audité | — | [trainer_hill.inc](trainer_hill.inc.md) |
| `include/gba/defines.h` | Modifié (fork) | Audité | — | [defines.h](defines.h.md) |
| `include/gba/flash_internal.h` | Modifié (fork) + battle | Audité | — | [flash_internal.h](flash_internal.h.md) |
| `include/gba/gba.h` | Modifié (fork) | Audité | — | [gba.h](gba.h.md) |
| `include/gba/io_reg.h` | Modifié (fork) | Audité | — | [io_reg.h](io_reg.h.md) |
| `include/gba/isagbprint.h` | Modifié (fork) | Audité | — | [isagbprint.h](isagbprint.h.md) |
| `include/gba/m4a_internal.h` | Modifié (fork) | Audité | Faible | [m4a_internal.h](m4a_internal.h.md) |
| `include/gba/macro.h` | Modifié (fork) | Audité | Faible | [macro.h](macro.h.md) |
| `include/gba/multiboot.h` | Modifié (fork) | Audité | — | [multiboot.h](multiboot.h.md) |
| `include/gba/syscall.h` | Modifié (fork) | Audité | — | [syscall.h](syscall.h.md) |
| `include/gba/types.h` | Modifié (fork) | Audité | — | [types.h](types.h.md) |
| `include/platform/debug_tools.h` | Ajouté (fork) | Audité | — | [debug_tools.h](debug_tools.h.md) |
| `include/platform/dma.h` + `src/platform/dma.c` | Ajouté (fork) | Audité | Moyenne | [dma.c](dma.c.md) |
| `include/platform/framedraw.h` | Ajouté (fork) | Audité | — | [framedraw.h](framedraw.h.md) |
| `include/platform/gfx.h` + `src/platform/gfx.c` | Ajouté (fork) + battle | Audité | Moyenne | [gfx.c](gfx.c.md) |
| `include/platform/gpu_renderer.h` | Ajouté (fork) | Audité | Faible | [gpu_renderer.h](gpu_renderer.h.md) |
| `include/platform/ppu_alloc.h` + `src/platform/ppu_alloc.c` | Ajouté (fork) | Audité | Moyenne | [ppu_alloc.c](ppu_alloc.c.md) |
| `include/platform/ppu_tilepool.h` + `src/platform/ppu_tilepool.c` | Ajouté (fork) | Audité | — | [ppu_tilepool.c](ppu_tilepool.c.md) |
| `include/platform/system.h` + `src/platform/system.c` | Ajouté (fork) | Audité | Moyenne | [system.c](system.c.md) |
| `include/platform/vulkan_video.h` + `src/platform/vulkan_video.c` | Ajouté (fork) + battle | Audité | Moyenne | [vulkan_video.c](vulkan_video.c.md) |
| `src/platform/bios.c` | Ajouté (fork) | Audité | Haute | [bios.c](bios.c.md) |
| `src/platform/gba_render.comp` | Ajouté (fork) | Audité | Moyenne | [gba_render.comp](gba_render.comp.md) |
| `src/platform/lcd_perfect.frag` | Ajouté (fork) | Audité | — | [lcd_perfect.frag](lcd_perfect.frag.md) |
| `src/platform/lcd_perfect.vert` | Ajouté (fork) | Audité | — | [lcd_perfect.vert](lcd_perfect.vert.md) |
| `src/platform/rom_graphics.c` | Ajouté (fork) + battle | Audité | Moyenne | [rom_graphics.c](rom_graphics.c.md) |
| `src/platform/sdl2.c` | Ajouté (fork) + battle | Audité | Moyenne | [sdl2.c](sdl2.c.md) |
| `src/platform/win32res/icon.bmp` | Ajouté (fork) | Audité | — | [icon.bmp](icon.bmp.md) |
| `src/platform/win32res/icon.ico` | Ajouté (fork) | Audité | — | [icon.ico](icon.ico.md) |
| `src/platform/win32res/res.rc` | Ajouté (fork) | Audité | — | [res.rc](res.rc.md) |
