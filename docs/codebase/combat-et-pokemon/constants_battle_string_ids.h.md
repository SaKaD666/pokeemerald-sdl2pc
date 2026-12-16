# `include/constants/battle_string_ids.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_string_ids.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — l’historique du fichier provient des synchronisations du fork avec plusieurs revues pret, mais aucun changement SDL2 spécifique n’est visible dans ses dernières modifications; les constantes restent un catalogue porté à l’identique.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header est le registre central des identifiants des messages de combat. Il distingue les six premiers IDs, qui sont convertis explicitement par `BufferStringBattle`, des messages indexés dans `gBattleStringsTable`, puis fournit les index locaux des familles de chaînes choisies par `printfromtable` et `MULTISTRING_CHOOSER`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts assembleur battle utilisent `STRINGID_*` dans `printstring`/`printselectionstring`; les fonctions C récupèrent la chaîne correspondante dans `gBattleStringsTable` via un offset à partir de `BATTLESTRINGS_TABLE_START`.
- **Structures & état global :** aucune structure n’est déclarée. `BATTLESTRINGS_COUNT=381` borne les plages `0..380`, `BATTLESTRINGS_TABLE_START=12` détermine l’origine du tableau C, et `gBattleCommunication[MULTISTRING_CHOOSER]` reçoit les petits index `B_MSG_*` des tables multiples.
- **Fonctions clés :** aucune fonction déclarée; les constantes servent surtout à `BattleStringExpandPlaceholders`, `BufferStringBattle`, `TryGetBattleString` et aux scripts battle.
- **Interactions avec le reste du dépôt :** [`src/battle_message.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_message.c:518) contient les 369 entrées du tableau correspondant aux IDs 12–380; [`data/battle_scripts_1.s`](/home/sakad/Botis/pokeemerald-sdl2pc/data/battle_scripts_1.s:303) et `data/battle_scripts_2.s` utilisent les IDs dans les scripts; [`src/battle_script_commands.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_script_commands.c:6463) lit des tables locales de sélection; [`include/battle_message.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/battle_message.h:226) expose `gBattleStringsTable`.

```mermaid
flowchart LR
  A[Script battle ou handler C] --> B[STRINGID_*]
  B --> C{ID < 12 ?}
  C -->|Oui| D[BufferStringBattle explicite]
  C -->|Non| E[ID - BATTLESTRINGS_TABLE_START]
  E --> F[gBattleStringsTable]
  F --> G[Expension des placeholders]
  H[B_MSG_*] --> I[MULTISTRING_CHOOSER]
  I --> J[Table locale g*StringIds]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte: les 375 noms `STRINGID_*` sont uniques, les valeurs 12–380 sont toutes présentes sans trou ni doublon, et les 369 labels de `gBattleStringsTable` couvrent exactement ce même intervalle sans entrée manquante ou supplémentaire.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_string_ids.h:11` — un TODO demande de rendre certains noms moins vagues (`attacker/target vs pkmn`, etc.); il s’agit d’une dette de lisibilité, pas d’une fonction absente.
- Rien d’autre à signaler: les IDs 6–11 sont volontairement absents du catalogue; ils précèdent `BATTLESTRINGS_TABLE_START` et ne sont pas requis dans `gBattleStringsTable` selon le commentaire situé au niveau 382.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_string_ids.h:382-387` — les identifiants réservent deux espaces distincts dans le même domaine numérique: `STRINGID_*` de 0 à 380 et `B_MSG_*` locaux commençant à zéro. Aucun type C n’empêche de confondre un ID de chaîne réel avec un index de sous-table.
- Faible — `include/constants/battle_string_ids.h:12-380` — toute insertion/décalage entre 12 et 380 change directement les offsets du tableau C et doit rester parfaitement synchronisée avec `gBattleStringsTable`; il n’y a pas de garde de génération compile-time contre les divergences.
