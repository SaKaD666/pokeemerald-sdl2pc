# `wild_encounters.json.txt`

## 1. Carte d'identité
- **Fichiers :** `src/data/wild_encounters.json.txt`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — reprise du template upstream avec une génération intégrée au pipeline JSON; aucune branche PC spécifique n'a été identifiée dans ce fichier.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce template Inja transforme `src/data/wild_encounters.json` en tables C `const` compatibles avec `struct WildPokemon`, `struct WildPokemonInfo` et `struct WildPokemonHeader`. Il fabrique les listes de Pokémon de chaque zone et le tableau global des headers de cartes ou des headers Frontière.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `json_data_rules.mk:4-6` rattache le template et le JSON à la cible générée `src/data/wild_encounters.h`; `jsonproc` est invoqué avec les deux fichiers d'entrée et le header de sortie.
- **Structures & état global :** pour chaque entrée JSON, le template génère jusqu'à quatre tableaux `WildPokemon`, puis leurs `WildPokemonInfo`, puis remplit les pointeurs optionnels du tableau `WildPokemonHeader`.
- **Fonctions clés :** deux boucles parcourent les groupes puis les encounters. Les quatre branches `existsIn(...)` rendent indépendamment les terres, eaux, rochers et poissons. Pour les groupes non liés à une carte, le champ `mapNum` reçoit `loop.index1`; pour les maps, il utilise `MAP_NUM(encounter.map)`.
- **Interactions avec le reste du dépôt :** lit `src/data/wild_encounters.json`; écrit `src/data/wild_encounters.h`; définit les données consommées par `src/wild_encounter.c:305-327,552-695,697-788`. Les pointeurs sont conformes aux structs déclarés dans `include/wild_encounter.h:6-27`.

```mermaid
flowchart LR
    A[JSON encounters] --> B[jsonproc]
    C[Template Inja] --> B
    B --> D[WildPokemon arrays]
    B --> E[WildPokemonInfo entries]
    B --> F[WildPokemonHeader arrays]
    F --> G[wild_encounter.c]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié. Une reproduction hors dépôt avec `tools/jsonproc/jsonproc` a produit exactement le contenu de `src/data/wild_encounters.h` (`cmp = 0`).

## 5. Oublis & parties incomplètes
- Rien à signaler. Le marqueur final `MAP_UNDEFINED` est généré une fois pour chaque groupe, ce qui permet notamment à `GetCurrentMapWildMonHeaderId` de terminer sa recherche sans dépassement de tableau.

## 6. Code bizarre / à revoir
- Faible — le template duplique quatre blocs presque identiques pour terre/eau/rocher/pêche (`src/data/wild_encounters.json.txt:4-42`), ce qui rend une modification structurante répétitive. Cette duplication reflète directement les quatre champs de `WildPokemonHeader` et ne pose pas de bug actuel.
