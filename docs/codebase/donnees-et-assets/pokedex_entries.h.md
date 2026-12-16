# `pokedex_entries.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/pokedex_entries.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — l'extension Pokédex nationale jusqu'à Pecharunt est documentée par le commit `1386f25d2`; elle ajoute les 1025 entrées nationales au catalogue.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier construit `gPokedexEntries[]`, le catalogue affiché par l'écran Pokédex: nom de catégorie, taille, poids, texte descriptif, échelles/offsets de sprite pour le monstre et l'entraîneur. Il couvre l'ordre du Pokédex national via les constantes `NATIONAL_DEX_*`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les entrées sont lues dans `src/pokedex.c:4258-4278,4612-4621,4782-4792` pour le cadrage, l'affichage hauteur/poids, la description et les getters de catégorie/taille. `src/international_string_util.c:88` lit aussi le nom de catégorie.
- **Structures & état global :** `gPokedexEntries[]` est un tableau `const struct PokedexEntry`, défini dans `include/pokedex.h` ou son header associé. Chaque entrée contient au moins `.categoryName`, `.height`, `.weight`, `.description`, `.pokemonScale/.pokemonOffset`, `.trainerScale/.trainerOffset`.
- **Fonctions clés :** aucune fonction n'est définie dans le fichier; il est entièrement constitué de données désignées.
- **Interactions avec le reste du dépôt :** les données textuelles référencent les symboles `g*PokedexText` de `src/data/pokemon/pokedex_text.h`; les IDs viennent de `include/constants/pokedex.h`, tandis que l'affichage est piloté par `src/pokedex.c`.

```mermaid
flowchart LR
  DexIDs[include/constants/pokedex.h] --> Entries[src/data/pokemon/pokedex_entries.h]
  PokedexText[src/data/pokemon/pokedex_text.h] --> Entries
  Entries --> PokedexUI[src/pokedex.c]
  Entries --> StringUtil[src/international_string_util.c]
```

## 4. Défauts, bugs & risques techniques
- Critique — la majorité du bloc moderne utilise des placeholders: 640 occurrences de `gDummyPokedexText` sont présentes dans `src/data/pokemon/pokedex_entries.h:1-11675`, alors que les entrées devraient avoir une description dédiée.
- Critique — les espèces modernes ajoutées au Pokédex sont données sans informations réelles. Exemple `NATIONAL_DEX_TURTWIG` à `src/data/pokemon/pokedex_entries.h:4646-4654`, `NATIONAL_DEX_SPRIGATITO` à `src/data/pokemon/pokedex_entries.h:10355-10363` et `NATIONAL_DEX_PECHARUNT` à `src/data/pokemon/pokedex_entries.h:11664-11672` utilisent tous catégorie POKéMON, taille 1.0 m, poids 100.0 kg et description factice.
- Moyenne — 1026 entrées désignées correspondent à `NATIONAL_DEX_COUNT = NATIONAL_DEX_PECHARUNT`, donc la couverture nationale moderne nominale est présente, mais pas nécessairement les informations de jeu vérifiées ou les formes espèce dans `NUM_SPECIES`.

## 5. Oublis & parties incomplètes
- Critique — des données réelles de catégorie, taille, poids et description sont absentes pour une grande partie du bloc moderne/étendu. Les valeurs `10/100/256/0` sont systématiquement conservées comme placeholders.
- Certaines descriptions historiques restent uniquement référencées par des symboles externes; l'absence locale de `gDummyPokedexText` est à vérifier dans `pokedex_text.h` pour distinguer texte réellement absent de simple placeholder déjà partagé.

## 6. Code bizarre / à revoir
- Faible — les données étendues reprennent une entrée uniforme `POKéMON/10/100/256/0/gDummyPokedexText`, ce qui masque visuellement une donnée inconnue comme une donnée valide.
