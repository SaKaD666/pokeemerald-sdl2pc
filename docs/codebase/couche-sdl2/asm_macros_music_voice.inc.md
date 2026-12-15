# `asm/macros/music_voice.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/music_voice.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commits `dc5b5b0be`, `bcc62472d` : adaptation dual 32/64 bits via `ptrvalue` et `space64 4`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) pour les descripteurs d'instruments/voix du moteur audio M4A (DirectSound, Square 1/2, Programmable Wave, Noise, Keysplit, etc.).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus dans les tables de voix audio (`sound/voicegroups.s`) au moment de l'assemblage.
- **Structures & état global :** Chaque macro génère une structure `ToneData` de `0x18` octets en 64 bits (`0xC` octets en 32 bits), alignée avec `voice_size` dans [`asm/macros/m4a.inc`](asm_macros_m4a.inc.md).
- **Fonctions clés :** `voice_directsound`, `voice_square_1`, `voice_square_2`, `voice_programmable_wave`, `voice_noise` (et leurs variantes `_alt` / `_no_resample`), utilisant `ptrvalue` pour les pointeurs d'échantillons et `space64 4` pour le padding 64 bits.
- **Interactions avec le reste du dépôt :** Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`, `space64`). Consommé par `sound/voicegroups.s` et lu par le moteur M4A.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte (aucun `.quad` ou `.4byte` résiduel).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
