# `tools/gbagfx/lz.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/lz.c`, `tools/gbagfx/lz.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente la compression et la décompression LZ77 (en-tête BIOS GBA `0x10`) pour l'outil CLI `gbagfx` (extension `.lz`). Utilisé lors du build pour compresser les graphismes et tilemaps.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `tools/gbagfx/main.c` via `HandleLZCompressCommand` et `HandleLZDecompressCommand`.
- **Structures & état global :** Aucun état global. Alloue et retourne des tampons bruts `unsigned char *` (libérés par l'appelant).
- **Fonctions clés :**
  - `LZDecompress` (`lz.c:8`) : lit la taille décompressée sur 24 bits (`src[1..3]`), alloue `dest`, puis décode les blocs compressés (références arrière sur 12 bits, longueur 3..18) et les octets littéraux.
  - `LZCompress` (`lz.c:72`) : écrit l'en-tête `0x10` + taille sur 24 bits, recherche la meilleure correspondance dans une fenêtre glissante de 4096 octets à partir de `minDistance` (ex. `2` pour compatibilité VRAM GBA), puis padde la sortie à un multiple de 4 octets.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`gbagfx_main.c`](gbagfx_main.c.md).
  - Utilise `FATAL_ERROR` (`tools/gbagfx/global.h`).

## 4. Défauts, bugs & risques techniques
- **En-tête `0x10` non vérifié (`tools/gbagfx/lz.c:13`, `LZDecompress`) :** `src[0]` n'est pas contrôlé (`0x10`), ni `destSize > 0`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
