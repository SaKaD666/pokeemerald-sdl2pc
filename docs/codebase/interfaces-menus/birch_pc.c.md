# `birch_pc.c`

## 1. Carte d'identité
- **Fichiers :** `src/birch_pc.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui (pas de modification SDL2 identifiable; seul le commentaire Pokédex a été normalisé dans l’historique récent)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/birch_pc.c` fournit les deux fonctions spéciales utilisées lorsque le script du PC du Professeur Chen affiche les statistiques ou l’évaluation du Pokédex. Il traduit les compteurs internes Hoenn/National en variables temporaires de script, puis choisit un message d’évaluation à partir du nombre attrapé dans le Pokédex Hoenn.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les fonctions sont enregistrées comme spécialités dans `data/specials.inc:232-233` puis appelées par `data/scripts/prof_birch.inc:55,62,72`. `ScriptGetPokedexInfo()` retourne également l’état d’activation du Pokédex National au bytecode script.
- **Structures & état global :** Le fichier lit `gSpecialVar_0x8004`, écrit `gSpecialVar_0x8005` et `gSpecialVar_0x8006`, puis lit `gSpecialVar_0x8004` à nouveau dans `ShowPokedexRatingMessage()`. Il utilise les constantes `FLAG_GET_SEEN`, `FLAG_GET_CAUGHT`, `SPECIES_JIRACHI`, `SPECIES_DEOXYS` et `HOENN_DEX_COUNT`.
- **Fonctions clés :**
  - `ScriptGetPokedexInfo()` : sélectionne les compteurs vus/attrapés Hoenn ou Nationaux selon `gSpecialVar_0x8004`, puis retourne `IsNationalPokedexEnabled()`.
  - `GetPokedexRatingText()` : classe le nombre Hoenn capturé par paliers de dix; traite les cas particuliers 200, 201 et 202 liés à Jirachi et Deoxys.
  - `ShowPokedexRatingMessage()` : transmet le texte sélectionné à `ShowFieldMessage()` pour affichage dans la boîte de message de champ.
- **Interactions avec le reste du dépôt :**
  - Appelle les compteurs de `src/pokedex.c:4856-4897`.
  - Utilise `GetSetPokedexFlag()` et `SpeciesToNationalPokedexNum()` déclarés dans `include/pokedex.h` et `include/pokemon.h`.
  - Lit les chaînes internationales externes définies dans `include/strings.h:541-561` et `data/text/pokedex_rating.inc`.
  - `data/scripts/prof_birch.inc:62-77` copie les compteurs dans les variables `VAR_0x8008`, `VAR_0x8009` et `VAR_RESULT`, puis affiche séparément l’évaluation Hoenn et Nationale.

```mermaid
flowchart TD
  A[Script prof_birch.inc] -->|specialvar| B[ScriptGetPokedexInfo]
  B --> C{National demandé ?}
  C -->|Non| D[GetHoennPokedexCount]
  C -->|Oui| E[GetNationalPokedexCount]
  D --> F[Variables 8005/8006]
  E --> F
  A -->|ShowRating| G[ShowPokedexRatingMessage]
  G --> H[GetPokedexRatingText]
  H --> I[GetSetPokedexFlag Jirachi/Deoxys]
  I --> J[ShowFieldMessage]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Le branchement utilise le seuil littéral `200` puis `HOENN_DEX_COUNT - 1` et `HOENN_DEX_COUNT` pour gérer les cas Jirachi/Deoxys. Ces valeurs sont explicites pour le décompte historique du Pokédex Hoenn, mais cette logique pourrait devenir fragile si `HOENN_DEX_COUNT` ou les exclusions évoluent; vérifier avec `src/birch_pc.c:66-81` et `include/constants/pokedex.h:1486`.
