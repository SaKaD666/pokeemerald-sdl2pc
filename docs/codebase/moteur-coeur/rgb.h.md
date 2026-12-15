# `include/constants/rgb.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/rgb.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (changement de permissions uniquement : `100644` → `100755` dans le commit `40d09fdcfdeb52d1dba68baaf544ef1013aeaa78` ; contenu identique à `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros de construction, d'extraction et de test des couleurs au format **RGB555** (15 bits utiles + 1 bit de transparence/alpha en bit 15) utilisé par le PPU GBA (palettes BG/OBJ, effets météo, cycle jour/nuit, traitement d'image, animations de combat), ainsi que les constantes de couleurs de base (`RGB_BLACK`, `RGB_WHITE`, `RGB_RED`, etc.).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par les fichiers C et assembleur/macros qui manipulent des couleurs 16 bits (`u16`).
- **Structures & état global :** Aucune structure ni variable globale ; uniquement des macros préprocesseur :
  - **Extraction** (`include/constants/rgb.h:4-6`) : `GET_R(color)`, `GET_G(color)`, `GET_B(color)` extraient les composantes 5 bits (`0..31`).
  - **Construction** (`include/constants/rgb.h:8-10`) :
    - `RGB(r, g, b)` : `((r) | ((g) << 5) | ((b) << 10))` (sans masquage).
    - `RGB2(r, g, b)` : `(((b) << 10) | ((g) << 5) | (r))` (ordre d'évaluation inversé pour le matching `agbcc` d'origine).
    - `_RGB(r, g, b)` : masque chaque composante avec `& 0x1F` avant décalage et addition.
  - **Alpha / bit 15** (`include/constants/rgb.h:12-13`) : `RGB_ALPHA` (`1 << 15`), `IS_ALPHA(color)` (`((color) & RGB_ALPHA)`).
  - **Constantes** (`include/constants/rgb.h:15-23`) : `RGB_BLACK`, `RGB_WHITE`, `RGB_RED`, `RGB_GREEN`, `RGB_BLUE`, `RGB_YELLOW`, `RGB_MAGENTA`, `RGB_CYAN`, `RGB_WHITEALPHA`.
- **Interactions avec le reste du dépôt :** Utilisé notamment par `src/palette.c`, `src/field_weather.c`, `src/day_night.c`, `src/image_processing_effects.c`, `src/title_screen.c` et `data/battle_anim_scripts.s`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.
*(Note mineure : `RGB(r, g, b)` et `RGB2(r, g, b)` ne masquent pas les composantes sur 5 bits, contrairement à `_RGB(r, g, b)`, ce qui est intentionnel dans `pret/pokeemerald` pour les constantes littérales.)*

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `include/constants/rgb.h` : Le fichier possède le bit exécutable (`100755`) suite au commit `40d09fdcfdeb52d1dba68baaf544ef1013aeaa78` du fork, sans raison fonctionnelle pour un header C.
- `include/constants/rgb.h:8-10` : Coexistence de trois macros (`RGB`, `RGB2`, `_RGB`) héritée du matching `agbcc` de `pret/pokeemerald`.
