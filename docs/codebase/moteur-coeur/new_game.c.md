# `new_game.c`

## 1. Carte d'identité
- **Fichiers :** `src/new_game.c`, `include/new_game.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — Ajout de `optionsAutorun = FALSE` dans `SetDefaultOptions()` (`43f604245`), appel à `ClearConnectedObjectTemplateChanges()` dans `NewGameInitData()` (`384bcd962`), remplacement de `GetGeneratedTrainerIdLower()` par `Random()` dans `InitPlayerTrainerId()` et suppression des branches `#ifdef PORTABLE` / `#ifndef PORTABLE` (`a735b6e58`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Initialise l'ensemble de l'état d'une nouvelle partie (`SaveBlock1`, `SaveBlock2`, Pokédex, équipe, sac, PC, drapeaux d'événements, RTC, records de mini-jeux et Frontier) et fournit les utilitaires de manipulation de l'ID dresseur (`SetTrainerId`, `GetTrainerId`, `CopyTrainerId`) ainsi que la réinitialisation des globaux de menus/équipe.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ResetMenuAndMonGlobals()` et `Sav2_ClearSetDefault()` sont appelés depuis `src/intro.c:1292,1296` et `src/reload_save.c:28,32`.
  - `NewGameInitData()` est appelé depuis `src/overworld.c:1684` lors du lancement d'une nouvelle partie.
- **Structures & état global :**
  - `gDifferentSaveFile`, `gEnableContestDebugging` (`EWRAM_DATA`, `src/new_game.c:55-56`).
  - `gSaveBlock1Ptr`, `gSaveBlock2Ptr`, `gPlayerPartyCount`, `gSaveFileStatus`.
- **Fonctions clés :**
  - `SetTrainerId(u32 trainerId, u8 *dst)` / `GetTrainerId(u8 *trainerId)` : sérialisation/désérialisation little-endian sur 4 octets.
  - `CopyTrainerId(u8 *dst, u8 *src)` : censée copier un ID dresseur de 4 octets.
  - `Sav2_ClearSetDefault()` : remet à zéro `SaveBlock2` et applique `SetDefaultOptions()`.
  - `ResetMenuAndMonGlobals()` : réinitialise les positions de défilement (Pokédex, Sac, Pokébloc) et vide les équipes.
  - `NewGameInitData()` : réinitialise toutes les structures de sauvegarde, donne 3000 ₽, téléporte le joueur dans le camion (`WarpToTruck()`) et exécute `EventScript_ResetAllMapFlags`.

## 4. Défauts, bugs & risques techniques
- **`CopyTrainerId` ne copie rien quand `src != NULL` (`src/new_game.c:77-85`) :** Lors de la suppression des `#ifdef PORTABLE` (commit `a735b6e58`), seule la branche `if (src == NULL) dst[i] = 0;` a été conservée et le `else { dst[i] = src[i]; }` a disparu. Quand `src` est non nul, la fonction boucle sans rien écrire dans `dst`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Double appel à `ZeroPlayerPartyMons()` (`src/new_game.c:161, 186`) :** `NewGameInitData()` appelle `ZeroPlayerPartyMons()` deux fois sans raison.
- **Inclusion dupliquée (`src/new_game.c:29, 32`) :** `#include "pokedex.h"` est inclus deux fois.
