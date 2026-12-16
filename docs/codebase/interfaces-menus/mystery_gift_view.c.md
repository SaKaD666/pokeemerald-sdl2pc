# `mystery_gift_view.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_gift_view.c`, `include/mystery_gift_view.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — ajouté pour adapter le rendu Wonder Card/News; l’historique récent confirme aussi une adaptation native 16:9 et la suppression ultérieure de chemins GBA.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier rend les écrans de présentation Wonder Card et Wonder News. Il initialise les données, décompresse les fonds, alloue les fenêtres, affiche les textes et icônes, pilote les transitions fade/BG et gère le défilement vertical limité des nouvelles.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `WonderCard_Init`/`WonderNews_Init` sont appelés par `LoadMysteryGiftData` dans `mystery_gift_menu.c:804-820`; les fonctions `*_Enter` exécutent les machines d’ouverture et `*_Exit` les machines de fermeture avant que le menu appelle `*_Destroy`.
- **Structures & état global :** `sWonderCardData` et `sWonderNewsData` sont des pointeurs EWRAM alloués dynamiquement. Chaque structure copie intégralement la carte/nouvelle, conserve les IDs de fenêtres/sprites, les textes sur 40 caractères, les buffers tilemap 4 Ko et les états d’entrée/sortie/scroll.
- **Fonctions clés :** `WonderCard_Init/Enter/Exit/Destroy` préparent l’écran Card; `BufferCardText` et `DrawCardWindow` forment les textes dynamiques; `CreateCardSprites`/`DestroyCardSprites` gèrent l’icône Pokémon et les stamps. Pour News, `WonderNews_Init/Enter/Exit/Destroy`, `UpdateNewsScroll` et `WonderNews_GetInput` pilotent l’affichage et les scroll arrows.
- **Interactions avec le reste du dépôt :** appelé principalement par `mystery_gift_menu.c`; lit les structures définies dans `global.h`/`mystery_gift.h`, les constantes dans `constants/mystery_gift.h`, puis utilise `bg.c`, `gpu_regs.c`, `palette.c`, `menu.c`, `text_window.c`, `list_menu.c`, `pokemon_icon.c` et les assets Wonder Card/News.

```mermaid
stateDiagram-v2
    [*] --> Init
    Init --> Entering
    Entering --> Display: Fade + BG + fenêtres + sprites
    Display --> Exit: B ou sélection
    Exit --> Destroy
    Destroy --> [*]
```

## 4. Défauts, bugs & risques techniques
- **Sprite mon Pokémon créé sans contrôle d’échec.** `CreateCardSprites` affecte directement le résultat de `CreateMonIconNoPersonality` puis indexe `gSprites[...]` à `src/mystery_gift_view.c:491-510`. `CreateMonIconSprite` retourne `SPRITE_NONE` (`>= MAX_SPRITES`) si aucun sprite n’est libre; la ligne suivante peut donc déréférencer hors du tableau `gSprites`. Symboles `CreateCardSprites`, `CreateMonIconNoPersonality`, `CreateMonIconSprite`.
- **API News déréférence son pointeur global sans garde.** `WonderNews_RemoveScrollIndicatorArrowPair`, `WonderNews_AddScrollIndicatorArrowPair` et `WonderNews_GetInput` utilisent `sWonderNewsData` sans vérifier qu’il est non nul, contrairement aux fonctions Enter/Exit à `src/mystery_gift_view.c:808-856`. Un appel après Destroy ou avant Init provoque un crash, symbole `WonderNews_GetInput`.
- **Parsing dynamique des stats sans garde sur les caractères de fin.** `BufferCardText` lit `i+1` et `i+2` dès qu’un `CHAR_DYNAMIC` est rencontré sans vérifier `i+2 < WONDER_CARD_TEXT_LENGTH` à `src/mystery_gift_view.c:346-368`. Une footerLine2 corrompue finissant sur le marqueur peut lire hors de la structure fixe.

## 5. Oublis & parties incomplètes
- Rien à signaler. Les fonctions publiques ont des implémentations actives et les chemins Card/News sont tous reliés à `mystery_gift_menu.c`.

## 6. Code bizarre / à revoir
- `WonderNews_GetInput` fait défiler par blocs de 16 pixels via `scrollIncrement=2` et `bgMove *= 256`, logique indirecte dépendante des unités internes du scrolling BG à `src/mystery_gift_view.c:828-866,911-928`.
- Les offsets Card/Footer, palettes, positions x/y et IDs de tile window sont dupliqués dans des tables statiques et indices numériques plutôt que décrits par une petite structure de mise en page à `src/mystery_gift_view.c:94-184,299-344,374-433`.
