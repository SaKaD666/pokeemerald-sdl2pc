# `heal_location.c`

## 1. Carte d'identité
- **Fichiers :** `src/heal_location.c`, `include/heal_location.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit l'accès aux points de soin / réapparition (`HealLocation` : groupe de carte, numéro de carte, coordonnées `x`, `y`) utilisés après un K.O. (blackout), un vol (Fly) ou une téléportation vers le dernier Centre Pokémon visité.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fonctions utilitaires appelées à la demande par `overworld.c` (`SetWhiteoutRespawnWarpAndHealerNPC`, `SetLastHealLocationWarp`, etc.).
- **Structures & état global :**
  - `struct HealLocation` (`include/heal_location.h:4-10`) : `{ s8 mapGroup; s8 mapNum; u16 x; u16 y; }`.
  - `sHealLocations[]` : tableau généré depuis `data/heal_locations.h` (indexation 1-based côté appelants, `0` = `HEAL_LOCATION_NONE`).
- **Fonctions clés :**
  - `GetHealLocationIndexByMap(mapGroup, mapNum)` (`src/heal_location.c:7-17`) : recherche linéaire dans `sHealLocations`, retourne `i + 1` ou `HEAL_LOCATION_NONE`.
  - `GetHealLocationByMap(mapGroup, mapNum)` (`src/heal_location.c:19-27`) : retourne le pointeur vers `sHealLocations[index - 1]` ou `NULL`.
  - `GetHealLocation(index)` (`src/heal_location.c:29-37`) : retourne `&sHealLocations[index - 1]` après vérification des bornes (`HEAL_LOCATION_NONE` et `> ARRAY_COUNT(sHealLocations)`).
- **Interactions avec le reste du dépôt :** Appelé par `src/overworld.c` (lignes 790, 802, 860).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
