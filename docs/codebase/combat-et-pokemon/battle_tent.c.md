# `battle_tent.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_tent.c`, `include/battle_tent.h`, `include/constants/battle_tent.h`, `include/constants/battle_tent_mons.h`, `include/constants/battle_tent_trainers.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Non identifié comme modification fonctionnelle SDL2 ; le fichier suit les synchronisations pret. La seule modification récente visible dans `git log -p -n 5` concerne des accents Unicode dans des commentaires Pokémon, sans changement d’exécution.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente les ponts script entre les trois Battle Tents et leurs mécanismes Frontier : Verdanturf reprend le Battle Palace, Fallarbor le Battle Arena et Slateport le Battle Factory. Le fichier initialise et sauvegarde les challenges, gère les prix et, pour Slateport, génère les locations de location de Pokémon loués et adverses.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les scripts Frontier appellent `CallVerdanturfTentFunction`, `CallFallarborTentFunction` ou `CallSlateportTentFunction` comme specials. Chaque appel lit `gSpecialVar_0x8004`, puis `asm/macros/battle_tent.inc` fournit l’opération correspondante avec les constantes `*_TENT_FUNC_*`.
- **Structures & état global :** état challenge dans `gSaveBlock2Ptr->frontier` (`challengeStatus`, `curChallengeBattleNum`, `challengePaused`, prix et `rentalMons`), variables script `gSpecialVar_0x8004..8006`, tables globales `gFacilityTrainers`/`gFacilityTrainerMons`, équipes temporaires `gFrontierTempParty`, adversaire `gTrainerBattleOpponent_A`, warp dynamique et sauvegarde Frontier.
- **Fonctions clés :** les trois tables `s*TentFuncs` servent de dispatch script ; les fonctions `Init*TentChallenge` et `Save*TentChallenge` initialisent/sauvegardent les streaks ; `SetRandom*TentPrize`/`Give*TentPrize` tirent et attribuent les récompenses ; `SelectInitialRentalMons` et `SwapRentalMons` délèguent à l’écran Battle Factory ; `GenerateInitialRentalMons` construit une équipe de location sans doublons d’espèce ni d’objet tenu ; `GenerateOpponentMons` choisit des trainers non répétés et une équipe compatible.
- **Interactions avec le reste du dépôt :** les scripts map utilisent les macros de `asm/macros/battle_tent.inc` et `data/specials.inc`; `battle_tower.c` complète les mechanics de tent, assemble les teams et lit les tables partagées; `battle_factory.c`/`battle_factory_screen.c` gèrent les locations Slateport; `pokemon_summary_screen.c` utilise `InSlateportBattleTent()` pour traiter le mode location; les données viennent de `src/data/battle_frontier/battle_tent.h`.

```mermaid
flowchart TD  
  Script[Scripts de map Battle Tent] --> Specials[Call*TentFunction]
  Specials --> Dispatch[sVerdanturf/Fallarbor/Slateport TentFuncs]
  Dispatch --> State[gSaveBlock2Ptr frontier]
  Dispatch --> Prize[Prix / objet / warp]
  Dispatch --> Slateport[Factory rental/opponent generation]
  Slateport --> Tables[gSlateportBattleTentMons / Trainers]
  Slateport --> Battle[battle_tower.c / battle_factory.c]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_tent.c:105-107`, `src/battle_tent.c:167-169`, `src/battle_tent.c:222-224` : `CallVerdanturfTentFunction`, `CallFallarborTentFunction` et `CallSlateportTentFunction` utilisent `gSpecialVar_0x8004` comme index direct sans validation. Une valeur script hors des tables peut lire hors tableau et appeler une adresse invalide, même si les appels normaux restent dictés par les macros centralisées.
- Moyenne — `src/battle_tent.c:313-347`, `src/battle_tent.c:364-425` : les deux générations Slateport sont des boucles de tirage aléatoire rejetant les espèces/objets déjà choisis, avec aucune limite de tentatives ni fallback. Dans une combinaison de tables insuffisante ou altérée, elles peuvent ne jamais satisfaire toutes les contraintes et rester bloquées dans une boucle.

## 5. Oublis & parties incomplètes
- Rien à signaler : aucune fonction vide, stub, TODO ou branchement modifié par le fork n’a été identifié dans ce fichier.

## 6. Code bizarre / à revoir
- Faible — `src/battle_tent.c:119` : `SetVerdanturfTentTrainerGfx` calcule un index adversaire par `(Random() % 255) * 5 / 64`, une formule empirique pour produire une plage réduite sans borne explicite ni constante nommée.
- Faible — `src/battle_tent.c:305-349` : `GenerateInitialRentalMons` maintient trois buffers locaux et réutilise `currSpecies` comme état implicite pour corriger l’unicité d’objet tenu, rendant l’algorithme difficile à auditer sans table centralisée des contraintes.
