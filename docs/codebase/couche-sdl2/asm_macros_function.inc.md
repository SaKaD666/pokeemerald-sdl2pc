# `asm/macros/function.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/function.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Non (code `pret` d'origine, dernier commit `2495d1813`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) de déclaration et de clôture de fonctions ARM et Thumb pour la cible GBA d'origine.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage via [`asm/macros.inc`](asm_macros.inc.md) (`asm/macros.inc:3`).
- **Structures & état global :** Aucune donnée propre.
- **Fonctions clés :**
  - `arm_func_start name:req` / `arm_func_end name:req` (`asm/macros/function.inc:1-10`) : alignement 4 octets, `.global`, `.arm`, `.type %function`, `.size`.
  - `thumb_func_start name:req` / `non_word_aligned_thumb_func_start name:req` / `thumb_func_end name:req` (`asm/macros/function.inc:12-29`) : idem avec `.thumb` et `.thumb_func`.
- **Interactions avec le reste du dépôt :** Destiné aux fichiers assembleur ARM/Thumb d'origine.

## 4. Défauts, bugs & risques techniques
- Les directives `.arm`, `.thumb` et `.thumb_func` (`asm/macros/function.inc:4,15,16,22,23`) sont spécifiques à l'assembleur ARM et ne sont pas portables sur x86/x86_64 si un fichier `.s` les invoquait dans le build PC.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
