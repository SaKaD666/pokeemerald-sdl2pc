# `battle_dome.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_dome.c`, `include/battle_dome.h`, `include/constants/battle_dome.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migrations graphiques SDL2 vers les API `Gfx_*`, suppression de chemins GBA/VRAM fixes et changements récents des callbacks HBlank/VBlank. Le coeur du Battle Dome reste issu du port `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module implémente le Battle Dome du Battle Frontier: préparation du défi, constitution des 16 équipes d'adversaires, classement des participants, création des parties ennemies, déroulement des tours éliminatoires, résolution des combats NPC/NPC, sauvegarde des streaks et affichage interactif de l'arbre du tournoi.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les scripts du Battle Dome appellent `special CallBattleDomeFunction` depuis `asm/macros/battle_frontier/battle_dome.inc`; `CallBattleDomeFunction` dispatch ensuite dans `sBattleDomeFunctions` avec `gSpecialVar_0x8004`. Les callbacks HBlank/VBlank pilotent les écrans graphiques de l'arbre et des cartes d'information.
- **Structures & état global :** `DOME_TRAINERS` pointe sur `gSaveBlock2Ptr->frontier.domeTrainers`, `DOME_MONS` sur leurs IDs de Pokémon. `gPlayerPartyLostHP` et `sPlayerPartyMaxHP` conservent des données historiques de tournoi; `sInfoCard` et `sTilemapBuffer` sont des buffers EWRAM temporaires pour les cartes d'information.
- **Fonctions clés :** `InitDomeChallenge` initialise un challenge; `InitDomeTrainers` classe les 16 dresseurs; `CreateDomeOpponentMons` construit une équipe ennemie; `GetDomeTrainerSelectedMons` choisit deux Pokémon selon l'efficacité des moves; `DecideRoundWinners` simule les rencontres NPC; `SaveDomeChallenge`/`IncrementDomeStreaks` persiste les résultats; les routines `Task_ShowTourneyTree` et `Task_HandleInfoCardInput` pilotent l'interface de l'arbre.
- **Interactions avec le reste du dépôt :** Données dans `include/constants/battle_dome.h`, `src/data/battle_frontier/battle_frontier_trainers.h` et `src/data/battle_frontier/battle_frontier_mons.h`; helpers Battle Frontier dans `src/frontier_util.c`; Pokémon et équipes dans `src/pokemon.c`; bataille dans `src/battle_main.c`/`src/battle_setup.c`; scripts dans `asm/macros/battle_frontier/battle_dome.inc`.

```mermaid
flowchart TD
  Script[Scripts Battle Dome] -->|gSpecialVar_0x8004| Dispatch[CallBattleDomeFunction]
  Dispatch --> Challenge[Init / Save / Streaks]
  Dispatch --> Opponents[InitDomeTrainers / CreateDomeOpponentMons]
  Opponents --> Battle[Battle setup]
  Dispatch --> Tree[Task_ShowTourneyTree]
  Tree --> Info[Task_ShowTourneyInfoCard]
  Info --> Scripts[Retour au script field]
```

## 4. Défauts, bugs & risques techniques
- **Haute — IV ennemies historiques**: lorsque `BUGFIX` n'est pas défini, `CreateDomeOpponentMon` passe l'indice de tournoi à `GetDomeTrainerMonIvs` au lieu de l'ID du dresseur dans `src/battle_dome.c:2588-2595`. Le commentaire du code indique que les Pokémon reçoivent alors des IV fixes de 3. Le défaut est actif par défaut car `BUGFIX` est commenté dans `include/config.h:48`.
- **Haute — scores NPC cumulés**: dans `DecideRoundWinners`, `points1` et `points2` sont déclarés une fois pour toute la boucle mais ne sont remis à zéro à chaque match que sous `BUGFIX` dans `src/battle_dome.c:6034-6077`. Avec `BUGFIX` désactivé, chaque rencontre cumule les scores précédents et peut modifier les vainqueurs simulés.
- **Moyenne — Wonder Guard**: `GetTypeEffectivenessPoints` contient une branche spécifique qui compare à une valeur `TYPE_x2` inexistante dans `gTypeEffectiveness` tant que `BUGFIX` n'est pas actif dans `src/battle_dome.c:2822-2845`. Les points d'efficacité peuvent donc ne pas reconnaître certains cas Wonder Guard.
- **Moyenne — dispatch non borné**: `CallBattleDomeFunction` indexe directement `sBattleDomeFunctions[gSpecialVar_0x8004]` dans `src/battle_dome.c:2144-2147`; `BATTLE_DOME_FUNC_*` couvre 0–22 mais aucune validation ni case de rejet n'est présente.
- **Moyenne — données 8005 sans default**: `GetDomeData` et `SetDomeData` utilisent des switch sur `gSpecialVar_0x8005` et ne définissent aucun comportement par défaut pour une clé inconnue dans `src/battle_dome.c:2167-2235`.

## 5. Oublis & parties incomplètes
- Deux styles de Battle Dome sont documentés comme inatteignables dans le catalogue des seuils: `DOME_BATTLE_STYLE_ENFEEBLE_HIGH` est masqué par `ENFEEBLE_LOW`, et `DOME_BATTLE_STYLE_DEF_OVER_ATK` par `DEF`, dans `src/battle_dome.c:550-559`.
- `gPlayerPartyLostHP` et `sPlayerPartyMaxHP` sont explicitement non lus après initialisation dans `src/battle_dome.c:164-165,2579-2581`.
- `sTourneyTreeButtonsSpritePal` est conservé mais commenté comme inutilisé dans `src/battle_dome.c:240-248`.
- `sIdToOpponentId` est accompagné d'un TODO sur ses noms dans `src/battle_dome.c:1178-1179`.

## 6. Code bizarre / à revoir
- Les indices du tournoi sont mélangés à plusieurs niveaux: ID de dresseur, ID de tournoi, seed de bracket et positions visuelles; les tableaux `sTourneyTreeTrainerIds`, `sIdToOpponentId` et les maps de matchs encodent ces correspondances manuellement, voir `src/battle_dome.c:1135-1139,1178-1179`.
- Une branche majeure de correction est contrôlée par `#ifdef BUGFIX` alors que ce macro est désactivé par défaut dans `include/config.h:48`; le fichier contient donc trois variantes de comportement implicites dépendantes du build.
- Plusieurs commentaires décrivent explicitement des bugs anciens (`BUG:`) ou contournements autour de Wonder Guard et des scores cumulés dans `src/battle_dome.c:2590-2595,2842-2845,6072-6077`.
