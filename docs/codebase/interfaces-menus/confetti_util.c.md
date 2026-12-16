# `confetti_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/confetti_util.c`, `include/confetti_util.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — retrait d'un chemin GBA conditionnel autour de `ReserveOamSlots`; les slots OAM réservés sont désormais toujours gérés par l'utilitaire commun natif SDL2/GBA.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module fournit un petit gestionnaire de particules/confettis basé sur les entrées réservées de l'OAM. Il stocke jusqu'à 64 objets, associe une tâche/callback à chacun, copie leurs attributs dans `gMain.oamBuffer` et libère proprement les ressources OAM réservées.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** utilisé actuellement par `Task_DoDomeConfetti` dans `src/hall_of_fame.c:1497`. `ConfettiUtil_Init(64)` réserve les slots OAM 64–127, puis les particules sont créées avec `ConfettiUtil_AddNew`, configurées par callbacks/data et mises à jour depuis `ConfettiUtil_Update`; `StopDomeConfetti` appelle `ConfettiUtil_Free`.
- **Structures & état global :** `sWork` est alloué en EWRAM et contient `count` plus un tableau `ConfettiUtil`. Cette structure duplique une partie de `OamData`, ajoute position/delta/tags/animation, cinq flags, huit champs `data[]` et un callback. Les slots 64–127 sont réservés via `ReserveOamSlots` et publiés dans `gMain.oamBuffer`.
- **Fonctions clés :**
  - `ConfettiUtil_Init` : alloue l'état/tableau, plafonne la capacité à 64, réserve les OAM et initialise les entrées avec `gDummyOamData`.
  - `ConfettiUtil_Free` : libère les OAM réservés puis remet à zéro et libère les deux allocations.
  - `ConfettiUtil_Update` : exécute les callbacks actifs, résout les tags palette/tile, calcule les positions finales et copie `OamData` dans le buffer principal.
  - `ConfettiUtil_AddNew` : cherche un slot libre, copie l'OAM, configure tags/position/priorité/animation.
  - `ConfettiUtil_SetData` / `ConfettiUtil_SetCallback` / `ConfettiUtil_Remove` : configurent ou retirent une particule avec validation d'ID.
- **Interactions avec le reste du dépôt :** consommateur principal dans `src/hall_of_fame.c`; dépend de `src/sprite.c`, `src/digit_obj_util.c` pour la réservation OAM, `src/main.c` pour `gMain.oamBuffer`, des tags sprite/palette et de `GetTilesPerImage`.

```mermaid
flowchart LR
    A[Task Hall of Fame] --> B[ConfettiUtil_Init]
    B --> C[ReserveOAM64-127]
    C --> D[ConfettiUtil_AddNew]
    D --> E[ConfettiUtil_SetCallback/Data]
    E --> F[ConfettiUtil_Update]
    F --> G[gMain.oamBuffer]
    A -->|Arrêt| H[ConfettiUtil_Free]
    H --> I[ReleaseOAM64-count]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `src/confetti_util.c:145-181` — `ConfettiUtil_AddNew` :** `SetAnimAndTileNum` peut échouer si le tag/tile est absent, mais sa valeur de retour est ignorée; l'entrée reste active avec une animation/tile potentiellement non initialisée.
- **Faible — `src/confetti_util.c:185-193` — `ConfettiUtil_Remove` :** après `memset`, seuls `y/x/dummied` sont restaurés; les champs restants valent zéro, mais `active` devient faux comme attendu. Le slot est donc désactivé sans exécuter une copie sprite dédiée.

## 5. Oublis & parties incomplètes
- **Faible — `src/confetti_util.c:123-139` — `ConfettiUtil_SetCallback/SetData` :** il n'existe aucune garde globale vérifiant que `sWork->array` est non nul indépendamment de `sWork`; l'init garantit normalement cet invariant, mais l'état peut devenir incohérent uniquement sur corruption/libération future.
- **Rien à signaler.**

## 6. Code bizarre / à revoir
- **Faible — `include/confetti_util.h:8-21` — `struct ConfettiUtil` :** la structure mélange données OAM, mouvement, ressources, flags bitfield et tableau de huit `s16` sans types dédiés; `data[7]` est réservé au taskId par le seul code appelant.
- **Faible — `src/confetti_util.c:16-19` — allocation de capacité dynamiquement plafonnée :** `count` est limité à 64 mais reste un `u8`; l'usage de 64 est cohérent avec les 64 slots réservés mais constitue une contrainte dupliquée hors constantes nommées.
