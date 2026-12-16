# `battle_scripts.h`

## 1. Carte d'identité
- **Fichiers :** `include/battle_scripts.h` ; définitions effectives dans `data/battle_scripts_1.s` et les fichiers battle scripts associés
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout récent des déclarations `BattleScript_SnowWarningActivates` et `BattleScript_TerrainSurgeActivates` en plus des scripts battle hérités.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header central de déclarations des scripts bytecode de combat. Il expose à `battle_main.c`, `battle_util.c`, `battle_util2.c` et `battle_script_commands.c` les pointeurs vers les tableaux `u8` assemblés contenant les effets, messages et machines à états du moteur battle.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les fonctions C poussent ces labels comme callbacks/cursors de script avec `BattleScriptPushCursorAndCallback` ou les passent directement à l'interprète battle. Les labels sont résolus depuis les fichiers `.s` assemblés.
- **Structures & état global :** aucune structure ou allocation n'est déclarée; seules des fonctions script externes de type `extern const u8 []` sont exportées. Les scripts modifient principalement `gBattleStruct`, `gBattleScripting`, les battlers, l'état météo/terrain et les buffers de message.
- **Fonctions clés :** les principaux groupes déclarés couvrent hit/miss/faint/exp, dégâts sur tour, météo/terrain, statuts, objets, ability triggers, exécution switch/run, transitions Frontier/Arena/Palace et lancer de balles.
- **Interactions avec le reste du dépôt :** définitions dans `data/battle_scripts_1.s`, utilisation C dans `battle_main.c`, `battle_util.c`, `battle_util2.c`, `battle_script_commands.c` et les modules battle appelants.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des ajouts fork. Les déclarations vérifiées correspondent à des scripts définis dans `data/battle_scripts_1.s:3965-3973`.

## 5. Oublis & parties incomplètes
Rien à signaler pour ce header: les deux nouveaux labels fork sont déclarés et leur définition existe dans le dossier `data/`.

## 6. Code bizarre / à revoir
Rien à signaler. Le fichier est une liste de prototypes externes volumineuse mais mécanique, sans type modèle ni enum pour identifier les catégories de scripts.
