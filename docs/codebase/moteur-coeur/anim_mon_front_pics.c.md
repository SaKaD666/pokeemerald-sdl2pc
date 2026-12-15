# `anim_mon_front_pics.c`

## 1. Carte d'identité
- **Fichiers :** `src/anim_mon_front_pics.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (migration de `INCBIN_U32` vers `INCGFX_U32` via `migrate_incgfx.py`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/anim_mon_front_pics.c` déclare les tableaux de données graphiques compressées (`gMonFrontPic_<Espece>[]`) pour les sprites animés de face (`anim_front.png`) de chaque espèce Pokémon (424 lignes).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Données statiques constantes (`const u32 ...[]`), embarquées à la compilation via la macro `INCGFX_U32(..., ".4bpp.lz")` et référencées par les tables de sprites Pokémon (`gMonFrontPicTable`, etc.).
- **Modifications du fork :** Remplacement des `INCBIN` GBA par `INCGFX_U32` pour permettre l'inclusion des assets `.4bpp.lz` dans le build natif PC/SDL2.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
