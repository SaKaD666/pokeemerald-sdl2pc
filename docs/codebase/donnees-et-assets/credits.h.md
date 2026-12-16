# `credits.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/credits.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fichier a été introduit par l’historique du fork avec les données de crédits; le commit ultérieur visible corrige surtout des avertissements modernes via le formatage/aligne les initialisations sans changement fonctionnel identifié.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient les chaînes et les tables statiques qui décrivent intégralement les pages du générique de fin de Pokémon Émeraude. Il associe chaque page à cinq entrées d’affichage, chacune portant le texte, le type titre/non-titre et une valeur numérique historique non consommée par l’affichage actuel.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le fichier est inclus dans `src/credits.c:179` juste avant les templates de BG; `Task_UpdatePage` lit `sCreditsEntryPointerTable` pour imprimer une page toutes les fois que la task atteint son état 2.
- **Structures & état global :** l’énumération `PAGE_*` définit 57 pages nommées puis `PAGE_COUNT` comme sentinelle; `ENTRIES_PER_PAGE` vaut 5; `sCreditsEntryPointerTable[PAGE_COUNT][ENTRIES_PER_PAGE]` assemble les pages; chaque `CreditsEntry` contient `unk`, `isTitle` et `text`.
- **Fonctions clés :** `sCreditsEntryPointerTable` fournit les cinq entrées de la page courante à `PrintCreditsText`; `sCreditsText_*` sont les chaînes encodées avec la macro `_()`; `sCreditsEntry_*` associe chaque chaîne à son rendu titre ou ligne normale.
- **Interactions avec le reste du dépôt :** les pages sont parcourues par `Task_UpdatePage` dans `src/credits.c:813-831`; `PAGE_INTERVAL` utilise `PAGE_COUNT` pour synchroniser les scènes visuelles dans `src/credits.c:898`; le tableau commence après la définition locale de `struct CreditsEntry` dans `src/credits.c:89-94`.

```mermaid
flowchart LR
    A[Hall of Fame] --> B[CB2_StartCreditsSequence]
    B --> C[Credits tasks]
    C --> D[Task_UpdatePage]
    D --> E[sCreditsEntryPointerTable]
    E --> F[5 CreditsEntry]
    F --> G[PrintCreditsText]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `sCreditsEntry_*` contient un premier champ numérique (`unk`) dont les valeurs 0–13 ne sont pas lues par l’affichage actuel; `struct CreditsEntry` le documente comme jamais lu dans `src/credits.c:89-94`, et `PrintCreditsText` reçoit seulement `text` et `isTitle` dans `src/credits.c:823-830`.
- La frappe `sCreditsText_AstukoFujii`/`sCreditsEntry_AstukoFujii` conserve une orthographe qui semble une propriété historique du crédit, sans correction vérifiable dans le dépôt: `[À VÉRIFIER : orthographe canonique du nom “Atsuko/Astuko Fujii”]` à `src/data/credits.h:153,180`.
