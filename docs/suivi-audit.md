# Suivi global de l'audit

Inventaire des **10388 fichiers** versionnés dans le dépôt (`git ls-files`) : **693 audités**, **0 restants** dans le périmètre (100.00%), et **49 entrées hors périmètre** (dépendances tierces, fichiers non-code, assets répétitifs).

## Tableau de bord

<div style="padding:1rem 1.2rem;border:1px solid rgba(128,128,128,0.28);border-radius:10px;background:rgba(128,128,128,0.06);margin-bottom:1.2rem;">
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Progression globale (hors périmètre exclu)</strong></span><span>693 / 693 (100.00%) — 0 restants</span></div><div style="width:100%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.00%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Build et outils</strong></span><span>95 / 95 (100.00%) — 0 restants</span></div><div style="width:100.00%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.0%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Couche SDL2 et plateforme</strong></span><span>53 / 53 (100.00%) — 0 restants</span></div><div style="width:100.00%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.0%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Moteur cœur</strong></span><span>114 / 114 (100.00%) — 0 restants</span></div><div style="width:100.00%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.0%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Overworld et scripts</strong></span><span>89 / 89 (100.00%) — 0 restants</span></div><div style="width:100%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.0%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Combat et Pokémon</strong></span><span>137 / 137 (100.00%) — 0 restants</span></div><div style="width:100%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.0%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Interfaces et menus</strong></span><span>89 / 89 (100.00%) — 0 restants</span></div><div style="width:100%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.0%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Audio</strong></span><span>8 / 8 (100.00%) — 0 restants</span></div><div style="width:100%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.0%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
<div style="margin-bottom:0.65rem;"><div style="display:flex;justify-content:space-between;font-size:0.88rem;margin-bottom:0.2rem;"><span><strong>Données et assets</strong></span><span>108 / 108 (100.00%) — 0 restants</span></div><div style="width:100%;height:10px;border-radius:999px;background:rgba(128,128,128,0.22);overflow:hidden;"><div style="width:100.00%;height:100%;border-radius:999px;background:linear-gradient(90deg,#2e7d32,#66bb6a);"></div></div></div>
</div>

```mermaid
%%{init: {'theme': 'base', 'themeVariables': {'pie1': '#43a047', 'pie2': '#78909c', 'pieStrokeColor': 'transparent', 'pieSectionTextColor': '#ffffff'}}}%%
pie showData
    title Avancement global de l'audit (périmètre actif)
    "Audités" : 693
    "Restants" : 0
```

## Répartition par module

| Module | Audités | Restants | Hors périmètre | Fiche |
| :--- | :---: | :---: | :---: | :--- |
| Build et outils | 95 | 0 | 28 | [`codebase/build-et-outils/`](codebase/build-et-outils/index.md) |
| Couche SDL2 et plateforme | 53 | 0 | 0 | [`codebase/couche-sdl2/`](codebase/couche-sdl2/index.md) |
| Moteur cœur | 114 | 0 | 1 | [`codebase/moteur-coeur/`](codebase/moteur-coeur/index.md) |
| Overworld et scripts | 89 | 0 | 0 | [`codebase/overworld-et-scripts/`](codebase/overworld-et-scripts/index.md) |
| Combat et Pokémon | 137 | 0 | 0 | [`codebase/combat-et-pokemon/`](codebase/combat-et-pokemon/index.md) |
| Interfaces et menus | 89 | 0 | 0 | [`codebase/interfaces-menus/`](codebase/interfaces-menus/index.md) |
| Audio | 8 | 0 | 0 | [`codebase/audio/`](codebase/audio/index.md) |
| Données et assets | 108 | 0 | 20 | [`codebase/donnees-et-assets/`](codebase/donnees-et-assets/index.md) |

## Build et outils

Makefile, scripts de build, dépendances et outillage (`tools/`, `deps/`).

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `.gitattributes` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `.gitignore` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `.gitmodules` | Ajouté (fork) + battle | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `INSTALL.md` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `Makefile` | Modifié (fork) + battle | Audité | Moyenne | [Makefile](codebase/build-et-outils/Makefile.md) |
| `README.md` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `audio_rules.mk` | Ajouté (fork) | Audité | Faible | [audio_rules.mk](codebase/build-et-outils/audio_rules.mk.md) |
| `build-all.sh` | Ajouté (fork) | Audité | Faible | [build-all.sh](codebase/build-et-outils/build-all.sh.md) |
| `build-debug.sh` | Ajouté (fork) | Audité | — | [build-debug.sh](codebase/build-et-outils/build-debug.sh.md) |
| `build-linux.sh` | Ajouté (fork) | Audité | Faible | [build-linux.sh](codebase/build-et-outils/build-linux.sh.md) |
| `build-switch.sh` | Ajouté (fork) | Audité | Faible | [build-switch.sh](codebase/build-et-outils/build-switch.sh.md) |
| `build-windows.sh` | Ajouté (fork) | Audité | Faible | [build-windows.sh](codebase/build-et-outils/build-windows.sh.md) |
| `charmap.txt` | Modifié (fork) | Audité | — | [charmap.txt](codebase/build-et-outils/charmap.txt.md) |
| `deps/agbplay` | Ajouté (fork) + battle | Audité | — | [CMakeLists.txt](codebase/build-et-outils/agbplay_CMakeLists.md) |
| `deps/switch-vulkan/` (37 fichiers) | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `graphics_file_rules.mk` | Modifié (fork) | Audité | — | [graphics_file_rules.mk](codebase/build-et-outils/graphics_file_rules.mk.md) |
| `icon.jpg` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `json_data_rules.mk` | Modifié (fork) | Audité | — | [json_data_rules.mk](codebase/build-et-outils/json_data_rules.mk.md) |
| `make_tools.mk` | Ajouté (fork) | Audité | Faible | [make_tools.mk](codebase/build-et-outils/make_tools.mk.md) |
| `map_data_rules.mk` | Modifié (fork) | Audité | — | [map_data_rules.mk](codebase/build-et-outils/map_data_rules.mk.md) |
| `tools/__pycache__/gen_seasonal_palettes.cpython-314.pyc` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/bin2c/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/bin2c/LICENSE` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/bin2c/Makefile` | Modifié (fork) | Audité | — | [bin2c_Makefile](codebase/build-et-outils/bin2c_Makefile.md) |
| `tools/bin2c/bin2c.c` | Non | Audité | Moyenne | [bin2c.c](codebase/build-et-outils/bin2c.c.md) |
| `tools/gbagfx/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/gbagfx/LICENSE` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/gbagfx/Makefile` | Modifié (fork) | Audité | — | [gbagfx_Makefile](codebase/build-et-outils/gbagfx_Makefile.md) |
| `tools/gbagfx/convert_png.c` | Modifié (fork) | Audité | Faible | [convert_png.c](codebase/build-et-outils/convert_png.c.md) |
| `tools/gbagfx/convert_png.h` | Non | Audité | Faible | [convert_png.c](codebase/build-et-outils/convert_png.c.md) |
| `tools/gbagfx/font.c` | Modifié (fork) | Audité | Faible | [font.c](codebase/build-et-outils/font.c.md) |
| `tools/gbagfx/font.h` | Non | Audité | Faible | [font.c](codebase/build-et-outils/font.c.md) |
| `tools/gbagfx/gfx.c` | Modifié (fork) | Audité | Moyenne | [gfx.c](codebase/build-et-outils/gfx.c.md) |
| `tools/gbagfx/gfx.h` | Modifié (fork) | Audité | Moyenne | [gfx.c](codebase/build-et-outils/gfx.c.md) |
| `tools/gbagfx/global.h` | Non | Audité | — | [options.h](codebase/build-et-outils/options.h.md) |
| `tools/gbagfx/huff.c` | Non | Audité | Faible | [huff.c](codebase/build-et-outils/huff.c.md) |
| `tools/gbagfx/huff.h` | Non | Audité | Faible | [huff.c](codebase/build-et-outils/huff.c.md) |
| `tools/gbagfx/jasc_pal.c` | Modifié (fork) | Audité | Faible | [jasc_pal.c](codebase/build-et-outils/jasc_pal.c.md) |
| `tools/gbagfx/jasc_pal.h` | Non | Audité | Faible | [jasc_pal.c](codebase/build-et-outils/jasc_pal.c.md) |
| `tools/gbagfx/lz.c` | Non | Audité | — | [lz.c](codebase/build-et-outils/lz.c.md) |
| `tools/gbagfx/lz.h` | Non | Audité | — | [lz.c](codebase/build-et-outils/lz.c.md) |
| `tools/gbagfx/main.c` | Modifié (fork) | Audité | Moyenne | [gbagfx_main.c](codebase/build-et-outils/gbagfx_main.c.md) |
| `tools/gbagfx/options.h` | Modifié (fork) | Audité | — | [options.h](codebase/build-et-outils/options.h.md) |
| `tools/gbagfx/rl.c` | Modifié (fork) | Audité | Faible | [rl.c](codebase/build-et-outils/rl.c.md) |
| `tools/gbagfx/rl.h` | Non | Audité | Faible | [rl.c](codebase/build-et-outils/rl.c.md) |
| `tools/gbagfx/util.c` | Non | Audité | — | [util.c](codebase/build-et-outils/util.c.md) |
| `tools/gbagfx/util.h` | Non | Audité | — | [util.c](codebase/build-et-outils/util.c.md) |
| `tools/gen_seasonal_palettes.py` | Ajouté (fork) | Audité | Faible | [gen_seasonal_palettes.py](codebase/build-et-outils/gen_seasonal_palettes.py.md) |
| `tools/jsonproc/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/jsonproc/Makefile` | Modifié (fork) | Audité | — | [jsonproc_Makefile](codebase/build-et-outils/jsonproc_Makefile.md) |
| `tools/jsonproc/inja.hpp` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/jsonproc/jsonproc.cpp` | Modifié (fork) | Audité | Faible | [jsonproc.cpp](codebase/build-et-outils/jsonproc.cpp.md) |
| `tools/jsonproc/jsonproc.h` | Non | Audité | — | [jsonproc.h](codebase/build-et-outils/jsonproc.h.md) |
| `tools/jsonproc/nlohmann/json.hpp` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/mapjson/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/mapjson/Makefile` | Modifié (fork) | Audité | — | [mapjson_Makefile](codebase/build-et-outils/mapjson_Makefile.md) |
| `tools/mapjson/json11.cpp`, `json11.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/mapjson/mapjson.cpp` | Modifié (fork) | Audité | Moyenne | [mapjson.cpp](codebase/build-et-outils/mapjson.cpp.md) |
| `tools/mapjson/mapjson.h` | Non | Audité | — | [mapjson.h](codebase/build-et-outils/mapjson.h.md) |
| `tools/mid2agb/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/mid2agb/LICENSE` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/mid2agb/Makefile` | Modifié (fork) | Audité | — | [mid2agb_Makefile](codebase/build-et-outils/mid2agb_Makefile.md) |
| `tools/mid2agb/agb.cpp` | Modifié (fork) | Audité | Faible | [mid2agb_agb.cpp](codebase/build-et-outils/mid2agb_agb.cpp.md) |
| `tools/mid2agb/agb.h` | Non | Audité | Faible | [mid2agb_agb.cpp](codebase/build-et-outils/mid2agb_agb.cpp.md) |
| `tools/mid2agb/error.cpp` | Non | Audité | — | [mid2agb_error.cpp](codebase/build-et-outils/mid2agb_error.cpp.md) |
| `tools/mid2agb/error.h` | Non | Audité | — | [mid2agb_error.cpp](codebase/build-et-outils/mid2agb_error.cpp.md) |
| `tools/mid2agb/main.cpp` | Modifié (fork) | Audité | Faible | [mid2agb_main.cpp](codebase/build-et-outils/mid2agb_main.cpp.md) |
| `tools/mid2agb/main.h` | Modifié (fork) | Audité | Faible | [mid2agb_main.cpp](codebase/build-et-outils/mid2agb_main.cpp.md) |
| `tools/mid2agb/midi.cpp` | Non | Audité | Faible | [mid2agb_midi.cpp](codebase/build-et-outils/mid2agb_midi.cpp.md) |
| `tools/mid2agb/midi.h` | Non | Audité | Faible | [mid2agb_midi.cpp](codebase/build-et-outils/mid2agb_midi.cpp.md) |
| `tools/mid2agb/tables.cpp` | Non | Audité | — | [mid2agb_tables.cpp](codebase/build-et-outils/mid2agb_tables.cpp.md) |
| `tools/mid2agb/tables.h` | Non | Audité | — | [mid2agb_tables.cpp](codebase/build-et-outils/mid2agb_tables.cpp.md) |
| `tools/preproc/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/preproc/LICENSE` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/preproc/Makefile` | Modifié (fork) | Audité | — | [preproc_Makefile](codebase/build-et-outils/preproc_Makefile.md) |
| `tools/preproc/asm_file.cpp` | Modifié (fork) | Audité | Moyenne | [asm_file.cpp](codebase/build-et-outils/asm_file.cpp.md) |
| `tools/preproc/asm_file.h` | Modifié (fork) | Audité | Moyenne | [asm_file.cpp](codebase/build-et-outils/asm_file.cpp.md) |
| `tools/preproc/c_file.cpp` | Modifié (fork) | Audité | Faible | [c_file.cpp](codebase/build-et-outils/c_file.cpp.md) |
| `tools/preproc/c_file.h` | Modifié (fork) | Audité | Faible | [c_file.cpp](codebase/build-et-outils/c_file.cpp.md) |
| `tools/preproc/char_util.h` | Modifié (fork) | Audité | — | [char_util.h](codebase/build-et-outils/char_util.h.md) |
| `tools/preproc/charmap.cpp` | Modifié (fork) | Audité | Moyenne | [charmap.cpp](codebase/build-et-outils/charmap.cpp.md) |
| `tools/preproc/charmap.h` | Non | Audité | Moyenne | [charmap.cpp](codebase/build-et-outils/charmap.cpp.md) |
| `tools/preproc/io.cpp` | Ajouté (fork) | Audité | Moyenne | [io.cpp](codebase/build-et-outils/io.cpp.md) |
| `tools/preproc/io.h` | Ajouté (fork) | Audité | Moyenne | [io.cpp](codebase/build-et-outils/io.cpp.md) |
| `tools/preproc/preproc.cpp` | Modifié (fork) | Audité | Moyenne | [preproc.cpp](codebase/build-et-outils/preproc.cpp.md) |
| `tools/preproc/preproc.h` | Non | Audité | — | [preproc.h](codebase/build-et-outils/preproc.h.md) |
| `tools/preproc/string_parser.cpp` | Modifié (fork) | Audité | Moyenne | [string_parser.cpp](codebase/build-et-outils/string_parser.cpp.md) |
| `tools/preproc/string_parser.h` | Non | Audité | Moyenne | [string_parser.cpp](codebase/build-et-outils/string_parser.cpp.md) |
| `tools/preproc/utf8.cpp` | Non | Audité | — | [utf8.cpp](codebase/build-et-outils/utf8.cpp.md) |
| `tools/preproc/utf8.h` | Non | Audité | — | [utf8.cpp](codebase/build-et-outils/utf8.cpp.md) |
| `tools/rsfont/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/rsfont/LICENSE` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/rsfont/Makefile` | Modifié (fork) | Audité | — | [rsfont_Makefile](codebase/build-et-outils/rsfont_Makefile.md) |
| `tools/rsfont/convert_png.c` | Non | Audité | — | [rsfont_convert_png.c](codebase/build-et-outils/rsfont_convert_png.c.md) |
| `tools/rsfont/convert_png.h` | Non | Audité | — | [rsfont_convert_png.c](codebase/build-et-outils/rsfont_convert_png.c.md) |
| `tools/rsfont/font.c` | Non | Audité | Faible | [rsfont_font.c](codebase/build-et-outils/rsfont_font.c.md) |
| `tools/rsfont/font.h` | Non | Audité | Faible | [rsfont_font.c](codebase/build-et-outils/rsfont_font.c.md) |
| `tools/rsfont/gfx.h` | Non | Audité | — | [rsfont_gfx.h](codebase/build-et-outils/rsfont_gfx.h.md) |
| `tools/rsfont/global.h` | Non | Audité | — | [rsfont_gfx.h](codebase/build-et-outils/rsfont_gfx.h.md) |
| `tools/rsfont/main.c` | Non | Audité | Faible | [rsfont_main.c](codebase/build-et-outils/rsfont_main.c.md) |
| `tools/rsfont/util.c` | Non | Audité | Faible | [rsfont_util.c](codebase/build-et-outils/rsfont_util.c.md) |
| `tools/rsfont/util.h` | Non | Audité | Faible | [rsfont_util.c](codebase/build-et-outils/rsfont_util.c.md) |
| `tools/scaninc/.gitignore` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/scaninc/LICENSE` | Non | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/scaninc/Makefile` | Modifié (fork) | Audité | — | [scaninc_Makefile](codebase/build-et-outils/scaninc_Makefile.md) |
| `tools/scaninc/asm_file.cpp` | Modifié (fork) | Audité | Moyenne | [scaninc_asm_file.cpp](codebase/build-et-outils/scaninc_asm_file.cpp.md) |
| `tools/scaninc/asm_file.h` | Non | Audité | Moyenne | [scaninc_asm_file.cpp](codebase/build-et-outils/scaninc_asm_file.cpp.md) |
| `tools/scaninc/c_file.cpp` | Modifié (fork) | Audité | Moyenne | [scaninc_c_file.cpp](codebase/build-et-outils/scaninc_c_file.cpp.md) |
| `tools/scaninc/c_file.h` | Modifié (fork) | Audité | Moyenne | [scaninc_c_file.cpp](codebase/build-et-outils/scaninc_c_file.cpp.md) |
| `tools/scaninc/scaninc.cpp` | Modifié (fork) | Audité | Moyenne | [scaninc.cpp](codebase/build-et-outils/scaninc.cpp.md) |
| `tools/scaninc/scaninc.h` | Modifié (fork) | Audité | Moyenne | [scaninc.cpp](codebase/build-et-outils/scaninc.cpp.md) |
| `tools/scaninc/source_file.cpp` | Modifié (fork) | Audité | — | [source_file.cpp](codebase/build-et-outils/source_file.cpp.md) |
| `tools/scaninc/source_file.h` | Modifié (fork) | Audité | — | [source_file.cpp](codebase/build-et-outils/source_file.cpp.md) |
| `tools/wav2agb/.gitignore` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/wav2agb/LICENSE` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/wav2agb/Makefile` | Ajouté (fork) | Audité | — | [wav2agb_Makefile](codebase/build-et-outils/wav2agb_Makefile.md) |
| `tools/wav2agb/README.md` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/build-et-outils/index.md) |
| `tools/wav2agb/converter.cpp` | Ajouté (fork) | Audité | — | [wav2agb_converter.cpp](codebase/build-et-outils/wav2agb_converter.cpp.md) |
| `tools/wav2agb/converter.h` | Ajouté (fork) | Audité | — | [wav2agb_converter.cpp](codebase/build-et-outils/wav2agb_converter.cpp.md) |
| `tools/wav2agb/test_fast_compress.sh` | Ajouté (fork) | Audité | — | [test_fast_compress.sh](codebase/build-et-outils/test_fast_compress.sh.md) |
| `tools/wav2agb/wav2agb.cpp` | Ajouté (fork) | Audité | — | [wav2agb.cpp](codebase/build-et-outils/wav2agb.cpp.md) |
| `tools/wav2agb/wav_file.cpp` | Ajouté (fork) | Audité | — | [wav_file.cpp](codebase/build-et-outils/wav_file.cpp.md) |
| `tools/wav2agb/wav_file.h` | Ajouté (fork) | Audité | — | [wav_file.cpp](codebase/build-et-outils/wav_file.cpp.md) |


