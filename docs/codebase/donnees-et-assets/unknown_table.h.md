# `unknown_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/unknown_table.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Inconnu pour le contenu — la table est incluse telle quelle depuis l’arbre pret et son symbole reste une donnée statique locale sans usage trouvé dans le dépôt.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Le fichier contient `sUnused`, un tableau inconnu de 440 valeurs `u32` indexées par les espèces historiques. Son propre commentaire indique « Unknown and unused ». Aucun lecteur n’a été trouvé dans le dépôt, donc il ne participe actuellement à aucun comportement confirmé du jeu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:323` inclut le fichier dans l’unité de compilation des données. Le tableau est `static const`, donc sa portée est limitée au fichier `src/data.c` résultant et aucune autre unité ne peut y accéder directement.
- **Structures & état global :** `sUnused` contient 440 entrées, indexées par `SPECIES_*` et utilisant trois valeurs principales (`0x888`, `0x886`, `0x88`) plus une valeur isolée `0x1882` pour `SPECIES_SPINDA`.
- **Fonctions clés :** aucune fonction ni symbole externe n’est déclaré. Aucun usage de `sUnused` n’a été trouvé hors de sa définition.
- **Interactions avec le reste du dépôt :** dépend des constantes `SPECIES_*` historiques jusqu’à `SPECIES_UNOWN_QMARK`, mais n’interagit avec aucun loader Pokémon, graphique ou moteur connu.

```mermaid
flowchart LR
  Species[SPECIES_*] --> Table[unknown_table.h:sUnused]
  Table -. aucun lecteur trouvé .-> X[Comportement jeu]
```

## 4. Défauts, bugs & risques techniques
- Faible — les valeurs n’ont pas de sémantique vérifiée. Les motifs `0x88`, `0x886`, `0x888` et `0x1882` pourraient être des résidus binaires, des valeurs d’origine, ou une donnée de debug, mais aucune preuve locale ne permet de leur attribuer un rôle; modifier ou supprimer la table sans vérifier son origine présente donc un risque limité mais réel.

## 5. Oublis & parties incomplètes
- Aucun oubli fonctionnel confirmé: le tableau est explicitement marqué comme inutilisé dans `src/data/pokemon_graphics/unknown_table.h:1`.
- Les espèces modernes 412–1666 n’ont aucune entrée explicite; cette absence est cohérente avec un tableau historique déjà sans usage, mais on ne peut pas confirmer qu’il devait être étendu.

## 6. Code bizarre / à revoir
- Faible — `sUnused` conserve des valeurs hexadécimales sans nom ni documentation: `0x88`, `0x886`, `0x888` et `0x1882`, avec `0x1882` isolé pour `SPECIES_SPINDA` dans `src/data/pokemon_graphics/unknown_table.h:312` dans `src/data/pokemon_graphics/unknown_table.h:276`.
- Faible — le nom `sUnused` est volontairement vague; il ne permet pas de distinguer une donnée historique préservée d’un placeholder accidentel.
