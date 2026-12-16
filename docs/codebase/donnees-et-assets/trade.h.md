# `trade.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/trade.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — migration des incbins vers `INCGFX` pour les assets de l'écran d'échange; les données et structures d'échanges restent le contenu pret historique.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier centralise les données statiques de l'écran d'échange: textes, cartes de mouvement du curseur, coordonnées, sprites, palettes, animations, backgrounds/windows, lettres Easy Chat des Pokémon échangés, ainsi que les quatre échanges en jeu et leurs courriers.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus exclusivement par `src/trade.c:323`; ses structures statiques sont utilisées pendant l'initialisation et les callbacks de la séquence d'échange.
- **Structures & état global :** Il définit les tags graphiques/couleurs, les tables de navigation curseur, les templates OAM/sprite, les templates BG/window, les trois courriers d'échange et `sIngameTrades[]` avec les quatre Pokémon et leurs propriétés.
- **Fonctions clés :** Les données sont consommées par `CreateInGameTradePokemonInternal`, `GetInGameTradeSpeciesInfo` et `GetInGameTradeMail` dans `src/trade.c:4627-4700`. `sIngameTrades[]` crée le Pokémon adverse avec espèce, personnalité, IV, talent, objets, conditions, surnom, Dresseur et metlocation.
- **Interactions avec le reste du dépôt :** Dépend de `include/constants/trade.h`, `struct InGameTrade` défini dans `src/trade.c:150-166`, `gSpeciesNames`, Easy Chat constants, graphiques `graphics/trade/` et les fonctions SPRITE/BG du moteur.

```mermaid
flowchart LR
    A[sIngameTrades 4 entrées] --> B[CreateInGameTradePokemonInternal]
    B --> C[Pokémon adverse]
    A --> D[GetInGameTradeSpeciesInfo]
    D --> E[gStringVar1/gStringVar2]
    A --> F[GetInGameTradeMail]
    F --> G[Mail Pokémon]
    H[Data UI trade.h] --> I[Trade sequence/callbacks]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification: les quatre échanges référencent les espèces classiques Seedot, Plusle, Horsea et Meowth dont les constantes et noms existent; les 19 chemins graphiques uniques vérifiés existent. `mailNum` pointe vers les trois rangées de `sIngameTradeMail` pour les trois échanges portant du mail; les courriers comportent exactement `MAIL_WORDS_COUNT + 1` cases.

## 5. Oublis & parties incomplètes
Rien à signaler. Plusieurs entrées sont explicitement commentées inutilisées (`sText_SpaceMove`, pallettes `Unused`, animation MenuText), mais elles sont une dette historique confirmée sans branchement actif dans le flux normal.

## 6. Code bizarre / à revoir
- `sUnusedStructSizes` duplique les tailles de structures historiques avec des commentaires RS et le code ne semble pas les utiliser dans la partie active du fichier; il s'agit d'une constante morte de portage historique, pas d'un accès dangereux.
- Les tailles explicites du Link Mon (`0x300`, Cable End `0x100`) sont des conventions cohérentes avec les dimensions des feuilles graphiques déjà utilisées par le fichier.