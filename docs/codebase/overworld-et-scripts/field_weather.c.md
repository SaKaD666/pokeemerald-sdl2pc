# `field_weather.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_weather.c`, `include/field_weather.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de la teinte jour/nuit et du cycle saisonnier, rechargement des palettes de mapsets lors d'un changement de saison, traitements étendus des fenêtres éclairées et retrait des garde-fous `PLATFORM_SDL2` devenus obsolètes (`src/field_weather.c:5-11, 237-305, 717-839, 1045-1055`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu

Ce fichier est le contrôleur central des effets météo de l'overworld. Il initialise la tâche météo, pilote les transitions entre les types de météo, transforme les palettes de fond et d'objets, gère les fondus, les coins de nuit/jour, les fenêtres éclairées, les saisons et les coefficients de blend. Les animations spécifiques et les allocations de sprites sont fournies par `src/field_weather_effect.c`.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `StartWeather()` est appelé lors du chargement du terrain par `src/overworld.c:2330`; il crée `Task_WeatherInit`, puis la tâche passe à `Task_WeatherMain`. `DoCurrentWeather()`/`ResumePausedWeather()` dans `src/field_weather_effect.c:2617-2652` demandent respectivement la météo courante ou sa reprise. Les commandes script et les écrans spéciaux peuvent changer la météo via `SetWeather()`, `SetNextWeather()` ou les variantes immédiates.
- **Structures & état global :** `gWeather` est un gros état `EWRAM_DATA` contenant les compteurs, sprites, indices de cartes de couleur, coefficients de blend, états de fondu et données propres à chaque météo (`include/field_weather.h:16-104`). `gWeatherPtr` pointe vers cette structure. Les trois tableaux statiques `sUnfadedFieldPaletteWeather`, `sPendingFieldPaletteWeather` et `sDisplayedFieldPaletteWeather` suivent la palette météo de chaque bank de palette BG afin d'appliquer correctement les fast fades, les changes de teinte et les restitutions (`src/field_weather.c:549-552`).
- **Fonctions clés :** `StartWeather()` alloue les palettes/fais les premières initialisations; `Task_WeatherInit` attend le fondu d'écran avant d'appeler les initialisations spécifiques; `Task_WeatherMain` nettoie ou installe la météo cible, met à jour les effets et les palettes. `BuildColorMaps()` construit les tables de contraste et d'obscurcissement; `ApplyColorMap()`/`ApplyColorMapWithBlend()` appliquent météo, jour/nuit et fondus aux palettes; `UpdateWeatherBlend()` anime les coefficients de blend. `GetCurrentWeather()` expose la météo courante au combat et aux scripts.
- **Interactions avec le reste du dépôt :** `src/field_weather_effect.c` fournit les callbacks météo via `sWeatherFuncs`; `src/overworld.c` démarre et met à jour la météo; `src/palette.c`, `src/task.c`, `src/gpu_regs.c`, `src/sprite.c` gèrent les primitives utilisées ici. `src/day_night.c` fournit la teinte courante, les masques de palettes exempte et les couleurs de fenêtres éclairées. `src/scrcmd.c` demande les opérations courantes de météo après chargement des cartes.

```mermaid
flowchart LR
    Overworld[overworld.c] -->|StartWeather| Init[Task_WeatherInit]
    Init --> Main[Task_WeatherMain]
    Main --> Callbacks[sWeatherFuncs]
    Callbacks --> Effects[field_weather_effect.c]
    Main --> Palettes[Palettes et Weather maps]
    Palettes --> DayNight[day_night.c]
    Effects --> Sprites[sprite.c / palette.c]
```

## 4. Défauts, bugs & risques techniques

Aucun défaut critique identifié après lecture et vérification du contexte. Le fichier ne fait pas de suppositions 64 bits dangereuses sur les pointeurs ni ne redimensionne des régions GBA au niveau PC.

## 5. Oublis & parties incomplètes

Rien à signaler. `SetFieldWeather()` et `IsFirstFrameOfWeatherFadeIn()` sont marqués `UNUSED` mais constituent du code explicitement conservé/plage morte héritée, pas une fonction météo active incomplète.

## 6. Code bizarre / à revoir

- Faible — `src/field_weather.c:239-241` : trois variables statiques locales gardent les dernières teintes, fenêtres et état de fondu pour éviter les rafraîchissements; elles ne sont jamais réinitialisées dans `StartWeather()`. Elles sont utilisées comme clés et se corrigent au premier cycle utile, mais leur portée persistante n'est pas évidente et mérite une structure d'état explicitement nommée si ce code évolue.
