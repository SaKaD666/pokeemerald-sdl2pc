# `include/constants/battle_setup.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_setup.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Modifié — l’historique ajoute surtout les noms documentés `TRAINER_BATTLE_PYRAMID` et `TRAINER_BATTLE_HILL`; aucun mode SDL2 fork propre n’est visible.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header énumère les modes encodés dans l’octet initial d’un script `trainerbattle`. Il choisit si le combat est simple/double, sans intro, en chaîne avec ou sans musique, rematch, Pyramid, Hill, ou si seul l’adversaire A/B est configuré.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** la macro ASM `trainerbattle` écrit le type puis les arguments script; `TrainerBattleLoadArg8` lit ce premier octet dans [`src/battle_setup.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_setup.c:1152).
- **Structures & état global :** aucune structure déclarée. Les constantes pilotent `sTrainerBattleMode`, `gTrainerBattleOpponent_A/B`, les scripts rematch/Pyramid/Hill et la musique d’approche.
- **Fonctions clés :** aucune fonction; `ConfigureTrainerBattle` utilise `sTrainerBattleMode` dans un switch 0–12, tandis que `GetTrainerBattleMode` restitue le mode au script battle.
- **Interactions avec le reste du dépôt :** [`asm/macros/event.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/event.inc:730) encode les modes; [`data/scripts/trainer_battle.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/data/scripts/trainer_battle.inc:113) les utilise pour terminer les scripts; `battle_setup.c` charge les paramètres des deux trainers.

```mermaid
flowchart LR
  A[Macro trainerbattle] --> B[Octet mode 0-12]
  B --> C[ConfigureTrainerBattle]
  C --> D[switch TRAINER_BATTLE_*]
  D --> E[Parametres trainer / rematch / Pyramid / Hill]
  E --> F[dotrainerbattle]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les 13 valeurs sont couvertes par la configuration ou par la branche `default`; `TRAINER_BATTLE_SINGLE=0` utilise aussi la branche ordinaire.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_setup.h:4-16` — aucune sentinelle `NUM_TRAINER_BATTLE_TYPES` ou garde compile-time n’indique le nombre de modes 0–12.
- Faible — `include/constants/battle_setup.h:10-11` — les modes SET_TRAINER_A/B sont des configurations partielles retournant `NULL` depuis `ConfigureTrainerBattle`; ils dépendent du script appelant pour compléter les données plutôt que d’une machine de validation locale.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_setup.h:4-16` — la suite mélange des modes de combat, des flags de reprise de script/musique et des types spéciaux Pyramid/Hill; elle n’est pas structurée en enum C et reste un espace numérique manuel.
- Faible — `include/constants/battle_setup.h:12` — `TRAINER_BATTLE_HILL` est ajouté au même espace que les scripts ordinaires, sans sentinelle séparée pour les modes de la Battlefield Frontier.
