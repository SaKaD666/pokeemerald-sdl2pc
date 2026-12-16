# `script_pokemon_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/script_pokemon_util.c`, `include/script_pokemon_util.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Inconnu — aucune modification fork spécifique n'est identifiable dans l'historique récent; les changements observés sont surtout issus de la synchronisation amont et de la mise à jour des prototypes.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit aux scripts des opérations Pokémon pratiques: soins de toute la party, création/réception d'un Pokémon ou d'un œuf, création d'un Pokémon sauvage scripté, modification d'une capacité d'un slot, lancement de sélections de party et réduction de la party aux Pokémon choisis.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `scrcmd.c` appelle les fonctions donnant des Pokémon, œufs ou remplaçant une capacité lors de l'exécution d'opcodes script. Les scripts/appels spéciaux utilisent aussi `HealPlayerParty` et `CreateScriptedWildMon`. Les callbacks `CB2_ReturnFromChooseHalfParty`/`CB2_ReturnFromChooseBattleFrontierParty` ramènent le joueur au champ après un choix de party.
- **Structures & état global :** les fonctions lisent/écrivent `gPlayerParty`, `gEnemyParty`, `gPlayerPartyCount`, `gSpecialVar_Result`, `gSelectedOrderFromParty` et `gMain.savedCallback`. Les Pokémon temporaires utilisent des struct `Pokemon` locales ou un tableau local de taille `MAX_FRONTIER_PARTY_SIZE`.
- **Fonctions clés :** `HealPlayerParty` restaure HP, PP et statut. `ScriptGiveMon` crée un mon, lui assigne son objet tenu, le donne au joueur puis met à jour les flags Seen/Caught. `ScriptGiveEgg` crée puis marque un œuf avant de le donner. `CreateScriptedWildMon` réinitialise la party ennemie et crée le mon sauvage. `ScriptSetMonMoveSlot` corrige le slot scripté de capacité. `ReducePlayerPartyToSelectedMons` copie la sélection puis reconstruit la party native.
- **Interactions avec le reste du dépôt :** appelé depuis `scrcmd.c`, `battle_setup.c` et les callbacks de party/menu; dépend de `pokemon.c`, `party_menu.c`, `pokedex.c`, `event_data.c`, `main.c`, `script.c`, `battle.h` et des constantes Frontier/items.

```mermaid
flowchart TD
    A[Opcode script] --> B[ScriptGiveMon ou ScriptGiveEgg]
    B --> C[CreateMon/CreateEgg]
    C --> D[SetMonData held item / egg]
    D --> E[GiveMonToPlayer]
    E --> F[Flags Pokédex Seen/Caught]
    G[Script wild/party] --> H[CreateScriptedWildMon]
    G --> I[Choose/selected party]
    I --> J[CB2 callback]
    J --> K[ReducePlayerPartyToSelectedMons]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte. Dans le build actuel, `Makefile:1` définit `MODERN := 1` et `include/config.h:52` active `UBFIX` pour ce mode; `ScriptSetMonMoveSlot` utilise donc la garde sûre `monIndex >= PARTY_SIZE` à `src/script_pokemon_util.c:151-156`. Le chemin historique sans BUGFIX reste conservé pour compatibilité amont mais n'est pas le chemin du port moderne.

## 5. Oublis & parties incomplètes
- `ScriptGiveMon` reçoit trois paramètres nommés `unused1`, `unused2`, `unused3`, puis ne les utilise pas; ils correspondent vraisemblablement à des arguments historiques de scripts et restent conservés pour compatibilité ABI/bytecode.
- Rien d'autre à signaler: aucun TODO/FIXME actif n'a été trouvé dans le fichier.

## 6. Code bizarre / à revoir
- Faible — paramètres conservés sans utilisation dans `ScriptGiveMon` (`src/script_pokemon_util.c:61-85`) : le prototype expose 6 arguments dont seuls `species`, `level` et `item` ont un effet; aucune constante ni commentaire ne précise leur ancienne signification.
- Faible — branche historique sans BUGFIX de `ScriptSetMonMoveSlot` (`src/script_pokemon_util.c:151-163`) : la comparaison permettait exactement `PARTY_SIZE` dans le chemin legacy, comportement conservé par la structure `#ifdef BUGFIX` même si désactivé dans le build moderne.
