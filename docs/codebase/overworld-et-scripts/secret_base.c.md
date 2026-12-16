# `secret_base.c`

## 1. Carte d'identité
- **Fichiers :** `src/secret_base.c`, `include/secret_base.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — modifications de compatibilité mineures observées autour des casts de `MapGridGetMetatileIdAt` supprimés lors d'une harmonisation du type de retour `fieldmap.c`; le reste provient principalement du noyau pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère presque tout le sous-système des bases secrètes: détection des emplacements, ouverture/fermeture des entrées, changement de base, apparition des décorations, registre des bases d'amis, combats, suivi des interactions, déplacement et sauvegarde/mélange des bases reçues.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `fieldmap.c` initialise les apparences lors du chargement de carte. Les scripts et specials appellent les fonctions publiques pour entrer/sortir, établir l'index courant, afficher le registre ou initialiser les décors. `SecretBasePerStepCallback` est exécutée par la boucle de callback par pas du terrain. `ReceiveSecretBasesData` est appelée depuis `record_mixing.c` après réception des sauvegardes.
- **Structures & état global :** `gSaveBlock1Ptr->secretBases[20]` contient jusqu'à 20 bases, noms, IDs, décorations, positions, party, statut de registre et compteurs. `sCurSecretBaseId` et `sInFriendSecretBase` sont les états EWRAM locaux. `sRegistryMenu` conserve les 11 entrées du menu plus leurs noms pendant l'écran registre.
- **Fonctions clés :** `TrySetCurSecretBaseIndex` résout une base vers `VAR_CURRENT_SECRET_BASE`; `InitSecretBaseAppearance` restaure PC/décorations non sprite; `InitSecretBaseDecorationSprites` instancie les décors sprite; `TrySaveFriendsSecretBase` et `SaveRecordMixBases` gèrent les sauvegardes reçues; `Task_ShowSecretBaseRegistryMenu` construit et pilote le registre.
- **Interactions avec le reste du dépôt :** appelé par `fldeff_misc.c`, `fieldmap.c`, `field_specials.c`, `scrcmd.c`, `record_mixing.c`, `decoration.c`, `tv.c` et les scripts de base secrète. Dépend de `event_object_movement.c`, `fieldmap.c`, `party_menu.c`, `decoration.h`, `window.c`, `task.c` et des structures `SecretBase` de `global.h`.

```mermaid
flowchart TD
    A[Entrée/chargement de carte] --> B[SetCurSecretBaseId / TrySetCurSecretBaseIndex]
    B --> C[InitSecretBaseAppearance]
    C --> D[InitSecretBaseDecorationSprites]
    D --> E[Spawn décors / PC / objets]
    F[Déplacements joueur] --> G[SecretBasePerStepCallback]
    G --> H[Flags TV / interactions]
    I[Record mixing] --> J[ReceiveSecretBasesData]
    J --> K[Déduplication / tri / sauvegarde]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — allocation du registre non vérifiée** (`src/secret_base.c:926`) : `Task_ShowSecretBaseRegistryMenu` appelle `AllocZeroed(sizeof(*sRegistryMenu))` puis `BuildRegistryMenuItems`/`FinalizeRegistryMenu` utilisent indirectement `sRegistryMenu` sans vérifier le pointeur. Une allocation EWRAM héape insuffisante peut produire une déréférence nulle.
- **Moyenne — index de décoration sprite non borné** (`src/secret_base.c:580-584`) : `InitSecretBaseDecorationSprites` indexe `gDecorations[decorations[i]]` sans contrôle; contrairement à `InitSecretBaseAppearance` à `src/secret_base.c:533`, cette fonction ne vérifie ni `decorations[i] <= NUM_DECORATIONS` ni `decorations[i]` dans une plage sûre. Une sauvegarde corrompue peut sélectionner hors tableau.
- **Faible — registre reçu et pointeur de record non borné** (`src/secret_base.c:1731-1768`) : `ReceiveSecretBasesData` calcule `secretBases + 2/3 * recordSize` et construit des pointeurs via `INIT_SECRET_BASE_RECORD_MIXER` sans vérifier que `recordSize` correspond au layout attendu ni que les zones reçues sont assez grandes. Cette limite est gérée par le format de record mixage, mais elle reste sensible à des données externes malformées.

## 5. Oublis & parties incomplètes
- `SecretBasePerStepCallback` contient un état 2 commenté comme jamais atteint; `tFldEff` n'est jamais affecté (`src/secret_base.c:1284-1290`). Il s'agit d'un chemin résiduel, pas d'un stub public.
- Aucun TODO/FIXME trouvé ailleurs dans le fichier.

## 6. Code bizarre / à revoir
- Faible — logique de registre de 11 items codée avec des tableaux fixes `struct SecretBaseRegistryMenu.items[11]/names[11][32]` (`src/secret_base.c:39-44,926`) alors que seulement 10 bases amies peuvent être enregistrées plus Cancel; la capacité est cohérente, mais les deux limites ne sont pas reliées par une constante nommée.
