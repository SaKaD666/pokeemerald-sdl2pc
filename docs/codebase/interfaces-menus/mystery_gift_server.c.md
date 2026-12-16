# `mystery_gift_server.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_gift_server.c`, `include/mystery_gift_server.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Ajouté (fork)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente la VM serveur Mystery Gift utilisée lorsqu’un joueur envoie une Wonder Card/News à un ami. Il interprète un script de commandes, copie les cartes/données sauvegardées, reçoit les GameData/réponses, construit les packets et retourne un code de résultat au menu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `MysterGiftServer_CreateForCard/News` alloue l’état et charge le script adapté. `MysterGiftServer_Run` est appelé à chaque tick par `mystery_gift_menu.c`. `SVR_RETURN` passe à `FUNC_DONE` puis libère toutes les allocations et retourne `SVR_RET_END` avec le résultat.
- **Structures & état global :** `sServer` est unique en EWRAM. `MysteryGiftServer` porte script/cmdidx, param, recvBuffer, Card/News, LinkGameData, pointeurs client/ram script, stamp et objet Link. `MysteryGiftServerCmd` contient opcode, parameter et ptr dynamique.
- **Fonctions clés :** init/free, init send, dispatch recv/send/run, copie Card/News/GameData, validate flags/stamps/questionnaire, charge les données dynamiques, goto/goto-if de script et retour du message terminal.
- **Interactions avec le reste du dépôt :** dépend de `mystery_gift.c`, `mystery_gift_link.c`, `mystery_gift_scripts.c`, `mystery_gift_menu.c`, `malloc.c`, `wonder_news.c`, `script.c`, `battle_tower.h` et Link/RFU.

```mermaid
stateDiagram-v2
    [*] --> Init
    Init --> Run
    Run --> Send: SVR_SEND
    Send --> Run
    Run --> Recv: SVR_RECV
    Recv --> Run
    Run --> Goto: SVR_GOTO/GOTO_IF_EQ
    Goto --> Run
    Run --> Done: SVR_RETURN
    Done --> [*]
```

## 4. Défauts, bugs & risques techniques
- **Allocations sans vérification.** `MysterGiftServer_CreateFor*` alloue `sServer` puis initialise sans vérification; `MysteryGiftServer_Init` alloue Card/News/recvBuffer/linkGameData sans vérification de leurs pointeurs. `src/mystery_gift_server.c:25-35,52-63`, symboles associés.
- **Script reçu/dynamique sans bornes.** `Server_Run` incrémente `cmdidx` et lit `script[cmdidx]` sans vérifier la taille ou un TERMINATE, peut goto vers un script arbitraire depuis `cmd->ptr`, et copie des buffers sans vérifier les longueurs. `src/mystery_gift_server.c:124-268`, symbole `Server_Run`.
- **RECV et copies depuis le Link sans taille exacte.** `SVR_COPY_GAME_DATA` copie exactement `sizeof(*linkGameData)` depuis `recvBuffer`; `SVR_COPY_CARD/NEWS/STAMP` lisent des pointeurs et tailles fixes; `SVR_READ_RESPONSE` lit `*(u32 *)recvBuffer`. `src/mystery_gift_server.c:140-198,238-243`, symboles associés. Le Link peut avoir reçu moins que prévu sans garantie locale.
- **RamScript/clientScript size peut dépasser le buffer.** Les cas `SVR_LOAD_RAM_SCRIPT`, `SVR_LOAD_CLIENT_SCRIPT`, `SVR_LOAD_MSG`, `SVR_LOAD_UNK` passent `cmd->parameter` à `MysteryGiftServer_InitSend`, qui utilise seulement `AGB_ASSERT(size <= MG_LINK_BUFFER_SIZE)` puis Link accepte. `src/mystery_gift_server.c:73-76,210-232,268-269`, symboles associés.
- **Comparaison utilisant pointeur comme entier.** `SVR_COMPARE` fait `*(void **)recvBuffer`, passe cette valeur au comparateur qui compare deux pointeurs en `b<a`, `b==a`, `b>a`. `src/mystery_gift_server.c:89-96,198-199`, symboles `MysteryGiftServer_Compare`, `SVR_COMPARE`.

## 5. Oublis & parties incomplets
- `svr->unused` est écrit à zéro sans lecture. `src/mystery_gift_server.c:54`, champ `unused` dans `include/mystery_gift_server.h:67`.
- `SVR_RET_UNUSED` est défini sans consommateur actif et les retours serveur autres que END sont principalement ignorés par le menu. `include/mystery_gift_server.h:10-15`, `src/mystery_gift_menu.c:1579-1583`.
- Plusieurs opcodes `UNK_1/UNK_2` sont conservés sans sémantique locale précise. `include/mystery_gift_server.h:34-49`, `src/mystery_gift_server.c:232-233,268-269`.

## 6. Code bizarre / à revoir
- La VM sert de bytecode interprété avec jumps, copies, loads et goto-if, sur des scripts statiques assez longs. `src/mystery_gift_server.c:124-268`, `src/mystery_gift_scripts.c:108-217`.
- `MysteryGiftServer_Compare` compare des valeurs issues d’un pointeur via arithmétique pointeur; la logique est adaptée aux adresses mais le `recvBuffer` peut être native/architecture différente. `src/mystery_gift_server.c:89-96,198-199`.
- Les noms de fonctions publiques sont mal orthographiés `MysterGiftServer` dans les trois API, sans alignement avec `MysteryGiftServer_*`. `include/mystery_gift_server.h:96-98`, `src/mystery_gift_server.c:25-48`.
