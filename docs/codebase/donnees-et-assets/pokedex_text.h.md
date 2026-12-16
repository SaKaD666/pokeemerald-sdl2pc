# `pokedex_text.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/pokedex_text.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Non identifié — l'historique visible ne montre que la conversion C originale et des corrections typographiques; aucune nouvelle description d'espèce moderne n'a été trouvée.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier contient les chaînes descriptives affichées sur les pages Pokédex. Chaque Pokémon historique dispose d'un tableau `const u8` construit avec `_()`; l'entrée nationale correspondante pointe vers ce symbole depuis `pokedex_entries.h`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le fichier est inclus dans `src/pokedex.c:863`, après quoi `gPokedexEntries[num].description` est passé au renderer de la page description dans `src/pokedex.c:4621`.
- **Structures & état global :** le fichier contient 387 tableaux nommés au total: `gDummyPokedexText` plus 386 descriptions d'espèces. Toutes sont des chaînes encodées par `_()` et terminées implicitement par le littéral C NUL. La dernière définition vérifiée est `gDeoxysPokedexText` à `src/data/pokemon/pokedex_text.h:2317-2321`.
- **Fonctions clés :** aucune fonction n'est définie. Les symboles sont exclusivement lus comme pointeurs `const u8 *` depuis `gPokedexEntries`.
- **Interactions avec le reste du dépôt :** le fournisseur principal est `src/pokedex.c`; les références viennent de `src/data/pokemon/pokedex_entries.h`; les textes utilisent la localisation `_()` définie par l'infrastructure du dépôt.

```mermaid
flowchart LR
  Text[src/data/pokemon/pokedex_text.h] -->|description pointer| Entries[src/data/pokemon/pokedex_entries.h]
  Entries --> Pokedex[src/pokedex.c]
```

## 4. Défauts, bugs & risques techniques
- Critique — seules 386 descriptions réelles sont définies, jusqu'à Deoxys/Chimecho; `NATIONAL_DEX_*` contient 1025 entrées modernes. Le bloc `pokedex_entries.h` contient 640 références à `gDummyPokedexText`, donc les textes modernes restent remplacés par « newly discovered POKéMON » à `src/data/pokemon/pokedex_text.h:1-5`.
- Aucun dépassement de chaîne n'a été confirmé: les littéraux concaténés sont terminés par le C standard et aucune allocation de taille fixe n'est faite localement.

## 5. Oublis & parties incomplètes
- Critique — aucune définition dédiée n'existe pour Torterra, Sprigatito, Pecharunt ou les autres espèces modernes au-delà de la couverture historique; les noms correspondants sont absents de ce fichier.
- Rien à signaler pour les chaînes historiques trouvées: elles sont toutes terminées par les littéraux C normaux et sans `TODO`/`FIXME` local.

## 6. Code bizarre / à revoir
- Faible — `gDummyPokedexText` est un contenu visible complet présenté comme description officielle tant qu'une donnée moderne manque; il n'y a pas de marqueur explicite « no data » distinguant le placeholder dans les métadonnées de la page.
