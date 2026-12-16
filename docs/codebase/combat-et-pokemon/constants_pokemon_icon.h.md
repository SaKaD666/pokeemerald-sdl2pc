# `include/constants/pokemon_icon.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/pokemon_icon.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajouté par le commit fork `b592c6eae5015e6b01198212444a3b852bda27d0` afin de centraliser la constante de base des palettes d'icônes Pokémon.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce petit header fournit `POKE_ICON_BASE_PAL_TAG`, utilisée comme première valeur de palette de sprite pour les trois palettes réelles des icônes Pokémon. Il évite que `src/pokemon_icon.c` et `src/pokemon_storage_system.c` dupliquent ou divergent sur cette valeur 56000.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** La macro est incluse lors de la compilation des consommateurs; elle n'a aucun état d'exécution ni allocation.
- **Structures & état global :** Aucun état global dans ce fichier. Elle sert à construire les tags de `struct SpritePalette`.
- **Fonctions clés :** `POKE_ICON_BASE_PAL_TAG` — base 16 bits utilisée pour les tags `56000`, `56001`, `56002` et, au-delà, les entrées historiques réservées.
- **Interactions avec le reste du dépôt :** [src/pokemon_icon.c](../../../src/pokemon_icon.c) construit `gMonIconPaletteTable[]`, charge, libère et applique les palettes à partir de cette base. [src/pokemon_storage_system.c](../../../src/pokemon_storage_system.c) alloue les identifiants locaux `PALTAG_MON_ICON_0..2` à partir de la même base.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler. Aucune fonction ou déclarateur incomplet n'est présent dans ce header.

## 6. Code bizarre / à revoir
- `POKE_ICON_BASE_PAL_TAG` vaut `56000` sans commentaire explicite sur sa plage ou sa relation avec les tags palette du moteur; ce choix est toutefois cohérent avec les usages vérifiés dans `src/pokemon_icon.c:3422-3433` et `src/pokemon_storage_system.c:220-223`. Risque de détachement documentaire, pas défaut confirmé.
