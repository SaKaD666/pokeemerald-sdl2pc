# `field_region_map.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_region_map.c`, `include/fieldmap.h`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui — ajout d'un retour sécurisé en cas d'échec de `Alloc`, ajout de `SetFrameViewToGbaSize(TRUE/FALSE)` au tour du mode SDL2, et suppression des anciens `#ifdef PLATFORM_SDL2` autour de ces appels.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier pilote la carte régionale murale affichée lorsque le joueur interagit avec une métatile de carte régionale. Il initialise une seconde vue GBA/SDL2 fixe, affiche les noms de régions, place l'icône du joueur et un curseur, traite A/B et les déplacements du curseur, puis restitue le callback précédent du champ.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Une métatile de carte régionale retourne `EventScript_RegionMap` depuis `src/field_control_avatar.c:424-427`; le script appelle ensuite `FieldShowRegionMap`, enregistré comme spécial dans `data/specials.inc:271`. `FieldShowRegionMap` installe `CB2_FieldShowRegionMap`, qui appelle `FieldInitRegionMap` avec `CB2_ReturnToFieldContinueScriptPlayMapMusic` comme callback de retour.
- **Structures & état global :** `sFieldRegionMapHandler` est alloué en EWRAM et contient `MainCallback callback`, un champ `u32 unused`, `struct RegionMap regionMap` et un état `u16`. Les deux arrière-plans sont définis par `sFieldRegionMapBgTemplates`; les fenêtres titre et nom de section sont définies par `sFieldRegionMapWindowTemplates`.
- **Fonctions clés :** `FieldInitRegionMap` alloue l'état, bascule vers le mode cadre GBA sur SDL2 et installe le callback d'initialisation. `MCB2_InitRegionMapRegisters` réinitialise les GPU/BG/OAM/palettes puis active les callbacks VBlank/main. `FieldUpdateRegionMap` pilote une machine à états sur six phases : création de carte, dessin, activation des BG, entrée utilisateur, fondu de sortie, nettoyage. `PrintRegionMapSecName` remplit la fenêtre du nom de section ou efface celle-ci quand aucune section n'est sélectionnée.
- **Interactions avec le reste du dépôt :** Réutilise `struct RegionMap` et les fonctions du module `region_map.c`; crée les sprites via `CreateRegionMapPlayerIcon/Cursor`; utilise les fenêtres, textes, polices, palette et chaînes du moteur; synchronise les copies BG, OAM et palettes depuis les callbacks main/VBlank; utilise `SetFrameViewToGbaSize` pour imposer/restaurer le cadre GBA natif.

```mermaid
stateDiagram-v2
    [*] --> Allocation
    Allocation --> Erreur: Alloc NULL
    Erreur --> CallbackPrecedent
    Allocation --> Init: Alloc OK
    Init --> Dessin
    Dessin --> Ouverture: fade terminé
    Ouverture --> Interaction
    Interaction --> Interaction: déplacement/cursor
    Interaction --> Fermeture: A ou B
    Fermeture --> Nettoyage: fade terminé
    Nettoyage --> CallbackPrecedent
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- Le champ `unused` de `sFieldRegionMapHandler` à `src/field_region_map.c:31-37` est conservé sans effet, mais il n'entraîne ni accès ni écriture incorrecte.

## 5. Oublis & parties incomplètes
- Aucun TODO/FIXME trouvé dans ce fichier. Sur échec d'allocation, `FieldInitRegionMap` appelle directement le callback précédemment demandé à `src/field_region_map.c:93-101`; aucun frame GBA n'a encore été activé à cet endroit.
- Le nom `u32 unused` reste incomplet/vestigial par rapport à sa construction, sans utilisation ni raison documentaire précise.

## 6. Code bizarre / à revoir
- `sFieldRegionMapHandler` contient un champ `u32 unused` dans `src/field_region_map.c:31-37`, vraisemblablement historique, qui pourrait être supprimé si la compatibilité binaire n'est pas requise.
- Les transitions sont des états numériques 0 à 6 dans `src/field_region_map.c:124-209` sans enum nommé; le fichier reste lisible mais les états pourraient être nommés pour réduire les erreurs de maintenance.
