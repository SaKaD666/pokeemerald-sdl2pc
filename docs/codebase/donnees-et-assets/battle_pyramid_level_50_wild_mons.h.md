# `src/data/battle_frontier/battle_pyramid_level_50_wild_mons.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/battle_pyramid_level_50_wild_mons.h`, consommé par `src/battle_pyramid.c`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — données Battle Frontier d’origine du dépôt; les commits concernés sont historiques (définition de l’ability random et documentation des données).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit 20 listes de rencontres sauvages pour le Battle Pyramid en mode Level 50. Chaque round contient huit entrées `PyramidWildMon` avec espèce, niveau de base, numéro d’ability et quatre attaques. Une table finale pointe vers les vingt rounds.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/battle_pyramid.c:104`; `GenerateBattlePyramidWildMon()` calcule le round selon la streak, choisit `sLevel50WildMonPointers[round]`, puis construit le Pokémon sauvage ([src/battle_pyramid.c:1341](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:1341)).
- **Structures & état global :** `PyramidWildMon` contient `species`, `lvl`, `abilityNum` et `moves[4]` ([src/battle_pyramid.c:45](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:45)). La table ne crée pas d’état global.
- **Fonctions clés :** aucune fonction dans ce fichier. Les fonctions consommatrices sont `GenerateBattlePyramidWildMon()` pour la création du Pokémon, avec indexation basée sur l’espèce courante et application des attaques/abilities.
- **Interactions avec le reste du dépôt :** dépend de `TOTAL_PYRAMID_ROUNDS` (20), des espèces, abilities, attaques et table d’expérience; fonctionne en parallèle avec le fichier Open Level.
- Vérification quantitative: 20 round declarations, 160 entrées Pokémon, 20 pointeurs de round et niveaux compris entre 35 et 50.

```mermaid
flowchart LR
    S[Streak Battle Pyramid] --> R[Round 0–19]
    R --> P[sLevel50WildMonPointers]
    P --> W[Entrée PyramidWildMon]
    W --> E[Espèce / niveau / ability / moves]
    E --> M[GenerateBattlePyramidWildMon]
```

## 4. Défauts, bugs & risques techniques
- Bug confirmé en aval: `GenerateBattlePyramidWildMon()` utilise `lvl` comme index dans `pyramidWinStreaks[lvl]` après avoir remplacé `lvl` par le niveau Pokémon, alors que cette zone est explicitement documentée comme UB sans `UBFIX` ([src/battle_pyramid.c:1400](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:1400)). Le frontend peut écrire/lire un mauvais mode de streak selon les configurations UBFIX.
- Risque déjà suivi: `id = species - 1` est utilisé comme index des tableaux sans borne avant accès ([src/battle_pyramid.c:1341](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:1341)). C’est un contrat implicite dépendant de l’espèce d’entrée fournie par les rencontres wild; vérifier la borne exacte lors d’un audit séparé du générateur.

## 5. Oublis & parties incomplètes
- Rien à signaler dans les données elles-mêmes.

## 6. Code bizarre / à revoir
- Une particularité historique est codée par `ABILITY_RANDOM == 2` dans `battle_pyramid.c` ([src/battle_pyramid.c:103](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:103)); elle est utilisée massivement dans ces tables, puis résolue selon la personnalité du Pokémon sauvage.
