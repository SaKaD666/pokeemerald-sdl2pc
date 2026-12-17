---
hero:
  eyebrow: 6.6.6 wip
  title: Botis
  text: A modern emerald romhack for modern device
  attractor: aizawa
  buttons:
    - text: Découvrir le projet
      href: "#le-projet"
    - text: Explorer le code
      href: codebase/
---

# Bienvenue dans la documentation de Botis

Cette documentation accompagne **Botis**, le projet `pokeemerald-sdl2pc` : un portage de Pokémon Émeraude basé sur la décompilation de [pret/pokeemerald](https://github.com/pret/pokeemerald), avec des cibles modernes utilisant SDL2 et Vulkan.

## Le projet

Le dépôt contient le moteur du jeu, le portage multiplateforme et les données de Pokémon Émeraude. Les pages ci-dessous servent de guide pour comprendre le projet, retrouver ses composants et consulter le résultat de l'audit technique.

## Explorer la documentation

| Espace | Contenu |
| :--- | :--- |
| [Cartographie du codebase](codebase/index.md) | Vue d'ensemble des modules et accès aux fiches techniques |
| [Synthèse de l'audit](audit/index.md) | Défauts confirmés, éléments incomplets, code à revoir et différentiel du fork |
| [Inventaire de l'audit](audit/inventaire-audit.md) | État final des fichiers examinés et éléments laissés hors périmètre |

## Construire le projet

Les commandes principales sont documentées dans le dépôt et les scripts de build :

- **Linux 64-bit** : `make` ou `make linux` (`./build-linux.sh`)
- **Windows MinGW depuis Linux/WSL** : `make winwsl` (`./build-windows.sh`)
- **Nintendo Switch** : `make switch` (`./build-switch.sh`)
- **Toutes les cibles** : `./build-all.sh`
- **Build debug** : `./build-debug.sh`

> [!NOTE]
> Les exécutables natifs chargent les graphismes et l'audio depuis une ROM US Pokémon Émeraude (`pokeemerald.gba`) placée à côté du binaire.
