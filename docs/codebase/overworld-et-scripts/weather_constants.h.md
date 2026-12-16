# `weather.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/weather.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non pour le contenu fonctionnel — l'historique fork ne montre qu'une synchronisation de merge et du nettoyage de formatage; les constantes et commentaires proviennent des versions amont `pret`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header centralise les identifiants numériques utilisés pour les modes météo de l'overworld, les identifiants distincts des événements de coordonnée météo et les emplacements encodés des événements météorologiques anormaux de Terra Cave et Marina Cave.

Il fournit une nomenclature commune à `src/field_weather.c`, `src/field_weather_effect.c`, `src/coord_event_weather.c`, `src/region_map.c`, `src/overworld.c`, les scripts et les données de carte.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** macros incluses lors des compilations C/headers et constantes lues à la génération des données; aucune exécution autonome.
- **Structures & état global :** aucune structure ni variable globale; définit uniquement des ordinals via `#define`. Les valeurs 0–15 représentent les modes internes de la météo; les valeurs 20–21 représentent les cycles Route 119 et Route 123. Les valeurs 16–19 sont volontairement absentes pour préserver les ordinals historiques.
- **Fonctions clés :** `WEATHER_*` est consommé par `SetWeather()`, `SetNextWeather()` et les callbacks `sWeatherFuncs` de `src/field_weather.c:95-107`; `COORD_EVENT_WEATHER_*` est traduit vers `WEATHER_*` par `src/coord_event_weather.c:28-105` et `src/field_weather.c:1216-1246`; `ABNORMAL_WEATHER_*` encode les emplacements anormaux pour les scripts, cartes de région et événements, tandis que `ABNORMAL_WEATHER_NONE` représente l’absence d’emplacement.
- **Interactions avec le reste du dépôt :** en amont, les macros sont utilisées par `overworld.c`, `field_control_avatar.c`, `field_specials.c`, `scrcmd.c`, `region_map.c`, `wild_encounter.c`, les commandes battle et les scripts `.inc`; en aval, `field_weather_effect.c:2676-2694` résout les modes cycliques et normaux vers la météo effectivement courante.

```mermaid
flowchart LR
    Maps[coord_weather_event / scripts] --> Coord[COORD_EVENT_WEATHER_*]
    Coord --> Translator[coord_event_weather.c / field_weather.c]
    Translator --> Internal[WEATHER_*]
    Internal --> Weather[field_weather.c / field_weather_effect.c]
    Abnormal[ABNORMAL_WEATHER_*] --> Region[region_map.c]
    Abnormal --> Scripts[data/scripts/abnormal_weather.inc]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des consommateurs contextuels.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/weather.h:8,13-14` : `WEATHER_SNOW`, `WEATHER_FOG_DIAGONAL` et `WEATHER_UNDERWATER` sont explicitement marqués unused, mais restent définis pour préserver les ordinals historiques. Ils ne constituent pas des implémentations manquantes du header.
- Faible — `include/constants/weather.h:19-21` : `WEATHER_ABNORMAL` et les cycles 119/123 sont des modes spéciaux non représentés directement dans `sWeatherFuncs` de `src/field_weather.c:95-107`; ils sont résolus ailleurs par `GetWeatherForTransition` dans `src/field_weather_effect.c:2676-2694`, conformément au modèle prévu.

## 6. Code bizarre / à revoir
- Faible — `include/constants/weather.h:23-38` : les identifiants d’événements de coordonnée sont un namespace séparé des identifiants internes, notamment `COORD_EVENT_WEATHER_*` 1–11 contre `WEATHER_*` 1–15. La convention est documentée dans le header mais aucune validation compile ne peut empêcher une confusion future entre les deux familles.
- Faible — `include/constants/weather.h:43-68` : les emplacements anormaux sont encodés comme une plage arithmétique 1–16 plutôt qu’une structure ou enum; ce format est stable et adapté aux index historiques de `src/region_map.c:184-199`, mais reste fragile si des emplacements sont insérés.
