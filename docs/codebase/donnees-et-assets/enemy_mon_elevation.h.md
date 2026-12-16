# `enemy_mon_elevation.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/enemy_mon_elevation.h`, `include/data.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le fork conserve les valeurs historiques puis ajoute explicitement 1255 entrées à zéro pour les espèces modernes/formes (de `SPECIES_TURTWIG` à `SPECIES_CUSTOM_END`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit `gEnemyMonElevation[NUM_SPECIES]`, une table de hauteur relative utilisée uniquement pour les sprites ennemis en combat. Les valeurs non nulles indiquent qu’un Pokémon flotte ou vole et doivent être levés au-dessus de la position de base, tandis que zéro signifie qu’aucun décalage d’élévation n’est appliqué.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:320` inclut la table dans la compilation des données; `GetBattlerElevation()` lit la valeur dans `src/battle_anim_mons.c:272-288` puis `GetBattlerSpriteFinal_Y()` soustrait cette hauteur lors du positionnement vertical dans `src/battle_anim_mons.c:292-315`. Les callbacks d’ombre ennemie lisent aussi la table dans `src/battle_gfx_sfx_util.c:1235-1262`.
- **Structures & état global :** `gEnemyMonElevation` est un tableau `const u8` externe déclaré dans `include/data.h:132` et dimensionné par `NUM_SPECIES`, défini à `SPECIES_EGG` (`1667`) dans `include/constants/species.h:1676`. Les espèces absentes du tableau initialisé obtiennent zéro grâce à l’initialisation globale implicite. Les données sont incluses directement dans `src/data.c` plutôt que déclarées dans une structure dédiée.
- **Fonctions clés :** aucune fonction n’est définie dans ce fichier. `GetBattlerElevation` sélectionne une élévation pour le camp adverse, traite spécifiquement Castform avec `sCastformElevations`, fournit une élévation index 0 pour les IDs hors plage, puis lit `gEnemyMonElevation[species]`. `SetBattlerShadowSpriteCallback` masque l’ombre des espèces à élévation nulle et affiche `SpriteCB_EnemyShadow` pour les espèces élevées.
- **Interactions avec le reste du dépôt :** les constantes `SPECIES_*` indexent la table; `src/battle_anim_mons.c` l’utilise pour le Y final du sprite et les ombres; `src/battle_gfx_sfx_util.c` l’utilise pour masquer ou afficher l’ombre selon l’élévation. Les transformations ennemies peuvent faire remplacer l’espèce courante par l’espèce transformée dans `src/battle_gfx_sfx_util.c:1235-1262`.

```mermaid
flowchart LR
  Species[SPECIES_*] --> ElevTable[enemy_mon_elevation.h]
  ElevTable --> Elev[GetBattlerElevation]
  ElevTable --> Shadow[SetBattlerShadowSpriteCallback]
  Elev --> Y[GetBattlerSpriteFinal_Y]
  Shadow --> Sprite[Sprite de bataille]
  Y --> Sprite
```

## 4. Défauts, bugs & risques techniques
- Moyenne — les espèces modernes ajoutées au fork sont toutes initialisées à zéro dans `src/data/pokemon_graphics/enemy_mon_elevation.h:63-1319`. Cela couvre techniquement les formes jusqu’à `SPECIES_CUSTOM_END`, mais aucune élévation spécifique n’est vérifiée pour les espèces flottantes/volantes modernes. Ainsi les sprites ou leurs ombres peuvent être placés comme des Pokémon au sol même si leur rendu devrait être élevé.
- Faible — aucun `_Static_assert` ne vérifie que `NUM_SPECIES` correspond à la dernière plage réellement initialisée ou que toutes les valeurs restent dans la plage attendue. `src/data/pokemon_graphics/enemy_mon_elevation.h:1-1321` dépend donc entièrement de la cohérence manuelle des constantes `SPECIES_*`.

## 5. Oublis & parties incomplètes
- Moyenne — après les espèces historiques non couvertes dans `src/data/pokemon_graphics/enemy_mon_elevation.h:1-60`, 1255 ajouts du fork sont des zéros fallback, sans données d’élévation dédiées. Plusieurs espèces/formes modernes visiblement volantes ou flottantes peuvent rester sans élévation tant que les données ne seront pas renseignées cas par cas.
- Rien à signaler pour des fonctions ou branches mortes locales: ce fichier ne contient aucune fonction.

## 6. Code bizarre / à revoir
- Faible — `src/data/pokemon_graphics/enemy_mon_elevation.h:63-1319` répète explicitement `[SPECIES_...] = 0` sur 1255 espèces. Ces entrées sont numériquement équivalentes aux valeurs implicites du tableau C, ce qui donne une apparence de couverture complète alors qu’elles ne portent aucune information visuelle vérifiée.
