# `battle_controller_link_partner.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_link_partner.c` (aucun header dédié; déclarations via `include/battle_controllers.h`)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adapté à la plateforme SDL2/portable, suppression de certains chemins GBA, mise à jour des positions graphiques et synchronisation des contrôleurs link.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Contrôleur associé au partenaire humain dans les combats link multi. Il reflète les actions, données, sprites, anims, barres et messages du partenaire joueur sans rendre directement l'interface locale; les choix réels arrivent depuis l'autre machine par le protocole battle link.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetControllerToLinkPartner` associe `LinkPartnerBufferRunCommand` à `gBattlerControllerFuncs[gActiveBattler]`. Le dispatch copie les commandes reçues depuis `gBattleBufferA[gActiveBattler][0]` vers les handlers. `LinkPartnerBufferExecCompleted` remet le contrôleur en attente et envoie `B_COMM_CONTROLLER_IS_DONE` au lien.
- **Structures & état global :** `gPlayerParty`, `gBattlerPartyIndexes`, `gBattleBufferA/B`, `gBattlerControllerFuncs`, `gBattleControllerExecFlags`, positions/sprites/healthboxes, tasks de send-out et buffers link.
- **Fonctions clés :** `LinkPartnerBufferRunCommand`, lecture/écriture mon data (`CopyLinkPartnerMonData`, `SetLinkPartnerMonData`), handlers sprite/switch/animation/health/status, `LinkPartnerHandleChoose*` pour la synchronisation des choix distants, `LinkPartnerBufferExecCompleted`.
- **Interactions avec le reste du dépôt :** dépend de `battle_controllers.c` pour transport/link, `battle_main.c`, `battle_controller_player.c` pour le protocole local, `battle_interface.c`, `battle_anim.c`, `battle_message.c`, `pokemon.c` et tasks/sprites.

```mermaid
flowchart LR
    Remote[Client link partenaire] --> Receive[gLinkBattleRecvBuffer]
    Receive --> BufferA[gBattleBufferA[partner]]
    BufferA --> Dispatch[sLinkPartnerBufferCommands]
    Dispatch --> Handler[LinkPartnerHandle*]
    Handler --> Party[gPlayerParty / sprites]
    Handler --> Done[LinkPartnerBufferExecCompleted]
    Done --> LinkOut[B_COMM_CONTROLLER_IS_DONE]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_controller_link_partner.c:1000-1007` : `LinkPartnerHandleSetRawMonData` calcule l'adresse avec un offset issu du buffer puis écrit `bytes` octets sans borne. Contrairement au handler texte/GBA, aucune protection n'empêche un paquet link de dépasser `gPlayerParty`.
- Moyenne — `src/battle_controller_link_partner.c:755-758` : `LinkPartnerHandleGetRawMonData` est un stub qui appelle directement `LinkPartnerBufferExecCompleted` sans copier ni répondre aux données demandées.
- Moyenne — `src/battle_controller_link_partner.c:424-446` : le tampon fixe de données mon est dimensionné pour deux Pokémon avec le commentaire `trying to get more will result in overwriting data`, mais plusieurs bits/parties peuvent être concaténés via `monToCheck`; le cumul `size` n'est pas plafonné.
- Faible — `src/battle_controller_link_partner.c:1314-1338` : les handlers action/move/item/pokemon sont des stubs qui marquent simplement le contrôleur terminé. Cette conception suppose que les choix ont été produits de manière externe et reçus; elle peut masquer une désynchronisation si le lien ne fournit jamais la réponse correspondante.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_link_partner.c:755-758` : le handler raw GET est explicitement un no-op fonctionnel, alors que les fonctions opposant/joueur disposent d'une lecture raw bornée.
- Faible — plusieurs handlers `Choose*`, `DataTransfer`, `Cmd32`, `OneReturnValue` sont de simples termineurs sans traitement local; ce sont des placeholders historiques liés au rôle passif du partenaire link.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controller_link_partner.c:424-1007` : le fichier duplique les mappings exhaustifs `REQUEST_*` pour la partie joueur partenaire, les lectures et écritures mon data, comme les autres contrôleurs; tout ajout Pokémon doit rester synchronisé sur trois implémentations.
- Faible — `src/battle_controller_link_partner.c:1314-1338` : les choix humains attendus sont représentés par des callbacks qui ne font rien, tandis que les autres contrôleurs utilisent des machines UI ou IA. Cette asymétrie est correcte pour un partenaire distant mais difficile à vérifier sans tests réseau.
