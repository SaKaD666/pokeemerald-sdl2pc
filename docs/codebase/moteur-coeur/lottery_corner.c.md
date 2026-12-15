# `lottery_corner.c`

## 1. Carte d'identité
- **Fichiers :** `src/lottery_corner.c`, `include/lottery_corner.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine, dernière synchro upstream `a7edc0532` remplaçant `0` par `ITEM_NONE` dans `ResetLotteryCorner`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère la loterie Pokémon du Centre Commercial de Nénucrique (Lilycove Department Store 1F) : tirage du numéro gagnant, stockage/lecture sur 32 bits via deux variables de sauvegarde (`VAR_POKELOT_RND1`, `VAR_POKELOT_RND2`), et comparaison avec les `OT_ID` des Pokémon de l'équipe et du PC pour attribuer le meilleur lot (`sLotteryPrizes`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ResetLotteryCorner()` est appelé au lancement d'une nouvelle partie (`src/new_game.c:199`).
  - `RetrieveLotteryNumber()` et `PickLotteryCornerTicket()` sont appelés en tant que `special` depuis le script de `LilycoveCity_DepartmentStore_1F` (`data/maps/LilycoveCity_DepartmentStore_1F/scripts.inc:19, 27`).
  - `SetRandomLotteryNumber()` est utilisé lors des mises à jour temporelles / tirages quotidiens.
- **Structures & état global :**
  - `sWinNumberDigit`, `sOtIdDigit` (`src/lottery_corner.c:11-12`) en `EWRAM_DATA`.
  - `sLotteryPrizes` (`src/lottery_corner.c:14-20`) : table `const u16` des 4 récompenses (`ITEM_PP_UP`, `ITEM_EXP_SHARE`, `ITEM_MAX_REVIVE`, `ITEM_MASTER_BALL`).
  - Variables de script utilisées : `gSpecialVar_Result`, `gSpecialVar_0x8004` (nombre de chiffres correspondants - 1), `gSpecialVar_0x8005` (objet gagné), `gSpecialVar_0x8006` (0 = équipe, 1 = boîte PC), `gStringVar1` (surnom du Pokémon gagnant).
- **Fonctions clés :**
  - `ResetLotteryCorner` (`src/lottery_corner.c:24-30`) : génère un numéro 32 bits aléatoire et réinitialise `VAR_POKELOT_PRIZE_ITEM` à `ITEM_NONE`.
  - `PickLotteryCornerTicket` (`src/lottery_corner.c:48-120`) : parcourt `gPlayerParty` puis `gPokemonStoragePtr->boxes` (en ignorant les œufs) et retient le Pokémon ayant le plus de chiffres consécutifs en commun (minimum 2) depuis les unités.
  - `GetMatchingDigits` (`src/lottery_corner.c:122-144`) : compte les chiffres identiques de droite à gauche (jusqu'à 5).
- **Interactions avec le reste du dépôt :** `src/new_game.c`, `data/specials.inc`, `src/pokemon.c` (`GetMonData`), `src/pokemon_storage_system.c` (`GetBoxMonData`).

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- *(Mineur / théorique)* `src/lottery_corner.c:28` : `Random() << 16` décale un `u16` promu en `int` signé de 16 bits vers la gauche (UB en C si le bit 15 de `Random()` vaut 1).

## 5. Oublis & parties incomplètes
- **Fonction inutilisée (`src/lottery_corner.c:165-168`, `include/lottery_corner.h:10`) :** `SetLotteryNumber16_Unused` est du code mort conservé d'origine `pret`.
- **Troncature 16 bits (`src/lottery_corner.c:44-45`) :** `RetrieveLotteryNumber()` tronque `GetLotteryNumber()` (`u32`) en `u16`, limitant le numéro affiché à `0..65535`.

## 6. Code bizarre / à revoir
- **Variables statiques pour usage local (`src/lottery_corner.c:11-12, 129-130`) :** `sWinNumberDigit` et `sOtIdDigit` sont déclarées en `static EWRAM_DATA` alors qu'elles ne servent que de variables temporaires dans `GetMatchingDigits`.
- **Boucle à wrap-around (`src/lottery_corner.c:36`) :** `while (--i != 0xFFFF)` dans `SetRandomLotteryNumber` repose sur le débordement d'un `u16`.
