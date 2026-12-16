# `match_call_messages.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/match_call_messages.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Modifié par le fork — principalement nommage explicite des chaînes par trainer/classe et intégration au tableau Match Call existant; aucun changement SDL2 de mécanisme identifié.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les quatre lignes de profil affichées sur la page « Check Page » des entraîneurs Match Call: stratégie, Pokémon utilisés, première ligne d’introduction et deuxième ligne d’introduction.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/pokenav_match_call_list.c:39`. Les chaînes sont regroupées dans `gMatchCallFlavorTexts[REMATCH_TABLE_ENTRIES][CHECK_PAGE_ENTRY_COUNT]`.
- **Structures & état global :** Chaque trainer possède quatre pointeurs nommés `gText_MatchCall<Classe>_<Nom>_{Strategy,Pokemon,Intro1,Intro2}`. Le tableau contient 78 lignes pour les 78 entrées `REMATCH_*` et quatre colonnes définies par `CHECK_PAGE_*`.
- **Fonctions clés :** `MCFLAVOR(name)` associe les quatre chaînes dans l’ordre Strategy/Pokemon/Intro1/Intro2. La page Match Call lit les chaînes via `gMatchCallFlavorTexts` pour construire les lignes du Pokénav.
- **Interactions avec le reste du dépôt :** Dépend de `REMATCH_TABLE_ENTRIES` dans `include/constants/rematches.h` et `CHECK_PAGE_ENTRY_COUNT` dans `include/pokenav.h`; consommé par `pokenav_match_call_list.c`/les données Match Call.

```mermaid
flowchart LR
    A[REMATCH_*] --> B[gMatchCallFlavorTexts]
    C[CHECK_PAGE_*] --> B
    D[match_call_messages.h strings] --> B
    B --> E[Pokenav Match Call Check Page]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié. Vérification: 78 lignes `[REMATCH_*]`, cohérentes avec `REMATCH_TABLE_ENTRIES=78`, et chaque ligne utilise les quatre colonnes attendues.

## 5. Oublis & parties incomplètes
Rien à signaler. Toutes les lignes du tableau rematch sont désignées, avec la seule limite que les entraîneurs non rematch/specialisés peuvent ne pas avoir de page Check Page selon leur type externe.

## 6. Code bizarre / à revoir
Rien à signaler. Les chaînes sont longues mais leurs noms redondants rendent l’association trainer/texte explicite et vérifiable.
