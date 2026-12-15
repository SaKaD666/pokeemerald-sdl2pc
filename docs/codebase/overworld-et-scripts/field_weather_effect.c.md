# `field_weather_effect.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_weather_effect.c`, callbacks déclarés via `include/field_weather.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — suppression des chemins GBA résiduels, adaptation des positions des overlays à `DISPLAY_WIDTH`/SDL2, alignement des grilles de pluie et intégration du schéma natif sans garde-fous `PLATFORM_SDL2` (`src/field_weather_effect.c:1024, 1509-1514, 1782, 1991-1994, 2269-2272`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce fichier implémente les variantes visuelles concrètes des météos de l'overworld : nuages, sécheresse, pluie, neige, orage, brouillards horizontal/diagonal, cendres, tempête de sable, ombre et bulles sous-marines. Il fournit les callbacks `InitVars`, `Main`, `InitAll` et `Finish` consommés par la machine d'état centrale de `src/field_weather.c`, ainsi que la sauvegarde/restauration de la météo courante de la map.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `src/field_weather.c:93-109` référence les fonctions exposées ici dans `sWeatherFuncs`. `Task_WeatherInit` appelle `*_InitAll()` après le fondu d'entrée; `Task_WeatherMain` appelle `*_Main()` ou `*_Finish()` selon les transitions. `DoCurrentWeather()` est appelé depuis `src/scrcmd.c:723` et `src/overworld.c:961`; `ResumePausedWeather()` est appelé au retour sur le terrain depuis `src/overworld.c:2331`.
- **Structures & état global :** le fichier partage `gWeather` via `gWeatherPtr` (`include/field_weather.h:16-104`) pour stocker le nombre de sprites, compteurs, offsets, timers et états d'effet. Il possède aussi des données EWRAM pour la météo anormale (`sCurrentAbnormalWeather`, `sUnusedWeatherRelated`, `src/field_weather_effect.c:18-19`) et les tâches temporaires telles que `Task_DoAbnormalWeather`.
- **Fonctions clés :** les familles `Clouds_*`, `Rain_*`, `Snow_*`, `Thunderstorm_*`, `FogHorizontal_*`, `Ash_*`, `Sandstorm_*`, `FogDiagonal_*`, `Drought_*`, `Shade_*` et `Bubbles_*` initialisent, allouent les sprites, mettent à jour les mouvements et nettoient les ressources. `SetSavedWeather()` traduit la météo vers la sauvegarde et met à jour les compteurs de pluie. `DoCurrentWeather()` et `ResumePausedWeather()` gèrent la météo anormale alternant averses/drought.
- **Interactions avec le reste du dépôt :** dépend directement de `src/field_weather.c` pour le registre d'effets, les couleurs de palettes et les transitions; utilise `src/sprite.c`, `src/palette.c`, `src/task.c`, `src/sound.c`, `src/trig.c`, `src/gpu_regs.c` et les tables des sprites/tiles. `src/overworld.c` orchestre son activation lors des chargements de map.

```mermaid
flowchart LR
    Overworld[overworld.c] -->|DoCurrentWeather / ResumePausedWeather| Saved[SetSavedWeather / saved weather]
    Saved --> Main[Task_WeatherMain]
    Main --> Init[Effect InitVars / InitAll]
    Main --> Run[Effect Main / Finish]
    Run --> Sprite[sprite.c]
    Run --> Palette[field_weather.c]
    Main --> Task[task.c]
```

## 4. Défauts, bugs & risques techniques

- Faible — `src/field_weather_effect.c:1601-1603` : `Ash_InitVars()` écrit temporairement `BLDALPHA_BLEND(64, 63)`. Le registre BLDALPHA ne possède que cinq bits par coefficient; `64` et `63` sont hors des valeurs GBA validées. `Weather_SetTargetBlendCoeffs(16, 0, 1)` corrige ensuite la valeur dans `Ash_Main()`, mais cette écriture initiale produit une combinaison invalide dans les frames intermédiaires et entre le stockage SDL2/Vulkan.

## 5. Oublis & parties incomplètes

- `src/field_weather_effect.c:19,2513-2516,2611-2615` : `sUnusedWeatherRelated`, `UnusedSetCurrentAbnormalWeather()` et `SetWeather_Unused()` sont des reliquats inutilisés conservés sans consommateur actif. Ils ne sont pas incomplets fonctionnellement, mais aucun appel public ne les utilise.
- `src/field_weather_effect.c:1339` : `sUnusedData` est un tableau statique sans aucune référence dans ce fichier ou dans le dépôt. C'est du code mort hérité.

## 6. Code bizarre / à revoir

- Faible — `src/field_weather_effect.c:1098-1110,1127-1138` : `weatherGfxLoaded` est affecté deux fois, à la même valeur, dans `Thunderstorm_InitVars()` et `Downpour_InitVars()`; les doublons peuvent être supprimés.
- Faible — `src/field_weather_effect.c:2016-2030` : le bloc de `Sandstorm_InitVars()` teste une branche morte dont la condition est constamment vraie ou fausse selon les constantes? Le commentaire confirme lui-même que le bloc est mort (« Dead code »), mais aucune preuve n'indique un effet attendu. À garder jusqu'à démonstration du contraire.
- Faible — `src/field_weather_effect.c:1601`, `src/field_weather_effect.c:2254` : champs explicitement inutiles `ashUnused` et `data[4] = 0x6730` sont conservés sans lecture ni effet identifié.
