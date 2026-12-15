# `mauville_old_man.c`

## 1. Carte d'identité
- **Fichiers :** `include/mauville_old_man.h`, `src/mauville_old_man.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui/Non/Inconnu — la plage historique visible ne montre pas de modification substantive du fork sur cette paire dans `git log -n 5`; le code central reste issu de pret, sauf fusions générales Porymap/port.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module implémente les cinq personnages qui peuvent occuper la maison du vieux homme de Mauville: barde, hipster, marchand, conteur et Giddy. Il initialise les données en sauvegarde, sert les scripts Easy Chat, les animations musicales, les menus, les échanges, les statistiques racontées et la sanitation des données reçues en record mix.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetMauvilleOldMan` est appelé depuis `src/new_game.c:196`; son choix dépend des deux octets faibles de l'ID entraîneur. Les scripts du Centre Pokémon déclenchent les specials exposés par `data/specials.inc`. `ResetMauvilleOldManFlag` est appelé après record mix depuis `src/record_mixing.c:640-646`.
- **Structures & état global :** Union `OldMan` dans `gSaveBlock1Ptr->oldMan`, sous-structures bard, storyteller, giddy, hipster et trader. `gBardSong` contient l'état de chant; `sStorytellerPtr`, `sStorytellerWindowId` et `sSelectedStory` sont des états temporaires; `sUnusedPitchTableIndex` est historique/non lu.
- **Fonctions clés :** `SetMauvilleOldMan` choisit/setup le personnage; `SaveBardSongLyrics`, `PrepareSongText`, `Task_BardSong` et `BardSing` gèrent le chant Easy Chat; `HipsterTryTeachWord` et Giddy gèrent les tendances et contes; Storyteller sélectionne les statistiques/histoires; les fonctions Trader sont déléguées à `src/trader.c`. Les fonctions Sanitize adaptent les données Ruby/Émeraude au record mix.
- **Interactions avec le reste du dépôt :** `src/new_game.c`, `src/record_mixing.c`, `src/trader.c`, `src/bard_music.c`, `src/easy_chat.c`, `src/task.c`, scripts de Mauville, `data/specials.inc`, union `OldMan` dans `include/global.h:706-773`.

```mermaid
flowchart TD
    A[Trainer ID] --> B[SetMauvilleOldMan]
    B --> C{ID modulo 10 / 2}
    C --> D[Bard]
    C --> E[Hipster]
    C --> F[Trader]
    C --> G[Storyteller]
    C --> H[Giddy]
    I[Record Mix] --> J[Sanitize reçu]
    J --> K[Reset flags / gfx]
```

## 4. Défauts, bugs & risques techniques
- **Bug confirmé:** `InitGiddyTaleList` contient une boucle avec l'indice incorrect dans `src/mauville_old_man.c:309-316`: `for (var = 0; i < ARRAY_COUNT(wordGroupsAndCount); var++)` utilise `i`, qui est l'indice externe de conte, au lieu de `var` comme indice des groupes. Lorsque `i >= 6`, la boucle ne vérifie aucun groupe; avant cela elle peut parcourir hors de `wordGroupsAndCount` si aucun mot ne rend la soustraction positive, accédant au groupe 6 hors tableau. Cela peut lire une catégorie/compteur hors limites.
- **Bug confirmé:** `StorytellerSetup` initialise dans `src/mauville_old_man.c:1198-1209` avec `trainerNames[0][i] = EOS` au lieu de `trainerNames[i][0] = EOS`. Toutes les lignes de noms du conteur restent potentiellement non initialisées; seules les nouvelles histoires écriront des noms via `StorytellerSetPlayerName`.
- **Risque:** `StorytellerSetRecordedTrainerStat` écrit quatre octets par pointeur `u8*` dans `src/mauville_old_man.c:1280-1287`; la valeur est limitée à 24/32 bits selon le jeu mais aucune vérification de `trainer` n'est faite avant l'indexation. Les appelants passent souvent `sSelectedStory` issu du menu, mais la fonction reste non défensive.

## 5. Oublis & parties incomplètes
- `SetMauvilleOldManLanguage` est définie `UNUSED` dans `src/mauville_old_man.c:793-856`; aucun appel externe n'est identifié.
- `sUnusedPitchTableIndex` est explicitement écrit sans lecture dans `src/mauville_old_man.c:36,506-507,723-728`; cet état ne participe pas au chant, même si `WORD_TO_PITCH_TABLE_INDEX` est utilisé directement pour calculer les sons.
- `SetupGiddy` ne réinitialise pas `randomWords`/`questionList` immédiatement; `InitGiddyTaleList` les initialise lors de la première ligne.

## 6. Code bizarre / à revoir
- `SetMauvilleOldMan` choisit selon `(trainerId % 10) / 2`, ce qui dépend seulement du chiffre des dizaines du modulo 10 dans `src/mauville_old_man.c:114-138`; c'est une distribution déterministe historique des cinq personnages.
- `WORD_TO_PITCH_TABLE_INDEX` est qualifié arbitraire dans `src/mauville_old_man.c:420-427`, avec un usage explicite pour une variable inutilisée.
- `StorytellerSetup` contient le commentaire d'hypothèse « Maybe they meant... » sur la mauvaise initialisation à `src/mauville_old_man.c:1204-1207`; cette hypothèse est maintenant confirmée comme anomalie d'indexation par la structure `trainerNames[NUM][PLAYER_NAME_LENGTH]` dans `include/global.h:725-733`.