## Couche SDL2 et plateforme

Abstraction SDL2, rendu Vulkan, audio plateforme, entrées, fichiers et stubs GBA (`src/platform/`, `include/platform/`, `include/gba/`, `asm/`).

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `asm/macros.inc` | Modifié (fork) | Audité | — | [asm_macros.inc](codebase/couche-sdl2/asm_macros.inc.md) |
| `asm/macros/asm.inc` | Modifié (fork) | Audité | — | [asm_macros_asm.inc](codebase/couche-sdl2/asm_macros_asm.inc.md) |
| `asm/macros/battle_ai_script.inc` | Modifié (fork) | Audité | — | [asm_macros_battle_ai_script.inc](codebase/couche-sdl2/asm_macros_battle_ai_script.inc.md) |
| `asm/macros/battle_anim_script.inc` | Modifié (fork) | Audité | — | [asm_macros_battle_anim_script.inc](codebase/couche-sdl2/asm_macros_battle_anim_script.inc.md) |
| `asm/macros/battle_frontier/apprentice.inc` | Modifié (fork) | Audité | — | [apprentice.inc](codebase/couche-sdl2/apprentice.inc.md) |
| `asm/macros/battle_frontier/battle_arena.inc` | Modifié (fork) | Audité | — | [battle_arena.inc](codebase/couche-sdl2/battle_arena.inc.md) |
| `asm/macros/battle_frontier/battle_dome.inc` | Modifié (fork) | Audité | — | [battle_dome.inc](codebase/couche-sdl2/battle_dome.inc.md) |
| `asm/macros/battle_frontier/battle_factory.inc` | Modifié (fork) | Audité | — | [battle_factory.inc](codebase/couche-sdl2/battle_factory.inc.md) |
| `asm/macros/battle_frontier/battle_palace.inc` | Modifié (fork) | Audité | — | [battle_palace.inc](codebase/couche-sdl2/battle_palace.inc.md) |
| `asm/macros/battle_frontier/battle_pike.inc` | Modifié (fork) | Audité | — | [battle_pike.inc](codebase/couche-sdl2/battle_pike.inc.md) |
| `asm/macros/battle_frontier/battle_pyramid.inc` | Modifié (fork) | Audité | — | [battle_pyramid.inc](codebase/couche-sdl2/battle_pyramid.inc.md) |
| `asm/macros/battle_frontier/battle_tower.inc` | Modifié (fork) | Audité | — | [battle_tower.inc](codebase/couche-sdl2/battle_tower.inc.md) |
| `asm/macros/battle_frontier/frontier_util.inc` | Modifié (fork) | Audité | — | [frontier_util.inc](codebase/couche-sdl2/frontier_util.inc.md) |
| `asm/macros/battle_script.inc` | Modifié (fork) + battle | Audité | Haute | [asm_macros_battle_script.inc](codebase/couche-sdl2/asm_macros_battle_script.inc.md) |
| `asm/macros/battle_tent.inc` | Modifié (fork) | Audité | — | [battle_tent.inc](codebase/couche-sdl2/battle_tent.inc.md) |
| `asm/macros/bit_width.inc` | Ajouté (fork) | Audité | — | [asm_macros_bit_width.inc](codebase/couche-sdl2/asm_macros_bit_width.inc.md) |
| `asm/macros/contest_ai_script.inc` | Modifié (fork) | Audité | À revoir | [asm_macros_contest_ai_script.inc](codebase/couche-sdl2/asm_macros_contest_ai_script.inc.md) |
| `asm/macros/event.inc` | Modifié (fork) | Audité | — | [asm_macros_event.inc](codebase/couche-sdl2/asm_macros_event.inc.md) |
| `asm/macros/field_effect_script.inc` | Modifié (fork) | Audité | — | [asm_macros_field_effect_script.inc](codebase/couche-sdl2/asm_macros_field_effect_script.inc.md) |
| `asm/macros/function.inc` | Modifié (fork) | Audité | — | [asm_macros_function.inc](codebase/couche-sdl2/asm_macros_function.inc.md) |
| `asm/macros/m4a.inc` | Modifié (fork) | Audité | — | [asm_macros_m4a.inc](codebase/couche-sdl2/asm_macros_m4a.inc.md) |
| `asm/macros/map.inc` | Modifié (fork) | Audité | — | [asm_macros_map.inc](codebase/couche-sdl2/asm_macros_map.inc.md) |
| `asm/macros/movement.inc` | Modifié (fork) | Audité | — | [asm_macros_movement.inc](codebase/couche-sdl2/asm_macros_movement.inc.md) |
| `asm/macros/music_voice.inc` | Modifié (fork) | Audité | — | [asm_macros_music_voice.inc](codebase/couche-sdl2/asm_macros_music_voice.inc.md) |
| `asm/macros/trainer_hill.inc` | Modifié (fork) | Audité | — | [trainer_hill.inc](codebase/couche-sdl2/trainer_hill.inc.md) |
| `include/gba/defines.h` | Modifié (fork) | Audité | — | [defines.h](codebase/couche-sdl2/defines.h.md) |
| `include/gba/flash_internal.h` | Modifié (fork) + battle | Audité | — | [flash_internal.h](codebase/couche-sdl2/flash_internal.h.md) |
| `include/gba/gba.h` | Modifié (fork) | Audité | — | [gba.h](codebase/couche-sdl2/gba.h.md) |
| `include/gba/io_reg.h` | Modifié (fork) | Audité | — | [io_reg.h](codebase/couche-sdl2/io_reg.h.md) |
| `include/gba/isagbprint.h` | Modifié (fork) | Audité | — | [isagbprint.h](codebase/couche-sdl2/isagbprint.h.md) |
| `include/gba/m4a_internal.h` | Modifié (fork) | Audité | Faible | [m4a_internal.h](codebase/couche-sdl2/m4a_internal.h.md) |
| `include/gba/macro.h` | Modifié (fork) | Audité | Faible | [macro.h](codebase/couche-sdl2/macro.h.md) |
| `include/gba/multiboot.h` | Modifié (fork) | Audité | — | [multiboot.h](codebase/couche-sdl2/multiboot.h.md) |
| `include/gba/syscall.h` | Modifié (fork) | Audité | — | [syscall.h](codebase/couche-sdl2/syscall.h.md) |
| `include/gba/types.h` | Modifié (fork) | Audité | — | [types.h](codebase/couche-sdl2/types.h.md) |
| `include/platform/debug_tools.h` | Ajouté (fork) | Audité | — | [debug_tools.h](codebase/couche-sdl2/debug_tools.h.md) |
| `include/platform/dma.h` + `src/platform/dma.c` | Ajouté (fork) | Audité | Moyenne | [dma.c](codebase/couche-sdl2/dma.c.md) |
| `include/platform/framedraw.h` | Ajouté (fork) | Audité | — | [framedraw.h](codebase/couche-sdl2/framedraw.h.md) |
| `include/platform/gfx.h` + `src/platform/gfx.c` | Ajouté (fork) + battle | Audité | Moyenne | [gfx.c](codebase/couche-sdl2/gfx.c.md) |
| `include/platform/gpu_renderer.h` | Ajouté (fork) | Audité | Faible | [gpu_renderer.h](codebase/couche-sdl2/gpu_renderer.h.md) |
| `include/platform/ppu_alloc.h` + `src/platform/ppu_alloc.c` | Ajouté (fork) | Audité | Moyenne | [ppu_alloc.c](codebase/couche-sdl2/ppu_alloc.c.md) |
| `include/platform/ppu_tilepool.h` + `src/platform/ppu_tilepool.c` | Ajouté (fork) | Audité | — | [ppu_tilepool.c](codebase/couche-sdl2/ppu_tilepool.c.md) |
| `include/platform/system.h` + `src/platform/system.c` | Ajouté (fork) | Audité | Moyenne | [system.c](codebase/couche-sdl2/system.c.md) |
| `include/platform/vulkan_video.h` + `src/platform/vulkan_video.c` | Ajouté (fork) + battle | Audité | Moyenne | [vulkan_video.c](codebase/couche-sdl2/vulkan_video.c.md) |
| `src/platform/bios.c` | Ajouté (fork) | Audité | Haute | [bios.c](codebase/couche-sdl2/bios.c.md) |
| `src/platform/gba_render.comp` | Ajouté (fork) | Audité | Moyenne | [gba_render.comp](codebase/couche-sdl2/gba_render.comp.md) |
| `src/platform/lcd_perfect.frag` | Ajouté (fork) | Audité | — | [lcd_perfect.frag](codebase/couche-sdl2/lcd_perfect.frag.md) |
| `src/platform/lcd_perfect.vert` | Ajouté (fork) | Audité | — | [lcd_perfect.vert](codebase/couche-sdl2/lcd_perfect.vert.md) |
| `src/platform/rom_graphics.c` | Ajouté (fork) + battle | Audité | Moyenne | [rom_graphics.c](codebase/couche-sdl2/rom_graphics.c.md) |
| `src/platform/sdl2.c` | Ajouté (fork) + battle | Audité | Moyenne | [sdl2.c](codebase/couche-sdl2/sdl2.c.md) |
| `src/platform/win32res/icon.bmp` | Ajouté (fork) | Audité | — | [icon.bmp](codebase/couche-sdl2/icon.bmp.md) |
| `src/platform/win32res/icon.ico` | Ajouté (fork) | Audité | — | [icon.ico](codebase/couche-sdl2/icon.ico.md) |
| `src/platform/win32res/res.rc` | Ajouté (fork) | Audité | — | [res.rc](codebase/couche-sdl2/res.rc.md) |


## Moteur cœur

