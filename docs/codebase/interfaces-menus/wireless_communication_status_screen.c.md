# `wireless_communication_status_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/wireless_communication_status_screen.c`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration vers une tilemap statique heap-less pour le fond, allocations modernes des buffers BG, suppression des dépendances directes VRAM et adaptation du cycle de palettes/VBlank au port SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Cet écran affiche en temps réel le nombre de joueurs qui communiquent sans fil, séparés entre échanges, combats, Union Room et total. Il est appelé depuis le script du club câblé après la vérification de l'adaptateur sans fil, écoute les activités RFU dans une task dédiée et revient au champ lorsqu'une touche A/B est pressée.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowWirelessCommunicationScreen()` installe `CB2_InitWirelessCommunicationScreen` comme callback principal. Le script [`cable_club.inc:1181-1188`](/home/sakad/Botis/pokeemerald-sdl2pc/data/scripts/cable_club.inc:1181) déclenche le spécial `ShowWirelessCommunicationScreen`. `CB2_InitWirelessCommunicationScreen()` configure les BG/fenêtres puis crée `Task_WirelessCommunicationScreen` et `CreateTask_ListenToWireless()`.
- **Structures & état global :** `sStatusScreen` conserve les compteurs courants/précédents, les dernières activités par joueur, et les IDs des deux tasks. `WirelessLink_Group`/`RfuPlayerList` sont placés dans les données de la task RFU par `union_room.c`; `UpdateCommunicationCounts()` les interprète comme une liste de joueurs.
- **Fonctions clés :** `CB2_InitWirelessCommunicationScreen()` initialise les ressources; `Task_WirelessCommunicationScreen()` imprime les titres, met à jour les compteurs, anime les palettes et traite A/B; `UpdateCommunicationCounts()` détecte les changements d'activités/groupes; `CountPlayersInGroupAndGetActivity()` associe chaque activité à Trade/Battle/Union/Total et compte les joueurs dynamiques selon `partnerInfo`.
- **Interactions avec le reste du dépôt :** Dépend de [`union_room.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/union_room.c) pour `CreateTask_ListenToWireless()`, de `librfu.h`/`link_rfu.h` pour les structures RFU, de `bg.c`, `window.c`, `menu.c`, `palette.c`, `task.c`, `scanline_effect.c` et des scripts `data/specials.inc`/`data/scripts/cable_club.inc`.

```mermaid
flowchart LR
  Script[special ShowWirelessCommunicationScreen] --> Init[CB2_InitWirelessCommunicationScreen]
  Init --> Main[Task screen]
  Init --> RFU[CreateTask_ListenToWireless]
  Main --> Count[UpdateCommunicationCounts]
  RFU --> Players[WirelessLink_Group/RfuPlayerList]
  Players --> Count
  Count --> Draw[compteurs/fenêtres/palettes]
  Draw -->|A/B| Exit[fade + CB2_Exit]
  Exit --> Field[CB2_ReturnToFieldContinueScriptPlayMapMusic]
```

## 4. Défauts, bugs & risques techniques
- **Critique — allocations principales non vérifiées** : `src/wireless_communication_status_screen.c:204-209` appelle `AllocZeroed()` pour `sStatusScreen` puis déréférence `sStatusScreen` pour créer les tasks; `:211-242` alloue aussi deux tilemaps BG sans vérifier leur succès avant `SetBgTilemapBuffer()` ou décompression. Un échec heap peut donc provoquer un crash pendant l'initialisation.
- **Critique — lecture RFU hors liste** : `src/wireless_communication_status_screen.c:475-483` interprète les données de task RFU via `struct RfuPlayer **` puis parcourt exactement `NUM_TASK_DATA` entrées. `RfuPlayerList` contient seulement `MAX_RFU_PLAYER_LIST_SIZE = 16` joueurs (`include/union_room.h:21,39-42`); les indices 16 à 31 dépassent donc le tableau.
- **Moyenne — premier compteur total initialisé artificiellement** : `src/wireless_communication_status_screen.c:249` fixe `prevGroupCounts[TOTAL] = 1`, obligeant une première actualisation même si tous les compteurs sont vides, tandis que les autres compteurs restent à zéro. C'est intentionnel pour forcer l'affichage initial, mais peut masquer une routine plus générale de détection de changement.
- **Faible — tilemap statique 0x1000 non liée à la taille de ressource** : `src/wireless_communication_status_screen.c:212-214` décompresse directement dans une table statique `0x1000`; aucune vérification de taille décompressée n'est faite avant l'accès `src[srcY * 32 + srcX]`.

## 5. Oublis & parties incomplètes
- **Détructions RFU sans compensation explicite locale** : `Task_WirelessCommunicationScreen()` demande à la task RFU d'arrêter via `gTasks[rfuTaskId].data[15] = 0xFF`, puis destroy uniquement la task d'affichage à `src/wireless_communication_status_screen.c:369-378`. L'arrêt/de destruction interne de la task RFU est implicitement implémenté dans `union_room.c` et n'est pas vérifié ici avant libération de `sStatusScreen`.
- Aucun `TODO`/`FIXME` n'a été trouvé dans le fichier.

## 6. Code bizarre / à revoir
- **Palette `sPalettes[1]` laissée à `{}`** : `src/wireless_communication_status_screen.c:66-81` conserve une entrée noire explicitement « Never read » pour que les indices de cycle restent alignés sur les assets animés. C'est un hack d'indexation qui devrait être remplacé par un offset nommé.
- **Activités codées dans une table compacte** : `src/wireless_communication_status_screen.c:115-144` encode activité/group_type/players avec des littéraux `0xFF` et données sans noms locaux. Cette table est lisible mais fragile lors d'ajout d'activités.
