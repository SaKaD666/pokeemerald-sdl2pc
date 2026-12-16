# `tmhm_learnsets.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/tmhm_learnsets.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — les noms des attaques remplacent les anciens indices numériques grâce à `912a80e27`, mais aucune extension des espèces modernes n'a été trouvée.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier encode les listes CT/CS apprenables par chaque espèce. Il utilise un `struct TMHMLearnset` de bits, puis expose l'union `gTMHMLearnsets` pour accéder aux bits sous forme de `u32`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CanMonLearnTMHM` et `CanSpeciesLearnTMHM` lisent `gTMHMLearnsets[species]` dans `src/pokemon.c:7561-7613` lors des menus et validations d'objets/CT.
- **Structures & état global :** `FOREACH_TMHM(TMHM_LEARN)` génère un champ bit `u32` par CT/CS dans `struct TMHMLearnset`; `gTMHMLearnsets[NUM_SPECIES]` stocke chaque liste sous forme de struct ou blocs `u32` via l'union.
- **Fonctions clés :** aucune fonction n'est définie. Les fonctions Pokémon calculent `tm/32` ou utilisent les deux premiers mots selon la taille du struct pour tester le bit correspondant.
- **Interactions avec le reste du dépôt :** dépend de `FOREACH_TMHM`/`FOREACH_TM/HM` dans `include/constants/tms_hms.h:66-100`, des noms de moves et de `NUM_SPECIES`; alimente `src/pokemon.c` et les menus appelants.

```mermaid
flowchart LR
  TMHM[include/constants/tms_hms.h] --> Learnsets[src/data/pokemon/tmhm_learnsets.h]
  Learnsets --> Pokemon[src/pokemon.c]
  Pokemon --> PartyMenu[menus/objets]
```

## 4. Défauts, bugs & risques techniques
- Critique — seules 412 entrées existent explicitement, jusqu'à `SPECIES_CHIMECHO`; `NUM_SPECIES=1667` laisse 1255 espèces modernes à initialisation implicite. `CanSpeciesLearnTMHM` indexera ces espèces sans données réelles et retournera zéro dans les chemins 32-bit vérifiés (`src/pokemon.c:7597-7613`).
- Faible — l'accès TM utilise les index de blocs `tm/32` calculés à partir de la taille du struct. Le fichier dépend de `sizeof(struct TMHMLearnset)` et de l'ordre de `FOREACH_TMHM`; toute extension modifiant un champ doit conserver cette correspondance.

## 5. Oublis & parties incomplètes
- Critique — aucune liste CT/CS dédiée n'est fournie pour Torterra, Sprigatito, Pecharunt ou les espèces postérieures à Chimecho.
- Aucun `TODO`/`FIXME` n'a été trouvé dans le fichier.

## 6. Code bizarre / à revoir
- Faible — l'union mélange deux représentations `struct` nommée et tableau `u32`; elle est efficace mais rend tout décalage futur sensible à la taille des bits et à l'endianness du type natif.
