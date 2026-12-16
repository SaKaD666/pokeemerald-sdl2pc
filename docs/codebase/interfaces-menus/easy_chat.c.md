# `easy_chat.c`

## 1. Carte d'identité
- **Fichiers :** `src/easy_chat.c`, `include/easy_chat.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — le port SDL2 supprime les variantes GBA, élargit les tilemaps BG à une taille complète 32×32/64×32 selon les buffers, ajuste les bases de tuiles, positions fenêtres/sprites et remplace certains chargements par des chemins de décompression/recopie natifs à 16:9. La logique métier Easy Chat reste principalement héritée de pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente l'écran Easy Chat complet : profils, paroles de combat, courrier, paroles de barde, interviews, tendances Dewford, questions du quiz Lilycove, concours et autres phrases à mots. Il gère le mode groupes, le mode alphabétique, la sélection de mots, les confirmations, la saisie clavier/curseurs, les titres et instructions, ainsi que la conversion des mots encodés en texte affichable. Il fournit aussi les utilitaires de génération, déverrouillage et validation des mots Easy Chat utilisés ailleurs dans le dépôt.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoEasyChatScreen` crée une tâche `Task_InitEasyChatScreen`, règle `gMain.callback2` sur `CB2_EasyChatScreen` et initialise la machine en plusieurs frames. `Task_EasyChatScreen` orchestre fade-in, entrée/sortie et les fonctions UI. `ExitEasyChatScreen` libère les trois états, restaure le callback principal fourni et masque la VBlank dédiée.
- **Structures & état global :** trois structures allouées en `EWRAM`/heap : `sEasyChatScreen` pour l'édition courante, `sScreenControl` pour fenêtres, curseurs, scrolling et buffers tilemap, `sWordData` pour groupes/mots déverrouillés. Le header expose aussi les dimensions de cadres, les templates d'écran et les unions group/mots. Les buffers `bg1TilemapBuffer` et `bg3TilemapBuffer` sont dimensionnés `BG_SCREEN_SIZE` pour le fork SDL2.
- **Fonctions clés :**
  - `DoEasyChatScreen`, `ShowEasyChatScreen`, `InitEasyChatScreen` : sélection du type, préparation des mots, allocation/chargement et démarrage de la UI.
  - `HandleEasyChatInput*`, `TryConfirmWords`, `DoQuizButton` : états clavier, sélection, prompts, quiz et sortie.
  - `LoadEasyChatScreen`, `BufferFrameTilemap`, `PrintCurrentPhrase` : chargement des BGs, cadres de phrase, texte et tilemaps 16:9/SDL2.
  - `SetUnlockedEasyChatGroups`, `SetUnlockedWordsByAlphabet`, `SetSelectedWordGroup*` : calcul des groupes/mots disponibles.
  - `CopyEasyChatWord`, `ConvertEasyChatWordsToString`, `IsEasyChatWordInvalid`, `IsBardWordInvalid` : validation et conversion des mots encodés.
  - `GetRandomEasyChatWordFromGroup`, `GetRandomEasyChatWordFromUnlockedGroup`, `UnlockRandomTrendySaying` : génération et déverrouillage Trendy Sayings.
- **Interactions avec le reste du dépôt :** appelé depuis `party_menu.c`, `lilycove_lady.c`, les scripts `ShowEasyChatScreen` et les écrans TV/concours. Les utilitaires sont consommés par `new_game.c`, `battle_tower.c`, `tv.c`, `mail.c`, `dewford_trend.c`, `mauville_old_man.c` et les données Easy Chat. Dépend fortement de `task.c`, `main.h`, `sprite.c`, `bg.c`, `window.c`, `palette.c`, `dma3_manager.c`, `text_window.c`, `data/easy_chat/*` et des constantes `constants/easy_chat.h`.

```mermaid
flowchart LR
    A[Callers / scripts] --> B[DoEasyChatScreen / ShowEasyChatScreen]
    B --> C[Task_InitEasyChatScreen]
    C --> D[WordData + Screen + Control allocations]
    D --> E[SDL2/BG/GFX loading]
    E --> F[Task_EasyChatScreen input loop]
    F --> G[Keyboard or word selection]
    G --> H[Phrase mutation and validation]
    H --> I[Confirm/exit callback]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `src/easy_chat.c:4705-4707,4745-4750,4904-4910,4998-5005,5043-5050` — création de sprites —** `CreateMainCursorSprite`, `CreateRectangleCursorSprites`, `CreateSideWindowSprites`, `CreateScrollIndicatorSprites` et `CreateStartSelectButtonSprites` prennent l'ID retourné sans vérification uniforme ou traitent seulement certains IDs; `gSprites[spriteId]` peut être indexé avec `MAX_SPRITES` lors d'une saturation du pool. `CreateScrollIndicatorSprites` peut ensuite déréférencer des pointeurs restés NULL dans `HideScrollIndicators`.
- **Faible — `src/easy_chat.c:5648-5657` — `InitEasyChatPhrases` —** hors `UBFIX`, la boucle originale écrit 64 fois dans `unlockedTrendySayings` alors que l'objet est le champ de la sauvegarde; le commentaire du fichier indique que le tableau est censé avoir 64 bits mais que 64 octets sont réellement touchés. Avec les dimensions actuelles ou des builds modernes, ce chemin devient moins sûr; le build actif fixe la taille via `UBFIX`.
- **Faible — `src/easy_chat.c:1514-1516,1524-1525,1529-1530,1538-1539,1547-1548` — indices externes —** certains types sont indexés directement depuis `gSpecialVar_0x8005/8006` dans les tableaux TV/sauvegarde. Ces chemins dépendent de scripts/callers validés mais aucun contrôle local de borne n'est effectué dans `ShowEasyChatScreen`.

## 5. Oublis & parties incomplètes
- `include/easy_chat.h:41,57,112` conserve des champs explicitement marqués ou commentés comme jamais lus : `unused`, `fourFooterOptions`, `unused[44]`. Ils sont résiduels du format/implémentation originale, sans rôle actif identifié.
- `src/easy_chat.c:718-719,2813-2815,5331-5348,5570-5574,5716-5724` contient des ressources marquées non utilisées ou des helpers `UNUSED` conservés (`sRSInterviewFrame_*`, `UnusedDummy`, conversion de secours, trendy unused, buffer group name unused). Aucun chemin actif confirmé ne les appelle.
- Les résultats et callbacks de sprites ne sont pas vérifiés uniformément pendant l'initialisation de la UI; `InitEasyChatScreen` ne dispose que d'un mécanisme robuste pour les trois allocations principales.

## 6. Code bizarre / à revoir
- **Faible — `src/easy_chat.c:1290-1298` — stockage task —** `DoEasyChatScreen` encode le pointeur de mots et le callback dans `Task.ptr.intPtr` via `uintptr_t`, avec les macros `TASKIDX_*`; la pratique fonctionne sur le fork PC mais exige que les mots et callbacks aient une durée de vie suffisante après `ResetTasks`.
- **Faible — `src/easy_chat.c:3061-3090,4173-4190` — double gestion de tilemaps —** le fork SDL2 décompresse un buffer temporaire puis recopie manuellement dans des buffers 64×32 avec offsets; `EasyChatSetTilemapTile` distingue explicitement les blocs x>=32. L'implémentation est correcte pour le layout wide mais repose sur des constantes et offsets fragiles.
- **Faible — `src/easy_chat.c:5648-5657` — `UBFIX`/legacy —** une branche correctrice permet de préserver le comportement moderne, mais l'autre est encore conservée pour reproduire l'ancien résultat; c'est un hack historique explicite, pas un comportement sans explication.
