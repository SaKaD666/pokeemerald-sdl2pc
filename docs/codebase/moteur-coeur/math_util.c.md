# `math_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/math_util.c`, `include/math_util.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine, uniquement touché par des commits de permissions/build globaux)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit des primitives d'arithmétique en virgule fixe (principalement Q8.8 sur 16 bits et Q24.8 sur 32 bits, ou avec décalage paramétrable `s`) pour la multiplication, la division et l'inversion, utilisées dans les calculs de trajectoires, vitesses et scores.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fonctions utilitaires pures appelées à la demande par la logique de jeu (animations de combat, mini-jeux).
- **Structures & état global :** Aucun état global ni structure.
- **Fonctions clés :**
  - `MathUtil_Mul16` (`src/math_util.c:3-11`), `MathUtil_Mul16Shift` (`src/math_util.c:13-21`), `MathUtil_Mul32` (`src/math_util.c:23-31`) : multiplient `x * y` puis divisent par `256` (ou `1 << s`).
  - `MathUtil_Div16` (`src/math_util.c:33-40`), `MathUtil_Div16Shift` (`src/math_util.c:42-49`), `MathUtil_Div32` (`src/math_util.c:51-62`) : décalent `x` de 8 bits (ou `s` bits) puis divisent par `y`, en retournant `0` si `y == 0`.
  - `MathUtil_Inv16` (`src/math_util.c:64-70`), `MathUtil_Inv16Shift` (`src/math_util.c:72-78`), `MathUtil_Inv32` (`src/math_util.c:80-86`) : calculent `0x10000 / y` (ou `(0x100 << s) / y`).
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/battle_anim_effects_2.c` (`MathUtil_Mul16`, `MathUtil_Inv16`) et `src/berry_crush.c` (`MathUtil_Mul16`, `MathUtil_Mul16Shift`, `MathUtil_Mul32`, `MathUtil_Div16Shift`, `MathUtil_Div32`).

## 4. Défauts, bugs & risques techniques
- **Division par zéro non protégée :** `MathUtil_Inv16` (`src/math_util.c:69`), `MathUtil_Inv16Shift` (`src/math_util.c:77`) et `MathUtil_Inv32` (`src/math_util.c:85`) ne vérifient pas `y == 0` (contrairement aux fonctions `MathUtil_Div*`), ce qui provoque un `SIGFPE` (crash) sur PC si `y == 0`.
- **Calculs 32 bits non signés sur des opérandes signés :** `MathUtil_Mul32` (`src/math_util.c:25-30`), `MathUtil_Div32` (`src/math_util.c:53-61`) et `MathUtil_Inv32` (`src/math_util.c:82-85`) utilisent `u32` en interne :
  - Si `x` ou `y` est négatif, la division/multiplication devient non signée (ex. dans `MathUtil_Inv32(-1)`, `y` est promu en `u32`, donnant `0x10000 / 0xFFFFFFFF == 0` au lieu de `-0x10000`).
- **Décalage à gauche signé (UB) :** `MathUtil_Div16` (`src/math_util.c:39`) et `MathUtil_Div16Shift` (`src/math_util.c:48`) font `(x << 8)` et `(x << s)` sur un `s16` promu en `int` signé ; si `x < 0`, c'est un comportement indéfini en C99/C11.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
