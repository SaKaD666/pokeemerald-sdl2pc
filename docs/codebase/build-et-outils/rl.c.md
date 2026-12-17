# `tools/gbagfx/rl.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/rl.c`, `tools/gbagfx/rl.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine ; marqué `Modifié (fork)` dans [l'inventaire de l'audit](../../audit/inventaire-audit.md) par rapport à la référence de l'inventaire)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente la compression et la décompression Run-Length Encoding (RL, en-tête BIOS GBA `0x30`) pour l'outil CLI `gbagfx` (extension `.rl`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `tools/gbagfx/main.c` via `HandleRLCompressCommand` et `HandleRLDecompressCommand`.
- **Structures & état global :** Aucun état global. Alloue et retourne des tampons bruts `unsigned char *` (libérés par l'appelant).
- **Fonctions clés :**
  - `RLDecompress` (`rl.c:8`) : lit la taille décompressée sur 24 bits (`src[1..3]`), alloue `dest`, puis décode les blocs compressés (`flags & 0x80`, longueur `(flags & 0x7F) + 3`) et non compressés (longueur `(flags & 0x7F) + 1`).
  - `RLCompress` (`rl.c:64`) : écrit l'en-tête `0x30` + taille sur 24 bits, encode les séquences répétées (≥ 3 octets identiques) et les séquences brutes, puis padde la sortie à un multiple de 4 octets.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`gbagfx_main.c`](gbagfx_main.c.md).
  - Utilise `FATAL_ERROR` (`tools/gbagfx/global.h`).

## 4. Défauts, bugs & risques techniques
- **Lecture hors bornes sur entrée tronquée (`tools/gbagfx/rl.c:34, 50`, `RLDecompress`) :** Après lecture de `flags`, aucune vérification que `srcPos < srcSize` (ligne 34) ou `srcPos + length <= srcSize` (ligne 50) avant de lire `src[srcPos++]`.
- **En-tête `0x30` non vérifié (`tools/gbagfx/rl.c:13`, `RLDecompress`) :** `src[0]` n'est pas contrôlé (`0x30`), ni `destSize > 0`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
