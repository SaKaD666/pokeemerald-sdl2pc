# `icon.ico`

## 1. Carte d'identité
- **Fichiers :** `src/platform/win32res/icon.ico`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — ajouté par le fork (`e488e4c79`, *Add icon to windows version*), puis mis à jour (`a36aee7a0`, `73ddb2ae4`, *Round corners with alpha transparency on Windows and SDL2 icons*).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ressource icône Windows multi-résolutions (5 icônes PNG RGBA 32 bits/pixel, dont 16×16 et 32×32, 73 768 octets) intégrée dans l'exécutable `.exe` lors d'un build Windows (`TARGET_OS=WINDOWS`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Référencé par `src/platform/win32res/res.rc:1` (`AppIcon ICON "icon.ico"`) et compilé dans `$(OBJ_DIR)/res.o` par `$(WINDRES)` (`Makefile:545-546`), puis lié à l'exécutable Windows (`Makefile:392-394`).
- **Structures & état global :** Aucune structure C ; fichier binaire de ressource Windows.
- **Fonctions clés :** Aucune.
- **Interactions avec le reste du dépôt :**
  - Déclaré par [`res.rc`](res.rc.md) (`src/platform/win32res/res.rc:1`).
  - Compilé par [`Makefile`](../build-et-outils/Makefile.md) (`Makefile:545-546`).
  - Complémentaire de [`icon.bmp`](icon.bmp.md) (icône de fenêtre SDL2 au runtime).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
