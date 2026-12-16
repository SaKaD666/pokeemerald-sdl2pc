# `reset_rtc_screen.c`

## 1. Carte d'identité
- **Fichiers :** `include/reset_rtc_screen.h`, `src/reset_rtc_screen.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation native 16:9, nouveaux BG helpers SDL2/PC et offsets RTL de l’affichage horaire
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair fournit l’écran secret d’autorisation/reset de l’horloge RTC, accessible depuis l’écran titre par une combinaison spéciale. Il affiche l’heure courante et précédente, demande confirmation, permet de modifier jours/heures/minutes/secondes, puis remet l’RTC à zéro, met à jour l’état sauvegardé lié aux baies et sauvegarde.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `title_screen.c:927-932` appelle `CB2_GoToResetRtcScreen()` après la combinaison `RESET_RTC_BUTTON_COMBO`; ce callback ouvre `CB2_InitResetRtcScreen()`.
- **Structures & état global :** La tâche principale conserve l’état du flux via `tState`/`tSubTaskId`. Les tâches secondaires placent jours/heures/minutes/secondes, confirmation, fenêtre et état terminé dans les champs de task data. `ResetRtcInputMap` décrit les bornes et déplacements du curseur.
- **Fonctions clés :** `Task_ResetRtcScreen()` pilote fade/vérification de sauvegarde/prompt/édition/save/reset/sortie; `Task_ShowResetRtcPrompt()` demande confirmation A/B; `Task_ResetRtc_Init()` initialise les valeurs depuis `gLocalTime`; `Task_ResetRtc_HandleInput()` déplace le curseur et modifie les valeurs; `Task_ResetRtcScreen` appelle `RtcReset()`, `RtcCalcLocalTimeOffset()` et `TrySavingData()`.
- **Interactions avec le reste du dépôt :** utilise les API RTC `RtcCalcLocalTime()`, `RtcReset()`, `RtcCalcLocalTimeOffset()`, la sauvegarde `TrySavingData()`, `gSaveBlock2Ptr->lastBerryTreeUpdate`, `VarSet`, `DisableResetRTC()`, plus les fenêtres, sprites, BG, fade et sons.

```mermaid
flowchart TD
  A[Titre: combinaison reset RTC] --> B[CB2_InitResetRtcScreen]
  B --> C[Task_ResetRtcScreen]
  C --> D{Sauvegarde valide ?}
  D -->|Non| E[Message + sortie]
  D -->|Oui| F[Task_ShowResetRtcPrompt]
  F -->|B| G[Soft reset sans modification]
  F -->|A| H[Task_ResetRtc_Init]
  H --> I[Task_ResetRtc_HandleInput]
  I -->|B| J[Annuler]
  I -->|Confirmer| K[RtcReset + offset + berry update]
  K --> L[TrySavingData]
  L --> M[Message + A + DoSoftReset]
```

## 4. Défauts, bugs & risques techniques
- **Faible — confirmé:** `Task_ResetRtc_Init()` utilise `AddWindow(&sInputTimeWindow)` puis transmet le résultat à `ShowChooseTimeWindow()` sans vérifier `WINDOW_NONE`: `src/reset_rtc_screen.c:515-527`. Une fenêtre inexistante peut être utilisée comme index dans les fonctions fenêtre.
- **Faible — confirmé:** `CreateCursor()` ignore les valeurs retournées par les deux `CreateSpriteAtEnd()` avant de configurer `gSprites[spriteId]` et ses callbacks: `src/reset_rtc_screen.c:326-342`. En cas d’échec, les sprites peuvent être invalides.
- **Faible — confirmé:** `Task_ResetRtc_HandleInput()` calcule `selectionInfo = &sInputMap[selection - 1]` avant les tests B/confirm: `src/reset_rtc_screen.c:458-462`. Avec `SELECTION_NONE` ou toute valeur hors enum, l’index devient négatif/hors tableau avant la sortie normale.

## 5. Oublis & parties incomplètes
- `ResetRtcInputMap.unk` est déclaré et initialisé à zéro mais jamais lu: `src/reset_rtc_screen.c:58-66,128-153`.
- Le fichier ne vérifie pas séparément le succès de `RtcReset()`/`RtcCalcLocalTimeOffset()`; il considère la réinitialisation effectuée puis sauvegarde et affiche `ClockHasBeenReset` sans résultat RTC exploitable.

## 6. Code bizarre / à revoir
- Dans `MoveTimeUpDown()`, les touches gauche/droite sont codées mais la fonction appelante ne fournit que `JOY_REPEAT(DPAD_UP | DPAD_DOWN)`: `src/reset_rtc_screen.c:413-438,507-511`. Les flèches gauche/droite servent aussi à déplacer le curseur, donc les incréments ±10 semblent difficiles ou impossibles sur ce chemin malgré le code.
