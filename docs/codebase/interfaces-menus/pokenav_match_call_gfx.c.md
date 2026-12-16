# `pokenav_match_call_gfx.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_match_call_gfx.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — fichier ajouté/adapté fortement pour le port PC; la logique utilise les buffers et assets SDL2 natifs, notamment `platform/gfx.h`, le chargement des assets PokéNav et `GetSpriteTilePtrByTile()`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit et pilote tout le sous-écran graphique PokéNav Match Call : arrière-plans, liste des contacts, fenêtres emplacement/info, curseur d’options, Pokéballs de rematch, appel téléphonique, messages, page Check et portraits d’entraînement. Il fait le pont entre la liste logique de `pokenav_match_call_list.c` et les assets graphiques, les sprites et les fenêtres.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `OpenMatchCall()` est enregistré dans le descripteur Pokenav de `src/pokenav.c` et alloue la sous-structure graphique, puis une LoopedTask charge les BG, fenêtres et sprites. `CreateMatchCallLoopedTask()` crée la machine d’état pour chaque action de curseur, appel, check page ou sortie. `FreeMatchCallSubstruct2()` nettoie sprites, liste et fenêtres.
- **Structures & état global :** `Pokenav_MatchCallGfx` contient les IDs des fenêtres, IDs de task, pointeurs sprites, buffers tilemap, pointer/stockage portrait trainer, palette offset et état DMA. Plusieurs buffers sont fixes dans la sous-structure et ne passent pas par `Alloc()` local.
- **Fonctions clés :** `LoopedTask_OpenMatchCall()` initialise le sous-écran; `CreateMatchCallList()` construit la liste Pokenav; `DrawMsgBoxForMatchCallMsg()` affiche le cadre d’appel; `PrintMatchCallMessage()` récupère le texte via `GetMatchCallMessageText()`; `LoadCheckPageTrainerPic()` décompresse et copie le portrait via DMA; `ExitMatchCall()` lance le fondu de sortie.
- **Interactions avec le reste du dépôt :** Dépend de `pokenav_match_call_list.c` pour liste, sélection et textes, de `match_call.c` pour les bords/fonds de fenêtre, de `pokenav.c` pour l’ouverture/libération, du système Sprite, DMA3, BG, palette, fenêtre et des helpers SDL2 `platform/gfx.h`. Fiches liées: [pokenav_match_call_data.c](pokenav_match_call_data.c.md), [match_call.c](match_call.c.md).

```mermaid
flowchart TD
  A[Pokenav callback] --> B[OpenMatchCall]
  B --> C[LoopedTask_OpenMatchCall]
  C --> D[Chargement BG / UI]
  C --> E[Création liste Match Call]
  C --> F[Création fenêtres / sprites]
  E --> G[Actions curseur]
  G --> H[Appel message]
  G --> I[Check page / portrait]
  H --> J[Nettoyage]
  I --> J
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_match_call_gfx.c:1245-1251`, symbole `CreateOptionsCursorSprite`: `CreateSprite()` peut retourner `MAX_SPRITES`; le code utilise directement `&gSprites[spriteId]` sans vérifier l’échec, puis déréfère potentiellement une entrée hors tableau.
- Moyenne — `src/pokenav_match_call_gfx.c:971-979,1095-1099`, symboles `DrawMatchCallLeftColumnWindows` et `LoadCallWindowAndFade`: `AddWindow()` peut retourner `WINDOW_NONE`, mais les fonctions remplissent, placent ou chargent la fenêtre immédiatement sans vérifier l’ID.
- Faible — `src/pokenav_match_call_gfx.c:1255-1258`, symbole `CloseMatchCallSelectOptionsWindow`: `DestroySprite()` est appelé avec le pointeur du curseur sans garde; un appel lors d’un état sans curseur peut déréférencer `NULL`.

## 5. Oublis & parties incomplètes
- `src/pokenav_match_call_gfx.c:44-51`, symbole `Pokenav_MatchCallGfx`: les champs `unused18`, `unused19` et `unusedTilemapBuffer` sont conservés sans lecture identifiée.
- `src/pokenav_match_call_gfx.c:311-319`, symbole `FreeMatchCallSubstruct2`: les trois IDs de fenêtres sont retirés sans vérifier qu’ils ont été alloués avec succès.

## 6. Code bizarre / à revoir
- `src/pokenav_match_call_gfx.c:1183-1227`, symbole `AllocMatchCallSprites`: le chargement récupère déjà les ressources options, puis le portrait peut échouer partiellement; les autres ressources ne sont pas toutes réinitialisées dans un chemin de rollback unique.
- `src/pokenav_match_call_gfx.c:1206-1210`, symbole `AllocMatchCallSprites`: le pointeur portrait passe par `GetSpriteTilePtrByTile()` uniquement sous SDL2 ou `Gfx_GetObjTilesPtr()` sur le chemin exclu du fork, ce qui rend le bon fonctionnement dépendant du port actif.