Boucle principale, tâches, sprites, fenêtres, textes, sauvegarde, RNG, maths et constantes globales.

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `constants/constants.inc` | Modifié (fork) | Audité | — | [constants.inc](codebase/moteur-coeur/constants.inc.md) |
| `constants/gba_constants.inc` | Non (identique à la base) | Audité | — | [gba_constants.inc](codebase/moteur-coeur/gba_constants.inc.md) |
| `constants/global.inc` | Non (identique à la base) | Audité | Faible | [global.inc](codebase/moteur-coeur/global.inc.md) |
| `constants/tms_hms.inc` | Non (pret) | Audité | Faible | [tms_hms.inc](codebase/moteur-coeur/tms_hms.inc.md) |
| `include/AgbRfu_LinkManager.h` + `src/AgbRfu_LinkManager.c` | Modifié (fork) | Audité | Moyenne | [AgbRfu_LinkManager.c](codebase/moteur-coeur/AgbRfu_LinkManager.c.md) |
| `include/agb_flash.h` + `src/agb_flash.c` | Modifié (fork) | Audité | — | [agb_flash.c](codebase/moteur-coeur/agb_flash.c.md) |
| `include/battle.h` | Modifié (fork) + battle | Audité | — | [battle.h](codebase/moteur-coeur/battle.h.md) |
| `include/bg.h` + `src/bg.c` | Ajouté (fork) | Audité | Faible | [bg.c](codebase/moteur-coeur/bg.c.md) |
| `include/blit.h` + `src/blit.c` | Modifié (fork) | Audité | Faible | [blit.c](codebase/moteur-coeur/blit.c.md) |
| `include/clear_save_data_menu.h` | Non (permissions uniquement) | Audité | — | [clear_save_data_menu.h](codebase/moteur-coeur/clear_save_data_menu.h.md) |
| `include/config.h` | Modifié (fork) | Audité | — | [config.h](codebase/moteur-coeur/config.h.md) |
| `include/constants/.gitignore` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/moteur-coeur/index.md) |
| `include/constants/abilities.h` | Modifié (fork) + battle | Audité | — | [abilities.h](codebase/moteur-coeur/abilities.h.md) |
| `include/constants/battle.h` | Modifié (fork) + battle | Audité | — | [battle.h](codebase/moteur-coeur/battle.h.md) |
| `include/constants/characters.h` | Ajouté (fork) | Audité | — | [characters.h](codebase/moteur-coeur/characters.h.md) |
| `include/constants/comparison_operators.h` | Ajouté (fork) | Audité | — | [comparison_operators.h](codebase/moteur-coeur/comparison_operators.h.md) |
| `include/constants/flags.h` | Modifié (fork) | Audité | — | [flags.h](codebase/moteur-coeur/flags.h.md) |
| `include/constants/game_stat.h` | Modifié (fork) | Audité | — | [game_stat.h](codebase/moteur-coeur/game_stat.h.md) |
| `include/constants/global.h` | Modifié (fork) + battle | Audité | — | [constants/global.h](codebase/moteur-coeur/constants_global.h.md) |
| `include/constants/maps.h` | Modifié (fork) | Audité | — | [maps.h](codebase/moteur-coeur/maps.h.md) |
| `include/constants/opponents.h` | Non (identique à la base) | Audité | Faible | [opponents.h](codebase/moteur-coeur/opponents.h.md) |
| `include/constants/rematches.h` | Ajouté (fork) | Audité | — | [rematches.h](codebase/moteur-coeur/rematches.h.md) |
| `include/constants/rgb.h` | Modifié (fork) | Audité | — | [rgb.h](codebase/moteur-coeur/rgb.h.md) |
| `include/constants/songs.h` | Modifié (fork) | Audité | — | [songs.h](codebase/moteur-coeur/songs.h.md) |
| `include/constants/tms_hms.h` | Ajouté (fork) | Audité | — | [tms_hms.h](codebase/moteur-coeur/tms_hms.h.md) |
| `include/constants/trainer_types.h` | Modifié (fork) | Audité | — | [trainer_types.h](codebase/moteur-coeur/trainer_types.h.md) |
| `include/constants/trainers.h` | Modifié (fork) | Audité | — | [trainers.h](codebase/moteur-coeur/trainers.h.md) |
| `include/constants/vars.h` | Modifié (fork) | Audité | — | [vars.h](codebase/moteur-coeur/vars.h.md) |
| `include/crt0.h` | Modifié (fork) | Audité | — | [crt0.h](codebase/moteur-coeur/crt0.h.md) |
| `include/data.h` + `src/data.c` | Modifié (fork) + battle | Audité | — | [data.c](codebase/moteur-coeur/data.c.md) |
| `include/day_night.h` + `src/day_night.c` | Ajouté (fork) | Audité | — | [day_night.c](codebase/moteur-coeur/day_night.c.md) |
| `include/debug.h` + `src/debug.c` | Ajouté (fork) + battle | Audité | — | [debug.c](codebase/moteur-coeur/debug.c.md) |
| `include/decompress.h` + `src/decompress.c` | Modifié (fork) | Audité | Faible | [decompress.c](codebase/moteur-coeur/decompress.c.md) |
| `include/dewford_trend.h` + `src/dewford_trend.c` | Modifié (fork) | Audité | — | [dewford_trend.c](codebase/moteur-coeur/dewford_trend.c.md) |
| `include/digit_obj_util.h` + `src/digit_obj_util.c` | Modifié (fork) | Audité | Faible | [digit_obj_util.c](codebase/moteur-coeur/digit_obj_util.c.md) |
| `include/dma3.h` | Ajouté (fork) | Audité | — | [dma3.h](codebase/moteur-coeur/dma3.h.md) |
| `include/fieldmap.h` + `src/fieldmap.c` | Modifié (fork) | Audité | — | [fieldmap.c](codebase/moteur-coeur/fieldmap.c.md) |
| `include/fldeff.h` | Modifié (fork) + battle | Audité | — | [fldeff.h](codebase/moteur-coeur/fldeff.h.md) |
| `include/fonts.h` + `src/fonts.c` | Ajouté (fork) | Audité | — | [fonts.c](codebase/moteur-coeur/fonts.c.md) |
| `include/gametypes.h` | Ajouté (fork) | Audité | — | [gametypes.h](codebase/moteur-coeur/gametypes.h.md) |
| `include/give_gift_ribbon_to_party.h` + `src/give_gift_ribbon_to_party.c` | Ajouté (fork) | Audité | Moyenne | [give_gift_ribbon_to_party.c](codebase/moteur-coeur/give_gift_ribbon_to_party.c.md) |
| `include/global.berry.h` | Modifié (fork) | Audité | — | [global.berry.h](codebase/moteur-coeur/global.berry.h.md) |
| `include/global.fieldmap.h` | Modifié (fork) | Audité | Moyenne | [global.fieldmap.h](codebase/moteur-coeur/global.fieldmap.h.md) |
| `include/global.h` | Modifié (fork) + battle | Audité | Moyenne | [global.h](codebase/moteur-coeur/global.h.md) |
| `include/global.tv.h` | Modifié (fork) | Audité | — | [global.tv.h](codebase/moteur-coeur/global.tv.h.md) |
| `include/gpu_regs.h` + `src/gpu_regs.c` | Ajouté (fork) | Audité | Faible | [gpu_regs.c](codebase/moteur-coeur/gpu_regs.c.md) |
| `include/graphics.h` + `src/graphics.c` | Modifié (fork) + battle | Audité | Faible | [graphics.c](codebase/moteur-coeur/graphics.c.md) |
| `include/gym_leader_rematch.h` + `src/gym_leader_rematch.c` | Modifié (fork) | Audité | — | [gym_leader_rematch.c](codebase/moteur-coeur/gym_leader_rematch.c.md) |
| `include/heal_location.h` + `src/heal_location.c` | Modifié (fork) | Audité | — | [heal_location.c](codebase/moteur-coeur/heal_location.c.md) |
| `include/image_processing_effects.h` + `src/image_processing_effects.c` | Modifié (fork) | Audité | Faible | [image_processing_effects.c](codebase/moteur-coeur/image_processing_effects.c.md) |
| `include/international_string_util.h` + `src/international_string_util.c` | Modifié (fork) | Audité | — | [international_string_util.c](codebase/moteur-coeur/international_string_util.c.md) |
| `include/io_reg.h` + `src/io_reg.c` | Modifié (fork) | Audité | — | [io_reg.c](codebase/moteur-coeur/io_reg.c.md) |
| `include/landmark.h` + `src/landmark.c` | Modifié (fork) | Audité | — | [landmark.c](codebase/moteur-coeur/landmark.c.md) |
| `include/libgcnmultiboot.h` | Modifié (fork) | Audité | Faible | [libgcnmultiboot.h](codebase/moteur-coeur/libgcnmultiboot.h.md) |
| `include/librfu.h` | Modifié (fork) | Audité | Moyenne | [librfu.h](codebase/moteur-coeur/librfu.h.md) |
| `include/link.h` + `src/link.c` | Modifié (fork) | Audité | Moyenne | [link.c](codebase/moteur-coeur/link.c.md) |
| `include/load_save.h` + `src/load_save.c` | Modifié (fork) + battle | Audité | — | [load_save.c](codebase/moteur-coeur/load_save.c.md) |
| `include/lottery_corner.h` + `src/lottery_corner.c` | Modifié (fork) | Audité | Faible | [lottery_corner.c](codebase/moteur-coeur/lottery_corner.c.md) |
| `include/main.h` + `src/main.c` | Modifié (fork) | Audité | Moyenne | [main.c](codebase/moteur-coeur/main.c.md) |
| `include/malloc.h` + `src/malloc.c` | Ajouté (fork) | Audité | Faible | [malloc.c](codebase/moteur-coeur/malloc.c.md) |
| `include/math_util.h` + `src/math_util.c` | Modifié (fork) | Audité | Moyenne | [math_util.c](codebase/moteur-coeur/math_util.c.md) |
| `include/mini_printf.h` + `src/mini_printf.c` | Ajouté (fork) | Audité | Haute | [mini_printf.c](codebase/moteur-coeur/mini_printf.c.md) |
| `include/mon_markings.h` + `src/mon_markings.c` | Modifié (fork) | Audité | Faible | [mon_markings.c](codebase/moteur-coeur/mon_markings.c.md) |
| `include/mp2k_common.h` | Ajouté (fork) | Audité | — | [mp2k_common.h](codebase/moteur-coeur/mp2k_common.h.md) |
| `include/multiboot.h` + `src/multiboot.c` | Modifié (fork) | Audité | Faible | [multiboot.c](codebase/moteur-coeur/multiboot.c.md) |
| `include/multiboot_pokemon_colosseum.h` | Modifié (fork) | Audité | Faible | [multiboot_pokemon_colosseum.h](codebase/moteur-coeur/multiboot_pokemon_colosseum.h.md) |
| `include/new_game.h` + `src/new_game.c` | Modifié (fork) | Audité | Haute | [new_game.c](codebase/moteur-coeur/new_game.c.md) |
| `include/palette.h` + `src/palette.c` | Modifié (fork) | Audité | Moyenne | [palette.c](codebase/moteur-coeur/palette.c.md) |
| `include/palette_util.h` + `src/palette_util.c` | Modifié (fork) | Audité | Moyenne | [palette_util.c](codebase/moteur-coeur/palette_util.c.md) |
| `include/platform.h` | Ajouté (fork) | Audité | Moyenne | [platform.h](codebase/moteur-coeur/platform.h.md) |
| `include/play_time.h` + `src/play_time.c` | Modifié (fork) | Audité | — | [play_time.c](codebase/moteur-coeur/play_time.c.md) |
| `include/pokeball.h` + `src/pokeball.c` | Modifié (fork) | Audité | — | [pokeball.c](codebase/moteur-coeur/pokeball.c.md) |
| `include/qol_field_moves.h` + `src/qol_field_moves.c` | Ajouté (fork) | Audité | Faible | [qol_field_moves.c](codebase/moteur-coeur/qol_field_moves.c.md) |
| `include/random.h` + `src/random.c` | Modifié (fork) | Audité | — | [random.c](codebase/moteur-coeur/random.c.md) |
| `include/recorded_battle.h` + `src/recorded_battle.c` | Modifié (fork) | Audité | Moyenne | [recorded_battle.c](codebase/moteur-coeur/recorded_battle.c.md) |
| `include/reload_save.h` + `src/reload_save.c` | Ajouté (fork) | Audité | — | [reload_save.c](codebase/moteur-coeur/reload_save.c.md) |
| `include/reshow_battle_screen.h` + `src/reshow_battle_screen.c` | Modifié (fork) | Audité | Faible | [reshow_battle_screen.c](codebase/moteur-coeur/reshow_battle_screen.c.md) |
| `include/rotating_gate.h` + `src/rotating_gate.c` | Modifié (fork) | Audité | Faible | [rotating_gate.c](codebase/moteur-coeur/rotating_gate.c.md) |
| `include/rtc.h` + `src/rtc.c` | Modifié (fork) | Audité | Moyenne | [rtc.c](codebase/moteur-coeur/rtc.c.md) |
| `include/save.h` + `src/save.c` | Modifié (fork) + battle | Audité | Critique | [save.c](codebase/moteur-coeur/save.c.md) |
| `include/save_location.h` + `src/save_location.c` | Modifié (fork) | Audité | Faible | [save_location.c](codebase/moteur-coeur/save_location.c.md) |
| `include/scanline_effect.h` + `src/scanline_effect.c` | Modifié (fork) | Audité | Faible | [scanline_effect.c](codebase/moteur-coeur/scanline_effect.c.md) |
| `include/siirtc.h` + `src/siirtc.c` | Modifié (fork) | Audité | — | [siirtc.c](codebase/moteur-coeur/siirtc.c.md) |
| `include/sprite.h` + `src/sprite.c` | Ajouté (fork) | Audité | Moyenne | [sprite.c](codebase/moteur-coeur/sprite.c.md) |
| `include/string_util.h` + `src/string_util.c` | Modifié (fork) | Audité | Moyenne | [string_util.c](codebase/moteur-coeur/string_util.c.md) |
| `include/strings.h` + `src/strings.c` | Modifié (fork) + battle | Audité | — | [strings.c](codebase/moteur-coeur/strings.c.md) |
| `include/task.h` + `src/task.c` | Modifié (fork) | Audité | Critique | [task.c](codebase/moteur-coeur/task.c.md) |
| `include/text.h` + `src/text.c` | Ajouté (fork) | Audité | Faible | [text.c](codebase/moteur-coeur/text.c.md) |
| `include/text_window.h` + `src/text_window.c` | Modifié (fork) | Audité | Faible | [text_window.c](codebase/moteur-coeur/text_window.c.md) |
| `include/trainer_pokemon_sprites.h` + `src/trainer_pokemon_sprites.c` | Modifié (fork) | Audité | — | [trainer_pokemon_sprites.c](codebase/moteur-coeur/trainer_pokemon_sprites.c.md) |
| `include/trig.h` + `src/trig.c` | Non (permissions uniquement) | Audité | — | [trig.c](codebase/moteur-coeur/trig.c.md) |
| `include/util.h` + `src/util.c` | Modifié (fork) | Audité | Moyenne | [util.c](codebase/moteur-coeur/util.c.md) |
| `include/wallclock.h` + `src/wallclock.c` | Modifié (fork) | Audité | — | [wallclock.c](codebase/moteur-coeur/wallclock.c.md) |
| `include/window.h` + `src/window.c` | Modifié (fork) + battle | Audité | Moyenne | [window.c](codebase/moteur-coeur/window.c.md) |
| `include/wonder_news.h` + `src/wonder_news.c` | Ajouté (fork) | Audité | — | [wonder_news.c](codebase/moteur-coeur/wonder_news.c.md) |
| `src/agb_flash_1m.c` | Modifié (fork) | Audité | — | [agb_flash_1m.c](codebase/moteur-coeur/agb_flash_1m.c.md) |
| `src/agb_flash_dummy.c` | Ajouté (fork) | Audité | — | [agb_flash_dummy.c](codebase/moteur-coeur/agb_flash_dummy.c.md) |
| `src/agb_flash_le.c` | Modifié (fork) | Audité | — | [agb_flash_le.c](codebase/moteur-coeur/agb_flash_le.c.md) |
| `src/agb_flash_mx.c` | Modifié (fork) | Audité | — | [agb_flash_mx.c](codebase/moteur-coeur/agb_flash_mx.c.md) |
| `src/anim_mon_front_pics.c` | Modifié (fork) | Audité | — | [anim_mon_front_pics.c](codebase/moteur-coeur/anim_mon_front_pics.c.md) |
| `src/braille.c` | Ajouté (fork) | Audité | — | [braille.c](codebase/moteur-coeur/braille.c.md) |
| `src/cable_car.c` | Modifié (fork) | Audité | — | [cable_car.c](codebase/moteur-coeur/cable_car.c.md) |
| `src/crt0.s` | Modifié (fork) | Audité | — | [crt0.s](codebase/moteur-coeur/crt0.s.md) |
| `src/dma3_manager.c` | Ajouté (fork) | Audité | Faible | [dma3_manager.c](codebase/moteur-coeur/dma3_manager.c.md) |
| `src/hof_pc.c` | Modifié (fork) | Audité | — | [hof_pc.c](codebase/moteur-coeur/hof_pc.c.md) |
| `src/libgcnmultiboot.s` | Modifié (fork) | Audité | Faible | [libgcnmultiboot.s](codebase/moteur-coeur/libgcnmultiboot.s.md) |
| `src/libisagbprn.c` | Modifié (fork) | Audité | Moyenne | [libisagbprn.c](codebase/moteur-coeur/libisagbprn.c.md) |
| `src/librfu_intr.c` | Modifié (fork) | Audité | Faible | [librfu_intr.c](codebase/moteur-coeur/librfu_intr.c.md) |
| `src/librfu_rfu.c` | Modifié (fork) | Audité | — | [librfu_rfu.c](codebase/moteur-coeur/librfu_rfu.c.md) |
| `src/librfu_sio32id.c` | Modifié (fork) | Audité | Faible | [librfu_sio32id.c](codebase/moteur-coeur/librfu_sio32id.c.md) |
| `src/librfu_stwi.c` | Modifié (fork) | Audité | Moyenne | [librfu_stwi.c](codebase/moteur-coeur/librfu_stwi.c.md) |
| `src/post_battle_event_funcs.c` | Modifié (fork) | Audité | — | [post_battle_event_funcs.c](codebase/moteur-coeur/post_battle_event_funcs.c.md) |
| `src/rom_header_gf.c` | Ajouté (fork) | Audité | Faible | [rom_header_gf.c](codebase/moteur-coeur/rom_header_gf.c.md) |
| `src/stub.c` | Ajouté (fork) | Audité | Moyenne | [stub.c](codebase/moteur-coeur/stub.c.md) |
| `src/text_input_strings.c` | Non | Audité | — | [text_input_strings.c](codebase/moteur-coeur/text_input_strings.c.md) |


