# `include/constants/battle_frontier_trainers.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_frontier_trainers.h`, `src/data/battle_frontier/battle_frontier_trainers.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel récent n’apparaît dans les cinq derniers commits; le catalogue est pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier définit les 300 IDs des entraîneurs génériques de Battle Frontier. Ces IDs servent à indexer `gBattleFrontierTrainers`, dont chaque entrée porte classe Facility, nom, trois phrases Easy Chat et le pool de configurations de mon.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont utilisées comme index lors de la génération des équipes, la résolution des noms/classes/gfx et les scripts Frontier. Le tableau est construit dans `src/data/battle_frontier/battle_frontier_trainers.h`.
- **Structures & état global :** les données sont un tableau `const struct BattleFrontierTrainer gBattleFrontierTrainers[FRONTIER_TRAINERS_COUNT]`; `FRONTIER_TRAINERS_COUNT=300` marque la frontière avant les IDs trainer spéciaux de `constants/trainers.h`.
- **Fonctions clés :** aucune fonction dans le header. `FRONTIER_TRAINER_*` est l’ensemble complet des index trainer; les blocs 0–299 sont divisés implicitement par tier de streak selon les plages du Battle Tower/Dome.
- **Interactions avec le reste du dépôt :** utilisée par `battle_tower.c`, `battle_dome.c`, `battle_factory.c`, `battle_palace.c`, `battle_pike.c`, `frontier_util.c` et le tableau [`battle_frontier_trainers.h`](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/battle_frontier_trainers.h).

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_frontier_trainers.h:299-309`, `src/battle_tower.c:3289-3310` — les 300 IDs sont une plage continue mais les tierages sont codés ailleurs par seuils nommés (`JILL`, `CHLOE`, etc.); ajouter un trainer peut décaler les bornes sans mise à jour automatique.
- Faible — `include/constants/battle_frontier_trainers.h:301-307`, `include/constants/trainers.h:7-13` — les domaines des trainer IDs partagent la plage 0–299 avec les Frontier puis recommencent aux IDs spéciaux; les codes consommateurs doivent distinguer les types par gardes `trainerId < FRONTIER_TRAINERS_COUNT`.

## 5. Oublis & parties incomplètes
- Aucun oubli majeur détecté: les 300 entrées déclarées correspondent aux 300 désignateurs du tableau, de BRADY 0 à GRETEL 299.
- Faible — certains noms comme `GILLIAN1/GILLIAN2` ou les doublons ANNE/ANN sont historiques; aucun commentaire central n’explique pourquoi ils sont distincts.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_frontier_trainers.h:4-299` — catalogue de 300 noms assignés manuellement à des indices; une insertion ou suppression décale les noms, les tier ranges et tout index stocké dans des données/scripts.
- Faible — les noms sont seulement des labels IDE: ils ne sont pas reliés automatiquement aux `.trainerName` du tableau de données, donc une simple faute de nom peut produire un index différent sans vérification compile-time.
