# `src/data/pokemon/cry_ids.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/cry_ids.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Non — tableau historique Hoenn conservé sans remappage des espèces modernes ajoutées au fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient la table `gSpeciesIdToCryId[]`, qui convertit les espèces Hoenn (Treecko à Chimecho) vers les identifiants numériques des cries audio historiques. Elle permet au système sonore de retrouver un cry appartenant à l’AGB ROM sans générer un mapping pour les espèces antérieures déjà accessibles via leur propre ID.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/pokemon.c:2653`; `SpeciesToCryId()` est appelé par `PlayCry_Normal`/chemins similaires dans `src/sound.c:490`.
- **Structures & état global :** tableau `const u16` sparse-indexé à partir de `SPECIES_TREECKO - 1` (276), avec 135 entrées couvrant les espèces 277 à 411.
- **Fonctions clés :** `SpeciesToCryId()` (`src/pokemon.c:7015-7023`) retourne l’ID direct pour les espèces <= Celebi-1, utilise Unown pour les espèces 252–275, puis lit la table pour les espèces Hoenn.
- **Interactions avec le reste du dépôt :** dépend des constantes `SPECIES_*` et alimente `agbplay_play_cry()` dans `src/sound.c` lorsque `agbplay_is_initialized()` est actif.

```mermaid
flowchart LR
    Species[ESPÈCE] --> Resolver[SpeciesToCryId]
    Resolver --> Old[ID direct <= Celebi]
    Resolver --> Unown[Unown fallback]
    Resolver --> HoennTable[gSpeciesIdToCryId]
    HoennTable --> Sound[agbplay_play_cry]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/pokemon/cry_ids.h:1-138`, symbole `gSpeciesIdToCryId`: la table ne couvre que les 135 espèces de 277 à 411. `SpeciesToCryId()` n’a pas de garde supérieure locale et peut indexer hors tableau pour les espèces >=412 si appelée directement. En pratique `src/sound.c:488-490` contient `if (species >= 412) return;`, donc le chemin appelé actuellement est protégé.

## 5. Oublis & parties incomplètes
- Moyenne — `src/data/pokemon/cry_ids.h:1-138`, symbole `gSpeciesIdToCryId`: aucune entrée dédiée n’est fournie pour les 1256 espèces modernes ajoutées après Chimecho; le système retourne explicitement avant de tenter leur cry en SDL2/AGB.

## 6. Code bizarre / à revoir
- Faible — `src/pokemon.c:7015-7023`, symbole `SpeciesToCryId`: les branches historiques utilisent des bornes et offsets codés en dur (`SPECIES_CELEBI - 1`, `SPECIES_TREECKO - 1`) plutôt que des constantes nommées pour Cry ID range. Elles sont cohérentes mais fragiles lors d’une expansion des espèces.
