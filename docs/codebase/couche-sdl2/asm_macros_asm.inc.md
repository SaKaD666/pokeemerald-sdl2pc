# `asm/macros/asm.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/asm.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Non (code `pret` d'origine, dernier commit `2495d1813`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit des macros utilitaires génériques pour l'assembleur (`gas`) : incrémentation de symbole et déclaration d'énumérations séquentielles.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage via [`asm/macros.inc`](asm_macros.inc.md) (`asm/macros.inc:1`).
- **Structures & état global :** Utilise le symbole interne `__enum__` (`.set __enum__, \x`) pour suivre la valeur courante d'une énumération.
- **Fonctions clés :**
  - `inc x:req` (`asm/macros/asm.inc:1-3`) : incrémente le symbole `\x` de 1.
  - `enum_start x=0` (`asm/macros/asm.inc:5-7`) : initialise `__enum__` à `\x` (0 par défaut).
  - `enum constant:req` (`asm/macros/asm.inc:9-12`) : définit `\constant` à la valeur courante de `__enum__` via `.equiv`, puis incrémente `__enum__`.
- **Interactions avec le reste du dépôt :** Utilisé par les autres fichiers de macros sous `asm/macros/` (notamment `battle_script.inc`, `event.inc`, etc.).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
