# `gift_ribbon_descriptions.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/gift_ribbon_descriptions.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — les noms d’exports historiques sont conservés; aucune modification fork identifiable dans les derniers commits du fichier.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient les 47 fragments de texte et les 64 paires de descriptions correspondant aux rubans cadeau distribués. Il permet au menu Rubans du Pokénav d’afficher le nom du ruban sur deux lignes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus dans `src/pokenav_ribbons_summary.c:145`. `GetGiftRibbonIds` construit les IDs depuis les Pokémon; `PrintGiftRibbonDescription` récupère puis affiche les deux pointeurs.
- **Structures & état global :** `gGiftRibbonDescriptionPointers[MAX_GIFT_RIBBON][2]` est une matrice de 64 lignes, chaque ligne contenant une partie 1 et une partie 2. `MAX_GIFT_RIBBON` vaut 64 dans `include/constants/pokemon.h:144`.
- **Fonctions clés :** Dans `src/pokenav_ribbons_summary.c:838-845`, la valeur sauvegardée non nulle est décrémentée de 1 puis utilisée comme `[ribbonId][line]`; 0 signale une case vide et les IDs 1 à 64 correspondent aux indices 0 à 63.
- **Interactions avec le reste du dépôt :** Dépend des constantes ruban et du format historique de save dans `include/constants/pokemon.h`/`include/global.h:1119`; alimenté par `gSaveBlock1Ptr->giftRibbons[]` et affiché par `pokenav_ribbons_summary.c`. Une autre voie peut écrire ces valeurs via `GiveGiftRibbonToParty` (`src/give_gift_ribbon_to_party.c:14-31`).

```mermaid
flowchart LR
    A[Gift ribbon ID 1..64] --> B[GiftRibbonDescriptionPointers]
    B --> C[Partie 1]
    B --> D[Partie 2]
    C --> E[PokeNav ribbons summary]
    D --> E
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié dans ce fichier. La matrice contient exactement 64 lignes, donc tout ID 1–64 est borné après décrémentation dans le lecteur confirmé du Pokénav.

## 5. Oublis & parties incomplets
Rien à signaler dans le fichier de données. Plusieurs rubans comme les vacances utilisent une seconde chaîne vide, ce qui est une représentation explicite destinée à l’affichage sur une seule ligne.

## 6. Code bizarre / à revoir
Rien à signaler. Les 47 fragments sont volontairement réutilisés pour former les 64 descriptions, une optimisation historique lisible par les noms des parties.
