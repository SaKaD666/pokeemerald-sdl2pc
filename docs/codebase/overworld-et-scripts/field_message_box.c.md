# `field_message_box.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_message_box.c`, `include/field_message_box.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non détecté au niveau historique récent — code principalement conservé du moteur pret, sans modification SDL2 spécifique identifiée dans les cinq derniers commits examinés.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce module contrôle la boîte de message légère utilisée hors des fenêtres de dialogue principales : affichage et défilement automatique des textes issus des scripts, masquage de la boîte, affichage Pokenav/Match Call et maintien d'un mode global (`hidden`, normal, auto-scroll).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitFieldMessageBox` est appelé lors du reset de l'overworld (`overworld.c:2311`). Les commandes script `message`, `closemessage`, `messageautoscroll` et les appels natifs de modules comme `cable_club.c`, `battle_setup.c`, `tv.c` utilisent ses APIs. `Task_DrawFieldMessage` charge les graphismes, dessine le cadre puis surveille `RunTextPrintersAndIsPrinter0Active` jusqu'à fermeture.
- **Structures & état global :** `sFieldMessageBoxMode` est la seule donnée locale persistante (EWRAM) et prend les valeurs hidden/unused/normal/auto-scroll. `gStringVar4` est le buffer source pour les chaînes développées ou l'affichage depuis buffer. Les tâches utilisent `gTasks[].data[0]` comme état d'affichage.
- **Fonctions clés :** `ShowFieldMessage`/`ShowFieldMessageFromBuffer`/`ShowFieldAutoScrollMessage` acceptent les textes après vérification que la boîte est libre; `ExpandStringAndStartDrawFieldMessage` développe les placeholders et démarre l'imprimante; `Task_DrawFieldMessage` pilote le chargement/cadre/impression; `ShowPokenavFieldMessage` démarre un Match Call; `HideFieldMessageBox`/`StopFieldMessage` arrêtent proprement la tâche et réinitialisent le mode.
- **Interactions avec le reste du dépôt :** `scrcmd.c` expose les commandes script; `overworld.c` initialise l'état; `menu.c`/`text.c` fournissent les cadres, l'imprimante et les chaînes; `match_call.c` pilote les messages Pokenav; `cable_club.c` et plusieurs systèmes utilisent les états de boîte pour synchroniser leurs écrans.

```mermaid
flowchart TD
    A[Script ou appel natif] --> B{Boîte hidden ?}
    B -- non --> C[Retour FALSE]
    B -- oui --> D[Expand placeholders / buffer]
    D --> E[AddTextPrinter]
    E --> F[Create Task_DrawFieldMessage]
    F --> G[Load gfx]
    G --> H[Draw frame]
    H --> I[Run printer]
    I -->|terminé| J[Hidden + DestroyTask]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des appels publics dans `scrcmd.c`, `cable_club.c` et les modules terrain.

## 5. Oublis & parties incomplètes
- `ForceShowFieldAutoScrollMessage` (`src/field_message_box.c:100-104`) est statique et marquée `UNUSED`; elle n'a aucun appel externe identifié.
- `ReplaceFieldMessageWithFrame` (`src/field_message_box.c:150-155`) est aussi statique, marquée `UNUSED`, et ne masque que la task/cadre sans dessiner de contenu, donc aucune fonctionnalité runtime actuelle ne lui est connue.
- `FIELD_MESSAGE_BOX_UNUSED` (`include/field_message_box.h:7`) n'est référencé nulle part comme état de boîte.

## 6. Code bizarre / à revoir
- **Faible — constantes de mode résiduelles** (`include/field_message_box.h:6-10`) : `FIELD_MESSAGE_BOX_UNUSED` est conservée mais jamais assignée; son nom indique un état historique sans équivalent fonctionnel actuel.
