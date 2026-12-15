# `mp2k_common.h`

## 1. Carte d'identité
- **Fichier :** `include/mp2k_common.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté par le fork pour le mixeur audio PC `mixer32` / `music_player.c`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header de configuration et de macro utilitaire pour le moteur audio MP2K/m4a porté sur PC (`src/music_player.c`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus uniquement par `src/music_player.c:4` à la compilation.
- **Macros définies :**
  - `FLOOR_DIV_POW2(a, b)` (`include/mp2k_common.h:8-12`) : division entière arrondie vers $-\infty$ par une puissance de 2 `b`, optimisée via `__builtin_ctz(b)` si le décalage à droite signé est arithmétique (`(-1 >> 1) == -1`).
  - `NOT_GBA_BIOS`, `NOT_GBA`, `POKEMON_EXTENSIONS` (`include/mp2k_common.h:14-17`) : flags activant les chemins de code PC/SDL2 et les extensions Pokémon dans `music_player.c`.
  - `// #define ORIGINAL_COARSE_POSITION_CLEARING` (`include/mp2k_common.h:16`) : désactivé dans le fork.
- **Interactions avec le reste du dépôt :** Uniquement utilisé par `src/music_player.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Garde d'inclusion `MP2020_COMMON_H` (`include/mp2k_common.h:1-2`) héritée du projet `mp2020` au lieu de `GUARD_MP2K_COMMON_H`.
