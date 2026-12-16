---
hero:
  eyebrow: 6.6.6 wip       # optional, small label above the title
  title: Botis                  # default site_name
  text: A modern emerald romhack  # default site_description
  attractor: aizawa             # default aizawa (the sphere); see below
  buttons:                      # optional, the first one is highlighted
    - text: Start
      href: start/              # relative to the site root, or absolute
---

# Botis

Documentation d'audit technique du dépôt `pokeemerald-sdl2pc`, portage C portable (SDL2 + Vulkan) basé sur la décompilation [pret/pokeemerald](https://github.com/pret/pokeemerald).

## Commandes de build (d'après `Makefile` et `README.md`)

- **Linux 64-bit portable (cible par défaut)** : `make` ou `make linux` (ou `./build-linux.sh`)
- **Windows MinGW (depuis Linux/WSL)** : `make winwsl` (ou `./build-windows.sh`)
- **Switch (devkitA64)** : `make switch` (ou `./build-switch.sh`)
- **Build complet multi-cibles** : `./build-all.sh`
- **Build debug** : `./build-debug.sh`

> [!NOTE]
> Les exécutables natifs chargent les graphismes et l'audio depuis une ROM US Pokémon Émeraude (`pokeemerald.gba`) placée à côté du binaire.

## Légende des statuts d'audit

| Statut | Signification |
| :--- | :--- |
| **Non audité** | Fichier inventorié lors de la Phase 0, non encore analysé |
| **Sain** | Code vérifié, comportement conforme et sans défaut notable |
| **À revoir** | Code fonctionnel mais fragile, redondant ou peu lisible |
| **Incomplet** | Stub, `TODO`, fonctionnalité partielle ou non branchée |
| **Critique** | Bug avéré, fuite mémoire, UB, crash ou corruption possible |

## Navigation rapide

- [Suivi global de l'audit](suivi-audit.md) — Inventaire complet des 878 entrées (10388 fichiers suivis par Git)
- [Synthèse de l'audit](audit/index.md)
  - [Défauts et bugs](audit/defauts-et-bugs.md)
  - [Oublis et incomplets](audit/oublis-et-incomplets.md)
  - [Code bizarre à revoir](audit/code-bizarre.md)
  - [Différentiel du fork (Git)](audit/diff-fork.md)
- [Cartographie du codebase](codebase/index.md)
