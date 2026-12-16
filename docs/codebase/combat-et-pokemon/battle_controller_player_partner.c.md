# `battle_controller_player_partner.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_player_partner.c`, `include/battle_controllers.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation des plateformes doubles/multi, décalages joueurs SDL2, palettes étendues via handles/tags et matrices OAM migrées vers les helpers modernes.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Implante le contrôleur du partenaire humain/IA dans les combats doubles, tag battle et Frontier. Il reçoit les commandes du moteur, copie/écrit les données du groupe joueur, charge sprites/trainers, envoie ou rappelle les Pokémon, affiche les interfaces, lance animations/cris/BGM et renvoie les choix de move/action au battle engine.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** La table `sPlayerPartnerBufferCommands` traduit les `CONTROLLER_*` reçus dans `gBattleBufferA[gActiveBattler]`; `PlayerPartnerBufferRunCommand` appelle le handler puis `PlayerPartnerBufferExecCompleted` poursuit le cycle. Les fonctions callbacks/Tasks gèrent les phases asynchrones.
- **Structures & état global :** `gActiveBattler`, `gBattleBufferA`, `gBattlerPartyIndexes`, `gPlayerParty`, `gBattleMons`, `gBattlerSpriteIds`, `gBattleSpritesDataPtr`, `gBattleControllerData`, `gBattlerControllerFuncs`, healthboxes, party summary et menus battle.
- **Fonctions clés :** `CopyPlayerPartnerMonData/SetPlayerPartnerMonData` sérialisent les données Pokémon selon `REQUEST_*`; les handlers raw écrivent directement dans la mémoire party; les handlers sprite/load/switch pilotent les Pokémon; `PlayerPartnerHandleChooseMove` appelle l'IA; `PlayerPartnerHandleIntroTrainerBallThrow/Task_StartSendOutAnim` lancent l'entrée multi/double; les autres handlers relient animations, texte, santé, EXP, status et standby.
- **Interactions avec le reste du dépôt :** dépend de [battle_controllers.c](battle_controllers.c.md), [battle_controller_player.c](battle_controller_player.c.md), [battle_controller_opponent.c](battle_controller_opponent.c.md), [battle_interface.c](battle_interface.c.md), [battle_intro.c](battle_intro.c.md), [battle_anim.c](battle_anim.c.md), `battle_ai_*`, `pokeball.c`, `pokemon.c`, `reshow_battle_screen.c` et les buffers de lien.

```mermaid
flowchart TD
  Engine[Battle engine] --> Buffer[gBattleBufferA]
  Buffer --> Dispatch[sPlayerPartnerBufferCommands]
  Dispatch --> Mon[Party/copy/set/raw]
  Dispatch --> Visual[Sprite/trainer/animation/intro]
  Dispatch --> Choice[Choose action/move/item]
  Mon --> Reply[BtlController Emit / transfer]
  Visual --> Reply[Exec completed]
  Choice --> Reply
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/battle_controller_player_partner.c:950-1030` : `PlayerPartnerHandleSetRawMonData` calcule `dst = &gPlayerParty[gBattlerPartyIndexes[gActiveBattler]] + offset` puis copie `count` octets sans borne d'offset/size ni de `gBattlerPartyIndexes[gActiveBattler]`. Un buffer de replay/link malformé peut écraser hors de la structure party ou indexer une entrée invalide.
- Haute — `src/battle_controller_player_partner.c:633-790,966-1100` : les handlers `COPY/SET MON DATA` utilisent `monId`, le masque party et des offsets de champ de `BattlePokemon/MovePPInfo` sans validation centralisée du slot; `monToCheck`/les boucles peuvent viser des slots hors `PARTY_SIZE` après corruption du buffer.
- Haute — `src/battle_controller_player_partner.c:1510-1532` : `PlayerPartnerHandleChooseMove` utilise `chosenMoveId = BattleAI_ChooseMoveOrAction()` puis indexe `moveInfo->moves[chosenMoveId]` et construit target sans confirmer que `chosenMoveId` est dans `MAX_MON_MOVES`; une valeur IA invalide peut indexer hors du tableau.
- Moyenne — `src/battle_controller_player_partner.c:1200-1218,1240-1268,1310-1340,1779-1815` : plusieurs handlers créent des sprites et accèdent ensuite à `gSprites[gBattlerSpriteIds[gActiveBattler]]` sans vérifier `SPRITE_NONE` ni le succès de `CreateSprite`/palette.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_player_partner.c:1527-1530` : les choix sont automatiquement produits par l'IA même pour un partenaire joueur/Frontier; les handlers item/action restent des stubs/complétions immédiates sans UI partenaire local.
- Faible — `src/battle_controller_player_partner.c:1935-1937` : `PlayerPartnerCmdEnd` est une fonction vide, conservée comme terminator historique de la commande dispatch.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controller_player_partner.c:633-790,966-1100` : les données mon sont dupliquées en fonctions de copie/setting exhaustives avec des offsets manuels, sans structure de taille/validation unique comme protocole battle; les layouts 32/64 bits peuvent diverger.
- Faible — `src/battle_controller_player_partner.c:1820-1848` : `Task_StartSendOutAnim` manipule deux battlers avec `gActiveBattler ^= BIT_FLANK` en sauvegardant/restaurant l'actif; la logique multi/double dépend d'un masque implicite peu lisible.
