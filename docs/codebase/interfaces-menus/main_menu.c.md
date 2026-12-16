# `main_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/main_menu.c`, `include/main_menu.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — migration GFX/atlas SDL2 pour les fonds Birch, ajout du viewport wide et helpers `Gfx_*`, redimensionnement des coordonnées de menu, nettoyage des VRAM 192 KB, allocations temporaires des sprites Birch et corrections de couches/fades.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit le menu principal (Continuer/Nouveau jeu/Mystery Gift/Options), vérifie la sauvegarde et la pile batterie, puis lance les actions choisies. Il contient aussi intégralement la séquence d’introduction Birch : choix du sexe, écran de nom, confirmation et transition vers `CB2_NewGame`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitMainMenu`/`CB2_ReinitMainMenu` appelent `InitMainMenu`, qui réinitialise BG, fenêtres, sprites, palettes et crée `Task_MainMenuCheckSaveFile`. Selon `gSaveFileStatus`, une tâche vérifie la sauvegarde puis la batterie, affiche les options disponibles et active `Task_HandleMainMenuInput`. A/B/transitions changent vers Continue, New Game, Options, Mystery Gift ou titre.
- **Structures & état global :** les énumérations définissent quatre variantes de menu et cinq actions; `sCurrItemAndOptionMenuCheck` conserve l’item courant et le flag Options. La task principale utilise `tMenuType/tCurrItem/tItemCount/tScrollArrowTaskId/tIsScrolled`. L’introduction Birch utilise plusieurs IDs sprite stockés dans les champs de task et des buffers statiques pour les graphiqes/trainer pics.
- **Fonctions clés :** `InitMainMenu` initialise les ressources; `Task_MainMenuCheckSaveFile` choisit le menu; `Task_DisplayMainMenu` affiche les fenêtres et flèches; `HandleMainMenuInput` gère navigation/A/B; `Task_HandleMainMenuAPressed` dispatch l’action; `Task_NewGameBirchSpeech_*` pilote l’introduction; `AddBirchSpeechObjects` crée les sprites Birch/Lotad/Brendan/May; `Task_NewGameBirchSpeech_Cleanup` retourne à `CB2_NewGame`.
- **Interactions avec le reste du dépôt :** appelé depuis `title_screen.c`; dépend de `save.c`, `link.c`, `option_menu.c`, `new_game.c`, `naming_screen.c`, `mystery_gift_menu.c`, `mystery_event_menu.c`, `pokedex.c`, `rtc.c`, `pokemon.c`, `pokeball.c`, `trainer_pokemon_sprites.c`, `sprite.c`, `bg.c`, `window.c`, `palette.c`, `platform/gfx.h`.

```mermaid
stateDiagram-v2
    [*] --> InitMainMenu
    InitMainMenu --> CheckSave
    CheckSave --> SaveError: Corrupt/Error
    CheckSave --> CheckBattery
    CheckBattery --> BatteryError
    CheckBattery --> DisplayMenu
    DisplayMenu --> HandleInput
    HandleInput --> Continue: Continue
    HandleInput --> BirchSpeech: New Game
    HandleInput --> Options
    HandleInput --> MysteryGift
    HandleInput --> Title: B
    BirchSpeech --> BoyOrGirl
    BoyOrGirl --> NameScreen
    NameScreen --> ConfirmName
    ConfirmName --> NewGame
```

## 4. Défauts, bugs & risques techniques
- **Sprites Birch créés sans contrôle d’échec.** `AddBirchSpeechObjects` appelle `AddNewGameBirchObject`, `CreateMonPicSprite_Affine` et `CreateTrainerSprite`, puis déréférence immédiatement chaque ID à `src/main_menu.c:2009-2037`. Les IDs peuvent être `MAX_SPRITES` ou invalides après saturation, avant toute vérification.
- **Allocations GFX Birch sans garde uniforme.** `LoadBirchSpeechBg3Layer` alloue `tilesBuf`, crée une tile sheet/tilemap et appelle `Gfx_GetSheetPtr/Gfx_Update*` sans vérifier toutes les handles/retours à `src/main_menu.c:1287-1327`. `GFX_HANDLE_INVALID` ou allocation NULL peut conduire à des opérations sur des ressources non créées.
- **Index du menu calculé sur l’état sans validation globale.** `Task_HandleMainMenuAPressed` transforme `tCurrItem/tMenuType` en enum action puis indexe des cases de menu à `src/main_menu.c:958-1121`. Les valeurs dépendantes de `tItemCount` sont bien testées à l’entrée, mais le callback ne re-vérifie pas `tCurrItem < tItemCount` avant dispatch après une transition/fade.
- **Nom preset indexé directement depuis Random.** `Task_NewGameBirchSpeech_StartNamingScreen` utilise `Random() % NUM_PRESET_NAMES` puis `NewGameBirchSpeech_SetDefaultPlayerName` indexe les listes homme/femme à `src/main_menu.c:1724-1731,2234-2244`. Les deux tableaux sont censés avoir la même taille via `min`, mais Random/namesId ne sont pas bornés dans le setter lui-même.

## 5. Oublis & parties incomplètes
- **Fonctions/modes Mystery Gift/E-Reader conservés.** Le commentaire indique Mystery Events désactivés, mais `HAS_MYSTERY_EVENTS`, `ACTION_MYSTERY_EVENTS` et plusieurs branches restent compilées à `src/main_menu.c:248-260,951-1121`.
- **Champ des données task `data[3]` initialisé à 0xFF.** Dans l’introduction Birch, `data[3]` reçoit une sentinelle sans macro/nom à `src/main_menu.c:1413-1415`; aucun lecteur clair n’a été identifié dans les transitions voisines.

## 6. Code bizarre / à revoir
- **Grande machine à états historique.** Plusieurs dizaines de tâches Birch utilisent des champs `data[]` génériques pour IDs sprites, offsets, timers, fades et index, avec des macros locales dispersées sur plus de 1000 lignes à `src/main_menu.c:629-633,1179-1180,1279-1285,2009-2037`.
- **Double gestion viewport GBA/wide.** Les chemins SDL2 dupliquent `SetFrameViewToGbaSize`, correction d’offset BG1/BG3 et calculs 320×180, tandis que les chemins GBA restent parallèles à `src/main_menu.c:1287-1390,1400-1415`.
- **Indicateurs flèche/scroll dupliqués.** Le menu Mystery Events transporte l’état scroll à la fois dans `tIsScrolled` et `gTasks[tScrollArrowTaskId].tArrowTaskIsScrolled` à `src/main_menu.c:878-884,924-936`; une désynchronisation peut décaler le soulignement/viewport.
