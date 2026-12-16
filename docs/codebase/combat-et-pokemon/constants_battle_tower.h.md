# `include/constants/battle_tower.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_tower.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — l’historique documente plusieurs ajouts d’étiquettes pret pour les fonctions, données Tower, partenaires/multilink et statistiques de retraite; aucune modification SDL2 spécifique n’est visible.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les protocoles numériques utilisés par les scripts Battle Tower: dispatch des fonctions special, clés des données de streak/niveau, IDs des messages partenaires multi, décisions link continue/retire et statuts de retrait pour les partenaires.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros Battle Frontier placent une opération dans `gSpecialVar_0x8004`; `CallBattleTowerFunction` indexe `sBattleTowerFuncs[]`; les autres sous-protocoles utilisent `gSpecialVar_0x8005/8006` pour choisir une donnée ou un message.
- **Structures & état global :** aucune structure n’est déclarée. Les IDs pilotent `gSaveBlock2Ptr->frontier`, les streaks Tower, le mode de niveau, les candidats partenaires, les opposants link et les variables de bataille/interview.
- **Fonctions clés :** aucune fonction déclarée dans le header. Les principaux consommateurs sont `sBattleTowerFuncs[]`, `GetTowerData`, `SetTowerData`, `ShowPartnerCandidateMessage` et les traitements link de `field_specials.c`.
- **Interactions avec le reste du dépôt :** [`src/battle_tower.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:802) contient le dispatch principal et les switches; [`asm/macros/battle_frontier/battle_tower.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_tower.inc:1) expose les macros scriptées; [`src/field_specials.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_specials.c:3675) utilise les protocoles link retire/continue.

```mermaid
flowchart LR
  A[Macro Battle Tower] --> B[gSpecialVar_0x8004]
  B --> C[sBattleTowerFuncs]
  C --> D[Init/Get/Set/Save/Opponent/Link]
  E[gSpecialVar_0x8005] --> F[TOWER_DATA_*]
  E --> G[PARTNER_MSGID_*]
  H[gSpecialVar_0x8004/8005] --> I[BATTLE_TOWER_LINKSTAT_*]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_tower.h:4-19`, `src/battle_tower.c:802-819,903` — `CallBattleTowerFunction` indexe `sBattleTowerFuncs[gSpecialVar_0x8004]` sans vérifier que la valeur est comprise dans 0–15. Une valeur script/corrompue peut lire hors du tableau et appeler un pointeur invalide.
- Faible — `include/constants/battle_tower.h:21-23`, `src/battle_tower.c:925-963` — les clés de données Tower sont dispersées dans plusieurs switches avec le cas `0` sans une garde explicite sur les autres valeurs; une valeur inconnue laisse silencieusement le résultat/état inchangé.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_tower.h:12-13` — `BATTLE_TOWER_FUNC_NOP` et `BATTLE_TOWER_FUNC_NOP2` restent des opérations nommées mais sans comportement utile; elles sont conservées pour compatibilité des scripts et n’ont pas de commentaire expliquant leur absence d’effet.
- Faible — `include/constants/battle_tower.h:4-19` — aucune sentinelle `NUM_BATTLE_TOWER_FUNCS` ne borne les 16 IDs; l’extension future doit mettre à jour simultanément header, tableau C et macros.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_tower.h:4-39` — plusieurs protocoles numériques utilisent des nombres locaux indépendants (`FUNC`, `TOWER_DATA`, `PARTNER_MSGID`, `LINK`, `LINKSTAT`) dans le même header; leurs domaines peuvent être confondus hors des switches correspondants.
- Faible — `include/constants/battle_tower.h:21-23` — `TOWER_DATA_LVL_MODE` est défini mais son traitement Get/Set copie seulement `lvlMode` vers `towerLvlMode` dans les deux branches, sans effet distinct; cela devrait être vérifié si une autre API écrase réellement ce champ.
