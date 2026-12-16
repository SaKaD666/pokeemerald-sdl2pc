# `slot_machine.c`

## 1. Carte d'identité
- **Fichiers :** `src/slot_machine.c`, `include/slot_machine.h`, `include/constants/slot_machine.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration des clear VRAM/OAM et des ressources BG vers `platform/gfx.h`, `Bg_ResetDynamicResources()`/`Gfx_ResetLayers()` et `SetFrameViewToGbaSize()` autour de l’écran SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente intégralement les machines à sous du Casino Mauville. Il gère les tours des trois rouleaux, les mises 1 à 3 pièces, les biais RNG de machines, les gains, les affichages numériques, les animations ReelTime, les effets Pikachu/Pika Power et la sortie vers le callback principal du script de champ.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `scrcmd.c:1956` appelle `PlaySlotMachine()` depuis `ScrCmd_playslotmachine`; l’écran retourne ensuite via `CB2_ReturnToFieldContinueScriptPlayMapMusic`. `PlaySlotMachine()` alloue l’état, crée une tâche temporaire transportant l’ID machine/callback, puis passe par `CB2_SlotMachineSetup` sur plusieurs états d’initialisation avant `CB2_SlotMachine`.
- **Structures & état global :** `struct SlotMachine` rassemble machineId, mise, pièces, gains, bias, état ReelTime, positions/vitesses des rouleaux, tâches, IDs sprites et fenêtres. Les pointeurs graphiques, buffers tilemap et tables d’images sont conservés dans des globals statiques du fichier. Les données de probabilités sont définies dans `sSpecialDrawOdds`, `sBiasProbabilities_*` et les tables des symboles/reels.
- **Fonctions clés :** `PlaySlotMachine_Internal()` transporte l’ID/callback; `InitSlotMachine()` initialise pièces/biais/positions; `Task_SlotMachine()` pilote la machine à états principale; `Task_Reel`/`DecideStop_*` contrôlent l’arrêt manipulé des rouleaux; `CheckMatch*()` vérifie lignes et diagonales; `Task_Payout()` verse les gains; `Task_SlotMachineReelTime()` gère ReelTime; `SlotTask_FreeDataStructures()` persiste les pièces, libère les ressources et restaure le callback précédent.
- **Interactions avec le reste du dépôt :** l’appel vient de `scrcmd.c:1956` depuis `ScrCmd_playslotmachine`; l’ID provient de `GetSlotMachineId()` dans `field_specials.c:1291-1318`; les pièces passent par [coins.c](./coins.c.md); les graphismes viennent de `graphics/slot_machine/*`; les sons/musiques utilisent les registres sonores et le TV enregistre la partie.

```mermaid
flowchart TD
  A[ScrCmd_playslotmachine] --> B[PlaySlotMachine]
  B --> C[Fade vers écran]
  C --> D[CB2_SlotMachineSetup]
  D --> E[Init BG/VRAM/OAM/palettes/sprites]
  E --> F[Task_SlotMachine]
  F --> G[Saisie mise]
  G --> H[Spin 3 rouleaux]
  H --> I[Calcul biais et arrêts]
  I --> J[CheckMatch / payout]
  J --> K{Quitter ?}
  K -->|Non| F
  K -->|Oui| L[SetCoins + cleanup]
  L --> M[Callback field précédent]
```

## 4. Défauts, bugs & risques techniques
- **Critique — `src/slot_machine.c:1031-1033` — `PlaySlotMachine` :** `sSlotMachine` est alloué avec `AllocZeroed()` puis `PlaySlotMachine_Internal()`/la task accèdent à cet état sans vérifier le retour. Une pénurie heap peut produire un déréférencement NULL durant `InitSlotMachine()`.
- **Critique — `src/slot_machine.c:4105-4106,4144-4145,4177-4178,4202-4204,4238-4240,4252-4254,4273-4274` — créateurs de sprites :** de nombreux `CreateSprite()` retournent `MAX_SPRITES` en cas d’échec, mais leurs IDs sont utilisés directement dans `gSprites`. La détection n’est pas uniforme sur tout le fichier.
- **Moyenne — `src/slot_machine.c:1148-1155,1167-1174` — initialisation SDL2 :** `Bg_ResetDynamicResources(); Gfx_ResetLayers();` est appelé deux fois lors de l’initialisation, une fois dans l’init BG/fenêtres puis une fois dans l’init VRAM. C’est actuellement cohérent avec la migration moderne, mais cette duplication doit être validée pour éviter une restauration implicite d’assets déjà chargés entre les deux étapes.

## 5. Oublis & parties incomplètes
- `src/slot_machine.c:6912-6950` conserve `sSubsprites_DigitalDisplay_Unused1` et sa table comme ressources explicitement inutilisées.
- `src/slot_machine.c:7875-7885` conserve `sUnusedColors`, sans appel actif ni rôle graphique vérifié.
- Aucun chemin de cleanup partiel n’est visible si une allocation ou une création de sprite échoue avant `SLOTTASK_FREE`.

## 6. Code bizarre / à revoir
- **Faible — `src/slot_machine.c:68` — `BIAS_REGULAR` :** la macro utilise `BIAS_LOATAD`, qui n’existe pas; la bonne macro est `BIAS_LOTAD` définie à `src/slot_machine.c:59`. Comme `BIAS_REGULAR` n’a pas d’appelant actif identifié, l’erreur reste actuellement inactive mais dangereuse si elle est réutilisée.
- **Faible — `src/slot_machine.c:1148` — appels complexes sur une ligne :** `Bg_ResetDynamicResources(); Gfx_ResetLayers();` et l’initialisation moderne sont encore mélangés à une convention historique de setup GBA, ce qui rend le chemin SDL2 moins lisible.
- **Faible — `src/slot_machine.c:258-360` — `struct SlotMachine` :** plusieurs champs sont commentés en offsets GBA, dont un doublon d’offset `0x49` pour les tableaux ReelTime, tandis que les macros offsets/commentaires ne sont pas source d’invariant vérifiable sur les architectures PC.
