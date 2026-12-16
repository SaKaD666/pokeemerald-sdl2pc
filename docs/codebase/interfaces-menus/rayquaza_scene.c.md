# `rayquaza_scene.c`

## 1. Carte d'identité
- **Fichiers :** `include/rayquaza_scene.h`, `src/rayquaza_scene.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptations native/SDL2, viewport GBA, extensions graphiques et registrations VBlank/HBlank
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair implémente les cinématiques Rayquaza qui suivent soit l’apparition initiale de Groudon/Kyogre, soit l’arrivée complète de Rayquaza. Il orchestre cinq scènes avec animation de tiles/BG, sprites, pluie, éclairs, fumée, caméra et fade avant de rendre la main au script ou au callback de champ.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `Script_DoRayquazaScene()` appelle `DoRayquazaScene()` depuis `data/specials.inc`/scripts selon `gSpecialVar_0x8004`; `DoRayquazaScene()` alloue l’état, puis fixe `CB2_InitRayquazaScene`. Les animations sont sélectionnées par `sTasksForAnimations[sRayScene->animId]`.
- **Structures & état global :** `sRayScene` contient callback de sortie, quatre buffers tilemap, identifiant d’animation, `endEarly`, positions de ligne de lumière et des réserves. Plusieurs tableaux statiques conservent les IDs de sprites dans `task->data`/`sprite->data`, et des IDs groupes sont encodés dans des `u16` avec `<<8`.
- **Fonctions clés :** `DoRayquazaScene()` initialise le contexte; `Task_SetNextAnim()` avance les cinq scènes ou termine tôt; `Task_EndAfterFadeScreen()` restaure BG/sprites/frame et appelle le callback; chaque famille `Task_*Anim/Handle/End` charge son BG, ses tiles, ses palettes et ses sprites.
- **Interactions avec le reste du dépôt :** appelé par les scripts/`field_specials.c`, utilise `graphics.h`, palette/BG/sprite/task, fade, scanline/HBlank, `m4a`/son et les assets `gRayScene*`.

```mermaid
flowchart TD
  A[Script / field_special] --> B[DoRayquazaScene]
  B --> C[CB2_InitRayquazaScene]
  C --> D[sTasksForAnimations animId]
  D --> E1[Duo fight]
  D --> E2[Takes flight]
  D --> E3[Descends]
  D --> E4[Charges]
  D --> E5[Chases away]
  E1 --> F[Task_SetNextAnim]
  E2 --> F
  E3 --> F
  E4 --> F
  E5 --> F
  F -->|suite| D
  F -->|fin| G[Task_EndAfterFadeScreen]
  G --> H[exitCallback]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `DoRayquazaScene()` alloue `sRayScene` puis déréfence immédiatement ses champs sans vérifier que `AllocZeroed()` a réussi: `src/rayquaza_scene.c:1288-1295`. Toute pénurie heap provoque un crash.
- **Critique — confirmé:** `CB2_InitRayquazaScene()` indexe `sTasksForAnimations[sRayScene->animId]` sans valider `animId`: `src/rayquaza_scene.c:1297-1309`. Aucun appelant ne garantit que `animId` est compris dans l’enum; une valeur hors plage lit hors du tableau statique.
- **Critique — confirmé:** plusieurs créateurs stockent des IDs `CreateSprite()` directement dans `gSprites`, et les scènes les utilisent comme opérations composées sans vérifier `MAX_SPRITES`: `src/rayquaza_scene.c:1443-1508,2951-2975`. Les échecs peuvent produire des IDs sentinelles et des gSprites hors tableau via callbacks/encodage.

## 5. Oublis & parties incomplètes
- `sRayScene->unk` est écrit puis jamais lu; `unused[12]` est réservé: `src/rayquaza_scene.c:67-69,1356`.
- Les fins de scène reposent sur plusieurs tâches auxiliaires distinctes sans état d’échec partagé; certaines retournent directement au changement d’animation ou au cleanup sans confirmer les ressources créées.

## 6. Code bizarre / à revoir
- Plusieurs groupes de sprites encodent plusieurs IDs dans un seul `u16` avec décalages 8 bits: `src/rayquaza_scene.c:1499-1508,1918-1927`. Cette convention dépend de `MAX_SPRITES < 256` et devient fragile si l’espace sprite augmente; sur les ports natifs, ce n’est pas une structure typée.
