# `crt0.h`

## 1. Carte d'identité
- **Fichiers :** `include/crt0.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (changement de permissions uniquement + nettoyage de commentaires lors du merge `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Déclare le symbole externe `IntrMain[]`, qui représente sur GBA la routine assembleur principale de dispatch des interruptions matérielles (`src/crt0.s`). Dans le portage PC/SDL2, `src/crt0.s` n'est pas compilé : `IntrMain` est fourni comme un tableau nul stubbé dans `src/stub.c` afin de satisfaire l'édition de liens avec `src/main.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus uniquement par `src/main.c` (`include/crt0.h` -> `src/main.c:4`).
- **Structures & état global :**
  - `extern u32 IntrMain[];` (`include/crt0.h:4`) : déclaré sans taille fixe dans le header, défini comme `u32 IntrMain[0x200] = {0};` dans `src/stub.c:15`.
- **Fonctions clés :** Aucune fonction déclarée.
- **Interactions avec le reste du dépôt :**
  - `src/main.c:314` copie `IntrMain` vers `IntrMain_Buffer` (`0x200` mots `u32`) via `DmaCopy32(3, IntrMain, IntrMain_Buffer, sizeof(IntrMain_Buffer));`, puis assigne `INTR_VECTOR = IntrMain_Buffer;` (`src/main.c:316`).
  - Sur PC, les interruptions GBA ne passent pas par `IntrMain` : le portage SDL2 gère le VBlank/rendu directement dans la boucle native.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `include/crt0.h` a des permissions exécutables (`100755`) dans Git (commit `40d09fdcf`), héritées d'une ancienne tentative d'intégration audio (`m4a`).
