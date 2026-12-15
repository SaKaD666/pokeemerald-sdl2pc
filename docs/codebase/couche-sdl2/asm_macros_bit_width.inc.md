# `asm/macros/bit_width.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/bit_width.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (ajouté par le fork dans `bd67e4006` puis étendu dans `270bc17ba` pour le support dual 32/64 bits)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit les macros assembleur (`gas`) permettant d'adapter la taille des pointeurs et le padding d'alignement entre les builds 32 bits et 64 bits sur PC.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage via [`asm/macros.inc`](asm_macros.inc.md) (`asm/macros.inc:2`). Dépend du symbole `VER_64BIT` injecté par `ASFLAGS` (`--defsym VER_64BIT=$(IS64BIT)` dans `Makefile:267`, `Makefile:269`).
- **Structures & état global :** Aucune donnée propre.
- **Fonctions clés :**
  - `space64 x:req` (`asm/macros/bit_width.inc:1-5`) : émet `.space \x` uniquement si `VER_64BIT == 1` (padding d'alignement 64 bits).
  - `ptrvalue x:vararg` (`asm/macros/bit_width.inc:7-13`) : émet `.quad \x` si `VER_64BIT == 1`, sinon `.int \x` (pointeurs 64 bits vs 32 bits).
- **Interactions avec le reste du dépôt :** Utilisé massivement dans les macros de scripts et de données (`asm/macros/battle_ai_script.inc`, `asm/macros/battle_script.inc`, `asm/macros/event.inc`, etc.).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
