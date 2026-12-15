# `m4a_tables.c`

## 1. Carte d'identité
- **Fichiers :** `src/m4a_tables.c`
- **Module :** `audio`
- **Modifié dans le fork :** Oui. La table des joueurs a été réintroduite avec les pointeurs de joueurs réels, les 30 entrées historiques du jump table ont été neutralisées à `NULL`, et les données embedded de cries ont été retirées au profit des tables ROM lues par agbplay.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier rassemble les tables de compatibilité M4A utilisées par `m4a.c`: correspondance des quatre lecteurs musicaux, table d’événements, tables de pitch/frequencement, échelles CGB, bruit, horloge, template de cry Pokémon et table étendue XCMD.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les objets `const` sont initialisés au chargement. `m4aSoundInit()` consulte `gMPlayTable`, copie `gPokemonCrySongTemplate` et initialise les jump tables via `MPlayJumpTableCopy`/`MPlayExtender`.
- **Structures & état global :** `gMPlayTable[4]` relie BGM, SE1, SE2 et SE3 à leurs lecteurs/pistes. `gMPlayJumpTableTemplate[36]` contient les callbacks historiques neutralisés; `gScaleTable`, `gFreqTable`, `gCgbScaleTable`, `gCgbFreqTable`, `gNoiseTable`, `gClockTable` alimentent les calculs de hauteur; `gPokemonCrySongTemplate` décrit le bytecode du cry.
- **Fonctions clés :** `gMPlayTable` fournit l’indexation des quatre lecteurs; `gMPlayJumpTableTemplate` est copiée dans `gMPlayJumpTable`; `gPcmSamplesPerVBlankTable[12]` fournit les tailles PCM historiques; `gXcmdTable[15]` associe les commandes étendues aux fonctions `ply_x*`.
- **Interactions avec le reste du dépôt :** [m4a.c](./m4a.c.md) utilise directement presque toutes les tables. [m4a_constants.inc](./m4a_constants.inc.md) décrit les offsets des structures. [music_player.c](./music_player.c.md) copie `gMPlayJumpTableTemplate` dans le chemin portable. `src/sound.c` configure les paramètres des cry via `gPokemonCrySongTemplate`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique confirmé après lecture complète. Les tables constantes sont statiques et les tailles principales correspondent aux limites utilisées par `m4a.c`.

## 5. Oublis & parties incomplètes
- Trente entrées du jump table sont volontairement `NULL` (`src/m4a_tables.c:23-58`). Elles représentent des événements MP2K retirés du sequencer fork, contrairement aux entrées 30-35 conservées pour compatibilité.
- Les tables embedded de tones/cries ne sont plus présentes dans ce fichier; le port lit désormais les positions ROM via agbplay (`src/platform/sdl2.c:444`). Ce comportement est une incompletude seulement si une ROM sans layout Emerald est chargée.

## 6. Code bizarre / à revoir
- `gMPlayJumpTableTemplate` contient des `NULL` et des commentaires « différents signatures » (`src/m4a_tables.c:21-58`) pour masquer les fonctions MP2K supprimées. C’est du code résiduel d’adaptation utile à garder tant que `m4a.c` initialise ses propres tables.
- `gPokemonCrySongTemplate` conserve un bytecode M4A entier pour compatibilité (`src/m4a_tables.c:275-301`) alors que le chemin agbplay lit directement les crys ROM; il reste principalement un fallback historique.
