# `ribbon_descriptions.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/ribbon_descriptions.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — aucune différence avec `origin/main` n'a été trouvée pour ce fichier.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les descriptions textuelles sur deux lignes des rubans normaux de Pokémon affichés dans le menu Rubans du Pokénav. Il couvre le Champion, les cinq catégories de concours à quatre rangs, ainsi que les rubans Winning, Victory, Artist et Effort.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus dans `src/pokenav_ribbons_summary.c:144`. `PrintRibbonNameAndDescription` lit l'identifiant ruban courant et affiche les deux pointeurs correspondants.
- **Structures & état global :** Dix-huit fragments sont déclarés comme chaînes globales `gRibbonDescriptionPart1_*`/`gRibbonDescriptionPart2_*`. `gRibbonDescriptionPointers[][2]` associe chaque identifiant normal à une partie 1 et une partie 2.
- **Fonctions clés :** `PrintRibbonNameAndDescription` récupère `ribbonId` avec `GetRibbonId` puis, si `ribbonId < FIRST_GIFT_RIBBON`, parcourt les deux colonnes de `gRibbonDescriptionPointers` dans `src/pokenav_ribbons_summary.c:819-829`. Au-delà, elle délègue aux rubans cadeaux dans `gift_ribbon_descriptions.h`.
- **Interactions avec le reste du dépôt :** Les identifiants normaux sont définis dans `include/constants/pokemon.h:97-131`; `FIRST_GIFT_RIBBON` vaut `MARINE_RIBBON` (25), séparant ces 25 descriptions des rubans cadeau 25–31. Le tableau est consommé exclusivement par `pokenav_ribbons_summary.c` dans le code recherché.

```mermaid
flowchart LR
    A[GetRibbonId] --> B{ID < FIRST_GIFT_RIBBON ?}
    B -->|Oui| C[gRibbonDescriptionPointers[ID][0..1]]
    C --> D[Deux lignes Pokénav]
    B -->|Non| E[gGiftRibbonDescriptionPointers]
    E --> D
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les 25 IDs normaux 0–24 sont tous présents dans le tableau; les IDs 25–31 sont correctement exclus du tableau normal par `FIRST_GIFT_RIBBON` et transmis au traitement séparé des rubans cadeau.

## 5. Oublis & parties incomplètes
Rien à signaler. Aucun cas normal 0–24 n'est absent du tableau; les rubans Marine, Land, Sky, Country, National, Earth et World sont volontairement gérés par le mécanisme séparé des gift ribbons.

## 6. Code bizarre / à revoir
Rien à signaler. La décomposition en deux parties et la réutilisation des fragments de rang sont cohérentes avec l'affichage sur deux lignes du menu Pokénav.