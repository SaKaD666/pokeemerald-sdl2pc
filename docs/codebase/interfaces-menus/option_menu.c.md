# `option_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/option_menu.c`, `include/option_menu.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — ajout de pages Extra, Shader et Audio; persistance des réglages shader/agbplay dans SaveBlock2; application live des paramètres; adaptation native/affichage du menu.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit l’écran Options du menu principal et centralise les réglages de texte, combat, son, boutons, cadre, autorun, barres de vie/EXP, unités, shader LCD et audio agbplay. Il modifie les tâches locales pendant l’édition puis écrit les valeurs dans `gSaveBlock2Ptr` à la sortie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitOptionMenu` est appelé depuis le menu principal, initialise les BG/fenêtres/palettes puis crée une task avec l’état des options lues de la sauvegarde. `Task_OptionMenuProcessInput` tourne tant que l’utilisateur change les choix. `Task_OptionMenuSave` copie les données vers SaveBlock2 et enchaîne fade-out/retour callback.
- **Structures & état global :** la task contient sélection, vitesse texte, scène/style combat, son, mode boutons, cadre, autorun, vitesses barres, unités et page courante. Les réglages shader/audio sont des états EWRAM séparés; ils sont appliqués live via `LcdShaderParams`/`AgbplayConfig`.
- **Fonctions clés :** `CB2_InitOptionMenu` prépare le rendu; `Task_OptionMenuProcessInput` route les touches selon les quatre pages; `Task_OptionMenuSave` persiste les choix; `OptionMenu_ApplyShaderParams`/`OptionMenu_ApplyAudioParams` restaurent les réglages depuis la sauvegarde au chargement; les fonctions `*_ProcessInput` et `*_DrawChoices` implémentent chaque ligne.
- **Interactions avec le reste du dépôt :** appelé depuis `main_menu.c`; lit/écrit `gSaveBlock2Ptr` dans `global.h`, utilise `GetWindowFrameTilesPal` pour les cadres, `Bg/Gpu/window/palette/task/menu/text` pour le rendu, `Video_SetShaderParams` pour le shader, `agbplay_apply_config` pour l’audio et `save.c` pour restaurer les paramètres au chargement.

```mermaid
flowchart TD
    A[main menu] --> B[CB2_InitOptionMenu]
    B --> C[Init BG/windows/palettes]
    C --> D[Task process input]
    D --> E[General/Extra/Shader/Audio]
    E --> F[Changement live shader/audio]
    E --> G[Changement menu/save task]
    D --> H[Cancel/B]
    H --> I[Task OptionMenuSave]
    I --> J[SaveBlock2]
    J --> K[gMain.savedCallback]
```

## 4. Défauts, bugs & risques techniques
- **État historique sans validation avant index frame/audio.** `CB2_InitOptionMenu` copie directement `optionsWindowFrameType` puis appelle `GetWindowFrameTilesPal` à `src/option_menu.c:503-510,537-546`; `OptionMenu_ApplyAudioParams` borne les réglages audio, mais les autres valeurs chargées ne sont pas toutes bornées avant leur dessin/dispatch. Une sauvegarde corrompue peut provoquer un index hors catalogue de cadres ou de styles.
- **Structures save sur champs compressés sans validation centralisée.** `optionsTextSpeed`, `optionsButtonMode`, `optionsHpBarSpeed`, `optionsExpBarSpeed`, `optionsUnitSystem` sont chargés directement dans des tâches `u8` puis convertis par fonctions qui supposent des plages connues à `src/option_menu.c:537-546,843-854`. Les macros définissent les valeurs attendues mais il n’y a pas de normalisation commune au chargement pour tous les champs.
- **Decode shader borné pour une seule valeur sauvegardée.** `DecodeShaderPercent` valide seulement `[-10,10]`, tandis que les autres lectures shader ne passent pas par une borne locale supplémentaire avant `ApplyShaderParams` à `src/option_menu.c:315-330,323-329`. Les champs `s8` sont décodés et les valeurs résultantes restent normalement 0..20, mais une sauvegarde avec bit/valeur inattendue peut produire un comportement dépendant de la représentation.
- **Tableaux de noms avec index modulo masquent l’invalidité.** `Audio_DrawAllChoices` utilise `% 5`, `% 12` et `% 3` à `src/option_menu.c:279-301`, ce qui cache une valeur hors plage au lieu de la signaler ou de normaliser; ce masque fonctionne tant que les sauvegardes sont invalides mais masque l’origine de corruption.

## 5. Oublis & parties incomplètes
- Rien à signaler dans les fonctions publiques principales: les quatre pages ont un Cancel et les réglages shader/audio ont leurs chemins Reset/Save.

## 6. Code bizarre / à revoir
- La page CurrentPage possède un champ `u8` dans la task mais les quatre pages sont contrôlées par des branches ternaires/nombres magiques; `OPTION_PAGE_COUNT` est utilisé seulement pour les rotations L/R à `src/option_menu.c:580-607`.
- Les choix sont redessinés avec des largeurs et offsets calculés manuellement puis dupliqués entre Général, Extra et les autres pages à `src/option_menu.c:915-1357`.
