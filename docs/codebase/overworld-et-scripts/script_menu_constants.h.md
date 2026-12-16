# `script_menu.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/script_menu.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout des trois catégories de bague standard `STDSTRING_MEDICINE`, `STDSTRING_BATTLEITEMS` et `STDSTRING_POWERUP` (30–32) pour le système 8 pochettes/999 objets (`include/constants/script_menu.h:168-170`, commit `5055c623a`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header fournit les identifiants numériques des listes multichoice et des chaînes standard utilisées par les scripts. Les IDs permettent à `multichoice`/`multichoicedefault`/`multichoicegrid` de sélectionner une table préconstruite, tandis que `STDSTRING_*` sélectionne un texte standard pour `bufferstdstring`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ScrCmd_multichoice` lit un octet depuis le script, puis appelle `ScriptMenu_Multichoice` avec cet ID (`src/scrcmd.c:1378-1400`). `DrawMultichoiceMenu` indexe `sMultichoiceLists[multichoiceId]` (`src/script_menu.c:67-116`). `bufferstdstring` utilise `gStdStrings[stdStringId]` via les tables de `src/data/script_menu.h:905-938`.
- **Structures & état global :** Le header ne définit aucune structure. `MULTICHOICE(name)` fabrique une paire `{name, ARRAY_COUNT(name)}`. `MAX_MULTICHOICE_WIDTH` limite la largeur affichée à 28 tuiles et `MULTI_B_PRESSED` vaut 127 pour distinguer l'annulation B du choix script.
- **Fonctions clés :** Les consommateurs importants sont `ScrCmd_multichoice`, `ScrCmd_multichoicedefault`, `ScrCmd_multichoicegrid`, `DrawMultichoiceMenu`, `ScriptMenu_MultichoiceGrid`, `GetLilycoveSSTidalSelection` et `gStdStrings`.
- **Interactions avec le reste du dépôt :** Les IDs alimentent des centaines de scripts de cartes; `src/data/script_menu.h` contient toutes les tables de menus. `src/script_menu.c` implémente les fenêtres/tâches d'entrée. Les nouveaux IDs 30–32 sont consommés par `data/scripts/obtain_item.inc` et alimentent les catégories du fork BetterBag.

```mermaid
flowchart LR
    A[Script bytecode] --> B[ScrCmd_multichoice]
    B --> C[ScriptMenu_Multichoice]
    C --> D[sMultichoiceLists[ID]]
    D --> E[Task_HandleMultichoiceInput]
    F[bufferstdstring] --> G[gStdStrings[STDSTRING_*]]
```

## 4. Défauts, bugs & risques techniques
- Les IDs proviennent d'un octet sans garde locale avant indexation de `sMultichoiceLists` dans `DrawMultichoiceMenu` (`src/script_menu.c:67-116`). Une valeur supérieure à la table peut produire une lecture hors tableau. Ce défaut est déjà recensé dans l'audit global du couple script menu/scrcmd.

## 5. Oublis & parties incomplètes
- Plusieurs `MULTI_UNUSED_*` sont conservés dans la plage 9–92 ainsi que les entrées remplacées S.S. Tidal 89–92 (`include/constants/script_menu.h:25-121`). Elles restent parfois mappées dans `src/data/script_menu.h` à des listes Exit ou à d'anciens contenus; ce ne sont pas des omissions du header tant que leur préservation conserve les IDs historiques.

## 6. Code bizarre / à revoir
- Faible — `MULTI_B_PRESSED` vaut 127, alors que les IDs multic hoice sont des octets; toute valeur inattendue peut donc être confondue avec l'annulation si le script reçoit un résultat externe non contrôlé (`include/constants/script_menu.h:8`, `src/script_menu.c:184-191,301-305`).
- Faible — la table de 114+ IDs combine les listes actives, les slots remplacés et les entrées unused dans un seul namespace séquentiel (`include/constants/script_menu.h:11-134`). Changer/reclasser un ID peut décaler tout le contrat des scripts.
