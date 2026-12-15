# `trig.c`

## 1. Carte d'identité
- **Fichiers :** `src/trig.c`, `include/trig.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (uniquement des changements de permissions de fichier `100644` ↔ `100755` dans l'historique git du fork ; code `pret` d'origine intact)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit les tables de lookup trigonométriques précalculées en virgule fixe (`Q8.8` et `Q4.12`) et les fonctions `Sin`, `Cos`, `Sin2`, `Cos2` utilisées partout dans le moteur (animations de combat, trajectoires de sprites, effets de scanline, rotations/échelles, etc.) pour éviter tout calcul flottant ou appel à `libm`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fonctions utilitaires pures (`const` tables en ROM/rodata) appelées à la demande depuis les callbacks de sprites, tâches (`Task`), effets de combat et routines graphiques.
- **Structures & état global :**
  - `gSineTable[]` (`src/trig.c:5-327`, exposée dans `include/trig.h:4`) : tableau constant de 320 `s16` en format `Q8.8` représentant $\sin(x \cdot \pi / 128)$ pour $x \in [0, 319]$ (un cercle complet = 256 unités, plus 64 entrées supplémentaires pour permettre à `Cos` d'indexer `index + 64` sans modulo).
  - `gSineDegreeTable[]` (`src/trig.c:330-512`, statique interne) : tableau constant de 180 `s16` en format `Q4.12` représentant $\sin(x^\circ)$ pour $x \in [0, 179]$.
- **Fonctions clés :**
  - `Sin(s16 index, s16 amplitude)` (`src/trig.c:515-518`) : retourne `(amplitude * gSineTable[index]) >> 8`.
  - `Cos(s16 index, s16 amplitude)` (`src/trig.c:521-524`) : retourne `(amplitude * gSineTable[index + 64]) >> 8`.
  - `Sin2(u16 angle)` (`src/trig.c:527-537`) : calcule le sinus en `Q4.12` pour un angle en degrés via `gSineDegreeTable[angle % 180]` et inverse le signe si `(angle / 180) & 1`.
  - `Cos2(u16 angle)` (`src/trig.c:540-543`) : délègue à `Sin2(angle + 90)`.
- **Interactions avec le reste du dépôt :** Appelé massivement par les fichiers d'animations de combat (`src/battle_anim_*.c`), les effets de sprites et de scanline (`gScanlineEffectRegBuffers`), etc. Aucune dépendance matérielle GBA ni SDL2 (hors macros `Q_8_8` / `Q_4_12` de `global.h`).

## 4. Défauts, bugs & risques techniques
- **Absence de vérification de bornes dans `Sin` et `Cos` (`src/trig.c:517,523`) :** `gSineTable[index]` et `gSineTable[index + 64]` n'appliquent aucun masque (`& 0xFF`) ni contrôle de bornes. Les appelants doivent garantir `0 <= index < 320` pour `Sin` et `-64 <= index < 256` pour `Cos`, sous peine de lecture hors limites.
- **Décalage à droite sur entier signé négatif (`src/trig.c:517,523`) :** `>> 8` sur un produit négatif est *implementation-defined* en C89/C99 (bien que compilé en décalage arithmétique sur GCC/Clang x86_64 et ARM).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **`Cos2(u16 angle)` (`src/trig.c:542`) :** `angle + 90` sur `u16` déborde si `angle > 65445` (`65536 % 360 = 16`), ce qui introduit un saut de phase pour des angles très grands (cas théorique non rencontré en pratique).
