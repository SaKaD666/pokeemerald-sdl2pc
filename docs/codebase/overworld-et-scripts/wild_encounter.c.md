# `wild_encounter.c`

## 1. Carte d'identité
- **Fichiers :** `include/wild_encounter.h`, `src/wild_encounter.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui — les constantes/slots sont maintenant générés depuis les données JSON; l'historique récent montre aussi une correction d'ordre d'include. La logique centrale de rencontre reste celle du moteur, sans modification structurante propre au fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier centralise les rencontres sauvages terrestres, aquatiques, de pêche et de cassage de rocher, ainsi que les variantes Frontière, Sweet Scent, outbreaks de masse et Feebas sur Route 119. Il choisit la table par carte, calcule la probabilité, applique les objets/abilities/montures/Repel, crée le Pokémon sauvage et lance la battle correspondante.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CheckStandardWildEncounter` dans `src/field_control_avatar.c:723-733` appelle `StandardWildEncounter` après le délai d'immunité des premiers pas. `fldeff_sweetscent.c` appelle `SweetScentWildEncounter`, `field_player_avatar.c` appelle `FishingWildEncounter` après l'animation de pêche, et les scripts/cassages utilisent `RockSmashWildEncounter` via `data/specials.inc:191`.
- **Structures & état global :** `gWildMonHeaders[]` décrit les tables de terre/eau/rocher/pêche par carte. Les données sont injectées depuis `src/data/wild_encounters.h`; `include/constants/wild_encounter.h` contient les constantes ordinaires générées depuis les données JSON. L'état EWRAM local contient uniquement `sWildEncountersDisabled` et le RNG déterministe de Feebas `sFeebasRngValue`.
- **Fonctions clés :** `GetCurrentMapWildMonHeaderId` sélectionne la carte ou la table Altering Cave; `ChooseWildMonIndex_*` choisit les slots avec les probabilités; `ChooseWildMonLevel` applique les niveaux et les abilities; `CreateWildMon` initialise nature, gender/Cute Charm et sync; `TryGenerateWildMon` assemble le Pokémon sauvage et les gardes Repel/Keen Eye; `WildEncounterCheck` calcule les probabilités finales; `StandardWildEncounter` orchestre terre/eau, roamers, outbreaks et Frontière; `FishingWildEncounter` gère Feebas; `UpdateRepelCounter` décrémente les pas et programme le script de fin.
- **Interactions avec le reste du dépôt :** dépend de `src/battle_setup.c`, `src/pokemon.c`, `src/roamer.c`, `src/tv.c`, `src/safari_zone.c`, `src/battle_pike.c`, `src/battle_pyramid.c`, `src/field_control_avatar.c`, `src/field_player_avatar.c`, `src/fldeff_sweetscent.c`, `src/data/wild_encounters.h`, `src/data/wild_encounters.json` et des constantes générées.

```mermaid
flowchart TD
    A[Pas / Sweet Scent / pêche / rocher] --> B[Décodage du header de carte]
    B --> C[Probabilité WildEncounterCheck]
    C -->|Oui| D[Choix slot et niveau]
    D --> E[Repel / Keen Eye / abilities]
    E -->|OK| F[Création du Pokémon sauvage]
    F --> G[Roamer / outbreak / battle normale]
    C -->|Non| H[Pas de battle]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut bloquant confirmé après lecture complète du fichier et vérification des appelants identifiés.
- Faible — `FishingWildEncounter` déréférence le header de carte sans vérifier `HEADER_NONE` avant `fishingMonsInfo` (`src/wild_encounter.c:780-788`). L'appel principal vérifie auparavant `DoesCurrentMapHaveFishingMons` (`src/field_player_avatar.c:1863-1865`, `1986-1988`), donc le chemin actif est protégé, mais la fonction publique reste insensible à un appel direct depuis une carte sans données.

## 5. Oublis & parties incomplètes
- `RockSmashWildEncounter` n'est pas déclaré dans `include/wild_encounter.h`; il est néanmoins référencé directement par `data/specials.inc:191` et `data/scripts/field_move_scripts.inc:92` (`src/wild_encounter.c:668-694`). C'est une interface publique scriptée sans prototype C dans le header associé.
- Une branche `#ifdef BUGFIX` conserve deux signatures/prototypes différents pour `TryGetAbilityInfluencedWildMonIndex`, choisissant une taille explicite uniquement dans le mode bugfix (`src/wild_encounter.c:936-952`). Ce n'est pas un stub actif, mais une dualité historique à conserver lors d'une refonte.

## 6. Code bizarre / à revoir
- Faible — `TryGetRandomWildMonIndexByType` utilise un VLA `u8 validIndexes[numMon]` (`src/wild_encounter.c:915-933`) et accepte une taille générique malgré des appels à des constantes fixes. Compatible C99 mais moins portable que des limites explicites/`ARRAY_COUNT`.
- Faible — la logique combine dans une seule unité les probabilités, RNG spécial Feebas, tables de carte, abilities, outbreaks, Frontière, pêche et roamers (`src/wild_encounter.c:1-967`).
