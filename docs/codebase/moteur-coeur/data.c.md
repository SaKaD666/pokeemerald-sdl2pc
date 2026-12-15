# `data.c` / `data.h`

## 1. Carte d'identité
- **Fichiers :** `src/data.c`, `include/data.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`sBattlerPicScratch` remplaçant les anciens buffers globaux ; tables `gMon*PicTable`, `gMon*PaletteTable`, `gTrainer*PicTable` et `gTrainer*PicPaletteTable` rendues non-`const` dans `include/data.h` pour permettre le chargement dynamique depuis la ROM GBA en RAM)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Centralise les tables de données fondamentales des Pokémon, des dresseurs et des animations de combat :
- Coordonnées, tables de sprites (front/back/still) et palettes (normales/shiny) des Pokémon et des dresseurs.
- Animations affines de combat (`gAffineAnims_BattleSpritePlayerSide`, `OpponentSide`, `Contest`) et frames d'animation des Pokémon (`gAnims_MonPic`).
- Données des dresseurs (`gTrainers`), noms des espèces (`gSpeciesNames`), noms des capacités (`gMoveNames`) et noms des classes de dresseurs (`gTrainerClassNames`).
- Buffers de frames pour les combattants (`gBattlerPicTable_*`) et les dos de dresseurs (`gTrainerBackPicTable_*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Unité de compilation purement déclarative (tables statiques/globales). Les tables non-`const` sont patchées au démarrage/chargement par le chargeur d'assets ROM du fork.
- **Structures & état global :**
  - `struct Trainer` (`include/data.h:80-92`) et `union TrainerMonPtr` (`include/data.h:72-78`) décrivant les équipes de dresseurs selon 4 variantes (`NoItemDefaultMoves`, `NoItemCustomMoves`, `ItemDefaultMoves`, `ItemCustomMoves`).
  - `struct MonCoords` (`include/data.h:23-29`) encodant largeur/hauteur sur 4 bits chacune (`MON_COORDS_SIZE`).
  - `sBattlerPicScratch[MON_PIC_SIZE * 16]` (`src/data.c:15`) : buffer statique de 32 Ko (16 slots de `MON_PIC_SIZE`) utilisé par `gBattlerPicTable_PlayerLeft`, `OpponentLeft`, `PlayerRight`, `OpponentRight` (`src/data.c:18-48`).
- **Fonctions clés :** Aucune fonction ; uniquement des macros utilitaires (`MON_COORDS_SIZE`, `TRAINER_ENCOUNTER_MUSIC`, `SPECIES_SPRITE`, `SPECIES_PAL`, `SPECIES_SHINY_PAL`) et des inclusions de tables `src/data/*.h`.
- **Interactions avec le reste du dépôt :** Utilisé massivement par le module de combat, le Pokédex, les écrans de résumé, l'overworld (rencontres dresseurs) et le chargeur d'assets ROM.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `sMinigameDigitsThin_Gfx` (`src/data.c:13`) et `sAnim_GeneralFrame0` / `sAnim_GeneralFrame3` (`src/data.c:116-126`) sont marqués inutilisés ou vestigiaux d'origine `pret`.
- Plusieurs `AffineAnimCmd` (`src/data.c:128-131`) sont conservés bien que le code de combat manipule souvent `SetSpriteRotScale` directement.
