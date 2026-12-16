# `script_menu.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/script_menu.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fork a ajouté trois chaînes standard de catégories d’objets (`MEDICINE`, `BATTLEITEMS`, `POWERUP`) pour le système BetterBag; le reste provient largement du dépôt pret avec commentaires documentant les entrées remplacées ou inutilisées.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier centralise les listes `MenuAction` utilisées par les menus multichoix des scripts, les chaînes standards de scripts, les options de liaison, les PC, les destinations du SS Tidal et plusieurs menus spécialisés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus directement par `src/script_menu.c:22`. Les scripts utilisent les IDs de `include/constants/script_menu.h` via les opcodes dans `src/scrcmd.c`; `ScriptMenu_Multichoice` lit `sMultichoiceLists[multichoiceId]` dans `src/script_menu.c:93-116`.
- **Structures & état global :** `struct MultichoiceListStruct` associe un pointeur vers `const struct MenuAction` et un nombre `u8 count`; `sMultichoiceLists[]` est indexée par les constantes `MULTI_*`. `gStdStrings[]` est indexée par `STDSTRING_*` et utilisée par `bufferstdstring`.
- **Fonctions clés :** `MULTICHOICE(name)` construit `{name, ARRAY_COUNT(name)}`; `DrawMultichoiceMenu` calcule largeur, affiche les actions et initialise l’input; les hooks de PC/Lilycove remplacent dynamiquement leurs choix au lieu d’utiliser des listes statiques.
- **Interactions avec le reste du dépôt :** Dépend des chaînes globales de `strings.h`/`strings.c`, des constantes `MULTI_*`/`STDSTRING_*` et des définitions `MenuAction` de `menu.h`; alimenté par `script_menu.c` et les scripts via `scrcmd.c`.

```mermaid
flowchart LR
    A[Script bytecode] --> B[ScrCmd multichoice/std string]
    B --> C[sMultichoiceLists / gStdStrings]
    C --> D[script_menu.c]
    D --> E[MenuAction / fenetre]
    F[include/constants/script_menu.h] --> C
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les entrées principales de 0 à 113 sont désignées dans `sMultichoiceLists`; les entrées remplacées/dynamiques sont explicitement programmées et la macro calcule les compteurs depuis chaque tableau.

## 5. Oublis & parties incomplètes
- Faible — `src/data/script_menu.h:47`, symbole `MultichoiceList_UnusedAshVendor`: cette liste historique d’articles/corner est conservée mais remplacée par un multichoice défilant, marqué via `MULTI_UNUSED_ASH_VENDOR` dans `include/constants/script_menu.h:47`.
- Faible — `src/data/script_menu.h:785-900`, symbole `sMultichoiceLists`: plusieurs IDs nommés `MULTI_UNUSED_*` ou remplacés pointent vers une liste `Exit` ou restent réservés pour compatibilité de valeurs script; aucun accès fonctionnel actif n’a été identifié pour ces IDs isolés.

## 6. Code bizarre / à revoir
- `src/data/script_menu.h:932-938`, symbole `gStdStrings`: les trois nouvelles entrées du fork (`STDSTRING_MEDICINE`, `STDSTRING_BATTLEITEMS`, `STDSTRING_POWERUP`) sont ajoutées après les entrées Battle Frontier, sans séparation documentaire de la liste standard vs extension BetterBag; la fonctionnalité reste vérifiée par `data/scripts/obtain_item.inc:56-66`.
