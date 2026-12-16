# `ai_book_data.inc`

## 1. Carte d'identité
- **Fichiers :** `src/data/ai_book_data.inc`, `src/battle_ai_book.c`, `include/battle_ai_book.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — fichier entièrement généré ajouté par le port IA distillée; il fournit les 89 entraîneurs du livre Emerald bosses.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient les données binaires compactes du opening-book/hand-plan IA: 89 IDs d’entraîneurs triés, leurs records de validation (hash, offset de plan et flags), les plans de partie, 89 tables de 8 leads possibles et des tableaux placeholders pour décisions/payloads encore désactivés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/battle_ai_book.c` uniquement lorsque `AI_DISTILL_BOOK` est actif et que `IS_FRLG` est faux. `AiBook_FindIndex()` utilise ensuite les IDs pour une recherche binaire, puis `AiBook_LookupHandPlan()`/`AiBook_GetLeadTable()` décodent les octets.
- **Structures & état global :** Définit les compteurs/version/hash, puis `sAiBookTrainerIds[89]`, `sAiBookTrainerRecords[712]`, `sAiBookPlans[1415]`, `sAiBookLeadTables[712]` éléments u16, avec deux tableaux placeholders `[1]` pour payload/entries. Toutes les données sont `static const` dans la compilation du fichier C.
- **Fonctions clés :** `sAiBookTrainerIds` fournit l’index trié; chaque record de 8 octets contient hash/config, offset, flags et compte d’entrées; `sAiBookPlans` contient les plans légers/complets compactés; `sAiBookLeadTables` fournit exactement 8 espèces par table selon `AI_BOOK_EXACT_LEADS`.
- **Interactions avec le reste du dépôt :** consommé par `battle_ai_book.c` et défini dans le même format que `include/battle_ai_book.h`. Les données couvrent les structures `Trainer`/parties; aucune occurrence runtime appelante n’a été trouvée hors du pair.

```mermaid
flowchart LR
  A[make_book.py generated data] --> B[ai_book_data.inc]
  B --> C[sAiBookTrainerIds sorted]
  C --> D[AiBook_FindIndex]
  D --> E[sAiBookTrainerRecords stride 8]
  E --> F[party hash + flags]
  F --> G[sAiBookPlans]
  F --> H[sAiBookLeadTables]
  G --> I[AiBook_LookupHandPlan]
  H --> J[AiBook_GetLeadTable]
```

## 4. Défauts, bugs & risques techniques
- **Faible — confirmé:** Les dimensions déclarées des plans et lead tables ne sont pas vérifiées par `_Static_assert` dans `src/battle_ai_book.c:16-21`; seul l’ID index et les records sont actuellement protégés. Une modification manuelle du `.inc` peut changer `sAiBookPlans`/`sAiBookLeadTables` sans erreur de compilation.
- **Faible — confirmé:** `AI_BOOK_DATA_SOURCE_HASH` et `AI_BOOK_DATA_SCOPE` sont déclarés dans `src/data/ai_book_data.inc:5-7`, mais le lecteur ne les vérifie pas: seul `AI_BOOK_DATA_GEN_TAG` intervient dans le hash, dans `src/battle_ai_book.c:55-68`. Une donnée provenant d’une autre source peut donc passer si le reste du format reste compatible sans que le scope/source soit contrôlé.
- **Incomplet — confirmé:** Les données de décisions sont absentes (`AI_BOOK_BYTES_PAYLOADS=0`, `AI_BOOK_VERIFIED_ENTRIES=0`) et les tableaux ne contiennent qu’un octet zéro dans `src/data/ai_book_data.inc:152-153`; `AiBook_LookupDecision()` retourne volontairement FALSE dans `src/battle_ai_book.c:224-242`.

## 5. Oublis & parties incomplètes
- Les métadonnées `AI_BOOK_DATA_SOURCE_HASH`/`SOURCE_HASH` ne sont accompagnées d’aucune validation runtime dans le pair; elles servent surtout de provenance générateur.
- Les constantes byte-size déclarées ne sont pas toutes reliées à `sizeof()` pour les plans, lead tables, payloads et entries. La cohérence dépend actuellement du script de génération.
- L’intégration battle est absente: la fiche `battle_ai_book.c` indique qu’aucun appelant actif n’a été trouvé dans le dépôt.

## 6. Code bizarre / à revoir
- Le fichier entier porte le commentaire `Generated ... do not edit`, mais les données sont compilées directement comme des tableaux C statiques modifiables uniquement par rediffusion du générateur dans `src/data/ai_book_data.inc:1-2`.
- Les compteurs sont dupliqués à plusieurs niveaux (`TRAINER_COUNT`, taille C, bytes, lead table count) et aucune assertion globale ne calcule `AI_BOOK_BYTES_TOTAL` à partir des quatre sections dans `src/data/ai_book_data.inc:8-19`.
