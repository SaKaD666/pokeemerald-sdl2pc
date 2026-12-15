# `event_data.c`

## 1. Carte d'identité
- **Fichiers :** `src/event_data.c`, `include/event_data.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — saison système ajoutée par `GetCurrentSeason` (`src/event_data.c:237-241`) avec offset debug via `DebugGetSeasonOffset`; retrait des chemins GBA pour cette fonction.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module centralise les flags, variables temporaires/permanentes/spéciales des scripts, les drapeaux temporaires/journaliers, les habilitations Mystery Event/Gift/Reset RTC et la saison courante. Presque tous les systèmes de script consultent ces fonctions.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitEventData` efface les tables à la création d'une partie. `ClearTempFieldEventData` est appelé au chargement/changement de carte pour nettoyer les temporaires. `ClearDailyFlags` est appelé par les mises à jour journalières RTC. Les commandes script et les systèmes C appellent `VarGet/VarSet/FlagGet/FlagSet/FlagClear` à chaque évènement.
- **Structures & état global :** `gSaveBlock1Ptr->flags` et `vars` contiennent l'état sauvegardé; `sSpecialFlags` contient les flags spéciaux non sauvegardés en RAM; douze variables 0x8000–0x800B plus les pseudo-variables résultat, objet, carte etc. sont EWRAM; `gSpecialVars[]` associe les IDs spéciaux 0x8000–0x8015 à leurs pointeurs dans `data/event_scripts.s`.
- **Fonctions clés :** `GetVarPointer`/`GetFlagPointer` dispatchent sauvegarde ou pseudo-variables/flags; `VarGet/VarSet` lisent ou écrivent les variables; `FlagSet/Clear/Get` manipulent les bits. `InitEventData`, `ClearTempFieldEventData` et `ClearDailyFlags` appliquent les politiques de durée de vie. Les helpers National Pokédex, Mystery Gift/Event et Reset RTC mettent à jour plusieurs états en une opération.
- **Interactions avec le reste du dépôt :** utilisé massivement par [`scrcmd.c`](./scrcmd.c.md), `overworld.c`, `field_tasks.c`, `clock.c`, `secret_base.c`, `new_game.c`, `field_weather.c`, `rtc.c` et les scripts; `GetCurrentSeason` est utilisé par `fieldmap.c` et `field_weather.c` pour recharger les palettes saisonnières.

```mermaid
flowchart TD
    A[Script or C subsystem] --> B{Flag or variable}
    B -- Variable --> C[GetVarPointer]
    C --> D[Save vars or gSpecialVars]
    B -- Flag --> E[GetFlagPointer]
    E --> F[Save flags or sSpecialFlags]
    D --> G[VarGet/VarSet]
    F --> H[FlagGet/Set/Clear]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — bornes absentes pour les IDs spéciaux** (`src/event_data.c:168-173`, `src/event_data.c:202-205`) : `GetVarPointer` accepte tout ID `>= SPECIAL_VARS_START` puis indexe `gSpecialVars[id - 0x8000]` sans maximum 0x8015; `GetFlagPointer` accepte tout ID `>= SPECIAL_FLAGS_START` puis indexe `sSpecialFlags[...]` sans maximum 0x407F. Une variable/flag extérieur peut provoquer une lecture hors tableau. Les constantes réelles définissent les bornes dans `include/constants/vars.h:280-304` et `include/constants/flags.h:1644-1653`.
- **Faible — `VarGet` retourne l'ID comme valeur** (`src/event_data.c:176-182`) : lorsque le pointeur est nul (ID sous `VARS_START`, spécial hors table ou hors branche), `VarGet` retourne `id` au lieu d'une valeur neutre comme `0`. Ce comportement est documenté implicitement par les scripts mais peut masquer un ID invalide comme une vraie valeur de variable.
- **Faible — saison ajoutée dépend de RTC et offset debug** (`src/event_data.c:237-241`) : `(RtcGetSeason() + DebugGetSeasonOffset()) & 3` suppose des deux fonctions des valeurs dont la somme reste convertible en un index 0–3. `RtcGetSeason` retourne normalement 0–3; l'offset est destiné au debug mais n'a pas de borne visible ici.

## 5. Oublis & parties incomplètes
Rien à signaler pour les tables ordinaires. Les pseudos-variables sont centralisées dans `data/event_scripts.s:gSpecialVars` et alignées sur les constantes; les pointeurs dépendants de `gTrainerBattleOpponent_A` restent résolus dynamiquement.

## 6. Code bizarre / à revoir
- **Faible — API de flags retourne toujours `0`** (`src/event_data.c:206-225`) : `FlagSet` et `FlagClear` sont déclarées comme `u8` mais ne retournent jamais autre chose que `0`; les appelants semblent ignorer la valeur, ce qui rend le type historique inutile.
