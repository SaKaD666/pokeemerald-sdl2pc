# `safari_zone.c`

## 1. Carte d'identité
- **Fichiers :** `src/safari_zone.c`, `include/safari_zone.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — seul le fork est natif/SDL2; aucune modification fonctionnelle notable identifiée dans `git log -p -n 5` sur ces deux fichiers.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère l'état global de la Safari Zone: entrée/sortie, compteur de pas, nombre de Safari Balls, statistiques de capture et activations des mangeoires à Pokéblocs. Il raccorde aussi la fin d'un combat Safari aux scripts de sortie, aux retours sur la carte et à la comptabilisation des captures/lancers.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `EnterSafariMode()` est appelé par le script d'entrée de Route 121. Chaque pas du joueur appelle `SafariZoneTakeStep()` depuis `field_control_avatar.c`. Les combats configurent `CB2_EndSafariBattle()` comme callback depuis `battle_setup.c`; la retraite passe par `SafariZoneRetirePrompt()` depuis `start_menu.c`.
- **Structures & état global :** `gNumSafariBalls`, `sSafariZoneStepCounter`, `sSafariZoneCaughtMons`, `sSafariZonePkblkUses` sont en EWRAM. Jusqu'à dix `PokeblockFeeder` sont conservés avec coordonnées carte, durée de vie et Pokébloc copié.
- **Fonctions clés :** `EnterSafariMode/ExitSafariMode` initialisent ou réinitialisent l'état et les mangeoires; `SafariZoneTakeStep` décrémente les compteurs et déclenche le script « temps écoulé »; `CB2_EndSafariBattle` comptabilise les résultats et traite trois cas de sortie; `SafariZoneActivatePokeblockFeeder` place un Pokébloc au devant du joueur; les fonctions `Get...Feeder` recherchent une mangeoire devant ou à moins de cinq cases.
- **Interactions avec le reste du dépôt :** dépend de `battle.c`, `field_control_avatar.c`, `overworld.c`, `battle_setup.c`, `pokeblock.c`, `start_menu.c`, `event_data.c`, `tv.c` et des scripts Safari sous `data/`. Aucun changement de la structure de sauvegarde n'est effectué.

```mermaid
flowchart TD
    Entrance[Script entrée] --> Enter[EnterSafariMode]
    Enter --> Steps[SafariZoneTakeStep]
    Steps -->|500 pas| TimesUp[Script times up]
    Steps --> Feeders[DecrementFeederStepCounters]
    Menu[start_menu] --> Retire[RetirePrompt]
    Battle[battle_setup] --> End[CB2_EndSafariBattle]
    End -->|capturé/boules| Field[Retour carte/scripts]
    Pokeblock[pokeblock.c] --> Activate[SafariZoneActivatePokeblockFeeder]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/safari_zone.c:75-89`, symbole `SafariZoneTakeStep`: `sSafariZoneStepCounter` est décrémenté sans garde sous zéro. Si la flag ou le script de fin ne quitte pas immédiatement ce chemin, un second appel après valeur zéro transforme le compteur `u16` en `0xFFFF`, empêchant un nouveau déclenchement à zéro jusqu'à une longue souscription.
- Moyenne — `src/safari_zone.c:203-227`, symbole `SafariZoneActivatePokeblockFeeder`: `pkblId` n'est pas vérifié avant `gSaveBlock1Ptr->pokeblocks[pkblId]`. Une valeur spéciale externe invalide peut lire hors du tableau Pokébloc.
- Moyenne — `src/safari_zone.c:52-57`, symbole `gNumSafariBalls`: chaque entrée remet les balles à 30 sans vérifier si `FLAG_SYS_SAFARI_MODE` était déjà actif; une reentrée directe peut écraser l'état courant. Le chemin script normal semble éviter ce cas, mais il n'est pas garanti localement.

## 5. Oublis & parties incomplètes
- Faible — `src/safari_zone.c:133-151,163-193`, fonctions `GetPokeblockFeederInFront`/`SafariZoneGetPokeblockInFront`: certaines routines sont commentées unused ou ne sont pas référencées depuis les scripts actifs. Elles restent conservées pour des fonctions historiques.
- Faible — `src/safari_zone.c:226-252`, symboles `DecrementFeederStepCounters`, `GetInFrontFeederPokeblockAndSteps`: la seconde routine est explicitement unused et ne présente aucune consommation active identifiée.

## 6. Code bizarre / à revoir
- `src/safari_zone.c:119-151,163-193`, symboles rechercheur: les recherches retournent `-1` dans une variable spéciale tandis que les fonctions vérifient ensuite `0xFFFF`; cela dépend du type exact de `gSpecialVar_Result` et masque l'invariant sur une constante nommée.
- `src/safari_zone.c:208-215`, symbole `SafariZoneActivatePokeblockFeeder`: une entrée libre est identifiée par `mapNum == 0 && x == 0 && y == 0`; ce test peut confondre une mangeoire réellement placée à l'origine avec une cellule libre selon les cartes où `(0,0)` est valide.
