# `clock.c`

## 1. Carte d'identité
- **Fichiers :** `src/clock.c`, `include/clock.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de `InitWallClockFromRtc` (`src/clock.c:88-94`) pour remplacer le réglage initial de l'horloge par une insertion de pilete dans `data/scripts/players_house.inc`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce module initialise les événements temporels du jeu et met à jour, à intervalles périodiques ou lors de changements de carte, les systèmes quotidiens/berrières dépendants de l'heure RTC. Il relie aussi le minigame horloge mural à l'état de sauvegarde et, dans le fork, fournit un chemin qui initialise l'heure depuis le RTC directement.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoTimeBasedEvents` est appelé par `overworld.c`, `field_tasks.c`, et l'opcode script `dotimebasedevents`. `StartWallClock` est appelé par le script spécial `StartWallClock`; son callback de retour exécute `InitTimeBasedEvents`. `InitWallClockFromRtc` est appelé directement par `data/scripts/players_house.inc:108` après le changement du fork.
- **Structures & état global :** utilise `gLocalTime`, `gSaveBlock2Ptr->lastBerryTreeUpdate`, `VAR_DAYS`, `FLAG_SYS_CLOCK_SET`, les flags quotidiens et les fonctions de mise à jour météo, TV, Dewford, Pokerus, Mirage, Birch, Frontiers et Shoal. `localTime` est calculé via la couche RTC.
- **Fonctions clés :** `InitTimeBasedEvents` active l'horloge, calcule l'heure locale et initialise le timestamp des arbres/compteur de jours. `DoTimeBasedEvents` calcule puis met à jour les événements journaliers/minutés hors Centre Pokémon. `UpdatePerDay` applique une fois les changements pour tous les jours écoulés. `UpdatePerMinute` calcule les minutes écoulées depuis la dernière mise à jour des baies. `InitWallClockFromRtc` prend l'heure RTC courante et initialise l'offset local.
- **Interactions avec le reste du dépôt :** dépend de [`rtc.c`](../moteur-coeur/rtc.c.md), `wallclock.c`, `overworld.c`, `field_tasks.c`, `berry.c`, `dewford_trend.c`, `time_events.c`, `tv.c`, `field_weather.c`, `lottery_corner.c` et des scripts maison/horloge. Ces modules reçoivent les effets induits après les mises à jour.

```mermaid
flowchart TD
    A[Map/task/script trigger] --> B{Clock set and outside PC?}
    B -- non --> C[No time update]
    B -- oui --> D[RtcCalcLocalTime]
    D --> E[UpdatePerDay]
    D --> F[UpdatePerMinute]
    E --> G[Flags, trend, TV, weather, Pokerus...]
    F --> H[BerryTreeTimeUpdate]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- **Faible — retour en arrière du RTC** (`src/clock.c:44-52`) : `UpdatePerDay` ignore toute diminution de `localTime->days` tant que `VAR_DAYS` reste supérieur. Une horloge ajustée en arrière ou une RTC corrigée ne provoque donc pas de mises à jour « journalières » immédiates; elle attend que le compteur retrouve/ dépasse la valeur enregistrée. C'est un comportement défensif possible contre les boucles de temps, mais il n'est pas documenté et peut retarder une synchronisation légitime.

## 5. Oublis & parties incomplètes
- Le TODO dans `include/clock.h:3` (« time of day and seconds in a day defines ») reste une dette documentaire/minigame et ne correspond pas à une fonction manquante identifiée.
- Aucun `TODO`/`FIXME` actif autour des fonctions de mise à jour.

## 6. Code bizarre / à revoir
- Rien à signaler.
