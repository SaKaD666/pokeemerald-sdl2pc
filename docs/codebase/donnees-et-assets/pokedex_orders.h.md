# `pokedex_orders.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/pokedex_orders.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le commit `1386f25d2` étend les listes avec les espèces modernes jusqu'à Pecharunt; les trois tableaux sont ensuite propagés jusqu'à 1025 entrées nationales.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les ordres alternatifs du Pokédex: alphabétique, poids du plus léger au plus lourd, et taille du plus petit au plus grand. Les tables sont consommées par `src/pokedex.c` pour construire la liste visible selon le critère choisi.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `gPokedexOrder_Alphabetical` est parcouru dans `src/pokedex.c:2471-2479`; `gPokedexOrder_Weight` est parcouru pour les vues léger/lourd à `src/pokedex.c:2487-2529`; `gPokedexOrder_Height` sert aux vues petit/tall à `src/pokedex.c:2515-2535`.
- **Structures & état global :** trois tableaux `const u16` contiennent des valeurs `NATIONAL_DEX_*`. Alphabétique contient 1050 entrées dont 25 anciens IDs Unown, tandis que poids et taille contiennent chacun 1025 entrées; les valeurs proviennent de `include/constants/pokedex.h`.
- **Fonctions clés :** aucune fonction n'est définie. Les tableaux sont lus avec `i`/`ARRAY_COUNT` ou les bornes `NATIONAL_DEX_COUNT` selon l'ordre sélectionné.
- **Interactions avec le reste du dépôt :** les tableaux alimentent `src/pokedex.c`, qui utilise aussi `NationalToHoennOrder`, les flags Seen/Caught et `gPokedexEntries`. Ils sont indépendants des tables d'espèces mais doivent rester cohérents avec les IDs nationaux.

```mermaid
flowchart LR
  DexIDs[include/constants/pokedex.h] --> Orders[src/data/pokemon/pokedex_orders.h]
  Orders --> Alphabetic[Ordre alphabétique]
  Orders --> Weight[Ordre poids]
  Orders --> Height[Ordre taille]
  Alphabetic --> Pokedex[src/pokedex.c]
  Weight --> Pokedex
  Height --> Pokedex
```

## 4. Défauts, bugs & risques techniques
- Moyenne — les tris poids/taille sont uniquement aussi fiables que `gPokedexEntries[].weight/.height`. Les espèces modernes utilisent toutes la valeur placeholder 10/100 dans `src/data/pokemon/pokedex_entries.h:4646-4654,10355-10363,11664-11672`, donc les ordres poids/taille modernes peuvent être arbitraires ou apparaitre dans l'ordre de la table même si les vraies dimensions sont inconnues.
- Faible — les tableaux possèdent les longueurs attendues (1025 poids/taille, 1050 alphabétique avec anciens Unown), mais aucune `_Static_assert`/garde de taille ne vérifie dynamiquement cette correspondance avec `NATIONAL_DEX_COUNT`.

## 5. Oublis & parties incomplètes
- Rien à signaler dans la présence des 1025 entrées nationales: aucun doublon n'a été trouvé dans les trois tableaux selon la validation locale des identifiants.
- Les anciens IDs Unown sont uniquement présents dans l'ordre alphabétique, cohérent avec son traitement historique distinct; ils ne sont pas censés faire partie des tableaux poids/taille.

## 6. Code bizarre / à revoir
- Faible — la taille du tableau alphabétique inclut 25 entrés `NATIONAL_DEX_OLD_UNOWN_*` en plus des Pokémon, avec un commentaire explicitant que les vrais Pokémon commencent ensuite à `src/data/pokemon/pokedex_orders.h:26`. C'est historique et volontaire, mais fragile si les constantes Unown anciennes sont réaffectées.
