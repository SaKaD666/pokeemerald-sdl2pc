# `time_events.c`

## 1. Carte d'identité
- **Fichiers :** `src/time_events.c`, `include/time_events.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel spécifique au fork n'est identifiable dans les 5 derniers historiques; les modifications visibles sont surtout de renommage/synchronisation amont.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier centralise quelques événements dépendants du temps réel: progression aléatoire de Mirage Island, apparition selon la personnalité du parti, marée de Shoal Cave selon l'heure locale, attente de transition météo et rotation cyclique de l'état Birch.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `clock.c` appelle `UpdateMirageRnd` et `UpdateBirchState` lorsque plusieurs jours se sont écoulés. `UpdateShoalTideFlag` est appelé lors des mises à jour de carte/météo concernées. `WaitWeather` est utilisé comme Task lorsque un effet de terrain attend la fin d'un changement météo.
- **Structures & état global :** utilise les variables `VAR_MIRAGE_RND_H/L`, `VAR_BIRCH_STATE`, `FLAG_SYS_SHOAL_TIDE`, la party du joueur, `gLocalTime` fourni par `rtc.c` et les types de carte/warp via `overworld.c`.
- **Fonctions clés :** `InitMirageRnd` génère un seed 32 bits mais est marquée unused. `UpdateMirageRnd` avance ce seed avec `ISO_RANDOMIZE2` pour chaque jour. `IsMirageIslandPresent` compare le demi-mot haut du seed à une personnalité de Pokémon dans la party. `UpdateShoalTideFlag` calcule la marée selon `gLocalTime.hours`. `UpdateBirchState` ajoute les jours puis réduit modulo 7.
- **Interactions avec le reste du dépôt :** appelé depuis `clock.c`, `overworld.c/fieldmap` et les scripts; dépend de `rtc.c`, `event_data.c`, `pokemon.c`, `random.h`, `field_weather.c`, `script.c`, `task.c` et des constantes de variables/flags.

```mermaid
flowchart TD
    A[RTC/local time update] --> B[clock.c UpdatePerDay]
    B --> C[UpdateMirageRnd]
    B --> D[UpdateBirchState]
    E[Arrivée/Update Shoal Cave] --> F[UpdateShoalTideFlag]
    F --> G[IsMapTypeOutdoors]
    G --> H[RtcCalcLocalTime]
    H --> I[Set/Clear tide flag]
    J[Effet weather] --> K[WaitWeather]
    K --> L[Attendre fin météo]
    L --> M[ScriptContext_Enable]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte. Les index de `tide[]` sont produits par `gLocalTime.hours` de `RtcCalcLocalTime`, dont les valeurs sont normalisées à 0–23 par les fonctions RTC.

## 5. Oublis & parties incomplètes
- `InitMirageRnd` est explicitement commentée unused à `src/time_events.c:25-29`; elle reste une primitive historique pour initialiser le seed sans appel actif vérifié.
- Aucun TODO/FIXME trouvé.

## 6. Code bizarre / à revoir
- Faible — `InitMirageRnd` compose un `u32` via deux appels `Random()` sans masque explicite (`src/time_events.c:26-29`); `Random()` retourne déjà le format attendu par cette combinaison historique, mais l'écriture reste moins lisible que des appels nommés.
