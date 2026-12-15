# `clear_save_data_menu.h`

## 1. Carte d'identité
- **Fichier :** `include/clear_save_data_menu.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (uniquement changement de permissions `100644` → `100755` dans l'historique git du fork)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header minimal exposant le point d'entrée `CB2_InitClearSaveDataScreen(void)` de l'écran d'effacement de sauvegarde (déclenché depuis l'écran-titre via la combinaison `Up + B + Select`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/title_screen.c:8` pour basculer le callback principal (`SetMainCallback2(CB2_InitClearSaveDataScreen)`).
- **Fonctions déclarées :** `void CB2_InitClearSaveDataScreen(void)` (`include/clear_save_data_menu.h:4`).
- **Interactions avec le reste du dépôt :** Implémenté dans `src/clear_save_data_menu.c`, appelé par `src/title_screen.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
