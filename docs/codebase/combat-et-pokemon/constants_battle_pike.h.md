# `include/constants/battle_pike.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_pike.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Modifié — principalement historique; `NUM_PIKE_ROOMS=14` a été ajouté et les anciens noms de monstres/dummies ont été clarifiés en 2019–2022, sans changement SDL2 spécifique identifié.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les types de salles et leurs nombres, les hints, les monstres/status de la salle de statut, les IDs du spécial script Pike, et les clés de données Pike.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros Pike placent `BATTLE_PIKE_FUNC_*` dans `VAR_0x8004`, les clés `PIKE_DATA_*` dans `VAR_0x8005`, puis appellent `special CallBattlePikeFunction`.
- **Structures & état global :** aucune structure ici. Les macros servent à indexer `sBattlePikeFunctions[]`, `sRoomTypeHints[]`, les tableaux rooms/status et les champs Pike de `gSaveBlock2Ptr->frontier`.
- **Fonctions clés :** aucune fonction. Les familles clés sont les neuf types de salle, trois directions, cinq hints, deux monstres de statut, cinq statuts, 29 handlers, cinq clés données.
- **Interactions avec le reste du dépôt :** [`src/battle_pike.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pike.c:481) utilise les fonctions; [`asm/macros/battle_frontier/battle_pike.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_pike.inc:1) expose les macros; les scripts map utilisent directement `PIKE_ROOM_*` et `PIKE_DATA_*`.

```mermaid
flowchart LR
  A[Macros pike_*] --> B[VAR_8004/8005/8006]
  B --> C[CallBattlePikeFunction]
  C --> D[sBattlePikeFunctions]
  D --> E[Room generation / save / UI]
  F[PIKE_ROOM_*] --> G[sRoomTypeHints / room setup]
  H[PIKE_STATUS_*] --> I[Status room]
```

## 4. Défauts, bugs & risques techniques
- Haute — `include/constants/battle_pike.h:34-62`, `src/battle_pike.c:542-545` — les 29 IDs 0–28 sont un dispatch script direct sans borne locale. Une valeur invalide dans `gSpecialVar_0x8004` indexe hors `sBattlePikeFunctions[]`.
- Moyenne — `include/constants/battle_pike.h:64-68`, `src/battle_pike.c:620-670` — les cinq clés `PIKE_DATA_*` n’ont pas de sentinelle ni de `default`; une clé inconnue laisse Get sans résultat stable et Set sans modification explicite.
- Moyenne — `include/constants/battle_pike.h:7-15,17-27`, `src/battle_pike.c:1016-1091,1337-1373` — les types, hints, statuts et directions sont des IDs 0–N sans validation avant les tableaux. Des valeurs corrompues peuvent indexer `sRoomTypeHints[]`, `roomTypesDisabled[]` ou les cases status.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_pike.h:43-44` — `BATTLE_PIKE_FUNC_DUMMY_1/2` sont réservés explicitement mais leurs handlers restent vides dans `src/battle_pike.c:717-725`.
- Faible — aucune sentinelle `NUM_BATTLE_PIKE_FUNCS`, `NUM_PIKE_DATA_TYPES`, ou `NUM_PIKE_HINT_TYPES` n’est fournie pour verrouiller les tailles des dispatch/tables.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_pike.h:34-62` — 29 opérations sont numérotées manuellement sur une seule plage; les holes ont été renommés en DUMMY mais aucune garde compile-time ne vérifie que la table C couvre exactement 0–28.
- Faible — `include/constants/battle_pike.h:7-15` — `NUM_PIKE_ROOM_TYPES=9` découle de valeurs 0–8 mais aucune dérivation compile-time n’empêche un ajout de décalage la sentinelle.
