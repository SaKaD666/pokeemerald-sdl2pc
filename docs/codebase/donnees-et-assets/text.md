# `data/text/`

## 1. Carte d'identité
- **Fichiers :** 36 fichiers `.inc` sous `data/text/`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — les 36 fichiers ont été modifiés/modifiés historiquement par le port/fork dans les textes et noms; un aperçu récent confirme aussi des renommages de labels et corrections de typographie. Certaines sources sont récemment ajoutées, notamment `questionnaire.inc`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce répertoire centralise les chaînes affichées par les scripts et certains systèmes. Il couvre les dialogues de PNJ/entraîneurs, interfaces de Battle Frontier, Concours, Match Call, TV, Mystery Gift, objets, soins, bases secrètes, etc. Les chaînes sont stockées sous forme de labels `.string` inclus dans `data/event_scripts.s` ou référencées par les scripts assembleur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les fichiers sont inclus à l’assemblage de `data/event_scripts.s` dans sa section `.rodata/script_data`; 35 inclusions sont présentes directement dans ce fichier. Les chaînes sont passées aux opcodes `msgbox`, `message`, `bufferstring`, `goto_if_*` ou chargées par les routines C via pointeurs globaux.
- **Structures & état global :** les textes sont principalement des chaînes encodées avec le charmap du jeu, des placeholders `{PLAYER}`, `{STR_VAR_1}`, couleurs, commandes `{CLEAR}`/`{COLOR}`, sauts `\p`, `\l`, `\n` et `\l`, ainsi que des labels nommés `*_Text_*`, `gText_*` ou `MatchCall_Text_*`. Ils sont lus par `script.c`, `scrcmd.c`, les routines texte C et les scripts bytes.
- **Fonctions clés :** les fichiers centraux sont `trainers.inc` (4781 lignes de textes PNJ/entraîneurs), `tv.inc` (2997), `match_call.inc` (2954), `apprentice.inc` (2527), `contest_strings.inc` (772) et `battle_tent.inc`/`cable_club.inc` pour les sous-systèmes liés. `birch_speech.inc` fournit les chaînes du début de partie; `save.inc`, `pc.inc`, `pc_transfer.inc` et `surf.inc` couvrent les actions générales.
- **Interactions avec le reste du dépôt :** inclus depuis [event_scripts.s](../../event_scripts.s); les scripts consommateurs sont dans [scripts.md](scripts.md) et `data/maps/*/scripts.inc`. Les textes sont encodés selon `charmap.txt` et assemblés via la chaîne Make. Certains labels sont définis ailleurs dans `data/event_scripts.s`, notamment les textes de l’écran d’accueil/Mystery Gift; ils restent résolus dans la même unité script globale.

```mermaid
flowchart LR
    A[Scripts: msgbox/message/bufferstring] --> B[Label texte]
    C[data/text/*.inc] --> D[data/event_scripts.s]
    E[Textes dynamiques event_scripts.s] --> D
    D --> F[Script bytecode/rodata]
    F --> G[Script engine]
    G --> H[Fenêtre text/printf du moteur]
```

## 4. Défauts, bugs & risques techniques
- **Rien de confirmé comme défaut bloquant.** Validation croisée des références `msgbox` trouvées dans `data/scripts/` et `data/maps/*/scripts.inc`: les 4433 références sont résolues sauf les références à `gStringVar4`, qui est une variable tampon dynamique définie dans le moteur et non un label `.string`, ainsi que les textes situés dans `data/event_scripts.s` plutôt que dans `data/text/`. Les labels cartographiques vérifiés (`gText_BigHoleInTheWall`, `gText_Sudowoodo_Attacked`, `gText_PlayerHouseBootPC`, `gText_PokemonTrainerSchoolEmail`, `gText_SandstormIsVicious`) sont tous définis dans `data/event_scripts.s:856-949` et inclus dans l’unité finale.

## 5. Oublis & parties incomplètes
- Aucun fichier central `data/text/` ne manque. Les 36 fichiers sont cohérents avec les inclusions observées dans `data/event_scripts.s`.
- Plusieurs entrées sont explicitement « Unused » ou conservent des textes morts (contest_strings, cable_club, battle_tent, contest_painting, match_call). Elles représentent du contenu historique conservé, pas une chaîne active attendue par l’ensemble des scripts.

## 6. Code bizarre / à revoir
- Les fichiers utilisent un mélange de déclarations `::` et `:` pour les labels selon qu’il s’agit de symboles globaux ou de tableaux de textes locaux. `trainers.inc` utilise surtout `:` sur des entrées telles que `Route102_Text_CalvinIntro`; c’est compatible avec les labels textuels locaux mais rend les audits automatisés plus faciles à fausser si ils ne cherchent que `::`.
- Plusieurs textes contiennent des coordonnées, offsets ou colonnes numériques en hexadécimal découpées par `{CLEAR_TO}`/`{CLEAR}` (`battle_tent.inc`, `contest_strings.inc`, `cable_club.inc`). Ce sont des données affichage historiques sensibles au charmap/layout mais pas des omissions détectées.
