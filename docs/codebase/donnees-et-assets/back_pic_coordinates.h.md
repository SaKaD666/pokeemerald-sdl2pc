# `back_pic_coordinates.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/back_pic_coordinates.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — la table historique a été reformattée et reste basée sur `MON_COORDS_SIZE`; aucun ajout explicite aux espèces modernes n'a été identifié.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier définit les dimensions visibles et l'offset vertical des sprites dos des Pokémon dans leurs cadres 64×64. Les coordonnées sont utilisées par les animations de combat pour placer les Pokémon dos à l'écran.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les consommateurs lisent `gMonBackPicCoords[species]` dans `src/battle_anim_mons.c:223-235,1892-1907,2128,2172-2218` lors du calcul de l'offset et de la création des sprites dos.
- **Structures & état global :** `struct MonCoords` contient `u8 size` et `u8 y_offset`; `MON_COORDS_SIZE(width,height)` encode largeur/hauteur arrondies en blocs de 8 bits dans `include/data.h:23-31`.
- **Fonctions clés :** aucune fonction n'est définie. `GET_MON_COORDS_WIDTH/HEIGHT` décompose l'encodage compact dans les autres modules consommateurs.
- **Interactions avec le reste du dépôt :** dépend des constantes `SPECIES_*`; alimente les animations Pokémon dos dans `src/battle_anim_mons.c`, et complète les tables frontales/autres ressources graphiques Pokémon.

```mermaid
flowchart LR
  Species[SPECIES_*] --> BackCoords[src/data/pokemon_graphics/back_pic_coordinates.h]
  BackCoords --> BattleAnim[src/battle_anim_mons.c]
  Frames[64x64 back sprites] --> BattleAnim
```

## 4. Défauts, bugs & risques techniques
- Moyenne — 440 entrées explicites existent seulement jusqu'à Chimecho/les formes Unown historiques. Les espèces modernes 412–1666 n'ont pas d'entrée désignée et reçoivent les zéros implicites du tableau, avec `size=0` et `y_offset=0`, tant que l'index reste couvert par l'initialiseur le plus grand (`SPECIES_UNOWN_QMARK`, environ 1694).
- Faible — pour une espèce moderne avec des dimensions réelles non carrées, `size=0` peut produire une largeur/hauteur nulle via `GET_MON_COORDS_WIDTH/HEIGHT`, tandis que `y_offset=0` place le sprite avec une base non calibrée.

## 5. Oublis & parties incomplètes
- Critique — aucune coordonnée explicite n'existe pour Torterra, Sprigatito, Pecharunt ou les autres espèces modernes; elles sont seulement couvertes par des valeurs implicites.
- Les Unown modernes sont hors liste historique mais les IDs finaux `SPECIES_UNOWN_*` après 1667 agrandissent artificiellement la taille maximale du tableau.

## 6. Code bizarre / à revoir
- Faible — le tableau sparse dépend entièrement des initialisateurs désignés C. Aucun `_Static_assert` ne vérifie que `NUM_SPECIES` possède bien une entrée et que les offsets restent dans les bornes 64×64.
