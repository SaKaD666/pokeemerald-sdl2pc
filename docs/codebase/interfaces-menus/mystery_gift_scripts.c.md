# `mystery_gift_scripts.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_gift_scripts.c`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Ajouté dans l’historique du fork — c’est un tableau de bytecodes/script jeux original migré tel quel pour le système Mystery Gift, sans branche SDL2 locale identifiée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier définit les scripts déclaratifs qui synchronisent Wonder Card/News entre un serveur Mystery Gift et le client. Il décrit les ordres d’envoi/réception, chargement des données locales, sauvegarde, comparaison des cartes existantes, prompt de remplacement, messages dynamiques et résultats de fin.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `mystery_gift_server.c` instancie les scripts `gMysteryGiftServerScript_SendWonderNews` ou `SendWonderCard`; `mystery_gift_client.c` initialise son buffer depuis `gMysteryGiftClientScript_Init`, puis reçoit les scripts envoyés par le serveur via `CLI_RECV/CLI_COPY_RECV`.
- **Structures & état global :** les tableaux sont des instructions `MysteryGiftClientCmd` ou `MysteryGiftServerCmd`; client utilise `instr/parameter`, serveur ajoute `ptr/parameter`. Les pointeurs servent à charger des sous-scripts client, messages ou pointeurs de `goto`.
- **Fonctions clés :** `gMysteryGiftClientScript_Init` reçoit puis copie le script courant; `sClientScript_SaveCard/SaveNews` stocke données/carte/news et renvoie la fin; `sClientScript_AskToss` demande remplacement; `gMysteryGiftServerScript_SendWonderCard/News` prépare les données locales, vérifie compatibilité/existence et sélectionne les sous-scripts appropriés.
- **Interactions avec le reste du dépôt :** directement interprétés par [mystery_gift_client.c](./mystery_gift_client.c.md) et [mystery_gift_server.c](./mystery_gift_server.c.md); réutilise les structures/IDs link de [mystery_gift.h](./mystery_gift.h.md), les liens Mystery Gift et les buffers save/card/news.

```mermaid
flowchart TD
  A[Server choose News/Card script] --> B[Load client init + game data]
  B --> C[Client sends compatibility data]
  C --> D{Card or News}
  D -->|News| E[SaveNews / response]
  D -->|Card| F[Check existing card]
  F -->|Same| G[HadCard]
  F -->|No card| H[SaveCard + RAM script]
  F -->|Different| I[AskToss]
  I -->|Toss| H
  I -->|Keep| J[Dynamic cancel]
  E --> K[ReadyEnd + result]
  H --> K
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture des tailles relatives: `PTR_ARG(pointer)` utilise `sizeof(pointer)` pour les sous-scripts/messages, cohérent avec les copies et charges des interpréteurs. Les scripts sont des données constantes sans allocation locale.
- Les valeurs de branchement (`HAS_DIFF_CARD`, `HAS_NO_CARD`, `TRUE/FALSE`) sont partagées avec les interpréteurs; elles doivent rester synchronisées avec les fonctions `SVR_CHECK_EXISTING_CARD/SVR_READ_RESPONSE`, mais aucune incohérence visible n’apparaît dans les scripts lus.

## 5. Oublis & parties incomplètes
- Rien à signaler. Les opcodes des sous-scripts sont référencés dans leurs deux tableaux statiques et les entrées publiques sont utilisées par les moteurs client/server.
- Aucun TODO/FIXME ou branche vide n’est présent dans les tableaux.

## 6. Code bizarre / à revoir
- **Faible — `src/mystery_gift_scripts.c:7` — texte local `sText_CanceledReadingCard` :** seul ce message serveur est encodé directement comme tableau texte dans le fichier, tandis que les autres messages sont résolus par enums; c’est une exception explicite pour un échec dynamique.
- **Faible — `src/mystery_gift_scripts.c:101-105` — scripts statiques déclarés selon la taille des pointeurs :** `PTR_ARG` mélange taille avec pointeur dans les initialisateurs serveur, une convention compacte mais dépendante du respect exact de la taille du tableau.
