# `tv.c`

## 1. Carte d'identité
- **Fichiers :** `src/tv.c`, `include/tv.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — renaming de `daysLeft` vers `daysBeforeOutbreak` dans les émissions mass outbreak; suppression locale d'une variable temporaire d'`InterviewAfter_Dummy`; aucune refonte majeure hors synchronisation upstream.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit, stocke, mélange, sélectionne et affiche l'ensemble des émissions TV, Pokénews, infos quotidiennes, visites de base secrète, concours, ligue, Frontière et événements record-mix. Il fait le lien entre les événements du jeu et les données sauvegardées visibles sur les écrans TV.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les fonctions `TryPut*` sont appelées depuis combats, scripts, magasins, concours, mélanges et visites; `DoTVShow` lit le slot choisi par `GetRandomActiveShowIdx` et pilote une machine à états. `UpdateTVShowsPerDay` évolue les shows à partir des jours écoulés.
- **Structures & état global :** `gSaveBlock1Ptr->tvShows[]` contient les émissions normales, record-mix, outbreaks et le slot temporaire de fin; `pokeNews[]` contient les PokeNews. Les structes temporaires `sTV_SecretBaseVisitMonsTemp`, `sTV_DecorationsBuffer`, `sTVShowState` et les états randomisés pilotent les conversations.
- **Fonctions clés :** `TryPutSecretBaseSecretsOnAir` collecte les interactions; `SecretBaseVisit_CalculatePartyData` synthétise la party pour les visites; `ReceiveTvShowsData`/`ReceivePokeNewsData` mélangent les données link; `SetMixedTVShows`/`SetMixedPokeNews` distribuent les shows; `DoTVShow` dispatch vers plus de 30 machines d'affichage; `TVShowDone` désactive le show courant.
- **Interactions avec le reste du dépôt :** appelé depuis `battle_setup.c`, `contest.c`, `shop.c`, `secret_base.c`, `record_mixing.c`, `clock.c`, `scrcmd.c`, `lilycove_lady.c` et les scripts TV. Dépend fortement de `pokemon.c`, `easy_chat.c`, `international_string_util.c`, `decoration.c`, `region_map.c`, `rtc.c`, `link.c` et des structs `TVShow` dans `global.h`.

```mermaid
flowchart TD
    A[Événement jeu] --> B[TryPut*OnAir]
    B --> C[Slot TV normal/record-mix]
    C --> D[Sauvegarde gSaveBlock1Ptr]
    E[Record mix] --> F[ReceiveTvShowsData]
    F --> G[SetMixedTVShows]
    G --> H[Compact/activate/deactivate]
    I[TV watched] --> J[GetRandomActiveShowIdx]
    J --> K[DoTVShow]
    K --> L[Machines à états texte]
    L --> M[TVShowDone]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — division/modulo par zéro dans une visite de base secrète** (`src/tv.c:2049-2096`) : `SecretBaseVisit_CalculatePartyData` suppose au moins un Pokémon non-œuf avec au moins une capacité. Sinon `Random() % numMoves` ou `sum / numPokemon`/`Random() % numPokemon` peut diviser/moduler par zéro. Il n'existe aucune garde sur `numMoves == 0` ou `numPokemon == 0`.
- **Faible — boucle de gift-ribbon sans sortie connue** (`src/tv.c:6089-6160`) : `DoTVShowSpotTheCuties` ne change pas `sTVShowState` pour les gift ribbons inconnus dans `SPOTCUTIES_STATE_RIBBON_INTRO`; l'émission peut rester sur le même état et répéter sans transition vers l'outro.

## 5. Oublis & parties incomplètes
- `TVSHOW_DUMMY` conserve des fonctions d'interview et d'affichage explicitement vides (`src/tv.c:1641-1644`, `2965-2968`, `4892-4895`). C'est un slot historique dummied-out, non une incompletude bloquante du flux actif.
- Plusieurs champs `unused1...unused5` restent dans les structures mass outbreak et sont initialisés sans lecture utile dans les shows actifs.

## 6. Code bizarre / à revoir
- Faible — plus de 6800 lignes combinent génération de shows, traduction, record-mix, PokeNews, tableaux de textes et machines d'affichage dans une seule unité.
