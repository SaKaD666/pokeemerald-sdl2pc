# `src/data/pokemon/experience_tables.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/experience_tables.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — historique de nettoyage des espaces autour des macros, sans changement observable des courbes ni ajout de nouveaux tiers de croissance.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier définit les six courbes d’expérience officielles et fournit `gExperienceTables` pour convertir niveau ↔ expérience. Il alimente le gain de niveau, l’affichage du résumé, les Pokémon générés pour combat et les outils Battle Frontier.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/pokemon.c:2654`; consulté partout lors de la création ou mise à jour d’un Pokémon via `gSpeciesInfo[species].growthRate`.
- **Structures & état global :** tableaux `u32` 101 valeurs (niveaux 0 à 100) pour six courbes: Medium Fast, Erratic, Fluctuating, Medium Slow, Fast et Slow.
- **Fonctions clés :** macros `EXP_*` calculent les seuils; les consommateurs utilisent `gExperienceTables[growthRate][level]`, notamment `GetMonExpByLevel` et les niveaux ennemis.
- **Interactions avec le reste du dépôt :** dépend de `MAX_LEVEL=100` et des constantes `GROWTH_*` dans `include/constants/pokemon.h`; utilisé par `pokemon.c`, battle controllers, summary screen, daycare, battle tower/pyramid/pike et trainer hill.

```mermaid
flowchart LR
    Species[Species info.growthRate] --> Row[gExperienceTables[row]]
    Row --> Level[Exp requis pour niveau]
    Level --> Pokemon[Calcul niveau/XP]
```

## 4. Défauts, bugs & risques techniques
- Faible — `src/data/pokemon/experience_tables.h:638-843`, symboles `Medium Fast copy 2/3`: deux lignes supplémentaires dupliquent Medium Fast aux indices 6 et 7, alors que les `GROWTH_*` valides sont seulement 0–5 (`include/constants/pokemon.h:217-222`). Elles ne sont utilisées par aucun growth rate connu mais peuvent devenir des index accidentels si les constantes sont étendues sans revue.

## 5. Oublis & parties incomplètes
- Faible — `src/data/pokemon/experience_tables.h:638-843`: les copies Medium Fast portent des commentaires `unused? to-do` et restent compilées sans raison active confirmée.
- Les six courbes principales sont complètes jusqu’au niveau 100, sans trou trouvé dans leurs lignes 20–637.

## 6. Code bizarre / à revoir
- Faible — `src/data/pokemon/experience_tables.h:638-741`, symboles copies Medium Fast: duplication de plus de 200 valeurs par deux tableaux supplémentaires; aucune méthode ne lit actuellement les index 6/7.
