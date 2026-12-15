# `res.rc`

## 1. Carte d'identité
- **Fichiers :** `src/platform/win32res/res.rc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — ajouté par le fork (`e488e4c79`, *Add icon to windows version*) pour associer l'icône Windows à l'exécutable.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Script de ressources Windows (Resource Compiler) qui embarque le fichier `icon.ico` sous l'identifiant `AppIcon` dans l'exécutable `.exe` généré lors d'un build ciblant Windows (`TARGET_OS=WINDOWS`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Compilé uniquement au moment du build Windows par `$(WINDRES)` dans `Makefile:545-546` pour produire `$(OBJ_DIR)/res.o`, ajouté à `OBJS` dans `Makefile:392-394`.
- **Structures & état global :** Aucune structure C ni état runtime. Déclare uniquement la ressource `AppIcon ICON "icon.ico"` (`src/platform/win32res/res.rc:1`).
- **Fonctions clés :** Aucune.
- **Interactions avec le reste du dépôt :**
  - Dépend de `src/platform/win32res/icon.ico` (dans le même répertoire).
  - Référencé par [`Makefile`](../build-et-outils/Makefile.md) (`Makefile:393`, `Makefile:545`).
  - Complémentaire de `src/platform/win32res/icon.bmp` (converti en `embedded_icon.h` par `xxd -i` pour l'icône de fenêtre SDL2 au runtime).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Pas de bloc `VERSIONINFO` (métadonnées Windows de version, nom du produit, description) dans `src/platform/win32res/res.rc:1`, uniquement l'icône applicative.

## 6. Code bizarre / à revoir
- Absence de saut de ligne final dans `src/platform/win32res/res.rc:1` (mineur).
