# `data/scripts/`

## 1. Carte d'identité
- **Fichiers :** 58 fichiers `.inc` sous `data/scripts/`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — `follower.inc` a été ajouté pour le système de Pokémon followers. D’autres fichiers ont aussi reçu des modifications récentes et des corrections de typographie/texte; les 58 fichiers restent organisés comme tableaux de scripts partagés inclus depuis `event_scripts.s` ou `mystery_gift.s`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce répertoire contient les scripts bytecode partagés qui implantent les nouvelles parties du jeu et les systèmes communs aux cartes: nouvelle partie, objets, soins, menus PC, mouvements de champ, concours, Safari, Battle Frontier, Mystery Gift, followers, etc. Les fichiers sont assemblés dans les sections script_data/rodata du ROM natif ou du port SDL2.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts sont inclus à l’assemblage par `data/event_scripts.s` (49 fichiers), `data/mystery_gift.s` (8 fichiers) et `data/scripts/secret_base.inc` (1 inclusion imbriquée). Chaque entrée `.inc` compile des labels `::` consommés par le script engine à travers les opcodes/macro `asm/macros/event.inc`.
- **Structures & état global :** les fichiers manipulent surtout des variables `VAR_*`, flags `FLAG_*`, objets, local IDs, item IDs, trainer IDs, pointeurs de texte et scripts de mouvements. `gStdScripts` indexe les scripts standards depuis `data/event_scripts.s:580-582`.
- **Fonctions clés :** les blocs centraux comprennent `new_game.inc` pour la partie initiale, `trainer_battle.inc` pour les combats, `players_house.inc` pour l’événement du joueur, `field_move_scripts.inc` pour les capacités de champ, `follower.inc` pour les actions de followers, `secret_base.inc`/`shared_secret_base.inc` pour les bases, `contest_hall.inc` pour les concours, `item_ball_scripts.inc` pour les objets visibles et les fichiers Mystery Gift pour les cadeaux distribués.
- **Interactions avec le reste du dépôt :** inclus depuis [event_scripts.s](../../event_scripts.s), [mystery_gift.s](../../mystery_gift.s) et les scripts de cartes sous `data/maps/*/scripts.inc`; exécutés par `src/script.c`, `src/scrcmd.c` et les callbacks du moteur de cartes. Les textes associés sont principalement situés dans `data/text/` et les constantes dans `include/constants/`.

```mermaid
flowchart LR
    A[Map JSON/header] --> B[Pointeur *_MapScripts]
    C[data/scripts/*.inc] --> D[data/event_scripts.s]
    E[gifts *.inc] --> F[data/mystery_gift.s]
    D --> G[Script bytecode .rodata/script_data]
    F --> G
    B --> H[Script engine src/script.c]
    G --> H
    H --> I[scrcmd.c / map tasks]
```

## 4. Défauts, bugs & risques techniques
- **Script Trainer Hill dépend d’un octet suivant en mode BUGFIX désactivé.** `data/scripts/trainer_hill.inc:14-20` définit `TrainerHill_1F_EventScript_DummyOnWarp` sans `end` hors `#ifdef BUGFIX`. Le commentaire affirme que le byte suivant peut être interprété comme la commande `end`; ce fonctionnement repose sur une propriété accidentelle du parser/script layout plutôt que sur une fin explicite. Dans une variante où le byte suivant change ou si la compilation enlève le bon alignement, le script peut continuer dans `TrainerHill_OnFrame` ou une autre zone. Le symbole est `TrainerHill_1F_EventScript_DummyOnWarp`.
- **Fallback historique absent dans quelques scripts de systèmes.** Plusieurs fichiers déclarent explicitement des scripts inutilisés ou laissés pour compatibilité, par exemple `CaveOfOrigin` (`data/scripts/cave_of_origin.inc:1`) et `RecordMix` (`data/scripts/record_mix.inc:1`). Ils ne représentent pas automatiquement un défaut runtime tant qu’ils ne sont pas appelés.

## 5. Oublis & parties incomplètes
- Plusieurs fichiers contiennent des scripts marqués « Unused », « Never reached » ou « Functionally unused »; ils sont conservés pour compatibilité/ROM mais ne sont pas des chemins actifs vérifiés (exemples `day_care.inc:235-252`, `contest_hall.inc:149-1638`, `trainer_hill.inc:56`).
- Aucun `TODO` ou `FIXME` explicite n’a été trouvé dans les 58 fichiers. Les commentaires `Unused` décrivent donc surtout du code mort historique, pas des chantiers visibles.

## 6. Code bizarre / à revoir
- `trainer_hill.inc:16-20` contient un `#ifdef BUGFIX` dont le comportement hors BUGFIX exploite explicitement le premier byte suivant comme une commande `end` implicite. C’est un hack historique fragile à réécrire avec un `end` explicite.
- `follower.inc` ajoute plusieurs macros assembleur locales comme `playfirstmoncry`, `bufferlivemonnickname` et `emote` puis appelle des symboles `ScrFunc_*` (`data/scripts/follower.inc:14-69`). Ces hooks sont propres au fork et doivent rester cohérents avec les implémentations natives correspondantes si le port SDL2 ou la configuration followers est modifiée.
- Un grand nombre de scripts sont conservés malgré leur annotation « unused »; la dette est surtout documentaire, mais les 58 fichiers mélangent chemins actifs, compatibilité, leftovers et nouvelles fonctionnalités fork.
