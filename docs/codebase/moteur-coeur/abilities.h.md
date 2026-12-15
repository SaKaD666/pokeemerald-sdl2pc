# `include/constants/abilities.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/abilities.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`+ battle`, commit `47d1a3f3f` : ajout des talents Gen 4 à Gen 9, passage de `ABILITIES_COUNT` de `78` à `321` nécessitant l'élargissement des IDs de talents à `u16`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les identifiants numériques de tous les talents (`ABILITY_NONE` = `0` à `ABILITY_AURA_GUARD` = `320`) ainsi que la constante de dimensionnement `ABILITIES_COUNT` (`321`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par les structures Pokémon (`struct Pokemon`, `struct BattlePokemon`), les tables de textes/descriptions de talents, le moteur de combat et les données d'espèces.
- **Structures & état global :** Aucune structure ni variable globale ; uniquement des `#define` :
  - **Gen 3 (`pret/pokeemerald`)** (`include/constants/abilities.h:4-81`) : `ABILITY_NONE` (`0`) à `ABILITY_AIR_LOCK` (`77`).
  - **Gen 4–9 (fork)** (`include/constants/abilities.h:83-325`) : `ABILITY_TANGLED_FEET` (`78`) à `ABILITY_AURA_GUARD` (`320`).
  - **Dimensionnement** (`include/constants/abilities.h:327`) : `ABILITIES_COUNT` (`321`), dépassant la limite `u8` (`255`) d'origine.
- **Interactions avec le reste du dépôt :** Utilisé par `src/pokemon.c`, `src/battle_main.c`, `src/battle_util.c`, `src/battle_script_commands.c`, `src/data/text/abilities.h` et `src/data/pokemon/species_info.h`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `include/constants/abilities.h:320,323` : Placeholders `ABILITY_314` (`315`) et `ABILITY_317` (`318`) non nommés.

## 6. Code bizarre / à revoir
- `include/constants/abilities.h:320,323` : Les noms `ABILITY_314` et `ABILITY_317` ont un décalage de `-1` par rapport à leurs valeurs (`315` et `318`), probablement hérité d'une numérotation interne avant insertion.
