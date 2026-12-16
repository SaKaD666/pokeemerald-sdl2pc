# `hall_of_fame.c`

## 1. Carte d'identité
- **Fichiers :** `src/hall_of_fame.c`, `include/hall_of_fame.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — remplacement d'un ancien buffer VRAM fixe par les allocations SDL2 dynamiques `sHofGfxPtr->tilemap1/tilemap2` et adaptation des resets VGBA/OAM; `SetFrameViewToGbaSize` conserve une sortie GBA pour cet écran. L'enregistrement Hall of Fame reste principalement pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche la cérémonie du Hall of Fame après la victoire, sauvegarde l'équipe des 50 derniers passages, anime les Pokémon et le champion, affiche les confettis et affiche le nom/ID/temps du joueur. Il fournit aussi l'écran PC permettant de parcourir les équipes sauvegardées.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_DoHallOfFameScreen` est installé par `post_battle_event_funcs.c` après la ligue. Il initialise BG, OAM, palettes et graphismes puis crée `Task_Hof_InitMonData`. `CB2_DoHallOfFamePC` est lancé depuis `hof_pc.c`; `Task_HofPC_*` charge les secteurs sauvegardés et affiche les équipes.
- **Structures & état global :** `HallofFameMon` stocke tid, personnalité, espèce, niveau et surnom; `HallofFameTeam` contient jusqu'à six membres. `sHofMonPtr` pointe vers l'équipe courante ou les équipes sauvegardées; `sHofGfxPtr` contient état et deux tilemaps; `sHofDecompBuf[0x2000]` sert aux secteurs sauvegarde HOF. Des champs task suivent Pokémon affiché, compteurs, sprites Pokémon/joueur.
- **Fonctions clés :**
  - `CB2_DoHallOfFameScreen` / `DontSaveData` : initialise la scène et choisit sauvegarde ou affichage seul.
  - `Task_Hof_InitMonData` / `Task_Hof_InitTeamSaveData` : copie le party et insère l'équipe dans les 50 slots avec rotation FIFO.
  - `Task_Hof_DisplayMon` / `Task_Hof_TryDisplayAnotherMon` : crée et anime les sprites Pokémon un par un.
  - `Task_Hof_DisplayPlayer` / `Task_Hof_ExitOnKeyPressed` : affiche le champion, les informations joueur et attend A.
  - `Task_HofPC_CopySaveData`, `Task_HofPC_DrawSpritesPrintText`, `Task_HofPC_HandleInput` : charge, parcourt et libère les équipes dans le PC.
  - `CreateHofConfettiSprite` / `SpriteCB_HofConfetti` : effets confettis.
- **Interactions avec le reste du dépôt :** appelé par `post_battle_event_funcs.c` et `src/hof_pc.c`; dépend de Pokémon/sprites, sauvegarde, BGs/windows/palettes, crédits, confetti util, text/window, trainer pic et les ressources graphiques Hall of Fame.

```mermaid
flowchart LR
    A[Post-battle / Hall of Fame PC] --> B[Init Hall of Fame graphics]
    B --> C[Copy party or load save teams]
    C --> D[Animate Pokémon sprites]
    D --> E[Welcome/confetti/player info]
    E --> F[Fade out and credits or PC return]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `src/hall_of_fame.c:379,428,438,823,869` — allocations Hall of Fame —** `sHofGfxPtr` et `sHofMonPtr` sont alloués sans vérifier le pointeur avant d'écrire leur état, tilemaps ou listes; un échec heap peut déréférencer `NULL` dans l'initialisation ou les tâches suivantes.
- **Moyenne — `src/hall_of_fame.c:601-609,716-717,950-951,1399-1403` — IDs sprites —** les Pokémon, le joueur, les sprites PC et les confettis déréférencent directement les valeurs retournées sans vérifier `SPRITE_NONE`/`MAX_SPRITES`; une saturation du pool peut provoquer une écriture hors table.
- **Faible — `src/hall_of_fame.c:1239-1240` — format de l'heure —** `text[8] = CHAR_SPACE` est écrit hors des indices utilisés pour construire puis terminer la chaîne; l'intention semble aligner les zéros initiaux, mais la valeur active est `text[0]/text[1]` et `text[8]` n'est pas dans le sous-tableau utilisé avant `EOS` à `text[6]`.

## 5. Oublis & parties incomplètes
- `src/hall_of_fame.c:349-352` conserve `sHallOfFame_SlotOrder` explicitement commenté UNUSED; il n'est référencé dans aucun parcours actif.
- `src/hall_of_fame.c:153-153` conserve `sUnusedTextColors`, déclaré puis jamais référencé dans les fonctions observées.
- Plusieurs paramètres `unused1/unused2`, `unusedPossiblyWindowId` sont conservés dans les fonctions d'impression, sans rôle actif.

## 6. Code bizarre / à revoir
- **Faible — `src/hall_of_fame.c:1239-1240` — correction d'affichage hors borne logique —** le format heures écrit dans `text[8]` au lieu d'ajuster clairement `text[0]/text[1]`; c'est sans effet sur la sortie finale mais rend l'alignement difficile à auditer.
- **Faible — `src/hall_of_fame.c:488-518` — rotation des 50 équipes —** la sauvegarde utilise un `HALL_OF_FAME_MAX_TEAMS` dur, décale toute la liste par copie de structs puis écrit à `lastSavedTeam`; le contrôle est fonctionnel mais dépend strictement de la contiguïté des secteurs et d'un buffer 0x2000.
- **Faible — `src/hall_of_fame.c:601-604,716,950,1399` — créations sans garde —** les quatre chemins sprites mélangent helpers Pokémon/trainer et `CreateSprite`, sans stratégie commune d'échec ou de cleanup.
