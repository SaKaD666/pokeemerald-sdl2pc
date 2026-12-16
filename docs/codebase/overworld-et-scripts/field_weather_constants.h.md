# `field_weather.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/field_weather.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — a remplacé les compteurs fixes `20` des overlays météo par une formule SDL2 basée sur 6 colonnes × 4 sprites, puis a supprimé définitivement la variante GBA à 5 colonnes lors du retrait des chemins GBA (`git log` : commit `384bcd962`, puis `a735b6e587`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce petit header fournit les capacités de sprites des effets météo de l'overworld et les états numériques utilisés par la machine de palette/fondus. Il fixe notamment les tailles des tableaux de pluie, nuages, brouillard, cendres, tempête de sable, tourbillons et neige.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le header est inclus par `include/field_weather.h`, puis cette structure publique est utilisée par `src/field_weather.c` et `src/field_weather_effect.c`; `data/event_scripts.s` l'inclut aussi pour les scripts compilés.
- **Structures & état global :** Il définit les constantes de capacité de `struct Weather::sprites`, dont les tableaux sont dimensionnés dans `include/field_weather.h:29-41`. Les états météo/palette sont lus par `src/field_weather.c:114-117,186,253-277,921-1001,1025-1067` et les valeurs de fondu par `FadeScreen()` à `src/field_weather.c:949-961`.
- **Fonctions clés :** Aucun symbole fonctionnel n'est déclaré ici. Les principales fonctions consommatrices sont `FadeScreen()`, `Task_WeatherMain()`, `UpdateWeatherColorMap()` dans `src/field_weather.c`, ainsi que les initialisations/allocation de sprites dans `src/field_weather_effect.c`.
- **Interactions avec le reste du dépôt :** `FIELD_WEATHER_OVERLAY_SPRITES` alimente quatre familles d'effets et le tableau de brouillard/tempête est partagé via `struct Weather`. `MAX_RAIN_SPRITES`, `NUM_CLOUD_SPRITES` et `NUM_SNOWFLAKE_SPRITES` dimensionnent ou limitent les sprites correspondants. `WEATHER_PAL_STATE_*` pilote les états palette, tandis que `FADE_*` est consommé par `FadeScreen()`.

```mermaid
flowchart LR
    A[field_weather_constants.h] --> B[include/field_weather.h: struct Weather]
    A --> C[src/field_weather.c]
    A --> D[src/field_weather_effect.c]
    D --> E[Sprite pools pluie/brouillard/cendres/neige/sable]
    C --> F[États palette + FadeScreen]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les valeurs sont des tailles fixes de tableaux/sprites compatibles avec les allocations natives actuelles; aucune opération de pointeur 32/64 bits n'est ajoutée par ce header.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Faible — `FIELD_WEATHER_OVERLAY_SPRITES` dérive 24 sprites de `FIELD_WEATHER_OVERLAY_COLUMNS * 4` (`include/constants/field_weather.h:6-11`). Cette valeur sert à quatre familles météo distinctes mais ne documente pas explicitement son arrangement 6 colonnes × 4 lignes; l'utilisation dans `src/field_weather_effect.c:1545-1573,1737-1765,1955-1981,2119-2244` confirme toutefois que le nombre est une capacité globale d'overlay, pas un format géométrique unique.
