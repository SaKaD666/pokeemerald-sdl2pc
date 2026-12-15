# `graphics_file_rules.mk`

## 1. Carte d'identité
- **Fichiers :** `graphics_file_rules.mk`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (hérite des évolutions `pret` récentes : `INCGFX`, `dd` au lieu de `head -c 12`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les règles Make spécialisées pour assembler ou convertir les assets graphiques composites (`.4bpp`, `.gbapal`, `.bin`) qui nécessitent une concaténation de plusieurs fichiers ou des options spécifiques de `gbagfx` (`-num_colors`, `-num_tiles`, `-Wnum_tiles`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Inclus par [`Makefile`](Makefile.md) (`Makefile:440`).
  - Complète les règles génériques `%.4bpp: %.png` et `%.gbapal: %.pal` définies dans [`Makefile`](Makefile.md) (`Makefile:456-462`).
- **Règles principales :**
  - **Castform** (`graphics_file_rules.mk:23-51`) : concatène `normal`, `sunny`, `rainy`, `snowy` pour `front.4bpp`, `back.4bpp`, `anim_front.4bpp`, `normal.gbapal`, `shiny.gbapal`.
  - **Divers** (`graphics_file_rules.mk:57-173`) : `pokemon_logo.gbapal` (`-num_colors 224`), sprites d'animations de combat, `move_types.4bpp`/`.gbapal`, `rayquaza_tail_fix.4bpp` (padding de 12 octets nuls via `dd`), roulette, transitions Frontier, machine à sous.
  - **Fonds d'écran PC (Storage System)** (`graphics_file_rules.mk:179-333`) : génère `frame.4bpp` / `bg.4bpp` avec `-num_tiles` exact puis concatène dans `tiles.4bpp`.
  - **Pokénav** (`graphics_file_rules.mk:339-352`) : concatène les 13 icônes dans `options.4bpp`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Variable inutilisée (`graphics_file_rules.mk:2`) :** `INTERFACEGFXDIR := graphics/interface` est défini mais jamais utilisé dans le fichier.
