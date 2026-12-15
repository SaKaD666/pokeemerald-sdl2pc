# `wonder_news.c` / `wonder_news.h`

## 1. Carte d'identité
- **Fichiers :** `src/wonder_news.c`, `include/wonder_news.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère les métadonnées des récompenses (Baies) liées aux Wonder News (Cadeau Mystère / Mystery Gift).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `WonderNews_Reset()` (`src/wonder_news.c:42-51`) réinitialise `WonderNewsMetadata` et `VAR_WONDER_NEWS_STEP_COUNTER`.
  - `WonderNews_SetReward(newsType)` (`src/wonder_news.c:21-40`) sélectionne une Baie aléatoire selon le type de Wonder News reçu ou envoyé (`WONDER_NEWS_RECV_FRIEND`, `WONDER_NEWS_RECV_WIRELESS`, `WONDER_NEWS_SENT`).
- **Structures & état global :**
  - Lit et modifie `struct WonderNewsMetadata` via `GetSavedWonderNewsMetadata()` (`mystery_gift.c`), ainsi que `VAR_WONDER_NEWS_STEP_COUNTER` et `gSpecialVar_Result`.
- **Interactions avec le reste du dépôt :**
  - Utilise `mystery_gift.c`, `random.c`, `event_data.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Code mort FRLG (`src/wonder_news.c:54-103`) :** `WonderNews_IncrementStepCounter()` et `WonderNews_GetRewardInfo()` sont commentées `// Only used in FRLG` et ne sont pas déclarées dans `include/wonder_news.h`.