## Overworld et scripts

Carte, déplacements, événements, scripts de terrain, météo, rencontres sauvages, vélo et followers.

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `include/bard_music.h` + `src/bard_music.c` | Modifié (fork) | Audité | Faible | [bard_music.c](codebase/overworld-et-scripts/bard_music.c.md) |
| `include/bike.h` + `src/bike.c` | Modifié (fork) | Audité | Faible | [bike.c](codebase/overworld-et-scripts/bike.c.md) |
| `include/braille_puzzles.h` + `src/braille_puzzles.c` | Modifié (fork) | Audité | Faible | [braille_puzzles.c](codebase/overworld-et-scripts/braille_puzzles.c.md) |
| `include/cable_club.h` + `src/cable_club.c` | Modifié (fork) | Audité | Faible | [cable_club.c](codebase/overworld-et-scripts/cable_club.c.md) |
| `include/clock.h` + `src/clock.c` | Modifié (fork) | Audité | Faible | [clock.c](codebase/overworld-et-scripts/clock.c.md) |
| `include/constants/cable_club.h` | Modifié (fork) | Audité | — | [cable_club_constants.h](codebase/overworld-et-scripts/cable_club_constants.h.md) |
| `include/constants/decorations.h` | Modifié (fork) | Audité | Faible | [decorations_constants.h](codebase/overworld-et-scripts/decorations_constants.h.md) |
| `include/constants/event_bg.h` | Non | Audité | Faible | [event_bg_constants.h](codebase/overworld-et-scripts/event_bg_constants.h.md) |
| `include/constants/event_object_movement.h` | Modifié (fork) | Audité | Faible | [event_object_movement_constants.h](codebase/overworld-et-scripts/event_object_movement_constants.h.md) |
| `include/constants/event_objects.h` | Modifié (fork) | Audité | Faible | [event_objects_constants.h](codebase/overworld-et-scripts/event_objects_constants.h.md) |
| `include/constants/field_effects.h` | Modifié (fork) | Audité | Faible | [field_effects_constants.h](codebase/overworld-et-scripts/field_effects_constants.h.md) |
| `include/constants/field_poison.h` | Modifié (fork) | Audité | — | [field_poison_constants.h](codebase/overworld-et-scripts/field_poison_constants.h.md) |
| `include/constants/field_specials.h` | Modifié (fork) | Audité | — | [field_specials_constants.h](codebase/overworld-et-scripts/field_specials_constants.h.md) |
| `include/constants/field_tasks.h` | Modifié (fork) | Audité | — | [field_tasks_constants.h](codebase/overworld-et-scripts/field_tasks_constants.h.md) |
| `include/constants/field_weather.h` | Modifié (fork) | Audité | — | [field_weather_constants.h](codebase/overworld-et-scripts/field_weather_constants.h.md) |
| `include/constants/lilycove_lady.h` | Modifié (fork) | Audité | Faible | [lilycove_lady_constants.h](codebase/overworld-et-scripts/lilycove_lady_constants.h.md) |
| `include/constants/map_scripts.h` | Modifié (fork) | Audité | Faible | [map_scripts_constants.h](codebase/overworld-et-scripts/map_scripts_constants.h.md) |
| `include/constants/map_types.h` | Non | Audité | — | [map_types_constants.h](codebase/overworld-et-scripts/map_types_constants.h.md) |
| `include/constants/mauville_old_man.h` | Modifié (fork) | Audité | Faible | [mauville_old_man_constants.h](codebase/overworld-et-scripts/mauville_old_man_constants.h.md) |
| `include/constants/metatile_behaviors.h` | Modifié (fork) | Audité | Moyenne | [metatile_behaviors_constants.h](codebase/overworld-et-scripts/metatile_behaviors_constants.h.md) |
| `include/constants/metatile_labels.h` | Modifié (fork) | Audité | — | [metatile_labels_constants.h](codebase/overworld-et-scripts/metatile_labels_constants.h.md) |
| `include/constants/script_menu.h` | Modifié (fork) | Audité | Moyenne | [script_menu_constants.h](codebase/overworld-et-scripts/script_menu_constants.h.md) |
| `include/constants/secret_bases.h` | Modifié (fork) | Audité | — | [secret_bases_constants.h](codebase/overworld-et-scripts/secret_bases_constants.h.md) |
| `include/constants/tv.h` | Modifié (fork) | Audité | Faible | [tv_constants.h](codebase/overworld-et-scripts/tv_constants.h.md) |
| `include/constants/weather.h` | Modifié (fork) | Audité | Faible | [weather_constants.h](codebase/overworld-et-scripts/weather_constants.h.md) |
| `include/coord_event_weather.h` + `src/coord_event_weather.c` | Modifié (fork) | Audité | — | [coord_event_weather.c](codebase/overworld-et-scripts/coord_event_weather.c.md) |
| `include/decoration.h` + `src/decoration.c` | Modifié (fork) | Audité | Faible | [decoration.c](codebase/overworld-et-scripts/decoration.c.md) |
| `include/decoration_inventory.h` + `src/decoration_inventory.c` | Modifié (fork) | Audité | Faible | [decoration_inventory.c](codebase/overworld-et-scripts/decoration_inventory.c.md) |
| `include/dynamic_placeholder_text_util.h` + `src/dynamic_placeholder_text_util.c` | Modifié (fork) | Audité | Moyenne | [dynamic_placeholder_text_util.c](codebase/overworld-et-scripts/dynamic_placeholder_text_util.c.md) |
| `include/event_data.h` + `src/event_data.c` | Modifié (fork) | Audité | Moyenne | [event_data.c](codebase/overworld-et-scripts/event_data.c.md) |
| `include/event_object_lock.h` + `src/event_object_lock.c` | Modifié (fork) | Audité | Moyenne | [event_object_lock.c](codebase/overworld-et-scripts/event_object_lock.c.md) |
| `include/event_object_movement.h` + `src/event_object_movement.c` | Modifié (fork) | Audité | Moyenne | [event_object_movement.c](codebase/overworld-et-scripts/event_object_movement.c.md) |
| `include/event_scripts.h` | Modifié (fork) | Audité | Faible | [event_scripts.h](codebase/overworld-et-scripts/event_scripts.h.md) |
| `include/faraway_island.h` + `src/faraway_island.c` | Modifié (fork) | Audité | Moyenne | [faraway_island.c](codebase/overworld-et-scripts/faraway_island.c.md) |
| `include/field_camera.h` + `src/field_camera.c` | Modifié (fork) | Audité | Faible | [field_camera.c](codebase/overworld-et-scripts/field_camera.c.md) |
| `include/field_control_avatar.h` + `src/field_control_avatar.c` | Modifié (fork) | Audité | Faible | [field_control_avatar.c](codebase/overworld-et-scripts/field_control_avatar.c.md) |
| `include/field_door.h` + `src/field_door.c` | Modifié (fork) | Audité | Faible | [field_door.c](codebase/overworld-et-scripts/field_door.c.md) |
| `include/field_effect.h` + `src/field_effect.c` | Modifié (fork) + battle | Audité | Moyenne | [field_effect.c](codebase/overworld-et-scripts/field_effect.c.md) |
| `include/field_effect_helpers.h` + `src/field_effect_helpers.c` | Modifié (fork) | Audité | Moyenne | [field_effect.c](codebase/overworld-et-scripts/field_effect.c.md) |
| `include/field_message_box.h` + `src/field_message_box.c` | Modifié (fork) | Audité | Faible | [field_message_box.c](codebase/overworld-et-scripts/field_message_box.c.md) |
| `include/field_player_avatar.h` + `src/field_player_avatar.c` | Modifié (fork) | Audité | Faible | [field_player_avatar.c](codebase/overworld-et-scripts/field_player_avatar.c.md) |
| `include/field_poison.h` + `src/field_poison.c` | Modifié (fork) | Audité | Faible | [field_poison.c](codebase/overworld-et-scripts/field_poison.c.md) |
| `include/field_screen_effect.h` + `src/field_screen_effect.c` | Modifié (fork) | Audité | Faible | [field_screen_effect.c](codebase/overworld-et-scripts/field_screen_effect.c.md) |
| `include/field_special_scene.h` + `src/field_special_scene.c` | Modifié (fork) | Audité | — | [field_special_scene.c](codebase/overworld-et-scripts/field_special_scene.c.md) |
| `include/field_specials.h` + `src/field_specials.c` | Modifié (fork) + battle | Audité | Moyenne | [field_specials.c](codebase/overworld-et-scripts/field_specials.c.md) |
| `include/field_tasks.h` + `src/field_tasks.c` | Non | Audité | Faible | [field_tasks.c](codebase/overworld-et-scripts/field_tasks.c.md) |
| `include/field_weather.h` + `src/field_weather.c` | Modifié (fork) | Audité | — | [field_weather.c](codebase/overworld-et-scripts/field_weather.c.md) |
| `include/fldeff_misc.h` + `src/fldeff_misc.c` | Modifié (fork) + battle | Audité | Moyenne | [fldeff_misc.c](codebase/overworld-et-scripts/fldeff_misc.c.md) |
| `include/follower_helper.h` + `src/follower_helper.c` | Ajouté (fork) | Audité | Moyenne | [follower_helper.c](codebase/overworld-et-scripts/follower_helper.c.md) |
| `include/lilycove_lady.h` + `src/lilycove_lady.c` | Modifié (fork) | Audité | Moyenne | [lilycove_lady.c](codebase/overworld-et-scripts/lilycove_lady.c.md) |
| `include/link_rfu.h` | Modifié (fork) | Audité | Critique | [link_rfu.h](codebase/overworld-et-scripts/link_rfu.h.md) |
| `include/map_name_popup.h` + `src/map_name_popup.c` | Modifié (fork) | Audité | Faible | [map_name_popup.c](codebase/overworld-et-scripts/map_name_popup.c.md) |
| `include/mauville_old_man.h` + `src/mauville_old_man.c` | Modifié (fork) | Audité | Moyenne | [mauville_old_man.c](codebase/overworld-et-scripts/mauville_old_man.c.md) |
| `include/metatile_behavior.h` + `src/metatile_behavior.c` | Modifié (fork) | Audité | Moyenne | [metatile_behavior.c](codebase/overworld-et-scripts/metatile_behavior.c.md) |
| `include/mirage_tower.h` + `src/mirage_tower.c` | Modifié (fork) | Audité | Moyenne | [mirage_tower.c](codebase/overworld-et-scripts/mirage_tower.c.md) |
| `include/mystery_event_menu.h` + `src/mystery_event_menu.c` | Modifié (fork) | Audité | À revoir | [mystery_event_menu.c](codebase/overworld-et-scripts/mystery_event_menu.c.md) |
| `include/mystery_event_msg.h` + `src/mystery_event_msg.c` | Non | Audité | Faible | [mystery_event_msg.c](codebase/overworld-et-scripts/mystery_event_msg.c.md) |
| `include/mystery_event_script.h` + `src/mystery_event_script.c` | Modifié (fork) | Audité | À revoir | [mystery_event_script.c](codebase/overworld-et-scripts/mystery_event_script.c.md) |
| `include/overworld.h` + `src/overworld.c` | Modifié (fork) + battle | Audité | Faible | [overworld.c](codebase/overworld-et-scripts/overworld.c.md) |
| `include/record_mixing.h` + `src/record_mixing.c` | Modifié (fork) | Audité | À revoir | [record_mixing.c](codebase/overworld-et-scripts/record_mixing.c.md) |
| `include/roamer.h` + `src/roamer.c` | Modifié (fork) | Audité | À revoir | [roamer.c](codebase/overworld-et-scripts/roamer.c.md) |
| `include/rotating_tile_puzzle.h` + `src/rotating_tile_puzzle.c` | Non | Audité | À revoir | [rotating_tile_puzzle.c](codebase/overworld-et-scripts/rotating_tile_puzzle.c.md) |
| `include/script.h` + `src/script.c` | Modifié (fork) | Audité | Faible | [script.c](codebase/overworld-et-scripts/script.c.md) |
| `include/script_menu.h` + `src/script_menu.c` | Modifié (fork) | Audité | À revoir | [script_menu.c](codebase/overworld-et-scripts/script_menu.c.md) |
| `include/script_movement.h` + `src/script_movement.c` | Modifié (fork) | Audité | — | [script_movement.c](codebase/overworld-et-scripts/script_movement.c.md) |
| `include/script_pokemon_util.h` + `src/script_pokemon_util.c` | Modifié (fork) | Audité | — | [script_pokemon_util.c](codebase/overworld-et-scripts/script_pokemon_util.c.md) |
| `include/secret_base.h` + `src/secret_base.c` | Modifié (fork) | Audité | Moyenne | [secret_base.c](codebase/overworld-et-scripts/secret_base.c.md) |
| `include/tileset_anims.h` + `src/tileset_anims.c` | Modifié (fork) | Audité | Moyenne | [tileset_anims.c](codebase/overworld-et-scripts/tileset_anims.c.md) |
| `include/tilesets.h` + `src/tilesets.c` | Modifié (fork) | Audité | — | [tilesets.c](codebase/overworld-et-scripts/tilesets.c.md) |
| `include/time_events.h` + `src/time_events.c` | Modifié (fork) | Audité | — | [time_events.c](codebase/overworld-et-scripts/time_events.c.md) |
| `include/trainer_see.h` + `src/trainer_see.c` | Modifié (fork) + battle | Audité | Moyenne | [trainer_see.c](codebase/overworld-et-scripts/trainer_see.c.md) |
| `include/tv.h` + `src/tv.c` | Modifié (fork) | Audité | Moyenne | [tv.c](codebase/overworld-et-scripts/tv.c.md) |
| `include/walda_phrase.h` + `src/walda_phrase.c` | Modifié (fork) | Audité | — | [walda_phrase.c](codebase/overworld-et-scripts/walda_phrase.c.md) |
| `include/wild_encounter.h` + `src/wild_encounter.c` | Modifié (fork) | Audité | À revoir | [wild_encounter.c](codebase/overworld-et-scripts/wild_encounter.c.md) |
| `include/constants/wild_encounter.h` | Modifié (fork) | Audité | — | [wild_encounter_constants.h](codebase/overworld-et-scripts/wild_encounter_constants.h.md) |
| `src/field_region_map.c` | Modifié (fork) | Audité | Faible | [field_region_map.c](codebase/overworld-et-scripts/field_region_map.c.md) |
| `src/field_weather_effect.c` | Modifié (fork) | Audité | Faible | [field_weather_effect.c](codebase/overworld-et-scripts/field_weather_effect.c.md) |
| `src/fldeff_cut.c` | Modifié (fork) + battle | Audité | Moyenne | [fldeff_cut.c](codebase/overworld-et-scripts/fldeff_cut.c.md) |
| `src/fldeff_dig.c` | Modifié (fork) | Audité | — | [fldeff_dig.c](codebase/overworld-et-scripts/fldeff_dig.c.md) |
| `src/fldeff_escalator.c` | Modifié (fork) | Audité | Faible | [fldeff_escalator.c](codebase/overworld-et-scripts/fldeff_escalator.c.md) |
| `src/fldeff_flash.c` | Modifié (fork) | Audité | Moyenne | [fldeff_flash.c](codebase/overworld-et-scripts/fldeff_flash.c.md) |
| `src/fldeff_rocksmash.c` | Modifié (fork) | Audité | Moyenne | [fldeff_rocksmash.c](codebase/overworld-et-scripts/fldeff_rocksmash.c.md) |
| `src/fldeff_softboiled.c` | Non | Audité | Moyenne | [fldeff_softboiled.c](codebase/overworld-et-scripts/fldeff_softboiled.c.md) |
| `src/fldeff_strength.c` | Modifié (fork) | Audité | Faible | [fldeff_strength.c](codebase/overworld-et-scripts/fldeff_strength.c.md) |
| `src/fldeff_sweetscent.c` | Modifié (fork) | Audité | Faible | [fldeff_sweetscent.c](codebase/overworld-et-scripts/fldeff_sweetscent.c.md) |
| `src/fldeff_teleport.c` | Modifié (fork) | Audité | — | [fldeff_teleport.c](codebase/overworld-et-scripts/fldeff_teleport.c.md) |
| `src/link_rfu_2.c` | Modifié (fork) | Audité | Moyenne | [link_rfu_2.c](codebase/overworld-et-scripts/link_rfu_2.c.md) |
| `src/link_rfu_3.c` | Modifié (fork) | Audité | Moyenne | [link_rfu_3.c](codebase/overworld-et-scripts/link_rfu_3.c.md) |
| `src/scrcmd.c` | Modifié (fork) | Audité | Faible | [scrcmd.c](codebase/overworld-et-scripts/scrcmd.c.md) |


