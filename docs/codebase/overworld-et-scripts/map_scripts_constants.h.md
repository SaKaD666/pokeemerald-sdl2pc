# `map_scripts.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/map_scripts.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non — comparaison avec `origin/battle` sans différence; l'historique récent n'ajoute que des changements historiques de synchronisation/formatage.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les sept types de scripts spéciaux attachés à une carte. Ces identifiants permettent de trouver, depuis `gMapHeader.mapScripts`, les scripts à exécuter au chargement, à la transition, à la reprise, après un warp, pour les dives, au retour au champ ou à chaque frame.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `asm/macros/map.inc:13-23` encode chaque entrée comme un octet d'identifiant suivi d'un pointeur, ou comme une table de conditions pour les scripts frame/warp. `src/script.c:307-404` parcourt ces données. Les appels sont déclenchés depuis `fieldmap.c`, `overworld.c`, `field_control_avatar.c`, `battle_pyramid.c` et `trainer_hill.c`.
- **Structures & état global :** Les scripts ne sont pas stockés dans une structure C dédiée. `struct MapHeader.mapScripts` est un pointeur vers une liste encodée en octets (`include/global.fieldmap.h:180-185`). Les deux types table utilisent des entrées `varIndex`, `compareValue`, pointeur (`src/script.c:334-359`).
- **Fonctions clés :** `MapHeaderGetScriptTable()` recherche le premier ID, `MapHeaderRunScriptType()` exécute un script simple, `MapHeaderCheckScriptTable()` prend la première condition satisfaite, puis les wrappers `RunOn*` et `TryRun*` exposent les sept phases.
- **Interactions avec le reste du dépôt :** `src/script.c` consomme tous les ordinals. `fieldmap.c` appelle `ON_LOAD`; `overworld.c` appelle les scripts transition, resume, dive, warp et return-to-field; `field_control_avatar.c` teste les tables frame. `asm/macros/map.inc` documente et encode le format des cartes.

```mermaid
flowchart TD
    A[MapHeader.mapScripts] --> B[MapHeaderGetScriptTable: tag]
    B --> C{Type}
    C -->|Simple| D[MapHeaderRunScriptType]
    C -->|Table| E[MapHeaderCheckScriptTable]
    D --> F[RunScriptImmediately]
    E -->|Première condition vraie| F
    G[ON_LOAD/TRANSITION/RESUME/DIVE] --> D
    H[ON_FRAME_TABLE/WARP_TABLE] --> E
```

## 4. Défauts, bugs & risques techniques
- `MapHeaderGetScriptTable()` suppose que la liste possède un terminal nul et parcourt chaque entrée avec `mapScripts += DSIZEPTR + 1` sans vérifier ni longueur disponible ni alignement du tableau généré (`src/script.c:307-324`). Une table de carte malformée peut poursuivre hors tampon jusqu'à rencontrer zéro. C'est un risque de validation des données de map générées, non une cible très probable en conditions normales. Sévérité faible; symbole `MapHeaderGetScriptTable`.

## 5. Oublis & parties incomplètes
Rien à signaler dans les ordinals: les sept constantes ont toutes au moins un wrapper actif et les scripts simples/tables sont utilisés dans les cartes.

## 6. Code bizarre / à revoir
- Faible — les commentaires utilisent une liste numérotée pour les sept phases, avec des ordres 1/2/3/4/5/6/7 dans des sections dont l'ordre naturel est différent (`include/constants/map_scripts.h:6-36`). Cela décrit l'ordre d'exécution mais les constances elles-mêmes utilisent un ordre 1 à 7 indépendant. Le texte reste utile mais est ambigu tant qu'on ne croise pas les points d'appel.
- Faible — deux fautes de commentaire (`exlusively`) et une partie du texte mêle l'ordre opérationnel aux descriptions (`include/constants/map_scripts.h:34`). Risque de maintenance documentaire limité.
