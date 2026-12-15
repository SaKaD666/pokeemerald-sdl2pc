# `wallclock.c` / `wallclock.h`

## 1. Carte d'identité
- **Fichiers :** `src/wallclock.c`, `include/wallclock.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (adaptation widescreen `WALLCLOCK_VIEW_OFFSET_X/Y` + `ExpandWallClockBgTilemap`, migration vers `Gfx_ResetLayers` / `Bg_ResetDynamicResources` et `ReserveOamMatrices` / `SetSpriteMatrixHandle` / `GetSpriteMatrixHandle`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente l'écran de l'horloge murale (dans la chambre du joueur) : réglage de l'heure locale RTC au début de partie (`CB2_StartWallClock`) et consultation de l'heure (`CB2_ViewWallClock`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `CB2_StartWallClock()` (`src/wallclock.c:752-783`) et `CB2_ViewWallClock()` (`src/wallclock.c:785-824`) initialisent les graphismes (`LoadWallClockGraphics`), les sprites des aiguilles et indicateurs AM/PM (`CreateWallClockSprites`), puis passent la main à `CB2_WallClock()` (`src/wallclock.c:826-835`).
  - En mode réglage : `Task_SetClock_WaitFadeIn` -> `Task_SetClock_HandleInput` (D-Pad gauche/droite pour tourner les aiguilles, A pour confirmer) -> `Task_SetClock_AskConfirm` -> `Task_SetClock_HandleConfirmInput` -> `Task_SetClock_Confirmed` (`RtcInitLocalTimeOffset`) -> `Task_WallClock_Exit`.
  - En mode lecture : `Task_ViewClock_WaitFadeIn` -> `Task_ViewClock_HandleInput` (mise à jour temps réel via `InitClockWithRtc`, A/B pour quitter) -> `Task_ViewClock_FadeOut` -> `Task_WallClock_Exit`.
- **Structures & état global :**
  - `sClockHandCoords[][2]` (`src/wallclock.c:263-625`) : table de 360 offsets `(x, y)` pour positionner les aiguilles selon l'angle.
  - Données de tâche (`tMinuteHandAngle`, `tHourHandAngle`, `tHours`, `tMinutes`, `tMoveDir`, `tPeriod`, `tMoveSpeed`, `tHandsReserved`).
- **Interactions avec le reste du dépôt :**
  - Utilise `rtc.c` (`RtcCalcLocalTime`, `RtcInitLocalTimeOffset`), `bg.c`, [window.c](window.c.md), `sprite.c`, `palette.c`, `menu.c`, `task.c` et `platform/gfx.h`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **`sUnused[8]` (`src/wallclock.c:144`) :** Tableau statique inutilisé.
- **Duplication `SpriteCB_MinuteHand` / `SpriteCB_HourHand` (`src/wallclock.c:1076-1114`) :** Les deux callbacks sont quasi identiques (seul l'angle lu diffère).
