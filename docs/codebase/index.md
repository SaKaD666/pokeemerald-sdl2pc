# Cartographie du codebase

| Module | Description | Entrées |
| :--- | :--- | :---: |
| [Build et outils](build-et-outils/index.md) | Makefile, scripts de build, dépendances et outillage (`tools/`, `deps/`). | 160 |
| [Couche SDL2 et plateforme](couche-sdl2/index.md) | Abstraction SDL2, rendu Vulkan, audio plateforme, entrées, fichiers et stubs GBA (`src/platform/`, `include/platform/`, `include/gba/`, `asm/`). | 53 |
| [Moteur cœur](moteur-coeur/index.md) | Boucle principale, tâches, sprites, fenêtres, textes, sauvegarde, RNG, maths et constantes globales. | 115 |
| [Overworld et scripts](overworld-et-scripts/index.md) | Carte, déplacements, événements, scripts de terrain, météo, rencontres sauvages, vélo et followers. | 88 |
| [Combat et Pokémon](combat-et-pokemon/index.md) | Moteur de combat, IA de combat, espèces, attaques, talents, objets tenus, Pokédex et Frontière. | 137 |
| [Interfaces et menus](interfaces-menus/index.md) | Menus, sac, PC, PokéNav, écrans de résumé, boutiques, mini-jeux et écrans titre/sauvegarde. | 89 |
| [Audio](audio/index.md) | Moteur sonore, lecture des musiques, cris et effets sonores. | 8 |
| [Données et assets](donnees-et-assets/index.md) | Tables de données (`src/data/`), scripts/cartes (`data/`) et ressources graphiques (`graphics/`). | 228 |
