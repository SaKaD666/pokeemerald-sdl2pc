# `src/data/battle_frontier/battle_frontier_trainers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/battle_frontier_trainers.h`, `include/constants/battle_frontier_trainers.h`, `include/battle_tower.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — hérité des données Battle Frontier originales et modifié principalement par les travaux de documentation/normalisation du dépôt; aucune modification SDL2 spécifique n’a été confirmée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier définit les 300 adversaires disponibles dans les modes Battle Frontier. Chaque entrée associe une classe de facility, un nom, trois phrases Easy Chat (avant, victoire, défaite) et un pointeur vers un ensemble de Pokémon provenant de `battle_frontier_trainer_mons.h`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/battle_tower.c:150` et affecté à `gFacilityTrainers` par Tower, Factory, Dome, Pike, Pyramid et utilitaires Frontier. Les fonctions de génération lisent alors `monSet`, `facilityClass` et les discours.
- **Structures & état global :** `struct BattleFrontierTrainer` contient classe, nom, trois tableaux Easy Chat de six mots et `const u16 *monSet` ([include/battle_tower.h:18](/home/sakad/Botis/pokeemerald-sdl2pc/include/battle_tower.h:18)). Le tableau global `gBattleFrontierTrainers[]` est indexé par `FRONTIER_TRAINERS_COUNT == 300` ([include/constants/battle_frontier_trainers.h:305](/home/sakad/Botis/pokeemerald-sdl2pc/include/constants/battle_frontier_trainers.h:305)).
- **Fonctions clés :** aucune fonction locale; les données sont consommées par `FillFrontierTrainerParty()`, `GetRandomFrontierMonFromSet()`, `FrontierSpeechToString()` et les fonctions de sélection de classe/sprite.
- **Interactions avec le reste du dépôt :** chaque `.monSet` pointe vers un tableau `gBattleFrontierTrainerMons_*` déclaré dans `battle_frontier_trainer_mons.h`; les indices `FRONTIER_TRAINER_*` sont définis dans `include/constants/battle_frontier_trainers.h`.
- Vérification automatique: 300 entrées, 300 `facilityClass`, 300 noms, 900 tableaux de discours (300×3), 300 pointeurs `monSet` et 300 définitions correspondantes dans `battle_frontier_trainer_mons.h`. Les 300 constantes nommées correspondent aux indices 0–299 sans doublon ni absence.

```mermaid
flowchart LR
    C[FRONTIER_TRAINER_*] --> T[gBattleFrontierTrainers]
    M[Tableaux gBattleFrontierTrainerMons_*] --> T
    T --> F[gFacilityTrainers]
    F --> BT[Battle Tower / Dome / Factory]
    F --> S[FrontierSpeechToString]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié. Les entrées disposent toutes des trois discours, de leur classe et de leur `monSet`, et chaque `monSet` possède une définition vérifiée.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler. Le volume élevé de données répétitives est une conséquence directe du format de table Battle Frontier; les index `[FRONTIER_TRAINER_*]` rendent malgré tout les rapports constants/table explicites.
