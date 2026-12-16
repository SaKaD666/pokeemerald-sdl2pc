# `trainer_class_names.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/trainer_class_names.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — aucune différence fonctionnelle avec `origin/main` n'a été trouvée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les noms affichables des classes d'entraîneurs. Il permet aux interfaces de combat, Match Call, Union Room, Battle Dome et aux utilitaires Pokémon de transformer un ID `TRAINER_CLASS_*` en texte lisible.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/data.c:326` avec les autres données centrales, puis exposé via `gTrainerClassNames` dans `include/data.h:138`. Il est consulté à chaque affichage nécessitant la classe d'un entraîneur plutôt que son nom propre.
- **Structures & état global :** `gTrainerClassNames[][13]` contient 66 chaînes indexées par les constantes `TRAINER_CLASS_*` comprises entre 0x00 et 0x41. Chaque ligne inclut l'espace pour 12 caractères encodés plus le terminateur EOS.
- **Fonctions clés :** Le fichier ne contient que des données. Les consommateurs indexent directement `gTrainerClassNames[trainerClass]`; `GetTrainerClassNameFromId` dans `src/pokemon.c:8282-8285` borne l'ID d'entraîneur puis lit la classe associée.
- **Interactions avec le reste du dépôt :** Les classes sont définies dans `include/constants/trainers.h:288-353`; les consommateurs principaux sont `battle_message.c`, `pokenav_match_call_list.c`, `pokenav_match_call_data.c`, `battle_dome.c`, `union_room.c` et `pokemon.c`.

```mermaid
flowchart LR
    A[TRAINER_CLASS_*] --> B[gTrainerClassNames]
    C[gTrainers[].trainerClass] --> B
    D[Résolveurs Union/Frontier/Dôme] --> B
    B --> E[Combat]
    B --> F[Pokénav Match Call]
    B --> G[Union Room / Battle Dome]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après vérification automatisée du contexte: les 66 constantes `TRAINER_CLASS_*` correspondent aux 66 entrées désignées, sans ID manquant ni doublon dans la plage 0–65. Toutes les chaînes vérifiées tiennent dans les 12 caractères avant EOS.

## 5. Oublis & parties incomplètes
Rien à signaler. Les constantes marquées inutilisées dans `include/constants/trainers.h:288-289` possèdent également une entrée, ce qui conserve un comportement historique stable.

## 6. Code bizarre / à revoir
Rien à signaler. Les variantes `PKMN TRAINER`, `RIVAL` et `RS PROTAG` utilisent toutes le même fragment d'affichage générique `{PKMN} TRAINER`, ce qui est une convention volontaire du moteur.