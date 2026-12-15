# `tools/gen_seasonal_palettes.py`

## 1. Carte d'identité
- **Fichier :** `tools/gen_seasonal_palettes.py`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — ajouté par le fork (`8c50878be`, *Add seasonal palettes for outdoor secondary tilesets*)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Script utilitaire hors-ligne (exécuté manuellement avec `python3 tools/gen_seasonal_palettes.py`, non appelé par le `Makefile`) qui génère les palettes saisonnières (`summer`, `autumn`, `winter`) des tilesets secondaires extérieurs à partir des palettes saisonnières du tileset primaire `general`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Exécution manuelle par un développeur ; les fichiers générés sont ensuite versionnés dans le dépôt.
- **Structures & état global :**
  - `SEASONS` (`["summer", "autumn", "winter"]`) et `FIELDS` (`palettesSummer`, `palettesAutumn`, `palettesWinter`).
  - `OUTDOOR` (`tools/gen_seasonal_palettes.py:32-37`) : liste codée en dur des 16 tilesets secondaires extérieurs ciblés.
  - `FIRST_SECONDARY_PAL = 6` à `LAST_SECONDARY_PAL = 12` : seules les palettes secondaires (indices 6 à 12) sont transformées ; l'index 0 (transparence) est préservé.
- **Fonctions clés :**
  - `load_known_remaps()` (`tools/gen_seasonal_palettes.py:74-84`) : extrait les correspondances couleur printemps → saison depuis `data/tilesets/primary/general/palettes/{01,02,03,05}.pal`.
  - `convert()` (`tools/gen_seasonal_palettes.py:87-112`) : réutilise une correspondance exacte si elle existe, sinon décale les verts (`is_green(color, 0.35, 0.25)`) en HSV vers la couleur de référence la plus proche, avec quantification 5 bits GBA (`int(round(x * 31)) * 255 // 31`).
  - `find_tileset_names()` (`tools/gen_seasonal_palettes.py:115-125`) : extrait le mapping dossier → nom C depuis `src/data/tilesets/graphics.h`.
  - `main()` (`tools/gen_seasonal_palettes.py:128-204`) : régénère les `.pal` saisonniers, écrit `src/data/tilesets/seasonal_graphics.h`, injecte les champs `.palettesSummer`/`.palettesAutumn`/`.palettesWinter` dans `src/data/tilesets/headers.h` et ajoute `#include "data/tilesets/seasonal_graphics.h"` dans `src/tilesets.c`.
- **Interactions avec le reste du dépôt :**
  - Lit `data/tilesets/primary/general/palettes/`, `data/tilesets/secondary/<name>/palettes/`, `src/data/tilesets/graphics.h`.
  - Écrit `data/tilesets/secondary/<name>/palettes/{summer,autumn,winter}/NN.pal`, `src/data/tilesets/seasonal_graphics.h`, `src/data/tilesets/headers.h`, `src/tilesets.c`.

## 4. Défauts, bugs & risques techniques
- `tools/gen_seasonal_palettes.py:100` : `min((k for k in known if season in known[k]), key=dist)` lèverait `ValueError` si `known` ne contenait aucune entrée pour `season` (protégé en pratique tant que les palettes primaires existent).

## 5. Oublis & parties incomplètes
- `tools/gen_seasonal_palettes.py:181-187` : l'injection dans `src/data/tilesets/headers.h` est additive uniquement ; si un tileset n'avait plus de palette modifiée lors d'une ré-exécution, l'ancien champ `.palettes*` ne serait pas retiré.

## 6. Code bizarre / à revoir
- `tools/gen_seasonal_palettes.py:32-37` : la liste `OUTDOOR` est codée en dur.
- `tools/__pycache__/gen_seasonal_palettes.cpython-314.pyc` : le bytecode Python compilé est versionné dans le dépôt.
