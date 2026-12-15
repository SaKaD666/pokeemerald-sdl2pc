# `field_screen_effect.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_screen_effect.c`, `include/field_screen_effect.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — suppression des chemins GBA et des registres matériels directs, buffers `u32` pour scanlines, fenêtres 32/64-bit compatibles écrans larges, règles spécifiques SDL2 dans les effets d'orbe et Flash.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module coordonne les transitions visuelles du terrain : fades noir/blanc, warps ordinaires, porte, plongée, chute, ascenseur, téléportation, contrôles de sortie de carte, écrans Flash/Pyramid et l'effet des orbes rouges/bleus. Il relie aussi le script bytecode à la fermeture/reprise des callbacks et à l'unlocking des contrôles joueur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les commandes script (`scrcmd.c`) appellent `DoWarp`, `DoDiveWarp`, `DoDoorWarp`, `DoFallWarp` et `AnimateFlash`; `field_control_avatar.c`, `field_effect.c` et les scènes spéciales déclenchent les autres warps. Les tâches passent par des machines à états avec `tState`, puis changent `gFieldCallback`, `CB2_LoadMap` ou `ScriptContext_Enable`.
- **Structures & état global :** `sFieldCircleScanlineBuffers[2][DISPLAY_HEIGHT+2]` pilote la fenêtre WIN0 sans `ScanlineEffect` GBA; `sFlashLevelToRadius` associe le niveau de Flash à un rayon. Les tâches utilisent `gTasks[].data` pour positions, radios, états et sauvegarde des registres GPU; plusieurs fonctions lisent/modifient `gPaletteFade`, météo, musique, objets et caméra.
- **Fonctions clés :** les fades `WarpFadeIn/OutScreen`, `FadeInFrom*`; les warps `DoWarp/DoDive/DoDoor/DoFall/...`; les callbacks de sortie `FieldCB_*`; les tâches portes/warp chargent la nouvelle map via `WarpIntoMap`/`CB2_LoadMap`; `AnimateFlash`, `WriteFlashScanlineEffectBuffer` et `UpdateFlashLevelEffect` gèrent la lumière; `Task_OrbEffect` gère l'orbe, le balayage circulaire et la panique/écran.
- **Interactions avec le reste du dépôt :** dépend fortement de `field_door.c`, `field_camera.c`, `overworld.c`, `field_player_avatar.c`, `event_object_movement.c`, `scanline_effect.c`, `palette.c`, `gpu_regs.c`, `bg.c`, `task.c`, `script.c`, `field_weather.c` et `field_effect.c`.

```mermaid
flowchart TD
    A[Script/control/avatar] --> B{Type de warp/effect}
    B --> C[Lock + fade/music]
    C --> D[Task_DoDoorWarp / Task_WarpAndLoadMap / effect]
    D --> E[Animate player/door/weather]
    E --> F{Fade/animation terminée}
    F -- oui --> G[WarpIntoMap + CB2_LoadMap]
    F -- flash/orbe --> H[Update scanline/window/camera]
    G --> I[gFieldCallback: entrée/fade]
    H --> J[EnableScript + Unlock]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `FadeOutOrbEffect` dereférence une tâche optionnelle** (`src/field_screen_effect.c:1245-1249`) : `FindTaskIdByFunc(Task_OrbEffect)` retourne `TASK_NONE` si la tâche orbe n'est plus active, puis `gTasks[taskId].tState = 6` indexe quand même `gTasks`. Comme cette fonction peut être appelée depuis un script spécial après `DoOrbEffect`, un appel hors séquence peut indexer une entrée invalide même si `TASK_NONE` vaut souvent 0xFF.
- **Faible — niveau Flash non borné** (`src/field_screen_effect.c:966-973`, `src/scrcmd.c:609`) : `AnimateFlash` indexe `sFlashLevelToRadius[newFlashLevel]` directement. La commande script lit un octet sans contrôle de borne visible; une valeur supérieure à 8 provoque une lecture hors tableau.

## 5. Oublis & parties incomplètes
- `OnTrainerHillEReaderChallengeFloor()` reste dans `FieldCB_WarpExitFadeFromBlack` mais le commentaire indique que la fonction est toujours fausse (`src/field_screen_effect.c:313`), laissant une condition résiduelle de chemin GBA/defi E-Reader historique.

## 6. Code bizarre / à revoir
- **Faible — buffer scanline portable codé en `u32`** (`src/field_screen_effect.c:51-72`, `793-831`) : le fork utilise une taille différente du chemin GBA supprimé pour couvrir l'écran SDL2 large et les ticks DMA supplémentaires. Le commentaire explique le `DISPLAY_HEIGHT+2`, mais les limites restent une dette spécifique au port.
