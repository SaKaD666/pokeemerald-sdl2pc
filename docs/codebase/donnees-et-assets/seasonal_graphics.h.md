# `seasonal_graphics.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/tilesets/seasonal_graphics.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — fichier entièrement ajouté par le fork pour porter les variantes saisonnières des palettes extérieures.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les tableaux de palettes été, automne et hiver associés à quinze tilesets secondaires extérieurs. Il permet à `struct Tileset` de remplacer ses palettes de base selon la saison chargée.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Généré par `tools/gen_seasonal_palettes.py:1-209`, inclus par `src/tilesets.c:6` et référencé par `src/data/tilesets/headers.h`. `GetTilesetPalettesForSeason` choisit ces tableaux dans `src/fieldmap.c:866-882`.
- **Structures & état global :** 45 tableaux `const u16 gTilesetPalettes_<Tileset>_<Season>[][16]`, répartis en 15 tilesets × 3 saisons. Chaque tableau contient exactement 16 entrées de palette.
- **Fonctions clés :** Aucun fonctionnement à l'exécution dans ce fichier; il expose seulement des données. Les données sont générées à partir des palettes normales et du jeu de remappages verts issu du tileset General par le script Python.
- **Interactions avec le reste du dépôt :** Couplé à `headers.h` et `fieldmap.c`; les fichiers `.pal` saisonniers sont aussi consommés par `INCGFX_U16` via les règles de génération graphique.

```mermaid
flowchart LR
    A[Outil gen_seasonal_palettes.py] --> B[Palette .pal saisonnières]
    A --> C[seasonal_graphics.h]
    C --> D[headers.h palettes*]
    E[Season courante] --> F[GetTilesetPalettesForSeason]
    D --> F
    F --> G[VRAM palettes]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après vérification. Les 45 déclarations ont chacune 16 entrées, les 364 chemins `.pal` uniques référencés existent, et les saisons sont reliées aux structures correspondantes dans `headers.h`.

## 5. Oublis & parties incomplètes
Rien à signaler dans les déclarations. Le fichier ne contient volontairement que les variantes où le générateur a trouvé des changements réels; pour les autres tilesets/saisons, les pointeurs restent NULL ou absents et `GetTilesetPalettesForSeason` revient aux palettes de base.

## 6. Code bizarre / à revoir
Le fichier doit être considéré comme dérivé et ne doit pas être édité à la main, conformément à son entête et au script `tools/gen_seasonal_palettes.py:1-209`. La génération remet aussi à jour les fichiers `.pal` et `headers.h`, donc un futur changement manuel isolé peut devenir incohérent.