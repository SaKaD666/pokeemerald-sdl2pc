# `rom_header_gf.c`

## 1. Carte d'identité
- **Fichiers :** `src/rom_header_gf.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté/repris depuis `pret/pokeemerald` dans le dépôt)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`src/rom_header_gf.c` définit la structure `struct GFRomHeader` et l'instance statique `sGFRomHeader`, qui exposaient dans la ROM GBA d'origine une table de métadonnées et de pointeurs vers les tables internes du jeu (sprites Pokémon, noms d'espèces, attaques, objets, offsets de `SaveBlock1`/`SaveBlock2`, etc.) à destination d'applications externes (Pokémon Colosseum/XD, éditeurs de sauvegarde, overlays).

Dans le portage natif PC/SDL2, ce fichier n'a plus d'utilité fonctionnelle : aucune partie du code C ne référence `sGFRomHeader` (seul `src/platform/rom_graphics.c:284` lit un `GFRomHeader` externe depuis une ROM GBA chargée en mémoire).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Donnée statique constante (`sGFRomHeader`, `src/rom_header_gf.c:99`), jamais appelée ni référencée par le code C du jeu.
- **Structures & état global :**
  - `struct GFRomHeader` (`src/rom_header_gf.c:18-94`) : regroupe la version (`GAME_VERSION`), la langue (`GAME_LANGUAGE`), le nom du jeu (`"pokemon emerald version"`), des pointeurs vers les tables de graphismes/données (`gMonFrontPicTable`, `gSpeciesNames`, `gItems`, `gBattleMoves`, etc.) et les offsets/tailles de `SaveBlock1` et `SaveBlock2`.
  - `sGFRomHeader` (`src/rom_header_gf.c:98-175`) : placée dans la section `.text.consts` via `__attribute__((section(".text.consts")))`.

## 4. Défauts, bugs & risques techniques
- **Incompatibilité 64 bits de la disposition mémoire :** `struct GFRomHeader` (`src/rom_header_gf.c:18-94`) mélange des champs `u32`/`u8` et des pointeurs (`const struct ... *`). Sur PC 64 bits, la taille des pointeurs (8 octets au lieu de 4 sur GBA) et le padding modifient tous les offsets de la structure, rendant le format binaire incompatible avec les outils externes attendant un `GFRomHeader` GBA 32 bits.

## 5. Oublis & parties incomplètes
- **Symbole non utilisé et potentiellement éliminé à la compilation :** `sGFRomHeader` (`src/rom_header_gf.c:99`) est `static const` sans `__attribute__((used))` et n'est référencée nulle part dans le code C ; avec l'optimisation ou le LTO, le compilateur/linker peut l'éliminer complètement.

## 6. Code bizarre / à revoir
- **Section `.text.consts` héritée de la GBA :** `__attribute__((section(".text.consts")))` (`src/rom_header_gf.c:98`) est un reliquat du linker script GBA (`ld_script.txt`) sans effet utile sur le binaire natif PC.
- **Champs inconnus / valeurs magiques :** `unk5` à `unk18` et `unk20` (`src/rom_header_gf.c:46-58,71,93,127-139,152,174`) contiennent des constantes numériques brutes non documentées.
