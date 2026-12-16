# `src/data/object_events/object_event_graphics_info_followers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/object_event_graphics_info_followers.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — ajout exclusif du portage follower: table species vers `ObjectEventGraphicsInfo`, formes Castform, palettes standalone et definitions graphiques des Poké Balls overworld.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier fournit les métadonnées graphiques des Pokémon utilisés comme object events followers. Il mappe les espèces vers OAM, sous-sprites, animations, frames et ombres, puis fournit des variantes Castform et des entrées Poké Ball optionnelles. L’inclusion est faite dans `src/event_object_movement.c:492` et les données sont consommées par le chemin follower.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** données statiques incluses dans `event_object_movement.c`; `SpeciesToGraphicsInfo()` choisit une entrée selon l’espèce, avec une gestion spéciale de l’espèce Unown.
- **Structures & état global :** `gPokemonObjectGraphics[]` est indexée par les constantes `SPECIES_*`; `gCastformObjectGraphics[]` contient quatre variantes climatiques; `gFollowerPalettes` est une table optionnelle de palette; `gPokeballGraphics[]` est conditionnée par `OW_MON_POKEBALLS`.
- **Fonctions clés :** aucune fonction locale. `SpeciesToGraphicsInfo()` (`src/event_object_movement.c:2284-2307`) lit `gPokemonObjectGraphics[species]`; les variantes de forme utilisent des branches dédiées avant cette lecture.
- **Interactions avec le reste du dépôt :** dépend de `base_oam.h`, `object_event_subsprites.h`, `object_event_anims.h`, `object_event_pic_tables.h`, des constantes `SPECIES_*` et de `ObjectEventGraphicsInfo` dans `include/global.fieldmap.h`.

```mermaid
flowchart LR
    Species[ESPÈCE / forme] --> Resolve[SpeciesToGraphicsInfo]
    Resolve --> PokemonTable[gPokemonObjectGraphics]
    Resolve --> Castform[gCastformObjectGraphics]
    PokemonTable --> OAM[OAM / subsprites]
    PokemonTable --> Anim[animations follower]
    PokemonTable --> Pics[pic tables]
    Pics --> Sprite[Sprite objet Pokemon]
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/data/object_events/object_event_graphics_info_followers.h:2-418`, symbole `gPokemonObjectGraphics`: la table ne contient que les espèces jusqu’à `SPECIES_DEOXYS` (410) avec 411 slots indexables au maximum, alors que `NUM_SPECIES` vaut `SPECIES_EGG` (1667) dans `include/constants/species.h:1676`. Les espèces modernes ajoutées par le fork peuvent indexer hors de cette table; `SpeciesToGraphicsInfo()` (`src/event_object_movement.c:2295-2305`) borne seulement très partiellement via `species < NUM_SPECIES` et peut propager des données non initialisées/indices hors plage. 
- Moyenne — `src/data/object_events/object_event_graphics_info_followers.h:433-437`, symbole `gFollowerPalettes`: la table ne contient qu’une entrée `[SPECIES_NONE]`; la logique promise de surcharge par espèce n’est donc pas alimentée. Toute palette standalone future devrait être vérifiée explicitement, sinon le fallback front-sprite reste le seul chemin actif.

## 5. Oublis & parties incomplets
- Critique — `gPokemonObjectGraphics[]` manque les espèces 411 à 1666. C’est une couverture incomplète confirmée par les 414 déclarations observées contre `NUM_SPECIES = 1667` (`include/constants/species.h:1676`).
- Faible — `gPokeballGraphics[]` (`src/data/object_events/object_event_graphics_info_followers.h:440-506`) est entièrement masquée lorsque `OW_MON_POKEBALLS` vaut `FALSE` (`include/constants/event_objects.h:324`); cette fonctionnalité est donc volontairement désactivée dans la configuration actuelle.

## 6. Code bizarre / à revoir
- `src/data/object_events/object_event_graphics_info_followers.h:433-437`, symbole `gFollowerPalettes`: commentaire prometteur d’overrides, mais tableau essentiellement vide. À garder vide pourrait être cohérent comme fallback, mais il faut documenter/automatiser son usage pour éviter une fausse impression de couverture.
