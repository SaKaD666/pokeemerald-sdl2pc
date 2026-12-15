# `hof_pc.c`

## 1. Carte d'identité
- **Fichiers :** `src/hof_pc.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret/pokeemerald` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/hof_pc.c` gère la transition entre le menu du PC dans l'overworld et l'interface de consultation du Panthéon (`Hall of Fame` PC) :
- **`AccessHallOfFamePC` (`src/hof_pc.c:14-18`) :** verrouille les contrôles du joueur et bascule le callback principal sur `CB2_DoHallOfFamePC`.
- **`ReturnFromHallOfFamePC` (`src/hof_pc.c:20-24`) :** revient sur l'overworld (`CB2_ReturnToField`) en programmant `ReshowPCMenuAfterHallOfFamePC` via `gFieldCallback`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AccessHallOfFamePC` est appelée depuis le script du PC du joueur ; `ReturnFromHallOfFamePC` est appelée par `src/hall_of_fame.c:1101` lorsque le joueur quitte l'écran du Panthéon.
- **Fonctions clés :**
  - `ReshowPCMenuAfterHallOfFamePC` (`src/hof_pc.c:26-34`) : reverrouille les contrôles, relance la musique de la carte, réaffiche le menu multichoix du PC (`ScriptMenu_CreatePCMultichoice`, `ScriptMenu_DisplayPCStartupPrompt`), lance un fondu d'entrée depuis le noir et crée la tâche `Task_WaitForPaletteFade`.
  - `Task_WaitForPaletteFade` (`src/hof_pc.c:36-40`) : détruit la tâche dès que `!gPaletteFade.active`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
