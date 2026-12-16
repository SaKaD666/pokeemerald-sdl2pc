# `nature_names.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/nature_names.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — ce fichier ne diffère pas de `origin/main`; son contenu est issu du dépôt pret/pokeemerald.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les noms textuels des 25 natures Pokémon et leur tableau de pointeurs indexé par la constante `NATURE_*`. Il alimente les écrans de résumé, les interfaces de blocs Poké, les affichages Safari et les autres zones qui doivent convertir un identifiant numérique de nature en chaîne.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le fichier est inclus comme données rom à l'emplacement `src/pokemon_summary_screen.c:323`; les chaînes sont donc définies dans cette unité de compilation. Les autres fichiers utilisent `gNatureNamePointers` via la déclaration externe de `include/pokemon_summary_screen.h:9` ou les headers équivalents.
- **Structures & état global :** 25 tableaux statiques `s<Name>NatureName[]` contiennent les chaînes encodées avec `_()`. `gNatureNamePointers[NUM_NATURES]` est un tableau de pointeurs constants vers ces chaînes; `NUM_NATURES` vaut 25 et les constantes `NATURE_HARDY` à `NATURE_QUIRKY` couvrent les indices 0 à 24 dans `include/constants/pokemon.h:48-73`.
- **Fonctions clés :** `gNatureNamePointers[nature]` fournit directement le nom correspondant à une nature déjà calculée. Les consommateurs l'utilisent pour recopier la chaîne dans une mémoire tampon ou comme valeur d’un placeholder dynamique.
- **Interactions avec le reste du dépôt :** `GetNature`/`GetNatureFromPersonality` dans `src/pokemon.c:6807-6814` produisent l'indice 0–24 avec `personality % NUM_NATURES`. Le tableau est consommé notamment par `src/pokemon_summary_screen.c:3589`, `src/use_pokeblock.c:1404` et `src/battle_interface.c:1321`.

```mermaid
flowchart LR
    A[Personality Pokémon] --> B[GetNature / GetNatureFromPersonality]
    C[NATURE_* constants] --> D[gNatureNamePointers]
    B --> E[Index nature 0-24]
    E --> D
    D --> F[Résumé Pokémon]
    D --> G[Pokéblocs]
    D --> H[Interface Safari/Battle]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après vérification du contexte: les 25 indices `NATURE_*` correspondent chacun à une entrée du tableau, `NUM_NATURES` vaut 25 et `GetNature` garantit un indice dans cette plage modulo 25.

## 5. Oublis & parties incomplètes
Rien à signaler. Le tableau couvre intégralement les constantes de nature définies par le dépôt.

## 6. Code bizarre / à revoir
Rien à signaler. L'inclusion de ce fichier de données depuis `pokemon_summary_screen.c` est une convention prét/pokeemerald cohérente avec les autres tables textuelles; son caractère `static` puis son export global via le tableau sont vérifiables et sans doublon observé.