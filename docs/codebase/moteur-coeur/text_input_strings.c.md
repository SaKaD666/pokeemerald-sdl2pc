# `text_input_strings.c`

## 1. Carte d'identité
- **Fichiers :** `src/text_input_strings.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret/pokeemerald` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/text_input_strings.c` définit les chaînes de caractères (`const u8 ...[]`) utilisées pour afficher les grilles de claviers virtuels dans trois interfaces :
- **Easy Chat** (`gText_EasyChatKeyboard_*`, `src/text_input_strings.c:4-7`)
- **Écran de saisie de nom** (`gText_NamingScreenKeyboard_*`, `src/text_input_strings.c:10-21`)
- **Chat de l'Union Room** (`gText_UnionRoomChatKeyboard_*`, `gText_EmptyTextInput1..8`, `gText_UnionRoomChatKeyboard_Emoji1..10`, `src/text_input_strings.c:24-64`)

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Données statiques constantes encodées via la macro `_("...")` (convertie par `preproc` selon `charmap.txt`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
