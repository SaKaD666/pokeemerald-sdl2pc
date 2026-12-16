# `clear_save_data_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/clear_save_data_screen.c`, `include/clear_save_data_menu.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration des écritures VRAM directes vers allocations DMA modernes et `LoadBgTiles/LoadBgTilemap`, ajout de `Platform_StoreSaveFile()` après effacement, et suppression des chemins GBA/VRAM legacy. Ces changements sont concentrés aux lignes 150-182.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Cet écran permet d'effacer entièrement la sauvegarde à partir de l'écran titre via la combinaison spéciale vérifiée par `title_screen.c`. Il demande une confirmation Oui/Non, efface tous les secteurs Flash avec `ClearSaveData()`, synchronise l'état de sauvegarde natif dans `platform/sdl2.c`, puis redémarre ou passe en soft reset.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitClearSaveDataScreen()` est installé depuis [title_screen.c:972-978](/home/sakad/Botis/pokeemerald-sdl2pc/src/title_screen.c:972) après détection de la combinaison d'effacement. `SetupClearSaveDataScreen()` prépare les ressources sur deux états `gMain.state`, puis crée `Task_DoClearSaveDataScreenYesNo`.
- **Structures & état global :** `sClearSaveBgTemplates` configure les BG0/BG3; `sClearSaveTextWindow` contient la fenêtre principale et une entrée dummy; `sClearSaveYesNo` configure le menu Oui/Non. L'état persistant utilisé est celui de la mémoire Flash `FLASH_BASE`, mais aucune structure locale n'est conservée dans ce fichier.
- **Fonctions clés :** `CB2_InitClearSaveDataScreen()` démarre l'initialisation multi-frame; `Task_DoClearSaveDataScreenYesNo()` dessine le cadre et crée le Oui/Non; `Task_ClearSaveDataScreenYesNoChoice()` gère A/B et la confirmation; `Task_ClearSaveData()` appelle `ClearSaveData()` puis `Platform_StoreSaveFile()`; `CB2_FadeAndDoReset()` fade puis libère les buffers de fenêtres et lance `DoSoftReset()`.
- **Interactions avec le reste du dépôt :** Appelé par `title_screen.c` via `CB2_InitClearSaveDataScreen()` déclaré dans `clear_save_data_menu.h`. Appelle [`save.c`](../moteur-coeur/save.c.md) pour `ClearSaveData()`, la couche [`platform/sdl2.c`](../couche-sdl2/sdl2.c.md) pour la persistance du fichier, et les modules `window.c`, `menu.c`, `text.c`, `palette.c`, `bg.c` et `dma3_manager.c`.

```mermaid
flowchart LR
  Title[title_screen: combo effacement] --> Init[CB2_InitClearSaveDataScreen]
  Init --> Setup[SetupClearSaveDataScreen]
  Setup --> Task[Task: confirmer Oui/Non]
  Task -->|Oui| Clear[ClearSaveData]
  Clear --> Erase[EraseFlashSector sur tous secteurs]
  Erase --> Store[Platform_StoreSaveFile]
  Store --> Fade[CB2_FadeAndDoReset]
  Fade --> Reset[FreeAllWindowBuffers + DoSoftReset]
  Task -->|Non/B| Fade
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — aucun diagnostic de succès de l'effacement** : `src/clear_save_data_screen.c:108-113` appelle `ClearSaveData()` puis `Platform_StoreSaveFile()` sans tester les retours. `ClearSaveData()` à `src/save.c:108-118` appelle `EraseFlashSector()` mais ignore systématiquement sa valeur de retour. Une erreur d'effacement peut donc être suivie d'un affichage minimal puis d'un soft reset comme si l'effacement avait réussi.
- **Moyenne — échec SDL de persistance invisible** : `src/platform/sdl2.c:770-800` retourne silencieusement si le fichier temporaire ne peut être ouvert, si l'écriture est incomplète ou si `rename()` échoue; `Platform_StoreSaveFile()` ne renvoie aucune valeur à `src/clear_save_data_screen.c:113`. L'utilisateur peut donc redémarrer après une erreur de disque.
- **Faible — allocations graphiques non vérifiées collectivement** : `src/clear_save_data_screen.c:156-181` alloue 0x20 octets et 0x1000 octets séparément, puis écrit leurs données uniquement si le pointeur est non NULL. Une allocation manquante laisse simplement des ressources d'arrière-plan manquantes ou partiellement initialisées, sans annuler l'écran ni afficher une erreur.

## 5. Oublis & parties incomplets
- **Effacement sans état d'attente** : `Task_ClearSaveData()` exécute tout l'effacement synchroniquement dans la task d'une frame, puis passe immédiatement au fade. `ClearSaveData()` parcourt tous les secteurs sans résultat ni message d'attente distinct après la confirmation.
- Aucun `TODO`/`FIXME` ou branche vide n'a été trouvé dans le fichier.

## 6. Code bizarre / à revoir
- **Double dépendance de l'effacement** : `src/clear_save_data_screen.c:110-113` réalise l'effacement mémoire puis appelle explicitement la couche plateforme pour le persister. Ce détail est nécessaire au port, mais aucune valeur de succès n'est exposée à l'écran.
- **Largeurs littérales** : `src/clear_save_data_screen.c:156-169` utilise `0x20`, `0x10`, `0x1000` et `0x800` pour les allocations/tilemaps au lieu de constantes nommées pour la taille graphique.
