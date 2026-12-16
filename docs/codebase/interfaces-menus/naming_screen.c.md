# `naming_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/naming_screen.c`, `include/naming_screen.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptations 16:9, largeur/positionnement des bannières, déplacement du clavier, nouveau système gfx atlas/VBlank et nettoyage de VRAM; les commits récents portent aussi sur les zones native PC et les BG.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente l’écran partagé de saisie de nom/phrase: nom du joueur, nom de boîte PC, surnom Pokémon, surnom après capture/éclosion et phrase Walda. Il maintient le clavier cyclique, le curseur, les boutons Page/Retour/OK, l’icône de la cible, les sprites d’entrée et la sauvegarde du texte dans le buffer appelant.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoNamingScreen(templateNum,destBuffer,...)` alloue `sNamingScreen` puis bascule vers `CB2_LoadNamingScreen`; celle-ci initialise les BG, palettes, sprites, fenêtres et tâches, puis `Task_NamingScreen` pilote les états fade/input/page/confirm/fade-out. Le retour appelle `returnCallback` après désactivation des fenêtres, DMA, sprites et buffers BG.
- **Structures & état global :** `sNamingScreen` est une allocation EWRAM contenant buffers tilemap/BG, texte 16 octets, données de sprite, page courante, offsets et pointeurs vers template/buffer appelant. Les templates définissent maxChars, fonction d’icône, genre, page initiale et titre; les données des joueurs, boîtes, Pokémon et Walda sont fournies par les appelants.
- **Fonctions clés :** `NamingScreen_Init` choisit template et copie éventuellement la chaîne existante; `HandleKeyboardEvent`/`Task_HandleInput` convertissent les touches en rôles caractère/page/back/OK; `AddTextCharacter`/`DeleteTextCharacter`/`SaveInputText` gèrent le texte; `StartPageSwapAnim` anime le changement de page; `DrawTextEntry`/`DrawTextEntryBox` rendent la saisie; `CreateSprites` construit curseur, clavier, boutons et icône cible.
- **Interactions avec le reste du dépôt :** appelé par `main_menu.c`, `pokemon_storage_system.c`, `egg_hatch.c`, `battle_script_commands.c`, `walda_phrase.c`, `tv.c`; dépend de `task.c`, `sprite.c`, `window.c`, `bg.c`, `gpu_regs.c`, `pokemon_icon.c`, `palette.c`, `data.h`, `overworld.c`, `field_specials.c` et des templates graphiques de naming screen.

```mermaid
stateDiagram-v2
    [*] --> Allocate
    Allocate --> SetupBGs: succès
    Allocate --> CallerCallback: échec allocation
    SetupBGs --> FadeIn
    FadeIn --> Input
    Input --> PageSwap: Select/Page
    PageSwap --> Input
    Input --> MoveToOK: buffer plein
    MoveToOK --> Input
    Input --> Confirm: OK
    Confirm --> PCMessage: Pokémon full caught
    Confirm --> FadeOut
    PCMessage --> FadeOut: A
    FadeOut --> Cleanup
    Cleanup --> CallerCallback
```

## 4. Défauts, bugs & risques techniques
- **Index template/icon/dispatch non bornés.** `DoNamingScreen` accepte un `templateNum` externe et `NamingScreen_Init` indexe directement `sNamingScreenTemplates[templateNum]`; `CreateInputTargetIcon` indexe ensuite `iconFunction` et `DrawTextEntryBox` indexe `templateNum` sans garde à `src/naming_screen.c:406-423,478-493,1412-1423,1757-1769`. Une valeur corrompue ou un appel nouveau peut produire une lecture hors tableau ou un callback nul.
- **Buffer appelant et allocation sans garde sur la capacité.** `destBuffer` peut être nul et n’a aucune taille en entrée; `NamingScreen_Init` copie la chaîne existante avec `StringCopy` et `SaveInputText` écrit via `StringCopyN(..., maxChars+1)` à `src/naming_screen.c:406-420,488-494,1887-1895`. Les appels connus passent des buffers nommés suffisants, mais le contrat public ne garantit ni pointeur ni taille. WALDA utilise aussi un buffer 16 octets et un texte de longueur template.
- **Créations de sprites sans contrôle `SPRITE_NONE`.** `CreateCursorSprite`, `CreatePageSwapButtonSprites`, `CreateTextEntrySprites` et les icônes prennent directement les identifiants retournés puis déréférencent `gSprites[...]` à `src/naming_screen.c:1153-1160,1260-1274,1371-1397,1442-1454`. `CreateSprite` peut échouer lorsque le pool est saturé; le code ne vérifie pas `MAX_SPRITES`/`SPRITE_NONE`.
- **Espèces Pokémon non vérifiées avant les tables.** Les chemins Mon/Nickname utilisent `monSpecies` pour `gSpeciesNames[]` et `CreateMonIcon`, sans borne locale à `src/naming_screen.c:1748-1752,1438-1454`. Les appelants passent normalement des espèces valides, mais la fonction publique n’a pas de validation avant index graphique/nom.

## 5. Oublis & parties incomplètes
- `NamingScreen_Dummy` est une fonction empty conservée dans les chemins de dessin BG à `src/naming_screen.c:1997-2001`; elle ne contient aucune logique.
- Les fonctions de debug `Debug_NamingScreen*` sont toutes marquées UNUSED à `src/naming_screen.c:2165-2184` et ne sont pas des chemins actifs.
- Les fonctions `IsWideLetter` contient toujours une boucle mais retourne systématiquement FALSE pour les caractères non trouvés; son commentaire annonce un cas non-latin conservé mais le comportement actuel ne distingue aucun caractère wide à `src/naming_screen.c:2110-2120`.

## 6. Code bizarre / à revoir
- La suppression Back écrit temporairement un zéro puis redessine avant de remettre EOS à `src/naming_screen.c:1845-1852`; commentée comme hack pour afficher la position courante et connaît déjà une ombre visuelle connue.
- Les offsets 16:9 sont mélangés à des constantes GBA et à des déplacements `NAMING_X_OFFSET_TILES/NAMING_X_OFFSET_PX` partout dans les fenêtres/sprites/BG à `src/naming_screen.c:240-270,508-530,1153-1159,1387-1397`.
- `inputCharBaseXPos` et les coordonnées de sprites utilisent des calculs fixes en pixels/tiles et des marges littérales (`+6`, `+11`, `*8`) sans objet de mise en page centralisé à `src/naming_screen.c:486-490,1387-1397,2005-2016`.
