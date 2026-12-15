# `coord_event_weather.c`

## 1. Carte d'identité
- **Fichiers :** `src/coord_event_weather.c`, `include/coord_event_weather.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non pour le comportement — les modifications d'historique visibles sont surtout la synchronisation amont et le nommage du paramètre `coordEventWeather`; aucune nouvelle branche météo fork n'a été trouvée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce module traduit les identifiants météo des événements de coordonnée de carte vers les modes météo du moteur. Il permet à une zone comme Route 119/120/123, Jagged Pass ou Route 113 de changer immédiatement l'effet météo lorsque le joueur traverse une coordonnée spéciale.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `TryRunCoordEventScript` dans `field_control_avatar.c` détecte un `CoordEvent` sans script, appelle `DoCoordEventWeather(coordEvent->trigger)` puis termine la vérification de l'événement.
- **Structures & état global :** `struct CoordEventWeather` associe un identifiant de coordonnée à un callback sans état. `sCoordEventWeatherFuncs` est une table ROM statique couvrant les treize modes définis par `constants/weather.h`. Les callbacks appellent `SetWeather`, qui modifie l'état météo central partagé par `field_weather.c`/`field_weather_effect.c`.
- **Fonctions clés :** `DoCoordEventWeather` recherche linéairement l'identifiant puis appelle le callback correspondant. Les treize callbacks sont de simples adaptateurs vers `SetWeather(WEATHER_*)`, avec les modes cycliques Route 119/123 conservés.
- **Interactions avec le reste du dépôt :** appelé par [`field_control_avatar.c`](./field_control_avatar.c.md); dépend de [`field_weather.c`](./field_weather.c.md) via `SetWeather` et des constantes `include/constants/weather.h`. Les données de carte utilisent `coord_weather_event` dans les fichiers `data/maps/*/events.inc` et leurs JSON associés.

```mermaid
flowchart TD
    A[CoordEvent reached] --> B[TryRunCoordEventScript]
    B --> C{coordEvent script == NULL?}
    C -- oui --> D[DoCoordEventWeather trigger]
    D --> E[Search sCoordEventWeatherFuncs]
    E --> F[SetWeather WEATHER_*]
    C -- non --> G[Run script normally]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler. Tout identifiant présent dans la table correspond à une constante météo documentée et à un callback; les identifiants inconnus sont silencieusement ignorés sans écrire d'état incohérent.

## 6. Code bizarre / à revoir
Rien à signaler.
