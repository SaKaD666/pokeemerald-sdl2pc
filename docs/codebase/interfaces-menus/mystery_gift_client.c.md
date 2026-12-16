# `mystery_gift_client.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_gift_client.c`, `include/mystery_gift_client.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Ajouté (fork)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente la machine virtuelle côté client du protocole Mystery Gift. Elle initialise des buffers send/recv, récupère un script de commandes reçu du serveur, exécute des instructions de réception/envoi/sauvegarde/affichage et peut exécuter les scripts Mystery Event ou les buffers binaires associés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `MysteryGiftClient_Create` est appelé lorsque le menu atteint la communication Link. Chaque tick `MysteryGiftMenu` appelle `MysteryGiftClient_Run`; les retours CLI demandent un Yes/No, un message, un ask-toss ou mettent fin au protocole. `MysteryGiftClient_AdvanceState` reprend l’exécution après une réponse UI.
- **Structures & état global :** `sClient` pointe vers un `struct MysteryGiftClient` unique alloué en EWRAM. Il contient `funcId`, `funcState`, `cmdidx`, buffers send/recv, script de commandes, message, objet Link et mode Wonder News/Card. Les scripts sont copiés depuis `recvBuffer` ou chargés depuis `gMysteryGiftClientScript_Init`.
- **Fonctions clés :** `MysteryGiftClient_Init` alloue les buffers et initialise le Link; `MysteryGiftClient_Run/CallFunc` dispatchent les fonctions principales; `Client_Recv/Send` attendent les opérations Link; `Client_Run` interprète les opcodes; les instructions sauvegardent Card/News/Stamp/RAM/script, chargent game data ou affichent des messages; `Client_RunMysteryEventScript`/`Client_RunBufferScript` poursuivent les scripts reçus.
- **Interactions avec le reste du dépôt :** dépend de `mystery_gift.c`, `mystery_gift_link.c`, `mystery_gift_scripts.c`, `mystery_event_script.c`, `mystery_gift_menu.c`, `malloc.c`, `save_block`, Link/RFU et scripts sauvegarés. Le menu pilote les retours et appelle les setters de paramètre.

```mermaid
stateDiagram-v2
    [*] --> Init
    Init --> Run
    Run --> Recv: CLI_RECV
    Recv --> Run
    Run --> Send: CLI_SEND*
    Send --> Run
    Run --> Wait: message/yes-no/toss
    Wait --> Run: AdvanceState
    Run --> RunMysteryEvent: CLI_RUN_MEVENT
    RunMysteryEvent --> Run
    Run --> RunBuffer: CLI_RUN_BUFFER
    RunBuffer --> Run
    Run --> Done: CLI_RETURN
    Done --> [*]
```

## 4. Défauts, bugs & risques techniques
- **Allocations sans vérification.** `MysteryGiftClient_Create` appelle `AllocZeroed` puis passe immédiatement `sClient` à `MysteryGiftClient_Init`; chaque buffer interne est aussi alloué sans vérifier son pointeur. `src/mystery_gift_client.c:30-34,67-77`, symboles `MysteryGiftClient_Create`, `MysteryGiftClient_Init`. Un échec mémoire entraîne des déréférences nulles.
- **`endVal` peut être nul.** `MysteryGiftClient_Run` écrit `*endVal = sClient->param` sur la valeur de retour END sans vérifier `endVal != NULL`. `src/mystery_gift_client.c:37-49`, symbole `MysteryGiftClient_Run`.
- **Script reçu sans borne de taille ni validation du programme.** `MysteryGiftClient_CopyRecvScript` copie exactement `MG_LINK_BUFFER_SIZE` depuis `recvBuffer`; `Client_Run` lit `script[cmdidx]` à chaque instruction sans vérifier `cmdidx` ni les blocs recevants. `src/mystery_gift_client.c:87-90,135-242`, symboles `MysteryGiftClient_CopyRecvScript`, `Client_Run`.
- **Exécution de code reçu sous `CLI_RUN_BUFFER_SCRIPT`.** `Client_RunBufferScript` cast un buffer reçu/copied à partir de Link en pointeur de fonction et l’exécute avec des pointeurs de sauvegarde. `src/mystery_gift_client.c:278-288`, symbole `Client_RunBufferScript`. Cela nécessite une confiance forte dans l’autre extrémité/protocole et élargit fortement les conséquences d’un payload malformé.
- **Pointeurs publics sans garde `sClient`.** `MysteryGiftClient_AdvanceState`, `GetMsg` et `SetParam` déréférencent `sClient` directement, tandis que `Run` traite déjà `NULL`. `src/mystery_gift_client.c:52-64`, symboles associés.

## 5. Oublis & parties incomplètes
- `sClient->unused` est explicitement conservé sans lecture. `src/mystery_gift_client.c:69`, champ `unused` dans `include/mystery_gift_client.h:50`.
- Aucun retour d’erreur spécifique n’est produit si les allocations échouent ou si un script reçu est tronqué/malveillant. `src/mystery_gift_client.c:30-77,135-242`.
- Les buffers statiques pour `CLI_RUN_BUFFER_SCRIPT` sont recréés par nom dans deux fonctions sans gestion centralisée de leur cycle de vie. `src/mystery_gift_client.c:239-243,278-288`.

## 6. Code bizarre / à revoir
- Une VM MystGift pilote les callbacks UI à travers un enum numérique `cmd->instr` et `param`, avec un dispatch `funcId` numérique. `src/mystery_gift_client.c:135-242,291-302`.
- Les instructions `COPY_RECV_IF*` utilisent directement le paramètre UI comme booléen sans normalisation. `src/mystery_gift_client.c:169-179`.
- Les deux mécanismes script utilisent le même `recvBuffer`: commandes client copiées à `script`, puis scripts Mystery Event/buffer exécutés directement depuis `recvBuffer`. `src/mystery_gift_client.c:87-90,230-288`.
