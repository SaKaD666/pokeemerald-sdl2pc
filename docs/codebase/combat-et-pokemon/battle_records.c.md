# `battle_records.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_records.c`, `include/battle_records.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migrations graphiques SDL2, reset dynamique des BG/resources, buffer tilemap allocé, affichage Trainer Hill adapté à une fenêtre 40x23, fonctions DGBA/VRAM remplacées par les APIs modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère les records battle link: stockage des cinq meilleurs adversaires par nombre total de combats, statistiques globales W/L/D, mises à jour des Trainer Cards, affichage du record link en fenêtre, puis écran records Trainer Hill avec temps/best time.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `UpdatePlayerLinkBattleRecords` est appelé après un combat link depuis `cable_club.c`; `ShowLinkBattleRecords` affiche une fenêtre depuis le menu/link; `ShowTrainerHillRecords` lance un callback à états pour construire l’écran Trainer Hill.
- **Structures & état global :** `LinkBattleRecords` contient cinq `LinkBattleRecord` et cinq langues dans `gSaveBlock1Ptr`; les compteurs sont également des Game Stats. `gTrainerCards` porte les W/L; `sTilemapBuffer` porte le tilemap Trainer Hill; `gRecordsWindowId` porte la fenêtre link.
- **Fonctions clés :** `ClearLinkBattleRecords` remet les records/stats à zéro; `FindLinkBattleRecord` cherche nom+trainerId; `SortLinkBattleRecords` trie par total de battles; `UpdateLinkBattleRecord` incrémente/borne 9999; `UpdatePlayerLinkBattleRecords` met à jour cards/save; `ShowLinkBattleRecords` imprime records; `CB2_ShowTrainerHillRecords` initialise le screen Hill par états.
- **Interactions avec le reste du dépôt :** appelé depuis `cable_club.c`, menus/field pour les records link, `trainer_hill.c` pour `PrintOnTrainerHillRecordsWindow`, et les Game Stats/save. Dépend de `bg.c`, `window.c`, `link.c`, `trainer_card.c`, `game_stat.c`, `trainer_hill.h`, `palette.c`, `malloc.c` et assets trainer hill.

```mermaid
flowchart TD
  Cable[cable_club battle end] --> Update[UpdatePlayerLinkBattleRecords]
  Update --> Cards[Update Trainer Cards]
  Update --> Records[UpdateLinkBattleRecords]
  Records --> Find[FindLinkBattleRecord]
  Records --> Sort[SortLinkBattleRecords]
  Find --> Add[slot 5 / clear]
  Menu[Link menu] --> Show[ShowLinkBattleRecords]
  TrainerHill[Trainer Hill] --> Hill[ShowTrainerHillRecords]
  Hill --> TrainerPrint[PrintOnTrainerHillRecordsWindow]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_records.c:259-269` : `UpdatePlayerLinkBattleRecords(s32 battler)` passe l’index directement à `gTrainerCards[battler]` sans vérifier `0 <= battler < MAX_LINK_PLAYERS` ni la validité du link. Une valeur issue d’un controller malformé peut indexer hors tableau.
- Moyenne — `src/battle_records.c:204-220` : `UpdateLinkBattleRecords` remplace toujours l’entrée 4 par un nouvel adversaire après trie, même si l’adversaire existe déjà hors des cinq premiers? `FindLinkBattleRecord` parcourt seulement cinq, donc toute entrée absente est écrasée à l’entrée basse; le comportement est prévu comme liste top5 mais peut supprimer un record valide faible sans promotion.
- Faible — `src/battle_records.c:495-496` : `CB2_ShowTrainerHillRecords` alloue `BG_SCREEN_SIZE * 2` pour le tilemap; le buffer n’est pas vérifié après `AllocZeroed` avant `SetBgTilemapBuffer`.
- Faible — `src/battle_records.c:390-407` : `ClearVramOamPlttRegs` appelle des macros de reset directes, DMA clear d’OAM/PLTT et registres; ce reset manuel peut supprimer des états initiaux partagés si l’écran est construit/repris sans séquence complète.

## 5. Oublis & parties incomplètes
- Faible — `include/battle_records.h` : seules les APIs link/trainer-hill sont exposées; aucune fonction de sérialisation locale n’est publiée ici, toute la structure vient de `global.h`.
- Rien d’autre à signaler pour les stubs actifs; les records ont des chemins réel link/menu/Trainer Hill.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_records.c:131-153` : tri implémenté avec deux boucles imbriquées et copies complètes `LinkBattleRecord`/language; le système reste correct pour cinq entrées mais coûteux à maintenir dans une boucle par combat.
- Faible — `src/battle_records.c:286-310` : le nom affiché est tronqué à 7 caractères puis converti selon langue; la distance d’affichage reste codée en pixels 80/128/176 sans dépendance au nombre de digits.
