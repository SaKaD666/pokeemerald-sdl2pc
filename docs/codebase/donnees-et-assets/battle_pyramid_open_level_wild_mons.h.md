# `src/data/battle_frontier/battle_pyramid_open_level_wild_mons.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/battle_pyramid_open_level_wild_mons.h`, consommé par `src/battle_pyramid.c`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — donnée Battle Frontier d’origine, avec normalisation historique des constantes et abilities.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les 20 rounds de rencontres sauvages du Battle Pyramid en mode Open Level. Chaque round contient huit entrées avec espèce, niveau relatif, ability et quatre attaques. La table finale pointe vers les 20 tableaux.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/battle_pyramid.c:105`; `GenerateBattlePyramidWildMon()` choisit `sOpenLevelWildMonPointers[round]` lorsque `lvlMode != FRONTIER_LVL_50` ([src/battle_pyramid.c:1341](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:1341)).
- **Structures & état global :** les entrées utilisent `struct PyramidWildMon` (`species`, `lvl`, `abilityNum`, `moves[4]`) ([src/battle_pyramid.c:45](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:45)). Les tableaux sont `static const` et ne possèdent pas d’état propre.
- **Fonctions clés :** aucune fonction locale. `GenerateBattlePyramidWildMon()` applique un niveau courant comme `SetFacilityPtrsGetLevel() - lvlBase - 5 + Random(11)`, puis charge les attaques et l’ability.
- **Interactions avec le reste du dépôt :** dépend de `TOTAL_PYRAMID_ROUNDS == 20`, des espèces/attaques/abilities et du générateur partagé avec le fichier Level 50.
- Vérification quantitative: 20 rounds, 160 entrées, 160 champs de chaque catégorie et 20 pointeurs. Les niveaux stockés vont de 5 à 15; ils sont ensuite ajustés par le niveau courant de la facility.

```mermaid
flowchart LR
    S[Streak et lvlMode Open Level] --> R[Round 0–19]
    R --> P[sOpenLevelWildMonPointers]
    P --> W[Entrée PyramidWildMon]
    W --> L[Niveau courant - niveau relatif ±5]
    W --> M[Espèce / ability / moves]
```

## 4. Défauts, bugs & risques techniques
- Bug confirmé en aval partagé avec le fichier Level 50: le générateur remplace `lvl` par le niveau Pokémon puis réutilise `lvl` comme index `pyramidWinStreaks[lvl]` hors du mode UBFIX ([src/battle_pyramid.c:1400](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:1400)).
- Risque d’index: `id = species - 1` est appliqué sans borne aux tableaux Open Level ([src/battle_pyramid.c:1358](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:1358)); dépend du contrat des rencontres wild déjà signalé dans l’audit Battle Pyramid.

## 5. Oublis & parties incomplètes
- Rien à signaler dans les données elles-mêmes.

## 6. Code bizarre / à revoir
- Les valeurs `lvl` ne sont pas des niveaux finaux: elles servent d’écart relatif par rapport au niveau courant de la facility avant un tirage aléatoire de ±5 ([src/battle_pyramid.c:1362](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:1362)). Ce comportement est valide mais n’est pas expliqué localement dans le fichier de données.
