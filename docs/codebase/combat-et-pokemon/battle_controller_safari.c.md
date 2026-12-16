# `battle_controller_safari.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_safari.c`, `include/battle_controllers.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui (alignement SDL2 du sprite entraîneur, préparation/différation du viewport d'action et simplification des branches GBA devenues natives)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante le contrôleur spécial des combats de Safari. Il remplace le contrôleur joueur normal pour afficher le menu Safari, recevoir les quatre actions (`SAFARI_BALL`, `POKEBLOCK`, `GO_NEAR`, `RUN`) et exécuter les commandes communes de rendu, texte, animation et sons émises par le moteur de combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `battle_controllers.c:166` sélectionne `SetControllerToSafari` pour le premier battler quand `BATTLE_TYPE_SAFARI` est actif. `SetControllerToSafari` branche `gBattlerControllerFuncs[gActiveBattler]` vers `SafariBufferRunCommand`; le moteur remplit `gBattleBufferA[gActiveBattler]` puis active `gBattleControllerExecFlags`.
- **Structures & état global :** Utilise `gBattleBufferA` comme requête/paramètres, `gBattleControllerExecFlags` pour l’exécution asynchrone, `gBattlerControllerFuncs` pour changer d’état local, `gActionSelectionCursor` pour le menu, `gBattlerSpriteIds`/`gHealthboxSpriteIds` pour les sprites et `gSpecialVar_ItemId` pour la Poké Ball/Boîte Pokéblocs.
- **Fonctions clés :** `SafariBufferRunCommand` dispatche les ordres `CONTROLLER_*`; `HandleInputChooseAction` construit les résultats Safari via `BtlController_EmitTwoReturnValues`; `SafariHandleChooseItem` ouvre la case Pokébloc; `CompleteWhenChosePokeblock` récupère `gSpecialVar_ItemId`; `SafariBufferExecCompleted` termine une commande et transmet l’achèvement en lien.
- **Interactions avec le reste du dépôt :** Démarré depuis [battle_controllers.c](battle_controllers.c) et déclaré par [battle_controllers.h](../../../include/battle_controllers.h). Réutilise les fonctions UI de `battle_interface.c`, les fenêtres, sprites, sons, animations et constantes d’`include/constants/battle_anim.h`/songs/rgb.

```mermaid
flowchart LR
  A[battle_controllers.c] -->|BATTLE_TYPE_SAFARI| B[SetControllerToSafari]
  B --> C[SafariBufferRunCommand]
  C --> D[sSafariBufferCommands]
  D --> E[Handlers Safari]
  E --> F[SafariBufferExecCompleted]
  D --> G[HandleInputChooseAction]
  G --> H[BtlController_EmitTwoReturnValues]
  D --> I[SafariHandleChooseItem]
  I --> J[OpenPokeblockCaseInBattle]
  J --> K[CompleteWhenChosePokeblock]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique confirmé après lecture intégrale et vérification des appelants. Plusieurs handlers sont des no-op de compatibilité, notamment `SafariHandleGetRawMonData`, `SafariHandleChoosePokemon` et `SafariHandleMoveAnimation` en `src/battle_controller_safari.c:260-332,484-492`, mais ils correspondent normalement à des commandes sans sémantique dans un combat Safari ou à des réponses déléguées au moteur.

## 5. Oublis & parties incomplètes
- `SpriteCB_Null4` est explicitement conservée comme `UNUSED` sans appel actif en `src/battle_controller_safari.c:153-154`.
- De nombreuses commandes `CONTROLLER_*` sont terminées immédiatement sans implémentation locale, notamment les données Pokémon, animations de switch/faint, santé, exp, choix move/pokemon et commandes inconnues en `src/battle_controller_safari.c:270-332,534-576,580-617`. Elles sont reprises comme no-op pour maintenir l’API commune; leur validité dépend donc du moteur central Safari plutôt que d’une réponse locale.

## 6. Code bizarre / à revoir
- La table `sSafariBufferCommands` duplique toute l’interface `CONTROLLER_CMDS_COUNT` avec une majorité de handlers qui ne font que `SafariBufferExecCompleted`, en `src/battle_controller_safari.c:88-141,270-332,534-617`. Cette uniformisation est nécessaire pour la compatibilité, mais rend difficile de distinguer rapidement les omissions réelles des commandes inapplicables au Safari.
- `SafariHandlePrintString` force `gBattle_BG0_X/Y` à zéro en `src/battle_controller_safari.c:417-426`, tandis que `SafariHandleChooseAction` gère explicitement les offsets SDL2 plus larges en `src/battle_controller_safari.c:442-472`. Le mélange peut mériter une vérification visuelle des fenêtres texte après changement de résolution; aucune valeur incorrecte n’est confirmée dans le dépôt actuel.
