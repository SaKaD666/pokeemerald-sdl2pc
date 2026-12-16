# `ereader_helpers.c`

## 1. Carte d'identité
- **Fichiers :** `src/ereader_helpers.c`, `include/ereader_helpers.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Inconnu/modifications SDL2 non isolables — aucun branchement `PLATFORM_SDL2` n'est présent dans cette paire. Elle conserve les interruptions Timer3/SIO et registres GBA directement adressés. Le fork semble avoir surtout hérité du dépôt pret, avec adaptation globale du port PC limitée aux types et registres interceptés par la couche SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les primitives de transfert série utilisées par l'écran E-Reader et les données Trainer Hill téléchargées. Il maintient une machine à états pour le handshake, l'envoi/réception 32-bit, le checksum et l'annulation. Il prépare aussi les ensembles `EReaderTrainerHillSet` reçus pour les écrire dans le secteur spécial Trainer Hill, puis les relit et les valide au démarrage.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ereader_screen.c` charge les handlers via `EReader_Load`, appelle `EReaderHandleTransfer(TRUE,...)` depuis sa task puis réinitialise les registres via `EReader_Reset`. Les données reçues sont placées dans `sEReaderBuf`, validées par `ValidateTrainerHillData`, puis écrites avec `TryWriteTrainerHill`. `trainer_hill.c` appelle `ReadTrainerHillAndValidate` au démarrage d'un challenge.
- **Structures & état global :** `SendRecvMgr` contient la direction parent/enfant, l'état de transfert, le payload, le curseur, la taille calculée, le checksum et la raison d'annulation. Les variables statiques sauvent IME/IE/Timer3/SIO/RCNT. `EReaderTrainerHillTrainer`/`EReaderTrainerHillSet` décrivent les données E-Reader serialisées et contiennent checksum, trainers, map de floor et padding.
- **Fonctions clés :**
  - `EReaderHandleTransfer` : machine handshake → start → transfer → checksum → done, avec annulation clavier/timer.
  - `EReaderHelper_SerialCallback` : échange le handshake, les mots payload et le checksum via `REG_SIODATA32`/`REG_SIOMLT_RECV`.
  - `EReaderHelper_Timer3Callback`, `EnableSio`, `StartTm3` : cadence Timer3/SIO du côté parent.
  - `EReaderHelper_SaveRegsState`, `RestoreRegsState` : restauration des registres GBA après une session.
  - `ValidateTrainerHillData`, `ValidateTrainerHillChecksum` : bornes nombre trainers et vérification byte-sum.
  - `TryWriteTrainerHill`, `TryReadTrainerHill`, `ReadTrainerHillAndValidate` : conversion/sector save et lecture du secteur Trainer Hill.
- **Interactions avec le reste du dépôt :** consommé directement par `src/ereader_screen.c` et `src/trainer_hill.c`; dépend de `trainer_hill.h`, `save.c`, `malloc.c`, `link.c`, `task.c`, `main.h`, des constantes d'entraînement/mouvements/items et des interruptions simulées/interceptées par la couche plateforme.

```mermaid
flowchart LR
    A[E-Reader screen] --> B[EReader_Load]
    B --> C[EReaderHandleTransfer]
    C --> D[Handshake SerialCallback]
    D --> E[32-bit payload exchange]
    E --> F[Checksum exchange]
    F --> G[ValidateTrainerHillData]
    G --> H[TryWriteTrainerHill]
    H --> I[Trainer Hill save sector]
```

## 4. Défauts, bugs & risques techniques
- **Élevée — `src/ereader_helpers.c:770-801,545-557,622-626` — transfert/réception non borné —** dans le mode enfant, la taille de réception est reprise directement du premier mot distant (`recv32 / 4 + 1`) sans borne locale avant son usage dans `size + 2` puis l'écriture `data[cursor - 1] = recv32`. Un appel de `EReader_Recv` ou une donnée distante corrompue peut ainsi conduire à des écritures hors du buffer fourni. La même surface est utilisée par `ereader_screen.c:sEReaderBuf[0x2000]` mais aucun contrôle ne vérifie que le payload annoncé tient dans ces 0x2000 octets.
- **Moyenne — `src/ereader_helpers.c:468-500` — allocations secteur —** `TryWriteTrainerHill`, `TryReadTrainerHill` et `ReadTrainerHillAndValidate` allouent `SECTOR_SIZE` ou une structure, puis passent le pointeur aux fonctions internes sans vérifier `AllocZeroed`/`Alloc`. Un échec mémoire peut produire `memset`, `memcpy` ou une validation sur pointeur nul.
- **Faible — `src/ereader_helpers.c:390-408,415-423` — checksums partiels —** `ValidateTrainerHillData` calcule séparément les checksum trainer puis celui des tableaux; `ValidateTrainerHillChecksum` utilise la taille complète après `trainers` sans vérifier explicitement la cohérence des champs `numTrainers` avant de calculer sur l'extension. L'ordre de bornes réduit les risques, mais les deux chemins restent indépendants et acceptent des champs padding non liés.

## 5. Oublis & parties incomplètes
- `include/ereader_helpers.h:46-48` marque `dummy` comme seulement lu dans une assertion et conserve `unk_ec0[40]` dans `EReaderTrainerHillSet` sans rôle actif identifié hors copie/sauvegarde.
- `src/ereader_helpers.c:55-376` conserve quatre templates Japanese Trainer Hill statiques; ils sont utilisés comme fallback final pour une seconde moitié de slot, mais aucune validation locale de langue/région n'est visible dans ce fichier.
- `EReader_Send` et `EReader_Recv` sont définis dans ce fichier mais aucun appel actif n'a été trouvé hors leurs définitions dans le dépôt; `ereader_screen.c` utilise directement `EReaderHandleTransfer`.
- Les appels aux fonctions spécifiques registres restent sans abstraction PC dédiée dans ce fichier et reposent sur l'interception/mapping de la couche plateforme.

## 6. Code bizarre / à revoir
- **Faible — `src/ereader_helpers.c:429-452` — assertions d'identifiants —** `dummy` et `id` sont validés avec `AGB_ASSERT_EX` référant `cereader_tool.c`, tandis que leur rôle dans le paquet est minimal. Les assertions peuvent être désactivées dans certains builds et ne constituent pas une validation booléenne du contenu reçu.
- **Faible — `src/ereader_helpers.c:504-563` — boucles send/recv dupliquées —** `EReader_Send` et `EReader_Recv` dupliquent le polling clavier, les masques de statut, les breaks et la boucle VBlank au lieu de partager un dispatcher commun.
- **Faible — `src/ereader_helpers.c:622-706,772-832` — machine protocolaire registre-centrée —** l'état est dispersé entre `SendRecvMgr`, `gShouldAdvanceLinkState`, compteurs `sCounter1/sCounter2` et registres SIO/Timer3; la synchronisation dépend de nombreux callbacks interruptifs sans sémantique centralisée.
