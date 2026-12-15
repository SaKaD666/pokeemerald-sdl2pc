# `landmark.c`

## 1. Carte d'identité
- **Fichiers :** `src/landmark.c`, `include/landmark.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Associe les sections de la carte de Hoenn (`MAPSEC_*`) aux noms de lieux remarquables (landmarks) affichés dans la carte du Pokénav, en filtrant selon les drapeaux de découverte (`FLAG_LANDMARK_*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `GetLandmarkName(mapSection, id, count)` est appelé par la carte régionale (`region_map.c`) pour afficher les lieux débloqués sur la case sélectionnée.
- **Structures & état global :**
  - `struct Landmark` (`src/landmark.c:5-9`) : `{ const u8 *name; u16 flag; }` (`-1` / `0xFFFF` = toujours visible).
  - `struct LandmarkList` (`src/landmark.c:11-16`) : `{ mapsec_u8_t mapSection; u8 id; const struct Landmark *const *landmarks; }`.
  - `sLandmarkLists[]` : table triée par `mapSection` croissant, terminée par `MAPSEC_NONE`.
- **Fonctions clés :**
  - `GetLandmarkName(mapSection, id, count)` (`src/landmark.c:398-422`) : parcourt la liste retournée par `GetLandmarks()` et renvoie le `count`-ième lieu dont `flag == 0xFFFF` ou `FlagGet(flag) == TRUE`.
  - `GetLandmarks(mapSection, id)` (`src/landmark.c:424-446`) : recherche linéaire dans `sLandmarkLists` avec arrêt anticipé si `mapSection` est dépassé.
- **Interactions avec le reste du dépôt :** Dépend de `event_data.c` (`FlagGet`) et `constants/region_map_sections.h`. Utilisé par `region_map.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
