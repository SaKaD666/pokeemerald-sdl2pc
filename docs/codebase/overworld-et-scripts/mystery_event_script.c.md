# `mystery_event_script.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_event_script.c`, `include/mystery_event_script.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — les calculs de pointeurs ont remplacé les variantes 32/64 bits historiques par `uintptr_t`, afin de conserver des offsets de script sûrs sur la version native PC.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier interprète les octets reçus pour un Mystery Event. Il vérifie une compatibilité de jeu/version, exécute une table d'opcodes dédiée, applique des cadeaux de baie/ruban, Pokédex, mots rares, Pokémon, entraîneurs ou scripts RAM, puis produit un statut consommé par l'écran et la messagerie du portage.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `mystery_event_menu.c:261` appelle `RunMysteryEventScript` après réception de tous les blocs. `mystery_gift_client.c:264-268` utilise aussi `InitMysteryEventScriptContext` puis `RunMysteryEventScriptContextCommand` pour l'exécution pas à pas d'un flux de cadeau.
- **Structures & état global :** `sMysteryEventScriptContext` est conservé en EWRAM. Les champs réutilisent `ScriptContext.data[0..3]` comme base, offset, statut et validité. Les messages sont placés dans `gStringVar4`; les cadeaux peuvent modifier la partie, les sauvegardes, les badges Pokédex, les baies et les données record mixing.
- **Fonctions clés :** `InitMysteryEventScript` installe la table `gMysteryEventScriptCmdTable`; `RunMysteryEventScript` exécute tout le script; les commandes `MEScrCmd_*` appliquent les effets et changent `mStatus`/`mValid`. `CheckCompatibility` vérifie les masques de région/langue/version; `GetRecordMixingGift` valide et décrémente un cadeau de mélange.
- **Interactions avec le reste du dépôt :** La table d'opcodes est définie dans `data/mystery_event_script_cmd_table.s`. Dépend de `script.c` pour le contexte/lecture bytecode, `mystery_event_msg.c` pour les textes, `pokemon.c`, `pokedex.c`, `berry.c`, `battle_tower.h`, `record_mixing.c`, `easy_chat.c` et `pokemon_storage_system.c` pour les effets.

```mermaid
flowchart LR
  A[Bloc reçu] --> B[RunMysteryEventScript]
  B --> C[Init ScriptContext]
  C --> D[gMysteryEventScriptCmdTable]
  D --> E[MEScrCmd_*]
  E --> F[Modifier sauvegarde/partie]
  E --> G[gStringVar4 + mStatus]
  G --> H[mystery_event_menu]
```

## 4. Défauts, bugs & risques techniques
- **Risque confirmé moyen — cadeau Pokémon sans bornes internes au script :** `MEScrCmd_givepokemon` lit un pointeur/script, une structure `Pokemon` et une structure `Mail` directement dans le tampon reçu avec seulement le recalcul d'adresse dans `src/mystery_event_script.c:314-342`. Aucun contrôle explicite ne borne les pointeurs calculés contre la taille du bloc 0x7D4; un payload malformé peut entraîner une lecture hors tampon ou des données Pokémon invalides.
- **Bug moyen confirmé — ruban rapporté comme réussi malgré rejet :** `MEScrCmd_giveribbon` affecte toujours `MEVENT_STATUS_SUCCESS` dans `src/mystery_event_script.c:265-272`, alors que `GiveGiftRibbonToParty` retourne silencieusement sans rien écrire si `index >= GIFT_RIBBONS_COUNT` ou `ribbonId > MAX_GIFT_RIBBON` dans `src/give_gift_ribbon_to_party.c:14-31`. L'écran peut annoncer un ruban spécial même si aucune donnée n'a été attribuée.

## 5. Oublis & parties incomplètes
- `CheckCompatibility` utilise des masques littéraux et vérifie uniquement les familles FRLG/RS évoquées dans les commentaires de `src/mystery_event_script.c:22-45`; elle ne documente pas localement toutes les combinaisons rejetées ou acceptées.
- Les fonctions contextuelles `InitMysteryEventScriptContext`/`RunMysteryEventScriptContextCommand` existent dans l'API publique mais ne sont consommées que par `mystery_gift_client.c:264-268`.

## 6. Code bizarre / à revoir
- Le `ScriptContext` stocke trois objets de types différents dans ses données via les macros `mScriptBase`, `mOffset`, `mStatus` et `mValid` dans `src/mystery_event_script.c:25-27`; les champs de rechargement sont implicites et fragiles lors d'une extension.
- Les pointeurs encodés dans le script sont recalculés avec `- mOffset + mScriptBase`, parfois en `uintptr_t`, ce qui mélange références relatives et adresses natives dans le même format bytecode: `src/mystery_event_script.c:60-63,190-191,314-358`.
