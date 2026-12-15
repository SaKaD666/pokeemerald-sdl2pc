# `icon.bmp`

## 1. Carte d'identité
- **Fichiers :** `src/platform/win32res/icon.bmp`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — ajouté par le fork (`a36aee7a0`, *Use icon.jpg across Windows resources and SDL2 window icon*), puis mis à jour (`73ddb2ae4`, *Round corners with alpha transparency on Windows and SDL2 icons*).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Icône applicative au format BMP 32 bits (64×64 px, canal alpha pour les coins arrondis, 16 438 octets) embarquée dans le binaire afin de définir l'icône de la fenêtre SDL2 au runtime sur PC (Linux et Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  1. À la compilation (`Makefile:524-526`), `xxd -i icon.bmp` génère `$(ASSETS_DIR_NAME)/embedded_icon.h` contenant les symboles `icon_bmp[]` et `icon_bmp_len`.
  2. Au démarrage de la fenêtre (`src/platform/sdl2.c:316-329`, hors `#ifndef __SWITCH__`), `SDL_RWFromConstMem(icon_bmp, icon_bmp_len)` + `SDL_LoadBMP_RW(iconRw, 1)` charge la surface, l'applique via `SDL_SetWindowIcon(sdlWindow, iconSurface)`, puis la libère avec `SDL_FreeSurface`.
- **Structures & état global :** Aucune structure C dans le fichier lui-même ; génère un tableau `unsigned char icon_bmp[]` et `unsigned int icon_bmp_len` dans `embedded_icon.h`.
- **Fonctions clés :** Aucune.
- **Interactions avec le reste du dépôt :**
  - Compilé/embarqué par [`Makefile`](../build-et-outils/Makefile.md) (`Makefile:524-528`, `Makefile:543`).
  - Consommé par [`sdl2.c`](sdl2.c.md) (`src/platform/sdl2.c:15`, `src/platform/sdl2.c:318-326`).
  - Complémentaire de `src/platform/win32res/icon.ico` (utilisé pour l'icône de l'exécutable Windows via [`res.rc`](res.rc.md)).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
