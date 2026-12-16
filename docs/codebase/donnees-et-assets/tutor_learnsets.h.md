# `tutor_learnsets.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/tutor_learnsets.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — historique prét avec 30 move tutors; aucune extension moderne `SPECIES_*` n'a été trouvée dans ce fichier.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier traduit les 30 slots Move Tutor vers les attaques réelles et fournit un masque de 32 bits par espèce indiquant quelles attaques Tutor elle peut apprendre.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CanLearnTutorMove` dans `src/party_menu.c:2096-2101` indexe `sTutorLearnsets[species]` avec l'identifiant Tutor puis masque le bit. `GetTutorMove` traduit le slot en `MOVE_*` à `src/party_menu.c:2091-2094`.
- **Structures & état global :** `gTutorMoves[30]` mappe `TUTOR_MOVE_*` vers `MOVE_*`; `sTutorLearnsets[]` est un tableau `static const u32` sparse de masques indexés directement par `SPECIES_*`.
- **Fonctions clés :** aucune fonction n'est définie dans le fichier. `TUTOR(move)` transforme un identifiant de move Tutor en bit `(1u << TUTOR_move)`.
- **Interactions avec le reste du dépôt :** dépend de `include/constants/party_menu.h:12-45` et des constantes `MOVE_*`; alimente `src/party_menu.c` et les chemins Move Tutor de `src/field_specials.c:3203-3222`.

```mermaid
flowchart LR
  TutorIDs[include/constants/party_menu.h] --> TutorMoves[gTutorMoves]
  TutorMoves --> PartyMenu[src/party_menu.c]
  Species[SPECIES_*] --> TutorMasks[sTutorLearnsets]
  TutorMasks --> PartyMenu
```

## 4. Défauts, bugs & risques techniques
- Critique — `sTutorLearnsets[]` ne contient que 387 espèces explicites, jusqu'à `SPECIES_CHIMECHO` à `src/data/pokemon/tutor_learnsets.h:5737-5750`. Le tableau est un fichier sparse indexé par numéro d'espèce, donc sa taille est bornée autour de l'ID Chimecho (~386), alors que `NUM_SPECIES=1667` à `include/constants/species.h:1676`. `CanLearnTutorMove` lit `sTutorLearnsets[species]` directement à `src/party_menu.c:2096-2101` sans garde; les espèces modernes provoquent donc une lecture hors-bande potentielle.
- `gTutorMoves` contient les 30 tutor moves attendus; son mapping est dense et cohérent avec `TUTOR_MOVE_COUNT=30`.

## 5. Oublis & parties incomplètes
- Critique — aucune liste Tutor moderne n'est fournie pour Torterra, Sprigatito, Pecharunt ou les espèces postérieures à Chimecho.
- Aucun `TODO`/`FIXME` n'a été trouvé localement.

## 6. Code bizarre / à revoir
- Faible — les masques sont codés avec `TUTOR(MOVE_*)` sur des shifts de 1 bit; une évolution future du nombre de Tutor moves dépassant 32 rendrait le format insuffisant sans migrer vers plusieurs mots ou une union, comme pour les TM/HM.
