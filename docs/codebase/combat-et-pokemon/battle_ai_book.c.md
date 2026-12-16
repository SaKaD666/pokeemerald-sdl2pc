# `battle_ai_book.c` + `battle_ai_book.h`

## 1. Carte d'identité
- **Fichiers :** `include/battle_ai_book.h`, `src/battle_ai_book.c`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui (nouveau runtime d'opening-book/hand-plan porté par les commits `a220d189efbe78f0a049fc7fde714857945377f1` et données générées associées)
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Fournit la lecture binaire de plans hors ligne pour 89 entraîneurs du scope bosses Emerald. Il peut valider un entraîneur par un hash de configuration et décoder soit un plan léger, soit un plan complet avec préférence de lead et orientation par monstre. Les décisions vérifiées futures sont annoncées mais ne sont pas encore décodées.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les lookup sont publics, mais aucun appelant externe n'a été trouvé dans le dépôt. `battle_ai_book.c` est compilé avec `AI_DISTILL_BOOK`; sinon il fournit des stubs retournant FALSE.
- **Structures & état global :** `AiBookHandPlan`, `AiBookMonPlan` et `AiBookDecision` décrivent les plans décodés. Les données générées sont statiques: trainer IDs, 8-byte records, plan bytes, lead tables, payloads and entries. Aucun état EWRAM hors du hook TESTING `sTestForceOffTrainerId`.
- **Fonctions clés :** `AiBook_HashTrainer()` calcule un fingerprint FNV partiel; `AiBook_FindIndex()` fait une recherche binary; `ValidatedRecord()` applique off-switch, force-off test et hash; `AiBook_LookupHandPlan()` décode les plans; `AiBook_GetLeadTable()` fournit les 8 leads exacts; `AiBook_LookupDecision()` est actuellement un stub de fallback.
- **Interactions avec le reste du dépôt :** Dépend du type `Trainer` dans `include/data.h`, des données générées `src/data/ai_book_data.inc`, et des flags build dans `include/battle_ai_book.h`. Aucun fichier battle actif ne l'appelle actuellement.

```mermaid
flowchart LR
  A[Trainer battle] -. no caller found .-> B[AiBook lookup]
  B --> C[ValidatedRecord]
  C --> D[Hash trainer]
  C --> E[Binary trainer index]
  E --> F[Hand plan / lead table]
  G[Verified decision] --> H[Not implemented]
```

## 4. Défauts, bugs & risques techniques
- **Hash ne couvre pas réellement la partie:** `AiBook_HashTrainer()` ne lit que `partySize`, `doubleBattle` et les flags configuration, pas les espèces ni le contenu de la partie (`src/battle_ai_book.c:55-68`). Malgré les commentaires qui parlent de party/config fingerprint, deux trainer structures ayant la même taille mais des Pokémon différents peuvent partager le même hash 16-bit.
- **Aucune intégration active:** aucune occurrence `AiBook_` autre que les définitions ne subsiste hors de ce pair (`src/battle_ai_book.c:55-269`, `include/battle_ai_book.h:149-168`). Les plans ne peuvent influencer une décision battle réelle actuellement.
- **Décodage vérifié absent:** `AiBook_LookupDecision()` vérifie une entrée mais n'en décode aucune et retourne toujours FALSE (`src/battle_ai_book.c:224-242`), donc le champ `AI_BOOK_FLAG_VERIFIED` est actuellement inerte.
- **Bornage incomplet des plans:** `AiBook_LookupHandPlan()` vérifie uniquement `planOffset < AI_BOOK_BYTES_PLANS`, puis lit jusqu'à 3 bytes par monstre dans `sAiBookPlans` sans vérifier `planOffset + taille requise <= AI_BOOK_BYTES_PLANS` (`src/battle_ai_book.c:118-194`). Une donnée binaire corrompue peut produire une lecture hors du tableau statique.

## 5. Oublis & parties incomplètes
- Les données générées sont uniquement pour le scope bosses Emerald; aucune donnée FRLG n'est présente actuellement (`src/battle_ai_book.c:9-13`, `src/data/ai_book_data.inc:1-12`).
- Le hook lead table existe mais aucun caller battle n'a été trouvé (`include/battle_ai_book.h:156-157`).
- `AiBook_LookupDecision()` conserve explicitement les zones payload/entry comme placeholders (`src/battle_ai_book.c:224-242`).
- Les _Static_assert vérifient les tailles globales des tableaux, pas le contenu, les offsets, ni les bornes de chaque plan (`src/battle_ai_book.c:17-21`).

## 6. Code bizarre / à revoir
- Le header affirme un O(log N) et un hash party/config, mais l'implémentation O(log N) est réelle tandis que le hash ne contient pas la composition de party (`include/battle_ai_book.h:149-152`, `src/battle_ai_book.c:55-68`).
- Les bits de full/cheap plan, flags et orientations sont décompactés avec plusieurs masks successifs sans type/enum central pour valider les champs hors plage (`src/battle_ai_book.c:118-194`).
