# `give_gift_ribbon_to_party.c` / `give_gift_ribbon_to_party.h`

## 1. Carte d'identité
- **Fichiers :** `src/give_gift_ribbon_to_party.c`, `include/give_gift_ribbon_to_party.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (issu de `pret`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Attribue un ruban événementiel (*Gift Ribbon*, ex. Marine, Land, Sky, Country, National, Earth, World) à l'ensemble des Pokémon non-œufs de l'équipe du joueur (`gPlayerParty`), enregistre l'ID dans `gSaveBlock1Ptr->giftRibbons[index]` et active `FLAG_SYS_RIBBON_GET`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé via `GiveGiftRibbonToParty(index, ribbonId)` (`src/give_gift_ribbon_to_party.c:14`) lors de la réception d'un ruban cadeau.
- **Structures & état global :**
  - `sGiftRibbonsMonDataIds[GIFT_RIBBONS_COUNT - 4]` (`src/give_gift_ribbon_to_party.c:7-12`) : 7 identifiants `MON_DATA_*_RIBBON`.
  - `gSaveBlock1Ptr->giftRibbons[index]` (`src/give_gift_ribbon_to_party.c:24`) et `gPlayerParty[i]` (`src/give_gift_ribbon_to_party.c:27`).
- **Interactions avec le reste du dépôt :** Utilise `GetMonData`/`SetMonData` (`pokemon.c`) et `FlagSet` (`event_data.c`).

## 4. Défauts, bugs & risques techniques
- **Lecture hors bornes sur la pile :** `array` a une taille de `GIFT_RIBBONS_COUNT - 4` (`src/give_gift_ribbon_to_party.c:7, 19`), mais la garde à `src/give_gift_ribbon_to_party.c:22` vérifie `index < GIFT_RIBBONS_COUNT`. Si `index` vaut entre `GIFT_RIBBONS_COUNT - 4` et `GIFT_RIBBONS_COUNT - 1`, `array[index]` (`src/give_gift_ribbon_to_party.c:31`) lit hors des bornes du tableau sur la pile.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `memcpy(array, sGiftRibbonsMonDataIds, sizeof(sGiftRibbonsMonDataIds));` (`src/give_gift_ribbon_to_party.c:20`) copie inutilement un tableau `const` sur la pile à chaque appel (artefact d'origine `pret` pour le matching).
