# `species_names.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/species_names.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — étendu massivement depuis les espèces originelles jusqu'à `SPECIES_CUSTOM_END` avec formes, méga-évolutions, formes régionales et espèces personnalisées.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit la table centrale des noms affichables des espèces Pokémon. Il convertit un identifiant `SPECIES_*` en chaîne destinée aux écrans de résumé, Pokédex, menus, combats, échanges, script et autres interfaces.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** La table est incluse via les données centrales du moteur et exposée comme `gSpeciesNames` par `include/data.h:139`. Elle est lue en permanence quand un code veut afficher le nom ou remplir une chaîne depuis un ID d'espèce.
- **Structures & état global :** `gSpeciesNames[][POKEMON_NAME_LENGTH + 1]` contient une chaîne pour chaque index d'espèce, où `POKEMON_NAME_LENGTH` vaut 10 dans `include/constants/global.h:101`. Les noms sont indexés par les constantes désignées de `include/constants/species.h`; `NUM_SPECIES` vaut `SPECIES_EGG` à la ligne 1676.
- **Fonctions clés :** Aucun code fonctionnel n'est présent dans ce fichier : il sert exclusivement de ressource ROM compilée. Les consommateurs utilisent `gSpeciesNames[species]` ou `&gSpeciesNames[...][0]` pour copier ou imprimer la chaîne.
- **Interactions avec le reste du dépôt :** Consommé par `pokemon_summary_screen.c`, `pokedex.c`, `party_menu.c`, `pokemon_storage_system.c`, `scrcmd.c`, `battle_interface.c`, `trade.c`, `battle_main.c`, `naming_screen.c` et de nombreux autres modules. La plage est pilotée par `SPECIES_NONE`, `NUM_SPECIES`/`SPECIES_EGG` et `SPECIES_CUSTOM_END` dans `include/constants/species.h`.

```mermaid
flowchart LR
    A[ID SPECIES_*] --> B[gSpeciesNames[ID]]
    B --> C[Pokédex / résumé]
    B --> D[Combats / interface]
    B --> E[Échanges / scripts]
    B --> F[Stockage / menus]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après vérification automatisée du contexte: les 1667 entrées constantes de `SPECIES_NONE` à `SPECIES_CUSTOM_END` sont présentes une seule fois et couvrent intégralement les indices 0–1666. Les chaînes respectent la largeur prévue de 10 caractères plus le terminateur; les formes non distinctes sont volontairement tronquées ou abrégées pour respecter cette limite.

## 5. Oublis & parties incomplètes
Rien à signaler pour les espèces jusqu'à `SPECIES_CUSTOM_END`. `SPECIES_EGG` est à 1667 et n'est pas une entrée de nom d'espèce normale, ce qui est cohérent avec son rôle spécial dans `NUM_SPECIES`.

## 6. Code bizarre / à revoir
Plusieurs noms de formes sont tronqués, abrégés ou identiques pour des formes de forme différente (par exemple les variantes Mega/Alola/Galar), ce qui est une contrainte historique de `POKEMON_NAME_LENGTH=10` dans `include/constants/global.h:101`. Cela mérite une future validation UX, mais ne constitue pas un défaut de complétude de la table: l'indexation désignée reste exacte.