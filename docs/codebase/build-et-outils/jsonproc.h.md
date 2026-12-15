# `tools/jsonproc/jsonproc.h`

## 1. Carte d'identité
- **Fichiers :** `tools/jsonproc/jsonproc.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (code d'origine `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header de l'outil `jsonproc` définissant la macro `FATAL_ERROR(...)` pour afficher un message d'erreur sur `stderr` et quitter avec le code `1`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `tools/jsonproc/jsonproc.cpp`.
- **Structures & état global :** Aucun.
- **Interactions avec le reste du dépôt :**
  - Inclus par `tools/jsonproc/jsonproc.cpp`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Inclusion dupliquée (`tools/jsonproc/jsonproc.h:6,10`) :** `#include <cstdlib>` est inclus deux fois.
