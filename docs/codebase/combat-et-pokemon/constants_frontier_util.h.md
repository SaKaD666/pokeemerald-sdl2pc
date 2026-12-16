# `include/constants/frontier_util.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/frontier_util.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — les constantes ont été documentées et complétées par les revues pret pour le dispatch Frontier; aucune modification SDL2 spécifique n’est visible.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header fournit les IDs des opérations scriptées du service Frontier, les clés des données de challenge, les états du Brain Frontier et les 26 bits représentant les streaks actifs par facility, mode et niveau.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros Frontier mettent une valeur dans `gSpecialVar_0x8004`; `CallFrontierUtilFunction` indexe `sFrontierUtilFuncs[]`; les sous-fonctions Get/Set utilisent `gSpecialVar_0x8005` avec `FRONTIER_DATA_*`.
- **Structures & état global :** aucune structure n’est déclarée. Les macros pilotent `gSaveBlock2Ptr->frontier`, les flags active streak, les flags Brain et les trainers/parties des facilities.
- **Fonctions clés :** aucune fonction déclarée directement. Les principaux consommateurs sont `sFrontierUtilFuncs[]`, `GetFrontierData`, `SetFrontierData`, `Script_GetFrontierBrainStatus`, `IncrementWinStreak` et `IsWinStreakActive` dans [`src/frontier_util.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/frontier_util.c:609).
- **Interactions avec le reste du dépôt :** [`asm/macros/battle_frontier/frontier_util.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/frontier_util.inc:1) expose les 23 opérations aux scripts; plusieurs modules Tower/Dome/Palace/Arena/Factory/Pike/Pyramid incluent ce header pour utiliser les services communs.

```mermaid
flowchart LR
  A[Macro frontier_util] --> B[gSpecialVar_0x8004]
  B --> C[sFrontierUtilFuncs]
  C --> D[Challenge/party/save/brain/symbol]
  E[gSpecialVar_0x8005] --> F[FRONTIER_DATA_*]
  G[STREAK_*] --> H[winStreakActiveFlags]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/frontier_util.h:15-37`, `src/frontier_util.c:609-631,789` — `CallFrontierUtilFunction` indexe directement `sFrontierUtilFuncs[gSpecialVar_0x8004]` sans borne sur 0–22. Une valeur script/corrompue peut lire hors du tableau et appeler un pointeur invalide.
- Faible — `include/constants/frontier_util.h:39-46`, `src/frontier_util.c:827-881` — Get/Set Frontier data ne possèdent pas de `default`; une clé inconnue laisse silencieusement le résultat ou la sauvegarde inchangés.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/frontier_util.h:13` — `FRONTIER_BRAIN_STREAK_LONG` possède un commentaire final vide; sa distinction exacte entre streak long et conditions de rencontre reste principalement expliquée dans `Script_GetFrontierBrainStatus`.
- Faible — `include/constants/frontier_util.h:15-37` — aucune sentinelle `NUM_FRONTIER_UTIL_FUNCS` ne garde la taille du tableau; les macros, le header et la table C doivent être modifiés ensemble.

## 6. Code bizarre / à revoir
- Faible — `include/constants/frontier_util.h:49-73` — 26 flags de streak sont répartis sur les bits 0–25 d’un u32 et doivent rester alignés avec les variables de streak des différentes facilities; ils ne sont pas regroupés par enum de mode.
- Faible — `include/constants/frontier_util.h:4-13` — plusieurs protocoles différents (texte, état Brain, dispatch, données, streak flags) partagent un même header sans types/enum séparés.
