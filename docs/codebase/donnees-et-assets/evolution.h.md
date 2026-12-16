# `src/data/pokemon/evolution.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/evolution.h`, `include/pokemon.h`, `include/constants/pokemon.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Non — table historique conservée, aucune ligne d’espèce moderne (>411) ajoutée dans les cinq derniers commits du chemin.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier contient la matrice `gEvolutionTable[NUM_SPECIES][EVOS_PER_MON]` reliant chaque espèce à ses méthodes d’évolution, paramètres et espèces cibles. Elle alimente les évolutions par niveau, amitié, objet, beauté, trade et branches personnelles comme Wurmple.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/pokemon.c:2654`; `GetEvolutionTargetSpecies()` lit la matrice pour chaque mode normal, trade ou usage d’objet (`src/pokemon.c:6817-6934`).
- **Structures & état global :** `struct Evolution` contient `method`, `param`, `targetSpecies`; `EVOS_PER_MON` vaut 5 (`include/constants/pokemon.h:255`) et les entrées non utilisées sont des zéros implicites.
- **Fonctions clés :** `GetEvolutionTargetSpecies()` gère Everstone, amitié/jour/nuit, niveaux, statistiques, beauté, trade/items et retourne `SPECIES_NONE` si aucune évolution.
- **Interactions avec le reste du dépôt :** consommé par `battle_main.c`, `evolution_scene.c`, `item_use.c`, `trade.c`, `daycare.c` et les chemins d’évolution du menu.

```mermaid
flowchart LR
    Pokemon[Pokémon] --> Resolver[GetEvolutionTargetSpecies]
    Resolver --> Table[gEvolutionTable]
    Table --> Target[Espèce cible]
    Target --> EvolutionScene[EvolutionScene / TradeEvolutionScene]
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/data/pokemon/evolution.h:1-187`, symbole `gEvolutionTable`: seules 172 lignes explicites jusqu’à Metagross sont présentes; le fork définit `NUM_SPECIES` jusqu’à `SPECIES_EGG=1667` (`include/constants/species.h:1676`). Toutes les espèces modernes sans ligne ont une matrice implicitement zéro, donc aucune méthode d’évolution moderne n’est configurée.
- Moyenne — `src/pokemon.c:6847-6898`, `GetEvolutionTargetSpecies`: plusieurs méthodes étendues modernes ne sont pas implémentées dans le switch historique. Les constantes évolution modernes peuvent exister hors de ce fichier, mais elles sont silencieusement ignorées par les cas non présents.

## 5. Oublis & parties incomplètes
- Critique — `src/data/pokemon/evolution.h:1-187`, symbole `gEvolutionTable`: formes/régions modernes, chaînes post-411 et méthodes modernes d’évolution ne sont pas présentes.
- Faible — les entrées non utilisées de chaque ligne sont remplies implicitement par `{0,0,0}`; aucune sentinelle nommée ni `_Static_assert` ne documente l’invariant des 5 slots.

## 6. Code bizarre / à revoir
- Faible — `src/data/pokemon/evolution.h:1-187`, symbole `gEvolutionTable`: la table utilise un tableau 2D dense de 1667×5 mais seulement 172 espèces sont explicitement renseignées; le reste repose sur l’initialisation globale implicite à zéro.
