# `battle_factory_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_factory_screen.c`, `include/battle_factory_screen.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migrations graphiques SDL2/Gfx, adaptation 16:9, suppression de blocs GBA/VRAM fixes et renommages de gestionnaires; la logique d'interface conserve une forte base `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module fournit les deux écrans du Battle Factory/Slateport Tent: sélection des trois locations initiales, confirmation et résumé, puis écran de swap permettant de remplacer un Pokémon du joueur par une option de l'équipe adverse.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `battle_factory.c::SelectInitialRentalMons` appelle `DoBattleFactorySelectScreen`; `battle_factory.c::SwapRentalMons` appelle `DoBattleFactorySwapScreen`. Les callbacks principaux utilisent des machines à états basées sur `Task` et les callbacks VBlank du moteur SDL2/GBA.
- **Structures & état global :** `FactorySelectScreen` contient le curseur, les six locations affichables, les trois Pokémon déjà choisis et l'état du résumé. `FactorySwapScreen` contient les curseurs joueur/adversaire, les IDs des parties, les sprites d'action et l'état du swap. Les buffers EWRAM temporaires contiennent les tuiles, tilemaps et structures Pokémon.
- **Fonctions clés :** `Select_InitMonsData` instancie les locations; `Select_AreSpeciesValid` interdit les doublons d'espèce; `Select_CopyMonsToPlayerParty` copie les choix; `Swap_AlreadyHasSameSpecies` bloque les swaps produisant une espèce déjà présente; `CopySwappedMonData` met à jour les parties et la sauvegarde; les fonctions `Create*SelectableMons` construisent les Pokémon avec IV, EV, moves, objet tenu et personnalité.
- **Interactions avec le reste du dépôt :** reçoit les locations depuis `battle_factory.c`, instancie les Pokémon via `pokemon.c`, ouvre les résumés via `pokemon_summary_screen.c`, utilise les sprites de Pokémon de `trainer_pokemon_sprites.c`, les données `gBattleFrontierMons`/`gSlateportBattleTentMons` et les layouts graphiques Factory.

```mermaid
flowchart TD
  Factory[battle_factory.c] -->|DoBattleFactorySelectScreen| Select[CB2_InitSelectScreen]
  Select --> User[Choix / résumé / confirmation]
  User --> Copy[Select_CopyMonsToPlayerParty]
  Copy --> Factory
  Factory -->|DoBattleFactorySwapScreen| Swap[CB2_InitSwapScreen]
  Swap --> Validate[Swap_AlreadyHasSameSpecies]
  Validate --> CopySwap[CopySwappedMonData]
  CopySwap --> Factory
```

## 4. Défauts, bugs & risques techniques
- **Critique — branche historique hors index de Task**: sans `UBFIX`, `tWinRight` utilise `data[24]` dans `src/battle_factory_screen.c:2144-2148`, alors que `gTasks[].data` dispose uniquement des indices 0–15. Cette branche est active si `MODERN`/`BUGFIX` ne définit pas `UBFIX`; elle constitue une écriture/lecture hors structure.
- **Moyenne — taille de sprite incorrecte**: sans `BUGFIX`, les feuilles `sActionHighlightLeft_Gfx` sont chargées avec `8 * TILE_SIZE_4BPP` dans `src/battle_factory_screen.c:643-647`, commentaire explicite « Incorrect size », au lieu de `sizeof(sActionHighlightLeft_Gfx)`.
- **Moyenne — arguments Deoxys inversés**: sans `BUGFIX`, `Swap_ShowSummaryMonSprite` passe `personality, otId` à `CreateMonPicSprite_HandleDeoxys`, tandis que le prototype attend `(species, otId, personality...)` dans `src/battle_factory_screen.c:4103-4111` et `include/trainer_pokemon_sprites.h:12`. Cela produit OT/personnalité inversés pour le sprite.
- **Moyenne — allocations sans vérification**: `CB2_InitSelectScreen` et `CB2_InitSwapScreen` allouent plusieurs buffers via `Alloc`/`AllocZeroed` sans vérifier leurs pointeurs avant copie/remplissage, notamment `src/battle_factory_screen.c:1157-1164` et `src/battle_factory_screen.c:3295-3302`.
- **Moyenne — taille mon-pic historique**: les buffers BG du mon-pic utilisent `sizeof(gFrontierFactoryMenu_Gfx)` au lieu de `sizeof(sMonPicBg_Gfx)` sans `BUGFIX` dans `src/battle_factory_screen.c:1158-1162` et `src/battle_factory_screen.c:3296-3300`.

## 5. Oublis & parties incomplètes
- Plusieurs champs `unused` sont conservés dans les structures `FactorySelectScreen`/`FactorySwapScreen` dans `src/battle_factory_screen.c:114-151`.
- Le sprite graphique `sPokeball_Gfx` est explicitement marqué unused dans `src/battle_factory_screen.c:266-267`; le système utilise `gPokeballSelection_Gfx` à la place.
- Le champ `tSpriteId` reste accompagné d'un TODO pour clarifier sa sémantique dans `src/battle_factory_screen.c:2144-2154`.

## 6. Code bizarre / à revoir
- Les écrans utilisent deux familles de macros corrigeant les mêmes bugs (`BUGFIX` pour les dimensions/arguments et `UBFIX` pour les index Task), contrairement à un chemin unique de port dans `include/config.h:48-55`.
- Les machines à états dupliquent des transitions identiques entre sélection et swap, avec plusieurs groupes de macros `STATE_*` locales sans énumération commune.
- Les tilemaps 16:9 sont transformés manuellement par des boucles et remappages `40x23` vers des buffers `32x23`, y compris `src/battle_factory_screen.c:1182-1198` et `src/battle_factory_screen.c:3320-3336`.
