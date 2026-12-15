# `fldeff_sweetscent.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_sweetscent.c`, API déclarée dans `include/fldeff.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — adaptation du masque de palette du joueur aux APIs étendues via `GetSpritePaletteHandle()`/`ObjPaletteMask()` (`src/fldeff_sweetscent.c:67-68,86-87`) et gestion explicite des échecs de tâches.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce fichier orchestre le mouvement Champ Doux Parfum : préparation du callback depuis le menu, fondu rouge des palettes, temporisation, tentative de rencontre sauvage et récupération des couleurs/weather dans le cas d'échec. Il renvoie ensuite au script de réussite ou d'échec via les scripts de terrain.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `SetUpFieldMove_SweetScent()` installe directement `FieldCallback_SweetScent` dans `gPostMenuFieldCallback`. `FldEff_SweetScent()` est démarré par l'effet de champ, place la météo en fondu écran sortant et crée une tâche Field Move. `StartSweetScentFieldEffect()` crée la tâche de rencontre et lance le fondu rouge.
- **Structures & état global :** utilise `gTasks` pour la tâche principale et pour le compteur jusqu'à 64 frames, `gPaletteFade`, `gPlttBufferUnfaded/Faded`, `gPaletteDecompressionBuffer`, `gSprites` pour exclure la palette du joueur, l'état météo via `gWeather` et les scripts globaux.
- **Fonctions clés :** `TrySweetScentEncounter()` attend la fin du fondu, applique temporairement un blend rouge, puis appelle `SweetScentWildEncounter()`. En échec, elle inverse le fondu et appelle `EventScript_FailSweetScent`; en réussite, elle détruit la tâche et laisse la transition battle prendre le relais. `FailSweetScentEncounter()` restaure les palettes sauvegardées et remet la météo à l'état idle.
- **Interactions avec le reste du dépôt :** dépend de `src/wild_encounter.c:697+` pour la détection/génération sauvage, `src/field_weather.c:1302-1310` pour pause/restauration météo, `src/palette.c` pour le fondu, `src/mirage_tower.c` pour les effets pulse, `src/fldeff_rocksmash.c` pour les tâches Field Move communes et `src/party_menu.c`/`src/field_effect.c` pour le déclenchement.

```mermaid
flowchart LR
    Menu[SetUpFieldMove_SweetScent] --> Callback[FieldCallback_SweetScent]
    Callback --> Field[FldEff_SweetScent]
    Field --> MoveTask[Task_DoFieldMove_Init]
    MoveTask --> Start[StartSweetScentFieldEffect]
    Start --> Fade[NormalPaletteFade red]
    Fade --> Try[TrySweetScentEncounter]
    Try -->|wild found| Battle[SweetScentWildEncounter / Battle]
    Try -->|none| Fail[FailSweetScentEncounter]
    Fail --> Restore[Restore palette + weather + script]
```

## 4. Défauts, bugs & risques techniques

- Faible — `src/fldeff_sweetscent.c:54-64` : la détection de saturation utilise `taskId == 0 && gTasks[0].isActive`, comme les autres modules modifiés. Si `CreateTask()` échoue alors que l'emplacement 0 est occupé, elle distingue l'échec; mais cette logique duplique l'ambiguïté de `CreateTask` et peut être remplacée par `TASK_NONE` si le backend évolue.
- Faible — `src/fldeff_sweetscent.c:73-95` : `TrySweetScentEncounter()` mélange l'attente du fondu, le red blend et le counter 64. Si une palette externe ou un écran battle devient active pendant la fenêtre, le passage à l'événement sauvage reste piloté par les callbacks globaux sans garde de contexte.

## 5. Oublis & parties incomplets

Rien à signaler. Le cas de tâche initiale et le chemin d'échec restaurent explicitement météo, palette et scripts.

## 6. Code bizarre / à revoir

- Faible — `src/fldeff_sweetscent.c:64-69` : sauvegarde la palette dans `gPaletteDecompressionBuffer` puis copie vers `gPlttBufferFaded/Unfaded`, avant le fondu. Cette technique globale doit rester synchronisée avec les autres utilisateurs du buffer; aucune vérification de réentrance n'est faite.
