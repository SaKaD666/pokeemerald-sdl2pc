# `include/constants/contest.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/contest.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — l’historique recentralise des constantes pret de concours (documentation des 48 effets, 25 flags d’IA, IDs gagnants et compteurs); aucun changement SDL2 spécifique n’est visible.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header décrit les paramètres du système Contest: rangs, types, appels, entrées/participant, gagnants des peintures, flags d’IA, effets d’attaques et starters de combos. Il fournit les identifiants utilisés aussi bien par les scripts que par les tables de moves/opponents Contest.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts modifient `VAR_CONTEST_TYPE`, les handlers Contest utilisent les ranks/effects, les 48 effets sont lus depuis `gContestMoves` pour chaque appel, et les scripts AI sont filtrés par les flags `CONTEST_AI_*`.
- **Structures & état global :** aucune structure n’est déclarée dans ce header. Les macros indexent/filtrent les sauvegardes des gagnants, les effect tables, `gContestMoves`, `gContestFinalStandings`, les categories et les tableaux de moves combo.
- **Fonctions clés :** aucune fonction déclarée; les consommateurs principaux sont [`src/contest.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/contest.c), [`src/contest_util.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/contest_util.c), [`src/contest_ai.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/contest_ai.c) et les données `src/data/contest_moves.h`.
- **Interactions avec le reste du dépôt :** [`include/contest.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/contest.h:6) inclut ce header; `data/contest_ai_scripts.s` utilise les flags/effect types; `src/data/contest_opponents.h` construit les ensembles d’IA; `src/contest_painting.c` utilise les IDs de gagnants.

```mermaid
flowchart LR
  A[Move/Contest data] --> B[CONTEST_EFFECT_*]
  B --> C[Effect type / appeal / jam]
  D[Contest opponent] --> E[CONTEST_AI_* flags]
  E --> F[contest_ai_scripts]
  G[VAR_CONTEST_TYPE] --> H[CONTEST_TYPE_*]
  H --> I[Contest rank / lobby]
  J[CONTEST_WINNER_*] --> K[contestWinners / paintings]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/contest.h:78-94` — 25 macros `CONTEST_AI_DUMMY_*` occupent les bits 7–31 d’un masque 32 bits mais sont décrits comme inactifs/dummy; toute logique qui combine `CONTEST_AI_COMMON` à des variables signées peut dépendre du comportement historique des décalages sur le bit 31.
- Faible — `include/constants/contest.h:151-158` — `CONTEST_EFFECT_TYPE_UNKNOWN=8` saute la valeur 7 sans sentinelle explicite; cette lacune peut être une valeur réservée mais aucune constante locale ne la documente.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/contest.h:78-94` — les 25 placeholders `CONTEST_AI_DUMMY_*` sont explicitement conservés et plusieurs restent sans scripts correspondants réels; ils servent surtout à réserver des bits historiques.
- Faible — `include/constants/contest.h:38-44` — les IDs 7–8 sont réservés aux données des deux peintures Hall sans emplacement actif dans les maps, tandis que seuls les IDs 1–6 sont actuellement affichés comme salles Hall.

## 6. Code bizarre / à revoir
- Faible — `include/constants/contest.h:29-47` — la plage des gagnants mélange un résultat artistique non sauvegardé (0), six Hall, deux données inutilisées (7–8) et cinq Museum (9–13); des offsets `-1` sont ensuite nécessaires dans plusieurs fonctions.
- Faible — `include/constants/contest.h:98-147` — les 48 effets 0–47 sont une table numérique héritée sans enum typé ni validation centrale contre `gContestEffectTable`/`sContestEffectDescription`.
- Faible — `include/constants/contest.h:160-220` — les 62 combo starters reprennent les IDs de moves plutôt qu’un espace abstrait stable; un décalage ou une modification des move constants peut seulement rester cohérent si les tables Contest sont mises à jour aussi.
