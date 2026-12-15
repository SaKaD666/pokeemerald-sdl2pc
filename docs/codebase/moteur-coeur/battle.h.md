# `include/constants/battle.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`+ battle`, commit `dfa5cf521` : ajout de constantes modernes de combat — `STATUS1_FROSTBITE`, `SIDE_STATUS_TAILWIND`/`AURORA_VEIL`/`LUCKY_CHANT`/`RAINBOW`/`SEA_OF_FIRE`/`SWAMP`, météos `B_WEATHER_*_PRIMAL`/`STRONG_WINDS`/`SNOW_*` et `FIELD_STATUS_*` pour terrains/salles/gravité)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Centralise toutes les constantes, énumérations et masques de bits du système de combat : positions et identifiants des combattants (`BattlerPosition`, `BattlerId`), drapeaux de type de combat (`BATTLE_TYPE_*`), résultats (`B_OUTCOME_*`), statuts primaires/volatiles/tertiaires (`STATUS1_*`, `STATUS2_*`, `STATUS3_*`), marqueurs de coup (`HITMARKER_*`), statuts de côté (`SIDE_STATUS_*`), météo (`B_WEATHER_*`), statuts de terrain (`FIELD_STATUS_*`), effets de capacités (`MOVE_EFFECT_*`), environnements (`BATTLE_ENVIRONMENT_*`) et IDs de fenêtres UI (`B_WIN_*`, `ARENA_WIN_*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par l'ensemble du moteur de combat, les scripts d'animation/combat et l'UI de combat.
- **Structures & état global :** Aucune structure ni variable globale ; définit uniquement des `enum` et `#define` :
  - **Positions & IDs** (`include/constants/battle.h:26-56`) : `enum BattlerPosition` (`0..3`), `enum BattlerId` (`0..3`), macros `BATTLE_OPPOSITE(id)` (`^ 1`) et `BATTLE_PARTNER(id)` (`^ 2`).
  - **Drapeaux 32 bits** : `BATTLE_TYPE_*` (`1 << 0` à `1 << 31`), `STATUS1_*` (`u32`, avec `STATUS1_FROSTBITE` ajouté en `1 << 12`), `STATUS2_*` (`u32`), `STATUS3_*` (`u32`), `HITMARKER_*` (`u32`).
  - **Drapeaux 16 bits** : `SIDE_STATUS_*` (`u16`, bits `0..15` — les bits `10..15` ont été ajoutés par le fork), `B_WEATHER_*` (`u16`, bits `0..12` — `8..12` ajoutés par le fork), `FIELD_STATUS_*` (`0..10` ajoutés par le fork).
  - **Effets & UI** (`include/constants/battle.h:279-420`) : `MOVE_EFFECT_*` (`0..59`, `NUM_MOVE_EFFECTS = 60`), `BATTLE_ENVIRONMENT_*` (`0..9`), `B_WIN_*` (`0..23`), `ARENA_WIN_*` (`15..22`), `HP_EMPTY_SLOT` (`0xFFFF`).
- **Interactions avec le reste du dépôt :** Utilisé massivement par `src/battle_main.c`, `src/battle_util.c`, `src/battle_script_commands.c`, `src/battle_controllers.c`, `src/pokemon.c` et les scripts de combat.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `include/constants/battle.h:217-221` : Bits `1 << 3` et `1 << 7` inutilisés dans `SIDE_STATUS_*` (héritage `pret/pokeemerald`).
- `include/constants/battle.h:335-338` : `MOVE_EFFECT_NOTHING_37` à `3A` conservés pour préserver les indices d'origine.
