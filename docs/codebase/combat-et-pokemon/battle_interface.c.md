# `battle_interface.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_interface.c`, `include/battle_interface.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — coordonnées healthbox adaptées au 16:9/320 px, ajout de vitesses HP/EXP instant/fast, déplacements marginaux des doubles, barres d’expérience, plateformes et Party Status Summary avec offsets plateformes; retrait des branches GBA obsolètes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente l’interface sprite des battlers: healthboxes divisées en trois sprites (gauche, droite, barre), affichage niveau/nick/HP/statut, barres HP/EXP animées, Poké Ball de pokédex, Safari, résumés party switch-in/start-battle, callbacks de synchronisation et tâches d’entrée/sortie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** créé par `BattleInitAllSprites` dans `battle_gfx_sfx_util.c`; les contrôleurs de battle appellent `UpdateHealthboxAttribute` après les changements de Pokémon/HP/statut. Les animations de barres sont avancées depuis les controllers/battle scripts via `MoveBattleBar`; les résumés party sont créés par les contrôleurs et pilotés par des tâches/callbacks.
- **Structures & état global :** les healthboxes utilisent `gHealthboxSpriteIds`, `gBattleSpritesDataPtr->battleBars`, `BattleHealthboxInfo`, `MonSpritesGfx->barFontGfx`, `gSprites` et les palettes/spritesheets locales. Chaque healthbox principale relie via `data[5/6/7]` ses trois parties et son battler.
- **Fonctions clés :** `CreateBattlerHealthboxSprites`/`CreateSafariPlayerHealthboxSprites` créent les sprites; `InitBattlerHealthboxCoords` place les rectangles selon battler/double/Safari/Contest; `UpdateHealthboxAttribute` distribue niveau, HP, barre, nick et statut; `UpdateStatusIconInHealthbox` écrit les glyphes/statut/palettes; `MoveBattleBar`/`CalcNewBarValue` pilotent les transitions; `CreatePartyStatusSummarySprites` construit les résumés party; `DestoryHealthboxSprite` détruit les trois sprites associés.
- **Interactions avec le reste du dépôt :** appelée principalement depuis `battle_gfx_sfx_util.c` et tous les contrôleurs battle (`battle_controller_player.c`, opponent, link, recorded, wally, safari). Dépend de `battle.h`, `battle_interface.h`, `battle_message.c`, `sprite.c`, `window.c`, `text.c`, `palette.c`, `pokedex.c`, `safari_zone.c`, `pokemon_summary_screen.c` et des assets `gHealthboxElementsGfxTable`.

```mermaid
flowchart TD
  Init[battle_gfx_sfx_util: BattleInitAllSprites] --> Create[CreateBattlerHealthboxSprites]
  Create --> Main[healthbox principale]
  Create --> Right[healthbox droite]
  Create --> Bar[healthbar sprite]
  Controllers[Contrôleurs battle] --> Update[UpdateHealthboxAttribute]
  Update --> Level[level/nick]
  Update --> HP[HP/status]
  Update --> Bars[SetBattleBarStruct + MoveBattleBar]
  Bars --> Tiles[Copie tiles healthbox]
  Status[CreatePartyStatusSummarySprites] --> Task[tâches/callbacks résumé]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_interface.c:897-950,974-978` : `CreateBattlerHealthboxSprites` et `CreateSafariPlayerHealthboxSprites` appellent plusieurs `CreateSprite`/`CreateSpriteAtEnd` puis derefèrent immédiatement les IDs et liennent les sprites sans vérifier `MAX_SPRITES` ni l’ID sentinelle. Le même risque existe pour le healthbar et les liens gauche/droite/barre.
- Moyenne — `src/battle_interface.c:1477-1494` : `CreatePartyStatusSummarySprites` crée une barre puis jusqu’à six sprites ball; chaque allocation peut échouer sans annuler les précédentes ni vérifier l’ID obtenu, tandis que le tableau `ballIconSpritesIds[PARTY_SIZE]` est rempli sans garde.
- Moyenne — `src/battle_interface.c:2490-2500,2516-2526` : `GetScaledExpFraction` et `GetScaledHPFraction` divisent par `maxValue`/`maxhp` sans garde. Une barre avec un max nul peut produire une division par zéro, notamment en cas de données Pokémon ou EXP incohérentes.
- Moyenne — `src/battle_interface.c:2236-2265` : le mode HP instant copie `hpScale = maxValue`, et le mode EXP instant remplace le pas par `receivedValue` brut. Ces valeurs ne sont ni bornées ni liées à la taille réelle de la barre; un maximum ou delta volontairement grand peut sauter directement au reste alors que l’interface attend une progression discrète.
- Faible — `src/battle_interface.c:2314-2318,2378-2385` : `MoveBattleBarGraphically` écrit six éléments health HP et huit exp, mais les tableaux locaux `array[8]` sont initialisés par les fonctions de calcul sans validation indépendante des bornes. Les offsets 0x24/0x5C sont hérités d’un layout particulier du healthbox.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_interface.c:770-772,1068-1071,2464-2484` : `DummiedOutFunction`, `DummyBattleInterfaceFunc` et les helpers de test healthbar sont conservés avec comportements ou tests explicitement inactifs; aucun appel actif n’a été identifié pour les fonctions dummy.
- Faible — `src/battle_interface.c:329-520,638-662` : subsprites/OAM/image/status summary inutilisés sont déclarés dans le fichier, avec leurs noms `sUnused*` explicites.
- Faible — `include/battle_interface.h:59-60` : `HEALTHBOX_UNUSED_7` et `HEALTHBOX_UNUSED_8` restent des éléments enum sans traitement actif identifié.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_interface.c:870-967` : un healthbox “64x32” est fragmenté manuellement en sprite gauche/droite/barre, avec offsets 32/64, affineParam utilisé comme lien et données numériques `data[5..7]`; le contrat est implicite et partagé avec `battle_gfx_sfx_util.c`.
- Faible — `src/battle_interface.c:1113-1140` : les coordonnées battle utilisent une combinaison de positions GBA, offsets 16:9, shifts joueur/opponent et exceptions Contest; plusieurs valeurs sont dupliquées sans table centralisée.
- Faible — `src/battle_interface.c:2236-2265` : les options de vitesse ajoutées au fork sont injectées directement dans `CalcNewBarValue` via des `u16`, multipliant les pas HP/EXP sans garde sur les modes et sans abstraction commune.
