# `include/constants/cable_club.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/cable_club.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout des constantes `CABLE_SEAT_WAITING`, `CABLE_SEAT_SUCCESS` et `CABLE_SEAT_FAILED`; renommage documentaire de `LINKUP_UNK8` vers `LINKUP_RETRY_ROLE_ASSIGN`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier centralise les constantes numériques utilisées pour encoder les modes d'activité du Cable Club, les états de retour de la création de liaison et l'état d'un siège de liaison. Il est partagé entre les scripts de données, le moteur C du Cable Club et le moteur overworld.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus indirectement par `include/cable_club.h`, puis utilisé dans le code C et dans les scripts assemblés/texte via les inclusions de constantes. Les valeurs sont interprétées lors des appels de spécialités, des callbacks de tâche et des transitions entre scripts.
- **Structures & état global :** aucune structure ou stockage global n'est déclaré ici. Le fichier définit seulement des macros entières sans type C énuméré.
- **Fonctions clés :** aucune fonction. Les constantes clés sont `USING_*` pour le mode choisi dans `VAR_CABLE_CLUB_STATE`, `LINKUP_*` pour les résultats de liaison et `CABLE_SEAT_*` pour la reconnaissance du siège par l'overworld.
- **Interactions avec le reste du dépôt :** [`cable_club.c`](./cable_club.c.md) consomme les trois familles dans ses machines à états; [`overworld.c`](./overworld.c.md) utilise les états `CABLE_SEAT_*` pour la création des sièges; les scripts dans `data/maps/**/scripts.inc` placent les modes dans les variables et comparent les résultats des spécialités.

```mermaid
flowchart LR
    A[Script de map] --> B[VAR_0x8004 / SPECIAL]
    B --> C[USING_*]
    C --> D[cable_club.c]
    D --> E[LINKUP_*]
    E --> F[goto_if_eq dans le script]
    D --> G[CABLE_SEAT_*]
    G --> H[overworld.c]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Les valeurs sont des macros entières anonymes plutôt qu'une `enum` de domaine, conformément au style historique `pret` du dépôt (`include/constants/cable_club.h:5-34`). Cela facilite leur utilisation dans les scripts mais ne fournit aucune vérification de type C ni garantie d'exhaustivité.
