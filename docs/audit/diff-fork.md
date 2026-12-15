# Différentiel du fork (Git)

## Remotes et points de référence identifiés

| Référence | Commit / Remote | Description |
| :--- | :--- | :--- |
| `HEAD` (branche active) | `battle` (`ee2807ee5`) | Branche courante du fork `SaKaD666/pokeemerald-sdl2pc` |
| `lunos/gen4_bike` (merge-base) | `13f37cf974e8f227db9ee68b2ca7987cf1f509a8` | Ancêtre commun `pret/pokeemerald` (2020-10-06, PR #1223) |
| `main` (merge-base) | `4172de75b1051140e63c026afd0b247b1704ee10` | Point de divergence entre `main` et `battle` (2026-12-13) |
| `merrp/followers` | — | Aucun ancêtre commun partagé avec `HEAD` |

## 1. Différentiel global du fork (`13f37cf97..HEAD`)

`git diff --name-status 13f37cf974e8f227db9ee68b2ca7987cf1f509a8..HEAD` : **12210 entrées**

- Ajoutés (`A`) : 4206
- Modifiés (`M`) : 1944
- Supprimés (`D`) : 5510
- Renommés/Autres : 550
- Dont fichiers C/H (`src/` et `include/` hors `src/data/`) : **718**

## 2. Différentiel de la branche `battle` (`4172de75b..HEAD`)

`git diff --name-status 4172de75b1051140e63c026afd0b247b1704ee10..HEAD` : **8422 entrées**

- Ajoutés (`A`) : 3217
- Modifiés (`M`) : 105
- Supprimés (`D`) : 5100
- Renommés/Autres : 0
- Dont fichiers C/H (`src/` et `include/` hors `src/data/`) : **93**

### Fichiers C/H touchés sur `battle` (`src/` et `include/` hors `src/data/`)

| Fichier | Statut (`main..HEAD`) |
| :--- | :---: |
| `include/battle.h` | `M` |
| `include/battle_ai_book.h` | `A` |
| `include/battle_ai_distill.h` | `A` |
| `include/battle_ai_distill_compat.h` | `A` |
| `include/battle_ai_field_statuses.h` | `A` |
| `include/battle_ai_items.h` | `A` |
| `include/battle_ai_main.h` | `A` |
| `include/battle_ai_switch.h` | `A` |
| `include/battle_ai_util.h` | `A` |
| `include/battle_main.h` | `M` |
| `include/battle_message.h` | `M` |
| `include/battle_scripts.h` | `M` |
| `include/battle_transition.h` | `M` |
| `include/battle_util.h` | `M` |
| `include/cgb_audio.h` | `D` |
| `include/cgb_tables.h` | `D` |
| `include/constants/abilities.h` | `M` |
| `include/constants/battle.h` | `M` |
| `include/constants/battle_ai.h` | `M` |
| `include/constants/global.h` | `M` |
| `include/constants/hold_effects.h` | `M` |
| `include/constants/item.h` | `M` |
| `include/constants/items.h` | `M` |
| `include/constants/moves.h` | `M` |
| `include/constants/pokedex.h` | `M` |
| `include/constants/pokemon.h` | `M` |
| `include/constants/species.h` | `M` |
| `include/data.h` | `M` |
| `include/fldeff.h` | `M` |
| `include/fldeff_misc.h` | `M` |
| `include/gba/flash_internal.h` | `M` |
| `include/global.h` | `M` |
| `include/graphics.h` | `M` |
| `include/intro_credits_graphics.h` | `M` |
| `include/option_menu.h` | `M` |
| `include/pokemon.h` | `M` |
| `include/pokemon_icon.h` | `M` |
| `include/save.h` | `M` |
| `src/battle_ai_book.c` | `A` |
| `src/battle_ai_distill.c` | `A` |
| `src/battle_ai_distill_student.c` | `A` |
| `src/battle_ai_field_statuses.c` | `A` |
| `src/battle_ai_items.c` | `A` |
| `src/battle_ai_main.c` | `A` |
| `src/battle_ai_switch.c` | `A` |
| `src/battle_ai_util.c` | `A` |
| `src/battle_controller_player.c` | `M` |
| `src/battle_main.c` | `M` |
| `src/battle_message.c` | `M` |
| `src/battle_pyramid.c` | `M` |
| `src/battle_script_commands.c` | `M` |
| `src/battle_transition.c` | `M` |
| `src/battle_tv.c` | `M` |
| `src/battle_util.c` | `M` |
| `src/credits.c` | `M` |
| `src/debug.c` | `M` |
| `src/field_effect.c` | `M` |
| `src/field_specials.c` | `M` |
| `src/fldeff_cut.c` | `M` |
| `src/fldeff_misc.c` | `M` |
| `src/graphics.c` | `M` |
| `src/intro.c` | `M` |
| `src/intro_credits_graphics.c` | `M` |
| `src/item.c` | `M` |
| `src/item_icon.c` | `M` |
| `src/item_menu.c` | `M` |
| `src/item_menu_icons.c` | `M` |
| `src/load_save.c` | `M` |
| `src/m4a.c` | `M` |
| `src/m4a_tables.c` | `M` |
| `src/menu_specialized.c` | `M` |
| `src/music_player.c` | `M` |
| `src/option_menu.c` | `M` |
| `src/overworld.c` | `M` |
| `src/platform/cgb_audio.c` | `D` |
| `src/platform/gfx.c` | `M` |
| `src/platform/rom_graphics.c` | `A` |
| `src/platform/sdl2.c` | `M` |
| `src/platform/vulkan_video.c` | `M` |
| `src/pokedex.c` | `M` |
| `src/pokemon.c` | `M` |
| `src/pokemon_icon.c` | `M` |
| `src/pokemon_storage_system.c` | `M` |
| `src/pokemon_summary_screen.c` | `M` |
| `src/pokenav_main_menu.c` | `M` |
| `src/pokenav_match_call_gfx.c` | `M` |
| `src/pokenav_menu_handler_gfx.c` | `M` |
| `src/save.c` | `M` |
| `src/sound.c` | `M` |
| `src/sound_mixer.c` | `D` |
| `src/strings.c` | `M` |
| `src/trainer_see.c` | `M` |
| `src/window.c` | `M` |
