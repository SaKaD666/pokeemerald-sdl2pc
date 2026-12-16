# `walda_phrase.c`

## 1. Carte d'identité
- **Fichiers :** `include/walda_phrase.h`, `src/walda_phrase.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Non — aucune modification de logique propre au fork n'a été identifiée; le dernier changement récent constaté dans l'historique est une qualification `const` upstream.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier gère la mini-fonction de saisie de phrase de Walda déclenchée dans la maison de Rustboro. Il mémorise la phrase proposée par le joueur, compare une nouvelle saisie à la sauvegarde, calcule si elle peut produire un nouveau fond d'écran de PC, puis initialise le motif, l'icône et les couleurs associés lorsque Walda « aime » la phrase.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les trois API publiques sont enregistrées comme specials script dans `data/specials.inc:529-531`. Le script `data/maps/RustboroCity_Flat1_2F/scripts.inc:4-17` appelle d'abord `TryBufferWaldaPhrase`, ouvre l'écran de saisie via `DoWaldaNamingScreen`, puis évalue le résultat avec `TryGetWallpaperWithWaldaPhrase`.
- **Structures & état global :** `struct WaldaPhrase` dans `include/global.h:904-912` contient les deux couleurs 16 bits, une chaîne de 16 octets, les IDs d'icône/motif et le booléen de déverrouillage. Il est rangé dans `gSaveBlock1Ptr->waldaPhrase` à `include/global.h:1135`. Les chaines temporaires `gStringVar1`/`gStringVar2` servent respectivement au stockage affichable et à la saisie du naming screen.
- **Fonctions clés :** `TryBufferWaldaPhrase` expose la phrase sauvegardée à `gStringVar1`; `DoWaldaNamingScreen` lance `NAMING_SCREEN_WALDA` avec callback `CB2_HandleGivenWaldaPhrase`; `CB2_HandleGivenWaldaPhrase` distingue phrase vide, inchangée ou nouvelle, fixe la phrase par défaut `PEEKABOO` si nécessaire et retourne au script; `TryGetWallpaperWithWaldaPhrase` calcule puis mémorise le fond d'écran; `TryCalculateWallpaper` applique les restrictions de caractères, le transformateur bit-à-bit et la vérification contre le trainer ID.
- **Interactions avec le reste du dépôt :** `include/walda_phrase.h` est inclus par `src/naming_screen.c` pour la longueur du template et par `src/pokemon_storage_system.c` pour les helpers de sauvegarde. Le module dépend de `include/global.h`, `include/naming_screen.h`, `include/pokemon_storage_system.h`, `src/naming_screen.c`, `src/pokemon_storage_system.c`, `src/main.c`, `src/string_util.c`, `src/text.c` et du script de la maison de Walda.

```mermaid
flowchart TD
    A[Script du père de Walda] --> B[TryBufferWaldaPhrase]
    B --> C[gStringVar1]
    C --> D[DoWaldaNamingScreen]
    D --> E[Naming screen NAMING_SCREEN_WALDA]
    E --> F[CB2_HandleGivenWaldaPhrase]
    F --> G[SetWaldaPhrase ou PEEKABOO]
    G --> H[TryGetWallpaperWithWaldaPhrase]
    H --> I[TryCalculateWallpaper]
    I -->|Succès| J[Motif, icône et couleurs sauvegardés]
    I -->|Échec| K[Verrouillé et aucune modification]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture complète du fichier, vérification des appels scripts/naming screen et des helpers de sauvegarde.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Faible — l'algorithme de fond d'écran repose sur des macros de champs, des offsets bitaires arbitraires, plusieurs rotations complètes/partielles et une vérification trainer ID difficilement lisible (`src/walda_phrase.c:126-197`). Cette densité historique n'a pas été remplacée par une structure plus explicite, mais son comportement paraît cohérent avec les accès aux 9 octets du calcul.
