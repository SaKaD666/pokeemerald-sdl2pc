# `src/data/party_menu.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/party_menu.h`, `include/constants/party_menu.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — retrait de chemins GBA identifiés dans l’historique récent, mais surtout maintien des données de présentation du menu équipe utilisées par SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier est le catalogue de données du menu équipe: templates BG/fenêtres, positions des six slots, coordonnées des icônes, palettes, tilemaps, chaînes d’action, templates sprites, animations Poké Ball/statuts et actions contextuelles. Il alimente toute la composition du menu sans contenir la machine à états principale.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les tableaux statiques sont inclus dans `src/party_menu.c`; ils sont lus lors de l’initialisation des BG/fenêtres, du rendu des slots et de la création des sprites.
- **Structures & état global :** utilise `PARTY_SIZE = 6`, quatre layouts (`SINGLE`, `DOUBLE`, `MULTI`, `MULTI_SHOWCASE`), les templates `WindowTemplate`, `SpriteTemplate`, `BgTemplate` et les palettes/anim tables.
- **Fonctions clés :** aucune fonction locale; les données sont consommées par les callbacks de setup, navigation, rendu des icônes et actions du menu dans `party_menu.c`.
- **Interactions avec le reste du dépôt :** dépend de la police/texte, des assets `graphics/party_menu`, des icônes Pokémon, des objets portés, des status icons et des constantes de `include/constants/party_menu.h`.

```mermaid
flowchart LR
    PartyMenu[party_menu.c] --> Layout[sPartyMenuSpriteCoords]
    PartyMenu --> Windows[WindowTemplate]
    PartyMenu --> Text[Action/Description tables]
    PartyMenu --> Sprites[Poké Ball/Status templates]
    Layout --> Render[Render slots]
    Windows --> Render
    Text --> Menu[Actions joueur]
    Sprites --> Render
```

## 4. Défauts, bugs & risques techniques
- Faible — `src/data/party_menu.h:1121-1130`, symbole `sMultiBattlePartnersPartyMask`: le commentaire annonce le 7e slot Cancel et le 8e slot inaccessible, mais le tableau est déclaré pour `PARTY_SIZE + 2 = 8` et n’initialise que sept valeurs. Le huitième élément est automatiquement à FALSE, donc le comportement actuel est probablement cohérent; l’ordre des sept premiers doit néanmoins être gardé synchronisé avec les slots partenaire.

## 5. Oublis & parties incomplètes
- Faible — `src/data/party_menu.h:575-596,681-687,1145-1152`, symboles `sUnusedWindowTemplate1`, `sUnusedWindowTemplate2`, `sUnusedData`, `sUnused_StatStrings`: des templates, données numériques et chaînes HP/ATK/DEF sont conservés sans usage identifié dans le dépôt.
- Faible — `src/data/party_menu.h:920-968`, symboles `sSmallPokeballAnim_Blank1` à `sSmallPokeballAnim_Blank4`: quatre animations vides sont déclarées comme jamais utilisées, conservées pour une ancienne animation bounce confirm/cancel.

## 6. Code bizarre / à revoir
- Faible — `src/data/party_menu.h:1121-1130`, symbole `sMultiBattlePartnersPartyMask`: tableau de huit slots pour traiter au plus sept positions visibles, avec valeurs implicites et commentaires absents pour l’ordre exact des partenaires.
- Faible — `src/data/party_menu.h:681-687`, symbole `sUnusedData`: 58 valeurs hexadécimales sans nom ni lecteurs actifs, conservées comme dette technique historique.
