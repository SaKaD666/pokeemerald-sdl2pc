# `include/constants/event_bg.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/event_bg.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Inconnu au niveau fonctionnalité — le header a été ajouté dans l'historique original du dépôt comme fichier de constantes; les cinq dernières modifications visibles sont antérieures à la modernisation SDL2/Vulkan du fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les identifiants du champ `kind` des événements de fond (`BgEvent`) présents dans les cartes. Les valeurs 0–4 décrivent l'orientation requise pour interagir avec une pancarte, 7 représente un objet caché et 8 une entrée de base secrète.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont utilisées lors de la compilation des données de carte par `asm/macros/map.inc`, puis interprétées en temps réel par `field_control_avatar.c`, `item_use.c` et `secret_base.c`.
- **Structures & état global :** les valeurs correspondent au champ `u8 kind` de [`struct BgEvent`](/home/sakad/Botis/pokeemerald-sdl2pc/include/global.fieldmap.h:139). Ce champ sélectionne l'union `bgUnion` contenant soit un pointeur script, soit `{item, hiddenItemId}`, soit `secretBaseId`.
- **Fonctions clés :** aucune fonction. `BG_EVENT_PLAYER_FACING_*` pilote les conditions d'interaction des pancartes; `BG_EVENT_HIDDEN_ITEM` sélectionne les objets cachés et les recherches de l'Itemfinder; `BG_EVENT_SECRET_BASE` sélectionne les entrées de base secrète.
- **Interactions avec le reste du dépôt :** [`field_control_avatar.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_control_avatar.c:359) lit l'événement sous le joueur et prépare le script d'interaction. [`item_use.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/item_use.c:350) détecte les objets cachés pour l'Itemfinder. [`secret_base.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/secret_base.c:388) ouvre les métatuiles des bases occupées. `asm/macros/map.inc:93-123` encode les événements dans le format binaire des cartes.

```mermaid
flowchart LR
    A[Macro bg_sign_event / hidden_item / secret_base] --> B[Champ u8 kind de BgEvent]
    B --> C{Valeur}
    C -->|0-4| D[Script / orientation]
    C -->|7| E[Objet caché]
    C -->|8| F[Base secrète]
```

## 4. Défauts, bugs & risques techniques
- **Faible — trous entre les ordinals 5 et 6** (`include/constants/event_bg.h:4-11`, `src/field_control_avatar.c:389`) : le switch traite `case 5` et `case 6` comme deux types d'objet caché avec la même sémantique que `BG_EVENT_HIDDEN_ITEM`, sans constantes nommées dans ce header ni preuve documentaire visible. Cela conserve vraisemblablement des types historiques, mais les valeurs sont magiques et aucune validation explicite de la compatibilité des cartes ne les documente.

## 5. Oublis & parties incomplètes
- Aucun nom de constante n'est fourni pour les valeurs historiques 5 et 6 (`include/constants/event_bg.h:4-11`); elles restent codées littéralement dans `src/field_control_avatar.c:389-390`. Leur origine réelle n'est pas décrite dans le dépôt du portage audité.

## 6. Code bizarre / à revoir
- Les IDs d'événement ne sont pas contigus: 0–4 puis 7–8, tandis que le switch accepte encore 5–6 comme objets cachés. Cette convention doit rester en phase avec `asm/macros/map.inc:93-123` et les données historiques des cartes.
