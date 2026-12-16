# `ereader_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/ereader_screen.c`, `include/ereader_screen.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — le fork remplace l'ancien buffer `gDecompressionBuffer` par le buffer statique local `sEReaderBuf[0x2000]` lors de la réception et validation de la carte. Aucun branchement graphique SDL2 direct n'est présent; cette paire reste principalement une machine de lien E-Reader pret adaptée à la plateforme native.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier lance l'écran E-Reader depuis Mystery Gift, vérifie la connexion GBA/E-Reader, envoie le petit programme multiboot E-Reader, attend le chargement d'une card, reçoit les données Trainer Hill et les fait valider puis sauvegarder. Il gère aussi les écrans d'aide, timeout, lien incorrect, annulation, erreur de sauvegarde et retour au titre/menu principal.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitEReader` dans `mystery_gift_menu.c` initialise le mode Mystery Gift E-Reader et appelle `CreateEReaderTask`. La task principale commence par des messages, ouvre un lien, vérifie la connexion, charge le multiboot, attend la card, puis valide/sauvegarde ses données avant de revenir au titre via `MainCB_FreeAllBuffersAndReturnToInitTitleScreen`.
- **Structures & état global :** `EReaderTaskData` contient timers, état texte, état machine, status et un buffer temporaire `unusedBuffer`. `EReaderData gEReaderData` contient status, taille et pointeur source du multiboot. `sEReaderBuf[0x2000]` stocke les données reçues dans le fork. Le header expose uniquement `CreateEReaderTask`.
- **Fonctions clés :**
  - `CreateEReaderTask` : crée la task E-Reader et alloue `unusedBuffer`.
  - `EReader_Load` / `EReader_Reset` : installe/restaure les callbacks séries/Timer3 et les registres sauvés par les helpers.
  - `ValidateEReaderConnection` : exige le handshake joueur 1/E-Reader joueurs 2–4 vides.
  - `TryReceiveCard` : attend l'échange Link, détecte erreurs/cancel/timeout et confirme les blocs reçus.
  - `Task_EReader` : machine principale, du handshake jusqu'à validation, écriture secteur ou sortie.
  - `ER_STATE_VALIDATE_CARD` / `ER_STATE_SAVE` : appelle les validateurs et écrivain Trainer Hill définis dans `ereader_helpers.c`.
- **Interactions avec le reste du dépôt :** lancé depuis `mystery_gift_menu.c::CB2_InitEReader`; utilise `ereader_helpers.c`, Link, timer/tâches, messages Mystery Gift, Save, Sound et les textes Japanese présents dans les données strings. Dépend des structs Trainer Hill d'`ereader_helpers.h` et du buffer bloc Link.

```mermaid
flowchart LR
    A[CB2_InitEReader] --> B[CreateEReaderTask]
    B --> C[Open Link/check handshakes]
    C --> D[Send EReader multiboot]
    D --> E[EReader_Reset]
    E --> F[Receive card blocks]
    F --> G[ValidateTrainerHillData]
    G --> H[TryWriteTrainerHill]
    H --> I[Success or error/return]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `src/ereader_screen.c:252-268,532-534` — `CreateEReaderTask`/`ER_STATE_END` —** `unusedBuffer` est alloué avec `AllocZeroed(CLIENT_MAX_MSG_SIZE)` sans vérifier le retour, mais aucun appel actif ne lit ce pointeur avant sa libération. L'allocation peut échouer inutilement; `Free(NULL)` peut être toléré par le mallocteur mais masque l'absence de capacité au lieu d'éliminer l'allocation.
- **Faible — `src/ereader_screen.c:407` — multiboot const —** le commentaire précise que le cast `(u32 *)gMultiBootProgram_EReader_Start` enlève le qualifier const avant `EReader_Load`. C'est du retrait historique d'aliasabilité/const, pas un écriture observée par le callback tant que `data` reste en lecture.
- **Faible — `src/ereader_screen.c:3,106,479,493` — buffer local fixe —** le fork remplace `gDecompressionBuffer` par `sEReaderBuf[0x2000]`, mais aucun invariant central ne garantit que chaque bloc/paquet écrit dans ce buffer reste dans 0x2000. La taille du paquet réel est contrôlée par le validateur Trainer Hill, sans vérifier directement la taille des blocs Link reçus avant les casts.

## 5. Oublis & parties incomplètes
- `src/ereader_screen.c:21-34,314-315` conserve de nombreux champs `unused1/2/3/4/5/6/7`, `unusedBuffer` et les états `ER_STATE_UNUSED_1/2` sans chemin actif identifié.
- `src/ereader_screen.c:45-46` conserve `gUnknownSpace[64]` comme espace COMMON explicitement UNUSED; aucune initialisation ou lecture locale n'est présente.
- `src/ereader_screen.c:314-315` les deux états UNUSED ne sont jamais référencés dans la machine principale.

## 6. Code bizarre / à revoir
- **Faible — `src/ereader_screen.c:252-268` — champs legacy —** la task alloue un buffer puis initialise une longue série de champs numériques sans types dédiés et sans lecture correspondante; la structure semble provenir d'un ancien Mystery Gift task layout.
- **Faible — `src/ereader_screen.c:409-416` — dispatch multiboot —** le transfert utilise `gEReaderData` global combiné à la task locale, avec reset VBlank/registers après le multiboot; l'état partagé n'a pas de propriétaire local explicite.
- **Faible — `src/ereader_screen.c:3,106,479,493` — migration SDL2 du buffer —** déplacer `gDecompressionBuffer` vers `sEReaderBuf` est une correction du fork pour 24 fichiers, mais elle rend la taille du buffer visible dans plusieurs littéraux `0x2000` au lieu d'une constante nommée.
