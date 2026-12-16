# `follower_messages.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/follower_messages.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajouté lors du port du système Pokémon followers; contient les messages génériques heureux, neutres, tristes, contrariés, en colère, pensifs, amoureux, surpris, curieux, musicaux et empoisonnés.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les textes affichés lorsque un Pokémon suivant marche derrière le joueur, ainsi que les scripts d’animation associés à certains messages.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus depuis `src/follower_helper.c:5`; les variables sont référencées par `gFollowerBasicMessages` dans `src/follower_helper.c:311-323`. Les scripts externes déclarés en tête provoquent les animations d’attitude après certains messages.
- **Structures & état global :** Chaque entrée est un `struct FollowerMsgInfo { text, script }`. Les tables sont séparées par émotion. `sHappyMsg31/32`, les messages sad 03+, upset 03 et music 14 sont marqués comme conditionnels par commentaires, mais les valeurs elles-mêmes restent dans les mêmes tableaux.
- **Fonctions clés :** Les tableaux sont indexés via `ARRAY_COUNT(...)` dans `gFollowerBasicMessages`, eux-mêmes associés aux constantes `FOLLOWER_EMOTION_*` dans `FOLLOWER_EMOTION_LENGTH`. Le champ `script` peut être NULL; les scripts externes déclenchent hopping, cuddling, look-around, dizzy, dance ou nostagia.
- **Interactions avec le reste du dépôt :** Dépend de `include/follower_helper.h:121-129` pour les structures/pools et de scripts d’événement externes déclarés au début du fichier; consommé par `src/follower_helper.c`.

```mermaid
flowchart LR
    A[follower_messages.h] --> B[Tables par emotion]
    B --> C[gFollowerBasicMessages]
    C --> D[follower_helper.c]
    E[EventScript_Follower_*] --> B
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les 138 déclarations textuelles possèdent chacune une entrée explicite dans une table, et les scripts facultatifs sont initialisés à NULL par agrégat.

## 5. Oublis & parties incomplètes
- Faible — `src/data/text/follower_messages.h:54,118,128,283`, commentaires: plusieurs messages sont marqués « Conditional » mais aucune borne d’index séparée ne les distingue dans les tableaux; la sélection des messages conditionnels dépend donc de la logique externe sans contrat typé local.

## 6. Code bizarre / à revoir
- Faible — `src/data/text/follower_messages.h:37`, chaîne `sHappyMsg15`: « doing it's best » utilise une apostrophe incorrecte; elle devrait être « doing its best » dans une correction textuelle.
