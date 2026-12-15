# `include/constants/characters.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/characters.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (déplacé depuis `gflib/` lors du commit `52c2728ff remove gflib` ; contenu issu de `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit la table d'encodage propriétaire des caractères Gen 3 (`charmap`), les codes de contrôle de texte (`EXT_CTRL_CODE_*`), les placeholders dynamiques (`PLACEHOLDER_ID_*`), les icônes manette (`CHAR_KEYPAD_ICON`), les symboles supplémentaires (`CHAR_EXTRA_SYMBOL`), les couleurs de texte (`TEXT_COLOR_*`) et les glyphes Braille (`BRAILLE_CHAR_*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par le moteur de texte (`src/text.c`, `src/string_util.c`), les menus, le rendu de fenêtres et les scripts.
- **Structures & état global :** Aucune structure ni variable globale ; uniquement des `#define` :
  - **Table de caractères (`0x00`–`0xFF`)** (`include/constants/characters.h:4-180`) : caractères accentués, chiffres (`0xA1`–`0xAA`), majuscules (`0xBB`–`0xD4`), minuscules (`0xD5`–`0xEE`), contrôles (`CHAR_DYNAMIC = 0xF7`, `EXT_CTRL_CODE_BEGIN = 0xFC`, `PLACEHOLDER_BEGIN = 0xFD`, `CHAR_NEWLINE = 0xFE`, `EOS = 0xFF`).
  - **Sous-codes** (`include/constants/characters.h:182-270`) : `CHAR_KEYPAD_ICON` (`0x00`–`0x0C`), `CHAR_EXTRA_SYMBOL` (`0x00`–`0x09`), `EXT_CTRL_CODE_*` (`0x01`–`0x18`), `TEXT_COLOR_*` / `TEXT_DYNAMIC_COLOR_*` (`0x0`–`0xF`), `PLACEHOLDER_ID_*` (`0x0`–`0xD`), `JAPANESE_CHAR_END` (`0xA0`).
  - **Braille** (`include/constants/characters.h:275-337`) : encodage 6 points (`0x00`–`0x3C`, `NUM_BRAILLE_CHARS = 0x40`).
- **Interactions avec le reste du dépôt :** Doit rester strictement synchronisé avec [`charmap.txt`](../build-et-outils/charmap.txt.md) utilisé par `preproc` à la compilation.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
