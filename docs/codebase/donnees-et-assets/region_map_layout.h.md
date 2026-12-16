# `region_map_layout.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/region_map/region_map_layout.h`, aucun fichier `.h` associé séparé
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — l'historique a remplacé les octets hexadécimaux historiques par les constantes `MAPSEC_*` et a ajouté le typedef `mapsec_u8_t`; le fork conserve ainsi la grille Hoenn de pret sans SDL2 spécifique identifiable.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit la grille 15×28 reliant chaque case logique de la carte région Hoenn à un identifiant `MAPSEC_*`. Elle permet au moteur de déterminer quelle zone est sous le curseur ou sous la position du joueur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus dans `src/region_map.c:140` après les données graphiques. `GetMapSecIdAt` (`src/region_map.c:998-1008`) applique d'abord les bornes du curseur, enlève les offsets `MAPCURSOR_X_MIN`/`MAPCURSOR_Y_MIN`, puis lit `[y][x]` dans la grille.
- **Structures & état global :** `sRegionMap_MapSectionLayout[MAP_HEIGHT][MAP_WIDTH]` est statique et constante. `MAP_HEIGHT` et `MAP_WIDTH` valent respectivement 15 et 28 dans `src/region_map.c:44-45`; les 15 lignes contiennent chacune exactement 28 identifiants.
- **Fonctions clés :** `GetMapSecIdAt` fournit l'identifiant utilisé par l'affichage du nom, la destination de vol et les mises à jour du déplacement du curseur. Les constantes sont les valeurs canoniques définies dans `include/constants/region_map_sections.h`.
- **Interactions avec le reste du dépôt :** Aucun autre fichier ne référence directement la grille dans `git grep`; elle est consommée via `GetMapSecIdAt` par la carte régionale et les modules Pokénav/Pokédex qui passent par `region_map.c`. Elle partage les dimensions avec les limites `MAPCURSOR_*` locales.

```mermaid
flowchart LR
    A[Grille MAPSEC 15x28] --> B[GetMapSecIdAt]
    C[Position curseur] --> B
    B --> D[Map section courante]
    D --> E[Nom / vol / affichage]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les bornes centralisées de `GetMapSecIdAt` empêchent les lectures hors tableau; la grille contient exactement 15 lignes de 28 entrées, conforme aux macros `MAP_HEIGHT`/`MAP_WIDTH`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `MAPSEC_NONE` est utilisé pour les grandes zones vides, mais reste une véritable valeur de section retournée: `src/data/region_map/region_map_layout.h:1-17` et `src/region_map.c:998-1008`. Cela peut être normal pour représenter les cases hors territoire, mais le sens doit être distingué d'une absence de données dans les consommateurs.
