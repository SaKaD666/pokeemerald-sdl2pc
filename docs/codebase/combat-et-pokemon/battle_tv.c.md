# `battle_tv.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_tv.c`, `include/battle_tv.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui sur le scoring des murs défensifs. La modification récente remplace les anciens tests de type par `gBattleMoves[gCurrentMove].category == CATEGORY_PHYSICAL/CATEGORY_SPECIAL` pour Reflect et Light Screen après l’ajout du physical/special split.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Collecte les événements d’un battle link pour produire les points d’une émission Battle TV. Il associe attaques, effets, statuts, KOs, météo, murs et setups aux Pokémon du côté player/opponent, puis sélectionne l’action et le monstre à envoyer à l’émission.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les contrôleurs player/link utilisent les hooks `BattleTv_SetDataBasedOnMove`, `BattleTv_SetDataBasedOnString` et `BattleTv_SetDataBasedOnAnimation` pendant les animations/messages; `TryPutLinkBattleTvShowOnAir` agrège les points et appelle `PutBattleUpdateOnTheAir`.
- **Structures & état global :** `gBattleStruct->tv` conserve les identifiants de moves/Pokemon responsables des effets; `gBattleStruct->tvMovePoints` est une matrice `[side][party*4+slot]` de scores s16; les structures bitfield limitent les identifiants de mon/slot.
- **Fonctions clés :** `BattleTv_SetDataBasedOnMove/String/Animation` enregistrent les événements; `AddMovePoints` applique les tables de points selon l’événement; `AddPointsOnFainting` attribue les KOs aux causes; `TrySetBattleSeminarShow` prépare les écrans Battle Seminar; `TryPutLinkBattleTvShowOnAir` choisit le meilleur mon/move.
- **Interactions avec le reste du dépôt :** appelé par les contrôleurs battle player/opponent/link; dépend de `battle.h`, `battle_anim.h`, `battle_message.h`, `tv.c`, `pokemon.c`, des constantes moves/effects/string IDs et du battle main pour les battlers courants.

```mermaid
flowchart TD
  Controllers[Battle controllers] --> String[SetDataBasedOnString]
  Controllers --> Move[SetDataBasedOnMove]
  Controllers --> Anim[SetDataBasedOnAnimation]
  String --> TV[gBattleStruct tv]
  Move --> TV
  Anim --> TV
  TV --> Points[AddMovePoints]
  Points --> Score[gBattleStruct tvMovePoints]
  Score --> Air[TryPutLinkBattleTvShowOnAir]
  Air --> TVShow[PutBattleUpdateOnTheAir]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_tv.c:971-997` : `BattleTv_SetDataBasedOnMove` protège seulement `moveSlot >= MAX_MON_MOVES`, mais utilise ensuite `gBattlerPartyIndexes[gBattlerAttacker]` comme index party sans validation. Un battler/party index corrompu peut pointer hors `gPlayerParty/gEnemyParty` avant les guards.
- Moyenne — `src/battle_tv.c:1148-1150` : `TryPutLinkBattleTvShowOnAir` initialise `playerBestMonId=0`, `opponentBestMonId=0`, mais si aucun membre éligible de la partie n’est trouvé, elle peut conserver l’index 0 et lire une espèce/EXP hors du contexte attendu. La vérification intervient uniquement plus tard via le score ou MOVE_NONE, pas avant indexation party.
- Faible — `src/battle_tv.c:1148-1214` : le choix de l’adversaire privilégie strictement le plus petit score puis l’EXP en cas d’égalité, tandis que le choix player utilise uniquement le premier score strictement supérieur. Deux parties valides peuvent produire des tie-breaks asymétriques selon l’ordre de la partie.
- Moyenne — `src/battle_tv.c:1148-1217` : les points et écritures utilisent des index dérivés des party indexes/monIds 3 bits sans borne centrale sur `(party*4+moveSlot)`. Une donnée incohérente peut dépasser `tvMovePoints.points[2][24]`.

## 5. Oublis & parties incomplètes
- Rien à signaler : aucune fonction vide, TODO ou branchement manifestement incomplet n’a été identifié.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_tv.c:541-970` : une longue cascade switch couvre dizaines de chaînes battle et encode une machine d’état implicite via les champs `BattleTv_*`; la relation entre identifiants mon, slots et causes n’est pas centralisée.
- Faible — `src/battle_tv.c:1148-1150` : deux entiers `zero=0`/`one=1` sont conservés uniquement pour faciliter des branches historiques mais pourraient être remplacés par `B_SIDE_PLAYER/B_SIDE_OPPONENT`.