## Combat et Pokémon

Moteur de combat, IA de combat, espèces, attaques, talents, objets tenus, Pokédex et Frontière.

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `include/apprentice.h` + `src/apprentice.c` | Modifié (fork) | Audité | Moyenne | [apprentice.c](codebase/combat-et-pokemon/apprentice.c.md) |
| `include/battle_ai_book.h` + `src/battle_ai_book.c` | Ajouté (fork) + battle | Audité | Moyenne | [battle_ai_book.c](codebase/combat-et-pokemon/battle_ai_book.c.md) |
| `include/battle_ai_distill.h` + `src/battle_ai_distill.c` | Ajouté (fork) + battle | Audité | Haute | [battle_ai_distill.c](codebase/combat-et-pokemon/battle_ai_distill.c.md) |
| `include/battle_ai_distill_compat.h` | Ajouté (fork) + battle | Audité | Critique | [battle_ai_distill_compat.h](codebase/combat-et-pokemon/battle_ai_distill_compat.h.md) |
| `include/battle_ai_field_statuses.h` + `src/battle_ai_field_statuses.c` | Ajouté (fork) + battle | Audité | Moyenne | [battle_ai_field_statuses.c](codebase/combat-et-pokemon/battle_ai_field_statuses.c.md) |
| `include/battle_ai_items.h` + `src/battle_ai_items.c` | Ajouté (fork) + battle | Audité | Haute | [battle_ai_items.c](codebase/combat-et-pokemon/battle_ai_items.c.md) |
| `include/battle_ai_main.h` + `src/battle_ai_main.c` | Ajouté (fork) + battle | Audité | Haute | [battle_ai_main.c](codebase/combat-et-pokemon/battle_ai_main.c.md) |
| `include/battle_ai_script_commands.h` + `src/battle_ai_script_commands.c` | Modifié (fork) | Audité | Haute | [battle_ai_script_commands.c](codebase/combat-et-pokemon/battle_ai_script_commands.c.md) |
| `include/battle_ai_switch.h` + `src/battle_ai_switch.c` | Ajouté (fork) + battle | Audité | Haute | [battle_ai_switch.c](codebase/combat-et-pokemon/battle_ai_switch.c.md) |
| `include/battle_ai_switch_items.h` + `src/battle_ai_switch_items.c` | Modifié (fork) | Audité | Moyenne | [battle_ai_switch_items.c](codebase/combat-et-pokemon/battle_ai_switch_items.c.md) |
| `include/battle_ai_util.h` + `src/battle_ai_util.c` | Ajouté (fork) + battle | Audité | Moyenne | [battle_ai_util.c](codebase/combat-et-pokemon/battle_ai_util.c.md) |
| `include/battle_anim.h` + `src/battle_anim.c` | Modifié (fork) | Audité | Moyenne | [battle_anim.c](codebase/combat-et-pokemon/battle_anim.c.md) |
| `include/battle_anim_internal.h` | Ajouté (fork) | Audité | Sain | [battle_anim_internal.h](codebase/combat-et-pokemon/battle_anim_internal.h.md) |
| `include/battle_arena.h` + `src/battle_arena.c` | Modifié (fork) | Audité | Moyenne | [battle_arena.c](codebase/combat-et-pokemon/battle_arena.c.md) |
| `include/battle_bg.h` + `src/battle_bg.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_bg.c.md) |
| `include/battle_controllers.h` + `src/battle_controllers.c` | Modifié (fork) | Audité | Haute | [battle_controllers.c](codebase/combat-et-pokemon/battle_controllers.c.md) |
| `include/battle_dome.h` + `src/battle_dome.c` | Modifié (fork) | Audité | Haute | [battle_dome.c](codebase/combat-et-pokemon/battle_dome.c.md) |
| `include/battle_factory.h` + `src/battle_factory.c` | Modifié (fork) | Audité | Haute | [battle_factory.c](codebase/combat-et-pokemon/battle_factory.c.md) |
| `include/battle_factory_screen.h` + `src/battle_factory_screen.c` | Modifié (fork) | Audité | Critique | [battle_factory_screen.c](codebase/combat-et-pokemon/battle_factory_screen.c.md) |
| `include/battle_gfx_sfx_util.h` + `src/battle_gfx_sfx_util.c` | Modifié (fork) | Audité | Moyenne | [battle_gfx_sfx_util.c](codebase/combat-et-pokemon/battle_gfx_sfx_util.c.md) |
| `include/battle_interface.h` + `src/battle_interface.c` | Modifié (fork) | Audité | Moyenne | [battle_interface.c](codebase/combat-et-pokemon/battle_interface.c.md) |
| `include/battle_main.h` + `src/battle_main.c` | Modifié (fork) + battle | Audité | Moyenne | [battle_main.c](codebase/combat-et-pokemon/battle_main.c.md) |
| `include/battle_message.h` + `src/battle_message.c` | Modifié (fork) + battle | Audité | Critique | [battle_message.c](codebase/combat-et-pokemon/battle_message.c.md) |
| `include/battle_pike.h` + `src/battle_pike.c` | Modifié (fork) | Audité | Critique | [battle_pike.c](codebase/combat-et-pokemon/battle_pike.c.md) |
| `include/battle_pyramid.h` + `src/battle_pyramid.c` | Modifié (fork) + battle | Audité | Haute | [battle_pyramid.c](codebase/combat-et-pokemon/battle_pyramid.c.md) |
| `include/battle_pyramid_bag.h` + `src/battle_pyramid_bag.c` | Modifié (fork) | Audité | Moyenne | [battle_pyramid_bag.c](codebase/combat-et-pokemon/battle_pyramid_bag.c.md) |
| `include/battle_records.h` + `src/battle_records.c` | Modifié (fork) | Audité | Haute | [battle_records.c](codebase/combat-et-pokemon/battle_records.c.md) |
| `include/battle_script_commands.h` + `src/battle_script_commands.c` | Modifié (fork) + battle | Audité | Haute | [battle_script_commands.c](codebase/combat-et-pokemon/battle_script_commands.c.md) |
| `include/battle_scripts.h` | Modifié (fork) + battle | Audité | — | [battle_scripts.h](codebase/combat-et-pokemon/battle_scripts.h.md) |
| `include/battle_setup.h` + `src/battle_setup.c` | Modifié (fork) | Audité | Moyenne | [battle_setup.c](codebase/combat-et-pokemon/battle_setup.c.md) |
| `include/battle_tent.h` + `src/battle_tent.c` | Modifié (fork) | Audité | À revoir | [battle_tent.c](codebase/combat-et-pokemon/battle_tent.c.md) |
| `include/battle_tower.h` + `src/battle_tower.c` | Modifié (fork) | Audité | À revoir | [battle_tower.c](codebase/combat-et-pokemon/battle_tower.c.md) |
| `include/battle_transition.h` + `src/battle_transition.c` | Modifié (fork) + battle | Audité | À revoir | [battle_transition.c](codebase/combat-et-pokemon/battle_transition.c.md) |
| `include/battle_transition_frontier.h` + `src/battle_transition_frontier.c` | Modifié (fork) | Audité | À revoir | [battle_transition_frontier.c](codebase/combat-et-pokemon/battle_transition_frontier.c.md) |
| `include/battle_tv.h` + `src/battle_tv.c` | Modifié (fork) + battle | Audité | À revoir | [battle_tv.c](codebase/combat-et-pokemon/battle_tv.c.md) |
| `include/battle_util.h` + `src/battle_util.c` | Modifié (fork) + battle | Audité | À revoir | [battle_util.c](codebase/combat-et-pokemon/battle_util.c.md) |
| `include/battle_util2.h` + `src/battle_util2.c` | Modifié (fork) | Audité | À revoir | [battle_util2.c](codebase/combat-et-pokemon/battle_util2.c.md) |
| `include/berry.h` + `src/berry.c` | Modifié (fork) | Audité | À revoir | [berry.c](codebase/combat-et-pokemon/berry.c.md) |
| `include/berry_fix_program.h` + `src/berry_fix_program.c` | Modifié (fork) | Audité | Critique | [berry_fix_program.c](codebase/combat-et-pokemon/berry_fix_program.c.md) |
| `include/berry_powder.h` + `src/berry_powder.c` | Modifié (fork) | Audité | À revoir | [berry_powder.c](codebase/combat-et-pokemon/berry_powder.c.md) |
| `include/constants/apprentice.h` | Modifié (fork) | Audité | À revoir | [constants/apprentice.h](codebase/combat-et-pokemon/constants_apprentice.h.md) |
| `include/constants/battle_ai.h` | Modifié (fork) + battle | Audité | À revoir | [constants/battle_ai.h](codebase/combat-et-pokemon/constants_battle_ai.h.md) |
| `include/constants/battle_anim.h` | Modifié (fork) | Audité | À revoir | [constants/battle_anim.h](codebase/combat-et-pokemon/constants_battle_anim.h.md) |
| `include/constants/battle_arena.h` | Modifié (fork) | Audité | À revoir | [constants/battle_arena.h](codebase/combat-et-pokemon/constants_battle_arena.h.md) |
| `include/constants/battle_dome.h` | Modifié (fork) | Audité | À revoir | [constants/battle_dome.h](codebase/combat-et-pokemon/constants_battle_dome.h.md) |
| `include/constants/battle_factory.h` | Modifié (fork) | Audité | À revoir | [constants/battle_factory.h](codebase/combat-et-pokemon/constants_battle_factory.h.md) |
| `include/constants/battle_frontier.h` | Modifié (fork) | Audité | À revoir | [constants/battle_frontier.h](codebase/combat-et-pokemon/constants_battle_frontier.h.md) |
| `include/constants/battle_frontier_mons.h` | Modifié (fork) | Audité | À revoir | [constants/battle_frontier_mons.h](codebase/combat-et-pokemon/constants_battle_frontier_mons.h.md) |
| `include/constants/battle_frontier_trainers.h` | Modifié (fork) | Audité | À revoir | [constants/battle_frontier_trainers.h](codebase/combat-et-pokemon/constants_battle_frontier_trainers.h.md) |
| `include/constants/battle_move_effects.h` | Modifié (fork) | Audité | À revoir | [constants/battle_move_effects.h](codebase/combat-et-pokemon/constants_battle_move_effects.h.md) |
| `include/constants/battle_palace.h` | Modifié (fork) | Audité | À revoir | [constants/battle_palace.h](codebase/combat-et-pokemon/constants_battle_palace.h.md) |
| `include/constants/battle_pike.h` | Modifié (fork) | Audité | À revoir | [constants/battle_pike.h](codebase/combat-et-pokemon/constants_battle_pike.h.md) |
| `include/constants/battle_pyramid.h` | Modifié (fork) | Audité | À revoir | [constants/battle_pyramid.h](codebase/combat-et-pokemon/constants_battle_pyramid.h.md) |
| `include/constants/battle_script_commands.h` | Modifié (fork) | Audité | Sain | [constants/battle_script_commands.h](codebase/combat-et-pokemon/constants_battle_script_commands.h.md) |
| `include/constants/battle_setup.h` | Modifié (fork) | Audité | Sain | [constants_battle_setup.h](codebase/combat-et-pokemon/constants_battle_setup.h.md) |
| `include/constants/battle_string_ids.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/combat-et-pokemon/constants_battle_string_ids.h.md) |
| `include/constants/battle_tent.h` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/constants_battle_tent.h.md) |
| `include/constants/battle_tent_mons.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/combat-et-pokemon/constants_battle_tent_mons.h.md) |
| `include/constants/battle_tent_trainers.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/combat-et-pokemon/constants_battle_tent_trainers.h.md) |
| `include/constants/battle_tower.h` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/constants_battle_tower.h.md) |
| `include/constants/berry.h` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/constants_berry.h.md) |
| `include/constants/contest.h` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/constants_contest.h.md) |
| `include/constants/daycare.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/combat-et-pokemon/constants_daycare.h.md) |
| `include/constants/frontier_util.h` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/constants_frontier_util.h.md) |
| `include/constants/hold_effects.h` | Modifié (fork) + battle | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/constants_hold_effects.h.md) |
| `include/constants/item.h` | Modifié (fork) + battle | Audité | Moyenne | [constants_item.h](codebase/combat-et-pokemon/constants_item.h.md) |
| `include/constants/item_effects.h` | Modifié (fork) | Audité | Sain | [constants_item_effects.h](codebase/combat-et-pokemon/constants_item_effects.h.md) |
| `include/constants/items.h` | Modifié (fork) + battle | Audité | À revoir | [constants_items.h](codebase/combat-et-pokemon/constants_items.h.md) |
| `include/constants/moves.h` | Modifié (fork) + battle | Audité | À revoir | [constants_moves.h](codebase/combat-et-pokemon/constants_moves.h.md) |
| `include/constants/pokedex.h` | Ajouté (fork) + battle | Audité | À revoir | [constants_pokedex.h](codebase/combat-et-pokemon/constants_pokedex.h.md) |
| `include/constants/pokemon.h` | Modifié (fork) + battle | Audité | À revoir | [constants_pokemon.h](codebase/combat-et-pokemon/constants_pokemon.h.md) |
| `include/constants/pokemon_icon.h` | Ajouté (fork) | Audité | Sain | [constants/pokemon_icon.h](codebase/combat-et-pokemon/constants_pokemon_icon.h.md) |
| `include/constants/pokemon_size_record.h` | Ajouté (fork) | Audité | Sain | [constants/pokemon_size_record.h](codebase/combat-et-pokemon/constants_pokemon_size_record.h.md) |
| `include/constants/species.h` | Modifié (fork) + battle | Audité | À revoir | [constants/species.h](codebase/combat-et-pokemon/constants_species.h.md) |
| `include/constants/trainer_hill.h` | Modifié (fork) | Audité | — | [constants/trainer_hill.h](codebase/combat-et-pokemon/constants_trainer_hill.h.md) |
| `include/contest.h` + `src/contest.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/contest.c.md) |
| `include/contest_ai.h` + `src/contest_ai.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/contest_ai.c.md) |
| `include/contest_effect.h` + `src/contest_effect.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/contest_effect.c.md) |
| `include/contest_link.h` + `src/contest_link.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/contest_link.c.md) |
| `include/contest_util.h` + `src/contest_util.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/combat-et-pokemon/contest_util.c.md) |
| `include/daycare.h` + `src/daycare.c` | Modifié (fork) | Audité | Moyenne | [daycare.c](codebase/combat-et-pokemon/daycare.md) |
| `include/egg_hatch.h` + `src/egg_hatch.c` | Modifié (fork) | Audité | Moyenne | [egg_hatch.c](codebase/combat-et-pokemon/egg_hatch.md) |
| `include/evolution_graphics.h` + `src/evolution_graphics.c` | Modifié (fork) | Audité | À revoir | [evolution_graphics.c](codebase/combat-et-pokemon/evolution_graphics.md) |
| `include/evolution_scene.h` + `src/evolution_scene.c` | Modifié (fork) | Audité | À revoir | [evolution_scene.c](codebase/combat-et-pokemon/evolution_scene.md) |
| `include/frontier_pass.h` + `src/frontier_pass.c` | Modifié (fork) | Audité | À revoir | [frontier_pass.c](codebase/combat-et-pokemon/frontier_pass.md) |
| `include/frontier_util.h` + `src/frontier_util.c` | Modifié (fork) | Audité | À revoir | [frontier_util.c](codebase/combat-et-pokemon/frontier_util.md) |
| `include/item.h` + `src/item.c` | Modifié (fork) + battle | Audité | À revoir | [item.c](codebase/combat-et-pokemon/item.md) |
| `include/item_icon.h` + `src/item_icon.c` | Modifié (fork) + battle | Audité | À revoir | [item_icon.c](codebase/combat-et-pokemon/item_icon.md) |
| `include/move_relearner.h` + `src/move_relearner.c` | Modifié (fork) | Audité | À revoir | [move_relearner.c](codebase/combat-et-pokemon/move_relearner.md) |
| `include/pokedex.h` + `src/pokedex.c` | Modifié (fork) + battle | Audité | Moyenne | [pokedex.c](codebase/combat-et-pokemon/pokedex.md) |
| `include/pokedex_area_region_map.h` + `src/pokedex_area_region_map.c` | Modifié (fork) | Audité | — | [pokedex_area_region_map.c](codebase/combat-et-pokemon/pokedex_area_region_map.md) |
| `include/pokemon.h` + `src/pokemon.c` | Modifié (fork) + battle | Audité | Critique | [pokemon.c](codebase/combat-et-pokemon/pokemon.c.md) |
| `include/pokemon_animation.h` + `src/pokemon_animation.c` | Modifié (fork) | Audité | Moyenne | [pokemon_animation.c](codebase/combat-et-pokemon/pokemon_animation.md) |
| `include/pokemon_icon.h` + `src/pokemon_icon.c` | Modifié (fork) + battle | Audité | Moyenne | [pokemon_icon.c](codebase/combat-et-pokemon/pokemon_icon.md) |
| `include/pokemon_jump.h` + `src/pokemon_jump.c` | Modifié (fork) | Audité | Moyenne | [pokemon_jump.c](codebase/combat-et-pokemon/pokemon_jump.md) |
| `include/pokemon_size_record.h` + `src/pokemon_size_record.c` | Modifié (fork) | Audité | Moyenne | [pokemon_size_record.c](codebase/combat-et-pokemon/pokemon_size_record.md) |
| `include/safari_zone.h` + `src/safari_zone.c` | Modifié (fork) | Audité | Moyenne | [safari_zone.c](codebase/combat-et-pokemon/safari_zone.md) |
| `include/trainer_hill.h` + `src/trainer_hill.c` | Modifié (fork) | Audité | Moyenne | [trainer_hill.c](codebase/combat-et-pokemon/trainer_hill.md) |
| `src/battle_ai_distill_student.c` | Ajouté (fork) + battle | Audité | Critique | [battle_ai_distill_student.c](codebase/combat-et-pokemon/battle_ai_distill_student.c.md) |
| `src/battle_anim_bug.c` | Modifié (fork) | Audité | Sain | [battle_anim_bug.c](codebase/combat-et-pokemon/battle_anim_bug.c.md) |
| `src/battle_anim_dark.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_dark.c](codebase/combat-et-pokemon/battle_anim_dark.c.md) |
| `src/battle_anim_dragon.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_dragon.c](codebase/combat-et-pokemon/battle_anim_dragon.c.md) |
| `src/battle_anim_effects_1.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_effects_1.c](codebase/combat-et-pokemon/battle_anim_effects_1.c.md) |
| `src/battle_anim_effects_2.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_effects_2.c](codebase/combat-et-pokemon/battle_anim_effects_2.c.md) |
| `src/battle_anim_effects_3.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_effects_3.c](codebase/combat-et-pokemon/battle_anim_effects_3.c.md) |
| `src/battle_anim_electric.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_electric.c](codebase/combat-et-pokemon/battle_anim_electric.c.md) |
| `src/battle_anim_fight.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_fight.c](codebase/combat-et-pokemon/battle_anim_fight.c.md) |
| `src/battle_anim_fire.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_fire.c](codebase/combat-et-pokemon/battle_anim_fire.c.md) |
| `src/battle_anim_flying.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_flying.c](codebase/combat-et-pokemon/battle_anim_flying.c.md) |
| `src/battle_anim_ghost.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_ghost.c.md) |
| `src/battle_anim_ground.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_ground.c.md) |
| `src/battle_anim_ice.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_ice.c.md) |
| `src/battle_anim_mon_movement.c` | Modifié (fork) | Audité | À revoir | [battle_anim_mon_movement.c](codebase/combat-et-pokemon/battle_anim_mon_movement.c.md) |
| `src/battle_anim_mons.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_mons.c.md) |
| `src/battle_anim_normal.c` | Modifié (fork) | Audité | Moyenne | [battle_anim_normal.c](codebase/combat-et-pokemon/battle_anim_normal.c.md) |
| `src/battle_anim_poison.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_poison.c.md) |
| `src/battle_anim_psychic.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_psychic.c.md) |
| `src/battle_anim_rock.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_rock.c.md) |
| `src/battle_anim_smokescreen.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_smokescreen.c.md) |
| `src/battle_anim_sound_tasks.c` | Modifié (fork) | Audité | À revoir | [battle_anim_sound_tasks.c](codebase/combat-et-pokemon/battle_anim_sound_tasks.c.md) |
| `src/battle_anim_status_effects.c` | Modifié (fork) | Audité | À revoir | [battle_anim_status_effects.c](codebase/combat-et-pokemon/battle_anim_status_effects.c.md) |
| `src/battle_anim_throw.c` | Modifié (fork) | Audité | Critique | [Fiche](codebase/combat-et-pokemon/battle_anim_throw.c.md) |
| `src/battle_anim_utility_funcs.c` | Modifié (fork) | Audité | À revoir | [battle_anim_utility_funcs.c](codebase/combat-et-pokemon/battle_anim_utility_funcs.c.md) |
| `src/battle_anim_water.c` | Modifié (fork) | Audité | Moyenne | [Fiche](codebase/combat-et-pokemon/battle_anim_water.c.md) |
| `src/battle_controller_link_opponent.c` | Modifié (fork) | Audité | Moyenne | [battle_controller_link_opponent.c](codebase/combat-et-pokemon/battle_controller_link_opponent.c.md) |
| `src/battle_controller_link_partner.c` | Modifié (fork) | Audité | Moyenne | [battle_controller_link_partner.c](codebase/combat-et-pokemon/battle_controller_link_partner.c.md) |
| `src/battle_controller_opponent.c` | Modifié (fork) | Audité | Moyenne | [battle_controller_opponent.c](codebase/combat-et-pokemon/battle_controller_opponent.c.md) |
| `src/battle_controller_player.c` | Modifié (fork) + battle | Audité | Moyenne | [battle_controller_player.c](codebase/combat-et-pokemon/battle_controller_player.c.md) |
| `src/battle_controller_player_partner.c` | Modifié (fork) | Audité | Critique | [battle_controller_player_partner.c](codebase/combat-et-pokemon/battle_controller_player_partner.c.md) |
| `src/battle_controller_recorded_opponent.c` | Modifié (fork) | Audité | Moyenne | [battle_controller_recorded_opponent.c](codebase/combat-et-pokemon/battle_controller_recorded_opponent.c.md) |
| `src/battle_controller_recorded_player.c` | Modifié (fork) | Audité | Moyenne | [battle_controller_recorded_player.c](codebase/combat-et-pokemon/battle_controller_recorded_player.c.md) |
| `src/battle_controller_safari.c` | Modifié (fork) | Audité | À revoir | [battle_controller_safari.c](codebase/combat-et-pokemon/battle_controller_safari.c.md) |
| `src/battle_controller_wally.c` | Modifié (fork) | Audité | À revoir | [battle_controller_wally.c](codebase/combat-et-pokemon/battle_controller_wally.c.md) |
| `src/battle_intro.c` | Modifié (fork) | Audité | À revoir | [battle_intro.c](codebase/combat-et-pokemon/battle_intro.c.md) |
| `src/battle_palace.c` | Modifié (fork) | Audité | À revoir | [battle_palace.c](codebase/combat-et-pokemon/battle_palace.c.md) |
| `src/berry_fix_graphics.c` | Modifié (fork) | Audité | Incomplet | [berry_fix_graphics.c](codebase/combat-et-pokemon/berry_fix_graphics.c.md) |
| `src/contest_link_util.c` | Modifié (fork) | Audité | Faible | [Fiche](codebase/combat-et-pokemon/contest_link_util.c.md) |


## Interfaces et menus

Menus, sac, PC, PokéNav, écrans de résumé, boutiques, mini-jeux et écrans titre/sauvegarde.

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `include/berry_blender.h` + `src/berry_blender.c` | Modifié (fork) | Audité | À revoir | [berry_blender.c](codebase/interfaces-menus/berry_blender.c.md) |
| `include/berry_crush.h` + `src/berry_crush.c` | Modifié (fork) | Audité | À revoir | [berry_crush.c](codebase/interfaces-menus/berry_crush.c.md) |
| `include/berry_tag_screen.h` + `src/berry_tag_screen.c` | Modifié (fork) | Audité | Moyenne | [berry_tag_screen.c](codebase/interfaces-menus/berry_tag_screen.c.md) |
| `include/coins.h` + `src/coins.c` | Modifié (fork) | Audité | Faible | [coins.c](codebase/interfaces-menus/coins.c.md) |
| `include/confetti_util.h` + `src/confetti_util.c` | Modifié (fork) | Audité | Faible | [confetti_util.c](codebase/interfaces-menus/confetti_util.c.md) |
| `include/constants/coins.h` | Modifié (fork) | Audité | Faible | [coins.c](codebase/interfaces-menus/coins.c.md) |
| `include/constants/easy_chat.h` | Modifié (fork) | Audité | — | [easy_chat.h](codebase/interfaces-menus/easy_chat.h.md) |
| `include/constants/mystery_gift.h` | Ajouté (fork) | Audité | — | [mystery_gift.h](codebase/interfaces-menus/mystery_gift.h.md) |
| `include/constants/party_menu.h` | Modifié (fork) | Audité | Faible | [party_menu.h](codebase/interfaces-menus/party_menu.h.md) |
| `include/constants/roulette.h` | Modifié (fork) | Audité | — | [roulette.h](codebase/interfaces-menus/roulette.h.md) |
| `include/constants/slot_machine.h` | Modifié (fork) | Audité | — | [slot_machine.h](codebase/interfaces-menus/slot_machine.h.md) |
| `include/constants/trade.h` | Modifié (fork) | Audité | Faible | [trade.h](codebase/interfaces-menus/trade.h.md) |
| `include/constants/union_room.h` | Modifié (fork) | Audité | Faible | [union_room.h](codebase/interfaces-menus/union_room.h.md) |
| `include/contest_painting.h` + `src/contest_painting.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/contest_painting.c.md) |
| `include/credits.h` + `src/credits.c` | Modifié (fork) + battle | Audité | Élevée | [credits.c](codebase/interfaces-menus/credits.c.md) |
| `include/diploma.h` + `src/diploma.c` | Modifié (fork) | Audité | Moyenne | [diploma.c](codebase/interfaces-menus/diploma.c.md) |
| `include/dodrio_berry_picking.h` + `src/dodrio_berry_picking.c` | Modifié (fork) | Audité | Élevée | [dodrio_berry_picking.c](codebase/interfaces-menus/dodrio_berry_picking.c.md) |
| `include/easy_chat.h` + `src/easy_chat.c` | Modifié (fork) | Audité | À revoir | [easy_chat.c](codebase/interfaces-menus/easy_chat.c.md) |
| `include/ereader_helpers.h` + `src/ereader_helpers.c` | Modifié (fork) | Audité | À revoir | [ereader_helpers.c](codebase/interfaces-menus/ereader_helpers.c.md) |
| `include/ereader_screen.h` + `src/ereader_screen.c` | Modifié (fork) | Audité | À revoir | [ereader_screen.c](codebase/interfaces-menus/ereader_screen.c.md) |
| `include/hall_of_fame.h` + `src/hall_of_fame.c` | Modifié (fork) | Audité | À revoir | [hall_of_fame.c](codebase/interfaces-menus/hall_of_fame.c.md) |
| `include/intro.h` + `src/intro.c` | Modifié (fork) + battle | Audité | À revoir | [intro.c](codebase/interfaces-menus/intro.c.md) |
| `include/intro_credits_graphics.h` + `src/intro_credits_graphics.c` | Modifié (fork) + battle | Audité | Critique | [intro_credits_graphics.c](codebase/interfaces-menus/intro_credits_graphics.c.md) |
| `include/item_menu.h` + `src/item_menu.c` | Modifié (fork) + battle | Audité | À revoir | [item_menu.c](codebase/interfaces-menus/item_menu.c.md) |
| `include/item_menu_icons.h` + `src/item_menu_icons.c` | Modifié (fork) + battle | Audité | À revoir | [item_menu_icons.c](codebase/interfaces-menus/item_menu_icons.c.md) |
| `include/item_use.h` + `src/item_use.c` | Modifié (fork) | Audité | À revoir | [item_use.c](codebase/interfaces-menus/item_use.c.md) |
| `include/list_menu.h` + `src/list_menu.c` | Modifié (fork) | Audité | À revoir | [list_menu.c](codebase/interfaces-menus/list_menu.c.md) |
| `include/mail.h` + `src/mail.c` | Modifié (fork) | Audité | À revoir | [mail.c](codebase/interfaces-menus/mail.c.md) |
| `include/main_menu.h` + `src/main_menu.c` | Modifié (fork) | Audité | À revoir | [main_menu.c](codebase/interfaces-menus/main_menu.c.md) |
| `include/match_call.h` + `src/match_call.c` | Modifié (fork) | Audité | À revoir | [match_call.c](codebase/interfaces-menus/match_call.c.md) |
| `include/menu.h` + `src/menu.c` | Modifié (fork) | Audité | À revoir | [menu.c](codebase/interfaces-menus/menu.c.md) |
| `include/menu_helpers.h` + `src/menu_helpers.c` | Modifié (fork) | Audité | À revoir | [menu_helpers.c](codebase/interfaces-menus/menu_helpers.c.md) |
| `include/menu_specialized.h` + `src/menu_specialized.c` | Modifié (fork) + battle | Audité | À revoir | [menu_specialized.c](codebase/interfaces-menus/menu_specialized.c.md) |
| `include/minigame_countdown.h` + `src/minigame_countdown.c` | Modifié (fork) | Audité | À revoir | [minigame_countdown.c](codebase/interfaces-menus/minigame_countdown.c.md) |
| `include/money.h` + `src/money.c` | Modifié (fork) | Audité | À revoir | [money.c](codebase/interfaces-menus/money.c.md) |
| `include/mystery_gift.h` + `src/mystery_gift.c` | Modifié (fork) | Audité | À revoir | [mystery_gift.c](codebase/interfaces-menus/mystery_gift.c.md) |
| `include/mystery_gift_client.h` + `src/mystery_gift_client.c` | Ajouté (fork) | Audité | À revoir | [mystery_gift_client.c](codebase/interfaces-menus/mystery_gift_client.c.md) |
| `include/mystery_gift_link.h` + `src/mystery_gift_link.c` | Ajouté (fork) | Audité | À revoir | [mystery_gift_link.c](codebase/interfaces-menus/mystery_gift_link.c.md) |
| `include/mystery_gift_menu.h` + `src/mystery_gift_menu.c` | Ajouté (fork) | Audité | À revoir | [mystery_gift_menu.c](codebase/interfaces-menus/mystery_gift_menu.c.md) |
| `include/mystery_gift_server.h` + `src/mystery_gift_server.c` | Ajouté (fork) | Audité | À revoir | [mystery_gift_server.c](codebase/interfaces-menus/mystery_gift_server.c.md) |
| `include/mystery_gift_view.h` + `src/mystery_gift_view.c` | Ajouté (fork) | Audité | À revoir | [mystery_gift_view.c](codebase/interfaces-menus/mystery_gift_view.c.md) |
| `include/naming_screen.h` + `src/naming_screen.c` | Modifié (fork) | Audité | À revoir | [naming_screen.c](codebase/interfaces-menus/naming_screen.c.md) |
| `include/option_menu.h` + `src/option_menu.c` | Modifié (fork) + battle | Audité | À revoir | [option_menu.c](codebase/interfaces-menus/option_menu.c.md) |
| `include/party_menu.h` + `src/party_menu.c` | Modifié (fork) | Audité | À revoir | [party_menu.c](codebase/interfaces-menus/party_menu.c.md) |
| `include/pc_screen_effect.h` | Modifié (fork) | Audité | Incomplet | [Fiche](codebase/interfaces-menus/pc_screen_effect.h.md) |
| `include/player_pc.h` + `src/player_pc.c` | Modifié (fork) | Audité | À revoir | [player_pc.c](codebase/interfaces-menus/player_pc.c.md) |
| `include/pokeblock.h` + `src/pokeblock.c` | Modifié (fork) | Audité | À revoir | [pokeblock.c](codebase/interfaces-menus/pokeblock.c.md) |
| `include/pokedex_area_screen.h` + `src/pokedex_area_screen.c` | Modifié (fork) | Audité | À revoir | [pokedex_area_screen.c](codebase/interfaces-menus/pokedex_area_screen.c.md) |
| `include/pokedex_cry_screen.h` + `src/pokedex_cry_screen.c` | Modifié (fork) | Audité | À revoir | [pokedex_cry_screen.c](codebase/interfaces-menus/pokedex_cry_screen.c.md) |
| `include/pokemon_storage_system.h` + `src/pokemon_storage_system.c` | Modifié (fork) + battle | Audité | À revoir | [pokemon_storage_system.c](codebase/interfaces-menus/pokemon_storage_system.c.md) |
| `include/pokemon_summary_screen.h` + `src/pokemon_summary_screen.c` | Modifié (fork) + battle | Audité | À revoir | [pokemon_summary_screen.c](codebase/interfaces-menus/pokemon_summary_screen.c.md) |
| `include/pokenav.h` + `src/pokenav.c` | Modifié (fork) | Audité | À revoir | [pokenav.c](codebase/interfaces-menus/pokenav.c.md) |
| `include/rayquaza_scene.h` + `src/rayquaza_scene.c` | Modifié (fork) | Audité | À revoir | [rayquaza_scene.c](codebase/interfaces-menus/rayquaza_scene.c.md) |
| `include/region_map.h` + `src/region_map.c` | Modifié (fork) | Audité | À revoir | [region_map.c](codebase/interfaces-menus/region_map.c.md) |
| `include/reset_rtc_screen.h` + `src/reset_rtc_screen.c` | Modifié (fork) | Audité | À revoir | [reset_rtc_screen.c](codebase/interfaces-menus/reset_rtc_screen.c.md) |
| `include/roulette.h` + `src/roulette.c` | Modifié (fork) | Audité | À revoir | [roulette.c](codebase/interfaces-menus/roulette.c.md) |
| `include/shop.h` + `src/shop.c` | Modifié (fork) | Audité | À revoir | [shop.c](codebase/interfaces-menus/shop.c.md) |
| `include/slot_machine.h` + `src/slot_machine.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/slot_machine.c.md) |
| `include/start_menu.h` + `src/start_menu.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/start_menu.c.md) |
| `include/starter_choose.h` + `src/starter_choose.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/starter_choose.c.md) |
| `include/title_screen.h` + `src/title_screen.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/title_screen.c.md) |
| `include/trade.h` + `src/trade.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/trade.c.md) |
| `include/trader.h` + `src/trader.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/trader.c.md) |
| `include/trainer_card.h` + `src/trainer_card.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/trainer_card.c.md) |
| `include/union_room.h` + `src/union_room.c` | Modifié (fork) | Audité | Critique | [union_room.c](codebase/interfaces-menus/union_room.c.md) |
| `include/union_room_battle.h` + `src/union_room_battle.c` | Modifié (fork) | Audité | À revoir | [union_room_battle.c](codebase/interfaces-menus/union_room_battle.c.md) |
| `include/union_room_chat.h` + `src/union_room_chat.c` | Modifié (fork) | Audité | À revoir | [union_room_chat.c](codebase/interfaces-menus/union_room_chat.c.md) |
| `include/union_room_player_avatar.h` + `src/union_room_player_avatar.c` | Modifié (fork) | Audité | À revoir | [union_room_player_avatar.c](codebase/interfaces-menus/union_room_player_avatar.c.md) |
| `src/birch_pc.c` | Modifié (fork) | Audité | Sain | [birch_pc.c](codebase/interfaces-menus/birch_pc.c.md) |
| `src/clear_save_data_screen.c` | Modifié (fork) | Audité | À revoir | [clear_save_data_screen.c](codebase/interfaces-menus/clear_save_data_screen.c.md) |
| `src/mail_data.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/mail_data.c.md) |
| `src/mystery_gift_scripts.c` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/interfaces-menus/mystery_gift_scripts.c.md) |
| `src/pokeblock_feed.c` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/pokeblock_feed.c.md) |
| `src/pokenav_conditions.c` | Ajouté (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/pokenav_conditions.c.md) |
| `src/pokenav_conditions_gfx.c` | Ajouté (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/pokenav_conditions.c.md) |
| `src/pokenav_conditions_search_results.c` | Ajouté (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/pokenav_conditions_search_results.c.md) |
| `src/pokenav_list.c` | Ajouté (fork) | Audité | À revoir | [Fiche](codebase/interfaces-menus/pokenav_list.c.md) |
| `src/pokenav_main_menu.c` | Modifié (fork) + battle | Audité | À revoir | [Fiche](codebase/interfaces-menus/pokenav_main_menu.c.md) |
| `src/pokenav_match_call_data.c` | Modifié (fork) | Audité | À revoir | [pokenav_match_call_data.c](codebase/interfaces-menus/pokenav_match_call_data.c.md) |
| `src/pokenav_match_call_gfx.c` | Ajouté (fork) + battle | Audité | À revoir | [pokenav_match_call_gfx.c](codebase/interfaces-menus/pokenav_match_call_gfx.c.md) |
| `src/pokenav_match_call_list.c` | Ajouté (fork) | Audité | À revoir | [pokenav_match_call_list.c](codebase/interfaces-menus/pokenav_match_call_list.c.md) |
| `src/pokenav_menu_handler.c` | Ajouté (fork) | Audité | À revoir | [pokenav_menu_handler.c](codebase/interfaces-menus/pokenav_menu_handler.c.md) |
| `src/pokenav_menu_handler_gfx.c` | Ajouté (fork) + battle | Audité | À revoir | [pokenav_menu_handler_gfx.c](codebase/interfaces-menus/pokenav_menu_handler_gfx.c.md) |
| `src/pokenav_region_map.c` | Modifié (fork) | Audité | À revoir | [pokenav_region_map.c](codebase/interfaces-menus/pokenav_region_map.c.md) |
| `src/pokenav_ribbons_list.c` | Ajouté (fork) | Audité | À revoir | [pokenav_ribbons_list.c](codebase/interfaces-menus/pokenav_ribbons_list.c.md) |
| `src/pokenav_ribbons_summary.c` | Ajouté (fork) | Audité | À revoir | [pokenav_ribbons_summary.c](codebase/interfaces-menus/pokenav_ribbons_summary.c.md) |
| `src/save_failed_screen.c` | Modifié (fork) | Audité | À revoir | [save_failed_screen.c](codebase/interfaces-menus/save_failed_screen.c.md) |
| `src/use_pokeblock.c` | Modifié (fork) | Audité | Critique | [use_pokeblock.c](codebase/interfaces-menus/use_pokeblock.c.md) |
| `src/wireless_communication_status_screen.c` | Modifié (fork) | Audité | Critique | [wireless_communication_status_screen.c](codebase/interfaces-menus/wireless_communication_status_screen.c.md) |


