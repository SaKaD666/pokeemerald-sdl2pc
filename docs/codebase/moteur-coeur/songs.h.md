# `include/constants/songs.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/songs.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (merges `pret` + permissions `40d09fdcf` ; contenu issu de `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les identifiants numériques de toutes les pistes audio du jeu : effets sonores (`SE_*`), musiques (`MUS_*`) et phonèmes du barde (`PH_*`), ainsi que les sentinelles `MUS_ROUTE118` (`0x7FFF`) et `MUS_NONE` (`0xFFFF`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par le moteur audio (`src/sound.c`, `src/m4a.c`), l'overworld (`src/overworld.c`), les scripts (`src/scrcmd.c`) et les menus/combats.
- **Structures & état global :** Aucune structure ni variable globale ; uniquement des `#define` :
  - **Effets & musiques** (`include/constants/songs.h:6-548`) : `MUS_DUMMY` (`0`), `SE_*`, `MUS_*`, `PH_*` (`PH_TRAP_BLEND` à `PH_NURSE_SOLO` = `609`), `MUS_ROUTE118` (`0x7FFF`), `MUS_NONE` (`0xFFFF`).
  - **Macros phonèmes** (`include/constants/songs.h:550-554`) : `FIRST_PHONEME_SONG`, `LAST_PHONEME_SONG`, `NUM_PHONEME_SONGS`, `PHONEME_ID(song)`, `PHONEME_ID_NONE` (`0xFF`).
- **Interactions avec le reste du dépôt :** Indexe `gSongTable` dans le moteur audio et les commandes de lecture musicale/SFX dans tout le jeu.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
