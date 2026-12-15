# `field_specials.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_specials.c`, `include/field_specials.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui (branchement graphique ROM vers tables SDL2 pour les palettes Deoxys, ajustement des palettes de sprites partenaires et initialisation par `Platform_GetRomData()`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier est le registre d'implémentations variées utilisées comme fonctions `special` depuis les scripts de carte. Il relie les scripts aux systèmes de terrain, aux objets de carte, aux centres Pokémon, aux compétitions cyclistes, aux ascenseurs, aux boutiques, aux fans, aux lieux événementiels et à plusieurs sous-systèmes du Battle Frontier. Il contient aussi des tâches locales pour les animations scriptées et les interfaces temporaires.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les fonctions sont principalement appelées via la table de dispatch `data/specials.inc` par `ScrCmd_special`/`scrcmd.c`. Certaines créent des tâches gérées par `task.c`, réutilisent `gSpecialVar_0x8004` à `0x8007`, ou basculent vers des callbacks de menu comme `CB2_ShowDiploma` et `CB2_ViewWallClock`.
- **Structures & état global :** Fichier fortement EWRAM-centric : état du challenge vélo (`gBikeCyclingChallenge`, `gBikeCollisions`, timer cycliste), état des ascenseurs, curseur et fenêtre du multichoice déroulant, fenêtres/tâches du Battle Frontier, et compteurs des scènes. Les données persistantes passent par `gSaveBlock1Ptr`, `gSaveBlock2Ptr`, `gMapHeader`, `gObjectEvents`, `gTasks`, `gMain` et les variables globales des scripts.
- **Fonctions clés :** `Special_ShowDiploma`, `Special_ViewWallClock`, `Special_BeginCyclingRoadChallenge`, `FinishCyclingRoadChallenge`, `MauvilleGymSetDefaultBarriers`, `PetalburgGymPressFloorSwitch`, `UpdateFrontierManiac`, `ShowScrollableMultichoice`, `DoDeoxysRockInteraction`, `BattleTowerReconnectLink`, `Task_LinkRetireStatusWithBattleTowerPartner`, `Script_DoRayquazaScene` et `CloseBattlePikeCurtain` orchestrent les interactions principales.
- **Interactions avec le reste du dépôt :** Dépend fortement de `scrcmd.c`, `overworld.c`, `fieldmap.c`, `field_effect.c`, `event_object_movement.c`, `task.c`, `menu.c`, `script_menu.c`, `battle_tower.c`, `link.c`, `pokemon_storage_system.c` et des fonctions graphiques du port. `rom_graphics.c` initialise les 11 palettes du rocher Deoxys à partir de la ROM.

```mermaid
flowchart LR
    A[data/specials.inc] --> B[scrcmd.c]
    B --> C[field_specials.c]
    C --> D[fieldmap / object events]
    C --> E[task.c / gTasks]
    C --> F[menu / window / sprites]
    G[rom_graphics.c] --> H[FieldSpecials_InitRomGraphics]
    H --> C
```

## 4. Défauts, bugs & risques techniques
- Risque confirmé du port SDL2 : `FieldSpecials_InitRomGraphics()` utilise des offsets absolus dans une ROM Emerald (`0x5B3280`) et `rom_graphics.c:314-325` les fournit sans vérifier que la ROM chargée correspond au layout attendu. Une ROM différente peut produire des pointeurs invalides vers les palettes Deoxys. `src/field_specials.c:3266-3276`, `src/platform/rom_graphics.c:314-325`, symbole `FieldSpecials_InitRomGraphics`.
- Anomalie confirmée dans les données du Battle Frontier : la valeur `{13,112}` pour `FRONTIER_MANIAC_PIKE` est explicitement signalée comme probablement erronée dans le fichier, avec la Pike Queen combattue plus tôt. `src/field_specials.c:2136`, symbole `sFrontierManiacRange` (table locale dans `ShowFrontierManiacMessage`).

## 5. Oublis & parties incomplètes
- `ScrollableMultichoice_RedrawPersistentMenu()` est référencé dans `data/specials.inc` mais commenté « Never called » et son chemin d'utilisation est absent du reste du dépôt; `ScrollableMultichoice_ClosePersistentMenu()` porte la même annotation. `src/field_specials.c:3167-3226`, symboles correspondants.
- Plusieurs fonctions sont explicitement mortes ou résiduelles : `Task_ShakeCamera` ne protège pas la division par `tDelay` si une commande script fournit zéro, `sLilycoveDeptStore_NeverRead` ne sert à aucun comportement observable, et les tableaux persistent menu contiennent des cas annotés « Never run ». `src/field_specials.c:979-989,84,1779-1803,2691-2706`.

## 6. Code bizarre / à revoir
- `sLilycoveDeptStore_NeverRead` porte son nom dans le code et est constamment remis à zéro sans lecture visible; `sFrontierExchangeCorner_NeverRead` est seulement utilisé pour masquer des icônes selon la sélection. `src/field_specials.c:84,2559-2633`.
- Plusieurs arguments scripts sont supposés contenus dans des variables magiques `gSpecialVar_0x8004` à `0x8007` sans validation de plage dans les fonctions appelantes. `src/field_specials.c:1473-1477,1837-1849,2258-2260,2564`.
- `ShouldDistributeEonTicket()` est commenté « Always returns FALSE » et implémente exactement ce comportement dans une fonction encore appelée depuis les scripts Mystery Gift/cable club. `src/field_specials.c:3625-3630`, symbole `ShouldDistributeEonTicket`.
