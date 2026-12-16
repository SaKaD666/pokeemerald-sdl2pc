# `battle_intro.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_intro.c`, `include/battle_anim.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration SDL2/GFX moderne: copie/miroir explicite de la tilemap d’entrée, écrans `512x256` élargis, offsets 16:9/320x180, nettoyage direct des maps étendues et adaptation des buffers scanline.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Pilote les écrans d’introduction des combats: slide des environnements, entrée link/partner, rideaux fenêtres, scanlines, blend BG/OBJ, rendu des battlers sur les couches BG et remise à zéro des registres à la fin.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé par les handlers `CONTROLLER_INTROSLIDE` des contrôleurs joueur/opposant/link/partner depuis les messages battle; crée une task prioritaire dont le callback dépend du type d’environnement ou de battle.
- **Structures & état global :** `gBattleTypeFlags`, `gBattleEnvironment`, `gBattle_BG1_X/Y`, `gBattle_BG2_X/Y`, `gBattle_WIN0V`, `gScanlineEffect`, `gBattleStruct` link VS sprites, `gMonSpritesGfxPtr`, registres GPU et tilemaps.
- **Fonctions clés :** `Set/GetAnimBgAttribute` modifie les champs BG; `HandleIntroSlide` sélectionne le callback; `BattleIntroSlide1/2/3/Link/Partner` avancent les machines d’état; `BattleIntroSlideEnd` remet les offsets/blends/windows; `DrawBattlerOnBg` copie les GFX Pokémon dans une tilemap BG.
- **Interactions avec le reste du dépôt :** appelée par les contrôleurs battle, dépend de [battle_bg.c](battle_bg.c.md), [battle_anim_utility_funcs.c](battle_anim_utility_funcs.c.md), `gpu_regs.c`, `scanline_effect.c`, `bg.c`, `platform/gfx.h`, `trig.c`, `battle_main.c` et `battle_setup.c`.

```mermaid
flowchart TD
  Controller[Battle controller intro slide] --> Handle[HandleIntroSlide]
  Handle --> Select[Environment/link/partner callback]
  Select --> State[Task state machine]
  State --> GPU[BG, scanline, window, blend]
  State --> Battler[DrawBattlerOnBg]
  GPU --> End[BattleIntroSlideEnd]
  Battler --> End
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_intro.c:107-147,255-369,370-458` : `HandleIntroSlide` indexe `sBattleIntroSlideFuncs[environment]` sans borne, et plusieurs états utilisent `DISPLAY_WIDTH/HEIGHT` dans des buffers scanline sans validation du paramètre reçu. Un environnement externe invalide peut indexer hors du tableau ou produire un accès inattendu.
- Moyenne — `src/battle_intro.c:610-625` : `DrawBattlerOnBg` appelle `GetBattlerAtPosition` puis `gMonSpritesGfxPtr->sprites.ptr[battlerPosition]` et utilise `gBattleMonForms[battler]` sans vérifier battler/position ni pointeurs; une position invalide peut indexer hors des tables Pokémon ou charger un pointeur nul.
- Moyenne — `src/battle_intro.c:198-240,288-352,402-440,459-535,537-609` : les machines d’état écrivent scanline pour `0..DISPLAY_HEIGHT-1`, repositionnent des BG et manipulent des registres avec des offsets SDL2 16:9 dupliqués; aucun garde ne vérifie les plages et les états peuvent prolonger l’exécution avec des compteurs/snapshots incohérents.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_intro.c:629-653` : `DrawBattlerOnBgDMA` reste explicitement `UNUSED`; elle conserve un chemin DMA historique potentiellement incohérent avec les GFX étendues SDL2.
- Faible — `src/battle_intro.c:41-103` : `Set/GetAnimBgAttribute` ignorent silencieusement les `bgId >= 4` et les `attributeId` inconnus; aucune erreur ou fallback n’est exposé.

## 6. Code bizarre / à revoir
- Faible — `src/battle_intro.c:129-143,216-232,311-330,420-440` : plusieurs blocs mirent/mémorisent la tilemap en mémoire avec des appels inline dupliqués (`memcpy/memset`) et des adresses fixes `0x800/0x1000/0x2000`, particulièrement fragile après modifications 16:9.
- Faible — `src/battle_intro.c:167-609` : cinq variantes de slide sont des machines d’état parallèles avec compteurs `data[2..6]` non typés par nom; les contrats sont difficiles à vérifier sans macros/enum locaux.
