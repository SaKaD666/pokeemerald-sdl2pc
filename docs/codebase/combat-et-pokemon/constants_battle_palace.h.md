# `include/constants/battle_palace.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_palace.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Non — les changements d’historique retrouvés sont principalement des mises à jour de commentaires `Pokemon` → `Pokémon` et une renumérotation historique des noms de données; aucune extension fork propre n’est visible sur ce fichier.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header fournit les IDs du protocole script `palace_*` vers `CallBattlePalaceFunction`, les clés de données sauvegardées/exposées au script, puis les préférences de groupe de moves et de cible utilisées par l’IA Battle Palace.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros ASM préparent `VAR_0x8004` à `BATTLE_PALACE_FUNC_*` et appellent le spécial `CallBattlePalaceFunction`; les scripts map peuvent aussi fournir les clés `PALACE_DATA_*` dans `VAR_0x8005` et les valeurs dans `VAR_0x8006`.
- **Structures & état global :** aucune structure n’est définie ici. Les constantes servent à indexer `sBattlePalaceFunctions[]`, à sélectionner les champs de `gSaveBlock2Ptr->frontier`, à grouper les moves et à mapper les natures vers les préférences de cible.
- **Fonctions clés :** aucune fonction dans le header. Côté implémentation, `CallBattlePalaceFunction` désigne les dix fonctions; `GetPalaceData`/`SetPalaceData` utilisent les trois clés; `GetBattlePalaceMoveGroup`/`GetBattlePalaceTarget` utilisent les deux familles suivantes.
- **Interactions avec le reste du dépôt :** [`src/battle_palace.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_palace.c:29) reçoit les IDs de fonction/données; [`asm/macros/battle_frontier/battle_palace.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_palace.inc:1) les expose aux scripts map; [`src/battle_gfx_sfx_util.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_gfx_sfx_util.c:183) utilise les groupes de moves et [`src/battle_anim_smokescreen.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_anim_smokescreen.c:22) la table nature vers cible.

```mermaid
flowchart LR
  A[palace_* ASM macro] --> B[VAR_8004/8005/8006]
  B --> C[CallBattlePalaceFunction]
  C --> D[sBattlePalaceFunctions]
  D --> E[Frontier save / scripts]
  F[PALACE_MOVE_GROUP_*] --> G[Battle Palace AI]
  H[PALACE_TARGET_*] --> I[Nature target selection]
```

## 4. Défauts, bugs & risques techniques
- Haute — `include/constants/battle_palace.h:4-13`, `src/battle_palace.c:79-81` — `VAR_0x8004` est utilisé comme index direct dans `sBattlePalaceFunctions[]` sans borne; une valeur externe hors 0–9 produit un index hors tableau et potentiellement un appel invalide.
- Moyenne — `include/constants/battle_palace.h:15-17`, `src/battle_palace.c:100-135` — les clés données 0–2 sont dispatchées sans `default`, donc une clé inconnue laisse `gSpecialVar_Result` inchangé côté Get ou la sauvegarde inchangée côté Set.
- Moyenne — `include/constants/battle_palace.h:20-27`, `src/battle_palace.c:84-98,166-179` — les modes `battleMode`/`lvlMode` indexent directement les tableaux Frontier 2×2 et streak; le header ne borne pas ces domaines, alors qu’un spécial script ou une variable corrompue peut produire un index hors tableau.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_palace.h:8,53-61` — `BATTLE_PALACE_FUNC_SET_OPPONENT`, `SET_PRIZE` et `GIVE_PRIZE` sont conservés, mais les macros `palace_setopponent`, `palace_setprize` et `palace_giveprize` sont commentées Unused ou le chemin de prix est marqué Unused.
- Faible — `include/constants/battle_palace.h:15-17` — aucune sentinelle `PALACE_DATA_COUNT` ou validation de plage n’est fournie pour les clés script, alors que les switches C dépendent exactement de trois valeurs.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_palace.h:20-27` — les groupes de move et les préférences de cible sont des triples numériques sans énumération typée ni sentinelle; seuls les noms rendent les contrats compréhensibles.
- Moyenne — `include/constants/battle_palace.h:4-13` — les fonctions du spécial sont numérotées manuellement mais `sBattlePalaceFunctions[]` n’a aucune garde de taille; toute insertion ou suppression exige de conserver le même ordre numérique.
