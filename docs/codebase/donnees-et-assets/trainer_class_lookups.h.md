# `trainer_class_lookups.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/trainer_class_lookups.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — plusieurs renommages/documentations historiques des classes, notamment les constantes Brendan/May/RS et Pokéfan/Ranger; les deux tables restent basées sur les IDs des Battle Frontier.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier traduit les classes de l'architecture Battle Frontier/Facility vers deux représentations: l'image du sprite d'entraîneur (`TRAINER_PIC_*`) et la classe nominale affichée/utilisée pour la musique (`TRAINER_CLASS_*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les tableaux sont consultés au moment de construire les sprites ou récupérer la classe d'un entraîneur facility, notamment dans Battle Tower, Battle Pyramid, Trainer Hill, PokéNav, Union Room et les sprites d'entraîneur.
- **Structures & état global :** deux tableaux `const u8[82]`, indexés par `FACILITY_CLASS_*` de `0x00` à `0x51`. `gFacilityClassToPicIndex` associe chaque classe à une image; `gFacilityClassToTrainerClass` associe à une classe de dialogue/annonce.
- **Fonctions clés :** aucune fonction n'est définie. `FacilityClassToPicIndex` et `FacilityClassToTrainerClass` dans `src/pokemon.c:8255-8261` servent de wrappers, tandis que plusieurs consommateurs indexent directement les tableaux.
- **Interactions avec le reste du dépôt :** dépend des constantes `FACILITY_CLASS_*`, `TRAINER_PIC_*` et `TRAINER_CLASS_*` de `include/constants/trainers.h`; alimente Battle Tower, Battle Dome/Pyramid, Trainer Hill, PokéNav Match Call, Union Room, Secret Bases et battle controllers.

```mermaid
flowchart LR
  Facility[FACILITY_CLASS_*] --> Pic[gFacilityClassToPicIndex]
  Facility --> Class[gFacilityClassToTrainerClass]
  Pic --> Tower[Battle Tower/Hill/Dome]
  Pic --> Nav[PokéNav/Union Room]
  Class --> Music[Musique/classes trainer]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- Les 82 entrées couvrent exactement les IDs `FACILITY_CLASS_*` de 0 à 81 (`FACILITY_CLASSES_COUNT=0x52`) selon `include/constants/trainers.h:123-205`; aucune lacune locale n'a été trouvée.

## 5. Oublis & parties incomplètes
- Rien à signaler: les deux tables ont chacune 82 entrées uniques et couvrent tout l'espace contigu des classes facility vérifié.

## 6. Code bizarre / à revoir
- Faible — plusieurs classes facility différentes sont volontairement consolidées vers une même classe ou image, par exemple Team Aqua/Team Magma, les variants mâle/femelle des triathlètes, ou Brendan/May en classe Rival. Cette compactage est cohérent mais masque les variations narratives sous des aliases; les consommateur doivent conserver l'ID facility séparément.
