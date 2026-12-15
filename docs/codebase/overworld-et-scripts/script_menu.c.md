# `script_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/script_menu.c`, `include/script_menu.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — plusieurs ajustements SDL2/16:9 ont été retirés ou remplacés: largeur native large, positionnement du start menu et remplissage 64×32 pour les chemins adaptés.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les menus invoqués par les scripts: choix simples, choix avec défaut, grilles, Oui/Non, sélection PC, destinations du S.S. Tidal, menu PokeNav tutoriel et fenêtres d'image Pokémon. Il convertit les résultats en `gSpecialVar_Result` puis réactive le contexte script.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les commandes script `yesnobox`, `multichoice`, `multichoicedefault`, `multichoicegrid`, `showmonpic` et `hidemonpic` appellent ces fonctions depuis `src/scrcmd.c:1365-1485`; les scripts mettent le contexte en pause jusqu'au choix.
- **Structures & état global :** `sProcessInputDelay` temporise l'input. `sLilycoveSSTidalSelections[7]` mémorise les destinations disponibles. Les tableaux de menus sont déclarés dans `src/data/script_menu.h` et les valeurs publiques dans `include/constants/script_menu.h`.
- **Fonctions clés :** `ScriptMenu_Multichoice*` créent une fenêtre et une tâche d'entrée; `ScriptMenu_YesNo` utilise le menu Oui/Non standard; `ScriptMenu_MultichoiceGrid` construit une grille; `ScriptMenu_ShowPokemonPic` crée le sprite Pokémon dans une fenêtre, puis `ScriptMenu_HidePokemonPic` programme sa destruction.
- **Interactions avec le reste du dépôt :** Appelé par `scrcmd.c`, avec les services menu/fenêtre/BG, `gSpecialVar_Result`, les flags/saveblocks et les sprites. Le menu PC utilise `apprentice.c`/`hof_pc.c` seulement indirectement via les données du jeu.

```mermaid
sequenceDiagram
  participant Scr as Script bytecode
  participant SM as script_menu
  participant Task as Tâche input
  participant Menu as menu/window/sprite
  Scr->>SM: ScriptMenu_*
  SM->>Scr: ScriptContext_Stop()
  SM->>Menu: Créer fenêtre/tâche
  Task->>SM: sélection
  SM->>Scr: gSpecialVar_Result + ScriptContext_Enable()
```

## 4. Défauts, bugs & risques techniques
- **Risque moyen confirmé — division par zéro dans les grilles :** `ScriptMenu_MultichoiceGrid` calcule `rowCount = count / columnCount` dans `src/script_menu.c:209-247` sans vérifier que `columnCount` est non nul. Cette valeur vient directement d'un octet script dans `src/scrcmd.c:1427-1437`; une donnée malveillante ou corrompue peut provoquer une division par zéro.
- **Risque moyen confirmé — IDs de menu non bornés :** `DrawMultichoiceMenu` et `ScriptMenu_MultichoiceGrid` indexent `sMultichoiceLists[multichoiceId]` dans `src/script_menu.c:67-76,209-247`. L'ID vient d'un octet script sans vérification. Hors tableau, lecture hors bornes ou tailles incohérentes possibles.
- **Risque faible confirmé — allocation Sprite non vérifiée :** `ScriptMenu_ShowPokemonPic` vérifie `MAX_SPRITES` dans `src/script_menu.c:576-597`, mais pas les dimensions/coordonnées `x`, `y` ni la largeur de la fenêtre fixe 8×8. Des paramètres script extrêmes peuvent sortir l'image/fenêtre hors écran.

## 5. Oublis & parties incomplètes
- `IsScriptActive` est explicitement hors usage actuel et reste une fonction publique sans appel externe visible dans `src/script_menu.c:145-154`.
- `InitMultichoiceNoWrap` reçoit `unusedCount` mais ne l'utilise pas dans `src/script_menu.c:689-700`; c'est un résidu d'API.

## 6. Code bizarre / à revoir
- `DisplayTextAndGetWidthInternal` utilise un tampon local de 64 octets avec `StringExpandPlaceholders` sans transmettre de capacité dans `src/script_menu.c:736-741`; le bon fonctionnement suppose que tous les textes restent sous cette limite.
- Plusieurs fonctions de menu dupliquent la création de tâche/fenêtre mais centralisent déjà une partie des styles via `InitMultichoiceCheckWrap`; le code reste dense sur 776 lignes.