## Audio

Moteur sonore, lecture des musiques, cris et effets sonores.

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `constants/m4a_constants.inc` | Modifié (fork) | Audité | — | [m4a_constants.inc](codebase/audio/m4a_constants.inc.md) |
| `include/constants/sound.h` | Ajouté (fork) | Audité | — | [sound.h](codebase/audio/sound.h.md) |
| `include/m4a.h` + `src/m4a.c` | Modifié (fork) + battle | Audité | Faible | [m4a.c](codebase/audio/m4a.c.md) |
| `include/music_player.h` + `src/music_player.c` | Ajouté (fork) + battle | Audité | — | [music_player.c](codebase/audio/music_player.c.md) |
| `include/sound.h` + `src/sound.c` | Modifié (fork) + battle | Audité | Moyenne | [sound.c](codebase/audio/sound.c.md) |
| `include/sound_mixer.h` | Ajouté (fork) | Audité | Faible | [sound_mixer.h](codebase/audio/sound_mixer.h.md) |
| `src/m4a_1.s` | Modifié (fork) | Audité | Moyenne | [m4a_1.s](codebase/audio/m4a_1.s.md) |
| `src/m4a_tables.c` | Modifié (fork) + battle | Audité | — | [m4a_tables.c](codebase/audio/m4a_tables.c.md) |


