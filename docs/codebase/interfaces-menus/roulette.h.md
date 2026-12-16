# `roulette.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/roulette.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Non identifié — seule l'ajout historique de cette constante est visible; aucun changement SDL2 propre dans les cinq derniers commits ciblés.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header expose le bit du mode spécial de la roulette utilisé lorsque la partie est jouée un jour de service du Game Corner. Il encode une bandelette dans `gSpecialVar_0x8004` pour combiner le choix de table avec le tarif spécial.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ROULETTE_SPECIAL_RATE` est lu au démarrage de `src/roulette.c` et lors de l'affichage des mises. Les scripts de roulette écrivent aussi les bits dans `gSpecialVar_0x8004`.
- **Structures & état global :** aucune structure; l'état est transporté par `gSpecialVar_0x8004`. Le bit 7 représente le mode spécial, le bit 0 représente l'une des deux tables, et `GET_MIN_BET_ID` combine ces bits avec les quatre tarifs possibles.
- **Fonctions clés / constantes structurantes :**
  - `ROULETTE_SPECIAL_RATE` : masque `1 << 7`.
  - Dans `src/roulette.c:155-156`, `GET_MIN_BET_ID(var)` combine table `(var & 1)` et mode spécial `((var >> 7) * 2)` pour indexer `sTableMinBets`.
- **Interactions avec le reste du dépôt :** consommée par `src/roulette.c:1135-1139,3445-3469` et les scripts `data/scripts/roulette.inc`; dépend de `gSpecialVar_0x8004`, `sRouletteTables` et `sTableMinBets`.

```mermaid
flowchart LR
    A[gSpecialVar_0x8004] --> B{bit 0: table}
    A --> C{bit 7: service spécial}
    B --> D[tableId]
    C --> E[isSpecialRate]
    D --> F[GET_MIN_BET_ID]
    E --> F
    F --> G[sTableMinBets]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification du masque et de son utilisation; seul le bit 7 est testé, les autres bits ne sont pas masqués avant l'entrée dans `gSpecialVar_0x8004`, mais les deux consommateurs connus lisent séparément les bits 0 et 7.

## 5. Oublis & parties incomplètes
- Rien à signaler. La constante est unique, documentée et reprise dans les chemins init/message de roulette.

## 6. Code bizarre / à revoir
- **Faible — `include/constants/roulette.h:5`, `src/roulette.c:155-156` — packing `gSpecialVar_0x8004` :** le masque spécial est dupliqué dans une macro locale qui calcule l'index des mises via le décalage 7 au lieu d'une abstraction dédiée de configuration roulette.
