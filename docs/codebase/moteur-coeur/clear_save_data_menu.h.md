# `clear_save_data_menu.h`

## 1. Carte d'identité
- **Fichiers :** `include/clear_save_data_menu.h`, `src/clear_save_data_screen.c`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — permissions historiques uniquement pour le header; l'implémentation a été largement migrée vers les GFX/allocations SDL2 modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Header minimal exposant le point d'entrée `CB2_InitClearSaveDataScreen(void)` de l'écran d'effacement de sauvegarde, déclenché depuis l'écran-titre via la combinaison spéciale.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/title_screen.c`, puis appelé via `SetMainCallback2(CB2_InitClearSaveDataScreen)`.
- **Fonctions déclarées :** `void CB2_InitClearSaveDataScreen(void)` (`include/clear_save_data_menu.h:4`).
- **Interactions avec le reste du dépôt :** Implémenté dans [`clear_save_data_screen.c`](../interfaces-menus/clear_save_data_screen.c.md), appelé depuis `src/title_screen.c` et lié à `ClearSaveData()`/`Platform_StoreSaveFile()`.

## 4. Défauts, bugs & risques techniques
Aucun défaut propre au header; les risques se trouvent dans l'implémentation d'effacement/persistance analysée dans [clear_save_data_screen.c](../interfaces-menus/clear_save_data_screen.c.md).

## 5. Oublis & parties incomplètes
Rien à signaler dans le header.

## 6. Code bizarre / à revoir
Rien à signaler dans le header.
