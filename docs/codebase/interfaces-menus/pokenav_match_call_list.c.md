# `pokenav_match_call_list.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_match_call_list.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — fork/PC port source; peu de modification SDL2 directe, mais il est intégré aux listes PokeNav natives et aux ajouts de typage `mapsec_u8_t/mapsec_u16_t`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit la liste des contacts enregistrés du PokéNav Match Call, mélange les contacts spéciaux aux dresseurs normaux, gère l’entrée/sélection/options/check page/appel, et traduit les entrées en noms, zones, portraits, icônes Pokéball, textes et messages.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PokenavCallback_Init_MatchCall()` est appelé depuis le gestionnaire du menu PokeNav. Une LoopedTask `LoopedTask_BuildMatchCallList()` charge d’abord les contacts spéciaux, puis les dresseurs rematch enregistrés. `CB2_HandleMatchCallInput()` traite ensuite les entrées jusqu’à appel, check page ou sortie.
- **Structures & état global :** `Pokenav_MatchCallMenu` contient curseur/options, compteurs, task/callback, état d’initialisation et tableau `PokenavMatchCallEntry` pour les entrées normales/spéciales. `PokenavMatchCallEntry` distingue les deux familles et transporte `headerId` + zone.
- **Fonctions clés :** `LoopedTask_BuildMatchCallList()` construit la liste; `CB2_HandleMatchCallInput()` route les inputs; `GetMatchCallTrainerPic()` sélectionne portrait trainer/facility; `GetMatchCallMessageText()` appelle message dynamique normal ou spécial; `GetIndexDeltaOfNextCheckPageDown/Up()` navigue entre pages accessibles.
- **Interactions avec le reste du dépôt :** Consomme `MatchCall_*` de `pokenav_match_call_data.c`, `SelectMatchCallMessage()` de `match_call.c`, `gRematchTable/gTrainers`, les flags d’enregistrement, les headers de carte et `PokenavList_*`. Fournit presque toutes les informations à `pokenav_match_call_gfx.c`. Fiches liées: [pokenav_match_call_data.c](pokenav_match_call_data.c.md), [pokenav_match_call_gfx.c](pokenav_match_call_gfx.c.md), [match_call.c](match_call.c.md).

```mermaid
flowchart TD
  A[Pokenav menu] --> B[PokenavCallback_Init_MatchCall]
  B --> C[Build special entries]
  C --> D[Build normal rematch entries]
  D --> E[PokenavList]
  E --> F[Input selection/options]
  F --> G[Message]
  F --> H[Check page]
  F --> I[Exit]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_match_call_list.c:329-348`, symbole `GetMatchCallTrainerPic`: pour un contact spécial sans rematch, `MatchCall_GetOverrideFacilityClass()` peut retourner `-1`, puis `gFacilityClassToPicIndex[-1]` est indexé. Les contacts comme Mr. Stone ou Mom sans override sont donc exposés à une lecture hors tableau.
- Moyenne — `src/pokenav_match_call_list.c:309-313,351-362,366-379,424-429`, symboles getters indexés: `GetMatchCallMapSec`, `GetMatchCallMessageText`, `GetMatchCallFlavorText`, `GetMatchTableMapSectionId` utilisent directement des indices sans vérifier `numRegistered`, plage rematch ou existence de l’entrée.
- Faible — `src/pokenav_match_call_list.c:468-487`, symbole `HasRematchEntry`: fonction actuellement UNUSED peut lire `gSaveBlock1Ptr->trainerRematches[index]` avec l’indice `REMATCH_TABLE_ENTRIES` renvoyé pour certains contacts spéciaux, sans borne locale.

## 5. Oublis & parties incomplètes
- `src/pokenav_match_call_list.c:281-299,468-487`, symboles helpers UNUSED: plusieurs fonctions de comptage/navigation/restauration sont conservées hors chemin actif.
- `src/pokenav_match_call_list.c:496-510`, symbole `ShouldDoNearbyMessage`: seule Wattson reçoit une règle spéciale de proximité; les autres leaders utilisent les données génériques sans mention locale des rematches disponibles.

## 6. Code bizarre / à revoir
- `src/pokenav_match_call_list.c:215-250`, symbole `LoopedTask_BuildMatchCallList`: construction par lots de 30 avec `j = state->headerId`, sans garde sur `numRegistered`, même si la capacité théorique est plafonnée à 99 entrées; l’invariant dépend entièrement des bornes MC_HEADER_COUNT/REMATCH_TABLE_ENTRIES.
- `src/pokenav_match_call_list.c:440-466`, symbole `GetIndexDeltaOfNextCheckPageDown/Up`: navigation par compteurs de delta signés et recherche linéaire, sans accès direct par borne ni cache du prochain élément.
