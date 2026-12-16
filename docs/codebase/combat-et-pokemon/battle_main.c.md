# `battle_main.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_main.c`, `include/battle_main.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout des types modernes jusqu'à Fairy, extension des talents à des IDs `u16`, parasites de vitesse modernes (Choice Scarf, Macho Brace), paralysie à 50 % moderne et plusieurs effets d'objet/terrain ajoutés au fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Le fichier initialise et pilote l'ensemble du système de combat. Il constitue le point d'entrée général des combats sauvages, entraîneurs, liens et Battle Frontier: allocation des ressources, réinitialisation des BG/présentations, création des équipes, initialisation des sprites et contrôleurs, boucle principale de sélection/action, calcul de l'ordre des tours, gestion des scripts de combat, fin du combat et retours vers le monde ou les évolutions.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitBattle` est installé comme callback par les modules de setup combat (battle_setup, battle_tower, recorded_battle, cable_club, union_room_battle). Il alloue les ressources, initialise les BG/sprites puis bascule vers les machines d'introduction et `BattleMainCB2`; `BattleMainCB1` reste la machine principale côté callback1 et `VBlankCB_Battle` synchronise le VBlank.
- **Structures & état global :** le fichier utilise les structures `BattlePokemon gBattleMons[]`, `gBattleStruct`, `gBattleResources`, `gBattleScripting`, `gBattleSpritesDataPtr`, `gMonSpritesGfxPtr`, les buffers `gBattleBufferA/B`, les compteurs de tour, les flags de côté, les timers, protections, weather et structures de liens. Une grande partie vit en `EWRAM_DATA` pour reproduire la mémoire GBA. `gBattleTypeFlags` pilote toutes les variantes.
- **Fonctions clés :** `CB2_InitBattle`/`CB2_InitBattleInternal` configurent les ressources et VBlank; `BattleMainCB2` rend sprites/OAM/textes/palettes et exécute les tâches; `VBlankCB_Battle` traite les registres, DMA et scanlines; `SetUpBattleVarsAndBirchZigzagoon`, `CreateNPCTrainerParty`, `BattleIntro*` construisent les équipes et l'entrée; `GetWhoStrikesFirst` applique vitesse, badges, items, météo, statut et options de move; `TryRunFromBattle`, `BattleTurnPassed`, `RunBattleScriptCommands*` exécutent les scripts et la fin du tour; `FreeResetData_ReturnToOvOrDoEvolutions` libère puis choisit retour/évolution.
- **Interactions avec le reste du dépôt :** dépend fortement de `pokemon.c`, `battle_controller_*`, `battle_script_commands.c`, `battle_setup.c`, `battle_anim.c`, `battle_util.c`, `battle_scripts.h`, `battle_controllers.h`, les registres GPU et la SDL2; `battle_main.h` expose `CB2_InitBattle`, `BattleMainCB2`, `VBlankCB_Battle` et `GetWhoStrikesFirst` aux contrôleurs, scripts et modules de lien.

```mermaid
flowchart TD
    Setup[battle_setup / tower / link] --> Init[CB2_InitBattle]
    Init --> Alloc[resources + sprites]
    Alloc --> Internal[CB2_InitBattleInternal]
    Internal --> VBlank[VBlankCB_Battle]
    Internal --> Intro[BattleIntro*]
    Intro --> Main[BattleMainCB1 / BattleMainCB2]
    Main --> Turn[selection + ordre des tours]
    Turn --> Script[battle_script_commands]
    Script --> End[fin du combat]
    End --> Evo[TryEvolvePokemon] 
    End --> Overworld[ReturnFromBattleToOverworld]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_main.c:1843` : dans `HandleLinkBattleSetup`, le commentaire `UB: overwrites berry data` confirme que `ptr[1] = gRecordedBattleRngSeed` écrit dans le bloc multi sans garantie de layout et risque d'écraser les données de baie. Symbole exact: `ptr` / état `MULTIUSE_STATE` dans `HandleLinkBattleSetup`.
- Faible — `src/battle_main.c:144-150` : `gDisplayedStringBattle[512]` dépend volontairement d'un débordement dans `sFlickerArray[25]` pour accueillir le texte de Juan. Symbole exact: `gDisplayedStringBattle`, `sFlickerArray`. Il s'agit d'une compatibilité historique qui peut devenir du débordement mémoire réel si les layouts ou la chaîne changent.
- Faible — `src/battle_main.c:5187-5194` : `FreeAllWindowBuffers()` a été déplacé avant les libérations pour éviter un use-after-free, mais l'indentation et l'enchaînement restent fragiles. Symbole exact: `FreeResetData_ReturnToOvOrDoEvolutions`; toute modification future des ordres de libération doit préserver cette séquence.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_main.c:2097`, `2738`, `2893`, `3729`, `3844` : plusieurs callbacks/fonctions sont explicitement marqués `UNUSED` (`HBlankCB_Battle`, `SpriteCB_InitFlicker`, `SetIdleSpriteCallback`, `BattleIntroSkipRecordMonsToDex`, `BattleIntroSwitchInPlayerMons`) et ne participent pas aux chemins actifs.
- `src/battle_main.c:153-206,239-240` : plusieurs variables sont explicitement réservées ou jamais lues (`gUnusedFirstBattleVar1`, `gUnusedFirstBattleVar2`, healthbox data); leurs noms restent nécessaires à la compatibilité historique mais leur rôle est absent.

## 6. Code bizarre / à revoir
- Faible — `src/battle_main.c:337-447` : `gTypeEffectiveness` est une liste de triplets type/type/multiplicateur à indexation macros; l'en-tête déclare une taille fixe `390` tandis que le tableau est désormais étendu Fairy. Toute modification du catalogue doit vérifier les ordinals et la taille à `include/battle_main.h:85`.
- Faible — `src/battle_main.c:4619-4712` : `GetWhoStrikesFirst` duplique les calculs battler1/battler2, utilise des opérations successives sans borne intermédiaire sur `u32`, et cumule les modifications modernes du fork. Une factorisation par fonction helper rendrait les règles plus faciles à auditer.
- Faible — `src/battle_main.c:5265-5274` : la branche `BUGFIX` corrige l'annulation du roamer dans `ReturnFromBattleToOverworld`, tandis que l'ancien chemin de test conserve un comportement volontairement buggy documenté.