## Données et assets

Tables de données (`src/data/`), scripts/cartes (`data/`) et ressources graphiques (`graphics/`).

| Fichiers | Modifié fork | Statut audit | Gravité | Fiche |
| :--- | :--- | :--- | :---: | :--- |
| `src/data/.gitignore` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/ai_book_data.inc` | Ajouté (fork) + battle | Audité | À revoir | [Fiche](codebase/donnees-et-assets/ai_book_data.inc.md) |
| `src/data/ai_distill_model.h` | Ajouté (fork) + battle | Audité | Critique | [ai_distill_model.h](codebase/donnees-et-assets/ai_distill_model.h.md) |
| `src/data/bard_music/` (15 fichiers) | Non | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/battle_anim.h` | Ajouté (fork) | Audité | À revoir | [battle_anim.h](codebase/donnees-et-assets/battle_anim.h.md) |
| `src/data/battle_frontier/apprentice.h` | Modifié (fork) | Audité | — | [battle_frontier/apprentice.h](codebase/donnees-et-assets/battle_frontier_apprentice.h.md) |
| `src/data/battle_frontier/battle_frontier_exchange_corner.h` | Modifié (fork) | Audité | — | [battle_frontier/battle_frontier_exchange_corner.h](codebase/donnees-et-assets/battle_frontier_exchange_corner.h.md) |
| `src/data/battle_frontier/battle_frontier_mons.h` | Non | Audité | — | [battle_frontier/battle_frontier_mons.h](codebase/donnees-et-assets/battle_frontier_mons.h.md) |
| `src/data/battle_frontier/battle_frontier_trainer_mons.h` | Modifié (fork) | Audité | À revoir | [battle_frontier/battle_frontier_trainer_mons.h](codebase/donnees-et-assets/battle_frontier_trainer_mons.h.md) |
| `src/data/battle_frontier/battle_frontier_trainers.h` | Modifié (fork) | Audité | — | [battle_frontier/battle_frontier_trainers.h](codebase/donnees-et-assets/battle_frontier_trainers.h.md) |
| `src/data/battle_frontier/battle_pyramid_level_50_wild_mons.h` | Non | Audité | À revoir | [battle_frontier/battle_pyramid_level_50_wild_mons.h](codebase/donnees-et-assets/battle_pyramid_level_50_wild_mons.h.md) |
| `src/data/battle_frontier/battle_pyramid_open_level_wild_mons.h` | Modifié (fork) | Audité | À revoir | [battle_frontier/battle_pyramid_open_level_wild_mons.h](codebase/donnees-et-assets/battle_pyramid_open_level_wild_mons.h.md) |
| `src/data/battle_frontier/battle_tent.h` | Modifié (fork) | Audité | — | [battle_frontier/battle_tent.h](codebase/donnees-et-assets/battle_tent.h.md) |
| `src/data/battle_frontier/trainer_hill.h` | Modifié (fork) | Audité | À revoir | [battle_frontier/trainer_hill.h](codebase/donnees-et-assets/trainer_hill.h.md) |
| `src/data/battle_moves.h` | Modifié (fork) + battle | Audité | Critique | [battle_moves.h](codebase/donnees-et-assets/battle_moves.h.md) |
| `src/data/contest_moves.h` | Non | Audité | Critique | [Fiche](codebase/donnees-et-assets/contest_moves.h.md) |
| `src/data/contest_opponents.h` | Modifié (fork) | Audité | — | [Fiche](codebase/donnees-et-assets/contest_opponents.h.md) |
| `src/data/contest_text_tables.h` | Modifié (fork) | Audité | Faible | [Fiche](codebase/donnees-et-assets/contest_text_tables.h.md) |
| `data/contest_ai_scripts.s` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/donnees-et-assets/contest_ai_scripts.s.md) |
| `src/data/credits.h` | Ajouté (fork) | Audité | — | [credits.h](codebase/donnees-et-assets/credits.h.md) |
| `src/data/decoration/description.h` | Non | Audité | — | [decoration/description.h](codebase/donnees-et-assets/decoration_description.h.md) |
| `src/data/decoration/header.h` | Modifié (fork) | Audité | — | [decoration/header.h](codebase/donnees-et-assets/decoration_header.h.md) |
| `src/data/decoration/icon.h` | Modifié (fork) | Audité | — | [decoration/icon.h](codebase/donnees-et-assets/decoration_icon.h.md) |
| `src/data/decoration/tilemaps.h` | Modifié (fork) | Audité | — | [decoration/tilemaps.h](codebase/donnees-et-assets/decoration_tilemaps.h.md) |
| `src/data/decoration/tiles.h` | Modifié (fork) | Audité | — | [decoration/tiles.h](codebase/donnees-et-assets/decoration_tiles.h.md) |
| `src/data/easy_chat/` (21 fichiers) | Non | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/field_effects/field_effect_object_template_pointers.h` | Modifié (fork) | Audité | — | [field_effect_object_template_pointers.h](codebase/donnees-et-assets/field_effect_object_template_pointers.h.md) |
| `src/data/field_effects/field_effect_objects.h` | Modifié (fork) + battle | Audité | À revoir | [field_effect_objects.h](codebase/donnees-et-assets/field_effect_objects.h.md) |
| `src/data/graphics/battle_environment.h` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/berries.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/berry_fix.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/decorations.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/intro_scene.h` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/items.h` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/mail.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/pokeballs.h` | Ajouté (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/pokemon.h` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/rayquaza_scene.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/slot_machine.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/graphics/trainers.h` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/heal_locations.constants.json.txt` | Ajouté (fork) | Audité | — | [heal_locations.constants.json.txt](codebase/donnees-et-assets/heal_locations.constants.json.txt.md) |
| `src/data/heal_locations.json` | Ajouté (fork) | Audité | — | [heal_locations.json](codebase/donnees-et-assets/heal_locations.json.md) |
| `src/data/heal_locations.json.txt` | Ajouté (fork) | Audité | À revoir | [heal_locations.json.txt](codebase/donnees-et-assets/heal_locations.json.txt.md) |
| `src/data/item_icon_table.h` | Modifié (fork) + battle | Audité | — | [item_icon_table.h](codebase/donnees-et-assets/item_icon_table.h.md) |
| `src/data/items.h` | Modifié (fork) + battle | Audité | À revoir | [items.h](codebase/donnees-et-assets/items.h.md) |
| `src/data/lilycove_lady.h` | Modifié (fork) | Audité | — | [lilycove_lady.h](codebase/donnees-et-assets/lilycove_lady.h.md) |
| `src/data/object_events/base_oam.h` | Modifié (fork) | Audité | Sain | [base_oam.h](codebase/donnees-et-assets/base_oam.h.md) |
| `src/data/object_events/berry_tree_graphics_tables.h` | Modifié (fork) | Audité | Sain | [berry_tree_graphics_tables.h](codebase/donnees-et-assets/berry_tree_graphics_tables.h.md) |
| `src/data/object_events/movement_action_func_tables.h` | Modifié (fork) | Audité | À revoir | [movement_action_func_tables.h](codebase/donnees-et-assets/movement_action_func_tables.h.md) |
| `src/data/object_events/movement_type_func_tables.h` | Modifié (fork) | Audité | À revoir | [movement_type_func_tables.h](codebase/donnees-et-assets/movement_type_func_tables.h.md) |
| `src/data/object_events/object_event_anims.h` | Modifié (fork) | Audité | À revoir | [object_event_anims.h](codebase/donnees-et-assets/object_event_anims.h.md) |
| `src/data/object_events/object_event_graphics.h` | Modifié (fork) + battle | Audité | À revoir | [object_event_graphics.h](codebase/donnees-et-assets/object_event_graphics.h.md) |
| `src/data/object_events/object_event_graphics_info.h` | Modifié (fork) | Audité | Sain | [object_event_graphics_info.h](codebase/donnees-et-assets/object_event_graphics_info.h.md) |
| `src/data/object_events/object_event_graphics_info_followers.h` | Ajouté (fork) | Audité | Critique | [object_event_graphics_info_followers.h](codebase/donnees-et-assets/object_event_graphics_info_followers.h.md) |
| `src/data/object_events/object_event_graphics_info_pointers.h` | Modifié (fork) + battle | Audité | Sain | [object_event_graphics_info_pointers.h](codebase/donnees-et-assets/object_event_graphics_info_pointers.h.md) |
| `src/data/object_events/object_event_pic_tables.h` | Modifié (fork) | Audité | À revoir | [object_event_pic_tables.h](codebase/donnees-et-assets/object_event_pic_tables.h.md) |
| `src/data/object_events/object_event_subsprites.h` | Modifié (fork) | Audité | Sain | [object_event_subsprites.h](codebase/donnees-et-assets/object_event_subsprites.h.md) |
| `src/data/party_menu.h` | Modifié (fork) | Audité | À revoir | [party_menu.h](codebase/donnees-et-assets/party_menu.h.md) |
| `src/data/pointillism_points.h` | Ajouté (fork) | Audité | — | [pointillism_points.h](codebase/donnees-et-assets/pointillism_points.h.md) |
| `src/data/pokedex_area_glow.h` | Ajouté (fork) | Audité | — | [pokedex_area_glow.h](codebase/donnees-et-assets/pokedex_area_glow.h.md) |
| `src/data/pokemon/cry_ids.h` | Non | Audité | À revoir | [cry_ids.h](codebase/donnees-et-assets/cry_ids.h.md) |
| `src/data/pokemon/egg_moves.h` | Non | Audité | À revoir | [egg_moves.h](codebase/donnees-et-assets/egg_moves.h.md) |
| `src/data/pokemon/evolution.h` | Non | Audité | Critique | [evolution.h](codebase/donnees-et-assets/evolution.h.md) |
| `src/data/pokemon/experience_tables.h` | Modifié (fork) | Audité | À revoir | [experience_tables.h](codebase/donnees-et-assets/experience_tables.h.md) |
| `src/data/pokemon/item_effects.h` | Modifié (fork) | Audité | Sain | [item_effects.h](codebase/donnees-et-assets/item_effects.h.md) |
| `src/data/pokemon/level_up_learnset_pointers.h` | Modifié (fork) + battle | Audité | Critique | [level_up_learnset_pointers.h](codebase/donnees-et-assets/level_up_learnset_pointers.h.md) |
| `src/data/pokemon/level_up_learnsets.h` | Modifié (fork) | Audité | Critique | [level_up_learnsets.h](codebase/donnees-et-assets/level_up_learnsets.h.md) |
| `src/data/pokemon/pokedex_entries.h` | Modifié (fork) + battle | Audité | Critique | [pokedex_entries.h](codebase/donnees-et-assets/pokedex_entries.h.md) |
| `src/data/pokemon/pokedex_orders.h` | Modifié (fork) + battle | Audité | À revoir | [pokedex_orders.h](codebase/donnees-et-assets/pokedex_orders.h.md) |
| `src/data/pokemon/pokedex_text.h` | Modifié (fork) | Audité | Critique | [pokedex_text.h](codebase/donnees-et-assets/pokedex_text.h.md) |
| `src/data/pokemon/species_info.h` | Ajouté (fork) | Audité | Critique | [species_info.h](codebase/donnees-et-assets/species_info.h.md) |
| `src/data/pokemon/tmhm_learnsets.h` | Modifié (fork) | Audité | Critique | [tmhm_learnsets.h](codebase/donnees-et-assets/tmhm_learnsets.h.md) |
| `src/data/pokemon/trainer_class_lookups.h` | Modifié (fork) | Audité | Sain | [trainer_class_lookups.h](codebase/donnees-et-assets/trainer_class_lookups.h.md) |
| `src/data/pokemon/tutor_learnsets.h` | Non | Audité | Critique | [tutor_learnsets.h](codebase/donnees-et-assets/tutor_learnsets.h.md) |
| `src/data/pokemon_graphics/back_pic_coordinates.h` | Modifié (fork) | Audité | À revoir | [back_pic_coordinates.h](codebase/donnees-et-assets/back_pic_coordinates.h.md) |
| `src/data/pokemon_graphics/back_pic_table.h` | Modifié (fork) + battle | Audité | À revoir | [back_pic_table.h](codebase/donnees-et-assets/back_pic_table.h.md) |
| `src/data/pokemon_graphics/enemy_mon_elevation.h` | Modifié (fork) + battle | Audité | À revoir | [enemy_mon_elevation.h](codebase/donnees-et-assets/enemy_mon_elevation.h.md) |
| `src/data/pokemon_graphics/footprint_table.h` | Modifié (fork) + battle | Audité | À revoir | [footprint_table.h](codebase/donnees-et-assets/footprint_table.h.md) |
| `src/data/pokemon_graphics/front_pic_anims.h` | Modifié (fork) | Audité | Critique | [front_pic_anims.h](codebase/donnees-et-assets/front_pic_anims.h.md) |
| `src/data/pokemon_graphics/front_pic_coordinates.h` | Modifié (fork) | Audité | Critique | [front_pic_coordinates.h](codebase/donnees-et-assets/front_pic_coordinates.h.md) |
| `src/data/pokemon_graphics/front_pic_table.h` | Modifié (fork) + battle | Audité | À revoir | [front_pic_table.h](codebase/donnees-et-assets/front_pic_table.h.md) |
| `src/data/pokemon_graphics/palette_table.h` | Modifié (fork) + battle | Audité | À revoir | [palette_table.h](codebase/donnees-et-assets/palette_table.h.md) |
| `src/data/pokemon_graphics/shiny_palette_table.h` | Modifié (fork) + battle | Audité | À revoir | [shiny_palette_table.h](codebase/donnees-et-assets/shiny_palette_table.h.md) |
| `src/data/pokemon_graphics/still_front_pic_table.h` | Modifié (fork) + battle | Audité | Critique | [still_front_pic_table.h](codebase/donnees-et-assets/still_front_pic_table.h.md) |
| `src/data/pokemon_graphics/unknown_table.h` | Ajouté (fork) | Audité | À revoir | [unknown_table.h](codebase/donnees-et-assets/unknown_table.h.md) |
| `src/data/pokemon_graphics/unused_anims.h` | Ajouté (fork) | Audité | À revoir | [unused_anims.h](codebase/donnees-et-assets/unused_anims.h.md) |
| `src/data/region_map/city_map_entries.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/city_map_entries.h.md) |
| `src/data/region_map/city_map_tilemaps.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/city_map_tilemaps.h.md) |
| `src/data/region_map/region_map_layout.h` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/region_map_layout.h.md) |
| `src/data/region_map/region_map_entries.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/region_map_entries.h.md) |
| `src/data/region_map/region_map_sections.constants.json.txt` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/region_map_sections.constants.json.txt.md) |
| `src/data/region_map/region_map_sections.json` | Ajouté (fork) | Audité | Faible | [Fiche](codebase/donnees-et-assets/region_map_sections.json.md) |
| `src/data/region_map/region_map_sections.json.txt` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/region_map_sections.json.txt.md) |
| `src/data/script_menu.h` | Modifié (fork) | Audité | À revoir | [Fiche](codebase/donnees-et-assets/script_menu.h.md) |
| `src/data/text/abilities.h` | Modifié (fork) + battle | Audité | À revoir | [Fiche](codebase/donnees-et-assets/abilities.h.md) |
| `src/data/text/follower_messages.h` | Ajouté (fork) | Audité | À revoir | [Fiche](codebase/donnees-et-assets/follower_messages.h.md) |
| `src/data/text/gift_ribbon_descriptions.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/gift_ribbon_descriptions.h.md) |
| `src/data/text/item_descriptions.h` | Non | Audité | À revoir | [Fiche](codebase/donnees-et-assets/item_descriptions.h.md) |
| `src/data/text/match_call_messages.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/match_call_messages.h.md) |
| `src/data/text/move_descriptions.h` | Modifié (fork) + battle | Audité | Critique | [Fiche](codebase/donnees-et-assets/move_descriptions.h.md) |
| `src/data/text/move_names.h` | Modifié (fork) + battle | Audité | À revoir | [Fiche](codebase/donnees-et-assets/move_names.h.md) |
| `src/data/text/nature_names.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/nature_names.h.md) |
| `src/data/text/ribbon_descriptions.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/ribbon_descriptions.h.md) |
| `src/data/text/species_names.h` | Modifié (fork) + battle | Audité | Sain | [Fiche](codebase/donnees-et-assets/species_names.h.md) |
| `src/data/text/trainer_class_names.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/trainer_class_names.h.md) |
| `src/data/tilesets/graphics.h` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/graphics.h.md) |
| `src/data/tilesets/headers.h` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/headers.h.md) |
| `src/data/tilesets/metatiles.h` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/metatiles.h.md) |
| `src/data/tilesets/seasonal_graphics.h` | Ajouté (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/seasonal_graphics.h.md) |
| `src/data/trade.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/trade.h.md) |
| `src/data/trainer_graphics/back_pic_anims.h` | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/trainer_graphics/back_pic_tables.h` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/trainer_graphics/front_pic_anims.h` | Non | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/trainer_graphics/front_pic_tables.h` | Modifié (fork) + battle | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
| `src/data/trainer_parties.h` | Non | Audité | — | [trainer_parties.h](codebase/donnees-et-assets/trainer_parties.h.md) |
| `src/data/trainers.h` | Modifié (fork) | Audité | Sain | [Fiche](codebase/donnees-et-assets/trainers.h.md) |
| `src/data/union_room.h` | Modifié (fork) + battle | Audité | Sain | [Fiche](codebase/donnees-et-assets/union_room.h.md) |
| `src/data/wallpapers.h` | Ajouté (fork) + battle | Audité | Moyenne | [wallpapers.h](codebase/donnees-et-assets/wallpapers.h.md) |
| `src/data/wild_encounters.constants.json.txt` | Ajouté (fork) | Audité | — | [wild_encounters.constants.json.txt](codebase/donnees-et-assets/wild_encounters.constants.json.txt.md) |
| `src/data/wild_encounters.json` | Modifié (fork) | Audité | — | [wild_encounters.json](codebase/donnees-et-assets/wild_encounters.json.md) |
| `src/data/wild_encounters.json.txt` | Modifié (fork) | Audité | — | [wild_encounters.json.txt](codebase/donnees-et-assets/wild_encounters.json.txt.md) |
| `data/maps.s` | Modifié (fork) | Audité | Sain | [maps.s](codebase/donnees-et-assets/maps.s.md) |
| `data/layouts/` (884 fichiers : `.bin` (882), `<sans ext>` (1), `.json` (1)) | Modifié (fork) | Audité | Sain | [layouts.md](codebase/donnees-et-assets/layouts.md) |
| `data/maps/` (988 fichiers : `.json` (519), `.inc` (468), `<sans ext>` (1)) | Modifié (fork) | Audité | Sain | [maps.md](codebase/donnees-et-assets/maps.md) |
| `data/scripts/` (58 fichiers : `.inc` (58)) | Modifié (fork) | Audité | À revoir | [scripts.md](codebase/donnees-et-assets/scripts.md) |
| `data/text/` (36 fichiers : `.inc` (36)) | Modifié (fork) | Audité | Sain | [text.md](codebase/donnees-et-assets/text.md) |
| `data/tilesets/` (1780 fichiers : `.pal` (1398), `.png` (226), `.bin` (140), `.4bpp` (16)) | Modifié (fork) | Audité | Sain | [tilesets.md](codebase/donnees-et-assets/tilesets.md) |
| `graphics/*/` (assets graphiques) | Modifié (fork) | Hors périmètre | — | [Fiche](codebase/donnees-et-assets/index.md) |
