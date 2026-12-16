# `trader.c`

## 1. Carte d'identité
- **Fichiers :** `src/trader.c`, `include/trader.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — `WINDOW_BASE_BLOCK_AUTO` pour le menu SDL2 et remplacement du frame GBA custom par `DrawStdWindowFrame()` dans le chemin moderne.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère le vieil homme trader de Mauville: initialisation des quatre décorations proposées, affichage des noms/joueurs/langues, sélection d’une décoration, échange avec l’inventaire PC, remise à jour du slot offert et flag évitant un second échange immédiat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `mauville_old_man.c:111` appelle `TraderSetup()` lors du setup du vieil homme; `TraderMenuGetDecoration()` crée une task menu depuis les scripts/écran décorations. `decoration.c` branche les actions « trade/exit » vers les callbacks de ce fichier.
- **Structures & état global :** `struct MauvilleOldManTrader` est stocké dans `gSaveBlock1Ptr->oldMan.trader`: quatre décorations, noms de 11 octets, langue et `alreadyTraded`. Les IDs de fenêtre sont conservés dans `data[3]` de la task.
- **Fonctions clés :** `TraderSetup()` initialise quatre offres; `CreateAvailableDecorationsMenu()` construit la fenêtre/liste; `Task_HandleGetDecorationMenuInput()` traite curseur/B/choix; `DecorationItemsMenuAction_Trade()` choisit une décoration PC à donner; `TraderDoDecorationTrade()` retire celle-ci, ajoute l’offre reçue et persiste le nouveau slot; `ExitTraderMenu()` annule proprement.
- **Interactions avec le reste du dépôt :** dépend de `decoration.c`, `decoration_inventory.c`, l’Old Man Mauville, le script menu, la gestion des fenêtres, les noms internationaux et `gSaveBlock1Ptr`.

```mermaid
flowchart TD
  A[TraderSetup / Mauville Old Man] --> B[Four offers]
  B --> C[TraderMenuGetDecoration]
  C --> D[CreateAvailableDecorationsMenu]
  D --> E[Menu input]
  E -->|Exit/B| F[Cancel + script enable]
  E -->|Offer| G[DecorationItemsMenuAction_Trade]
  G --> H{Decoration selected in PC?}
  H -->|Yes| I[TraderDoDecorationTrade]
  H -->|No| J[0xFFFF + cancel]
  I --> K[Swap inventory + save slot]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `src/trader.c:67-91` — `CreateAvailableDecorationsMenu` :** `AddWindow()` peut retourner `WINDOW_NONE`, mais l’ID est utilisé immédiatement pour frame, textes, menu et cleanup sans vérification.
- **Faible — `src/trader.c:79-85,107-118` — accès aux décorations :** les valeurs sont testées comme `> NUM_DECORATIONS`, puis les autres valeurs sont directement indexées dans `gDecorations` sans borne garantissant `decorationId < NUM_DECORATIONS`. Une valeur corrompue dans la save peut dépasser la table avant que le test ne soit effectué.
- **Faible — `src/trader.c:116-126,184-196` — transfert de sélection :** les entrées menu peuvent produire des IDs de décoration invalides dans `gSpecialVar_0x8004/8005/8006`; les chemins dépendent ensuite d’indexation/qualificateurs dans decoration.c sans validation locale plus forte.

## 5. Oublis & parties incomplètes
- Rien à signaler pour les fonctions publiques: les quatre offres, reset et actions d’échange sont toutes reliées aux scripts/menus décorations.
- Aucun rollback explicite n’est prévu si `AddWindow()` échoue avant `InitMenuInUpperLeftCornerNormal()` ou si le menu de décoration ne confirme pas l’échange.

## 6. Code bizarre / à revoir
- **Faible — `src/trader.c:75-85` — largeur du menu :** la largeur est recalculée depuis les noms dynamiques puis convertie en tuiles, tandis que la hauteur reste fixée à 10 pour quatre offres + Exit; une petite divergence de police/traduction peut produire des retours de largeur inattendus.
- **Faible — `src/trader.c:98-111` — sentinelle décoration :** `0xFFFF` signifie aucune/sélection spéciale; elle est encodée dans un `u16` après avoir testé un `u8`/indexes décorations, sans constante nommée pour cette convention.
