# `contest_ai_scripts.s`

## 1. Carte d'identité
- **Fichiers :** `data/contest_ai_scripts.s`, `asm/macros/contest_ai_script.inc`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — l’historique récent contient une migration du format de pointeurs `quad` vers `ptrvalue`/macro port 64 bits.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient les scripts bytecode de l’IA Contest. Il associe sept scripts actifs utiles à des flags AI et conserve vingt-cinq scripts dummy plus plusieurs scripts explicitement inutilisés. Les macros assemblées encodent les opcodes, valeurs et pointeurs consommés par `ContestAI_DoAIProcessing`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `gContestAI_ScriptsTable` est indexé par `eContestAI.currentAIFlag` depuis `src/contest_ai.c:351`. Chaque script utilise les macros de `asm/macros/contest_ai_script.inc`, puis le script interprète les opcodes 0x00–0x87 et peut modifier les scores des quatre moves.
- **Structures & état global :** la table contient `AI_CheckBadMove`, `AI_CheckCombo`, `AI_CheckBoring`, `AI_CheckExcitement`, `AI_CheckOrder`, `AI_CheckGoodMove`, `AI_Erratic`, puis les scripts dummy `AI_Nothing`; les scripts utilisent les valeurs `CONTEST_EFFECT_*`, catégories/ranks, l’état `eContestAI`, les points, l’excitation et les tours.
- **Fonctions clés :** `AI_CheckBadMove`/`AI_CheckGoodMove` ajustent les effets utiles; `AI_CheckCombo` récompense les starters/finishers; `AI_CheckBoring` pénalise les répétitions; `AI_CheckExcitement` adapte les moves à l’excitation; `AI_CheckOrder` gère l’ordre du prochain tour; `AI_Erratic` ajoute une variante aléatoire.
- **Interactions avec le reste du dépôt :** fourni à l’interpréteur `ContestAI_DoAIProcessing` dans `src/contest_ai.c`, dépend des constantes Contest et des données `gContestMoves/gContestEffects`, et utilise les macros centralisées d’`asm/macros/contest_ai_script.inc`.

```mermaid
flowchart TD
    A[AI flag contestant] --> B[gContestAI_ScriptsTable]
    B --> C[Script bytecode]
    C --> D[Macros opcode/operand]
    D --> E[ContestAICmd dispatcher]
    E --> F[Modification moveScores]
```

## 4. Défauts, bugs & risques techniques
- **Macro `if_most_jamming_move` mal typée.** `asm/macros/contest_ai_script.inc:297-300` utilise `.4bye \\destination` au lieu de l’instruction 32 bits attendue `.4byte`. Cette macro ne correspond pas aux pointeurs `ptrvalue` des autres branches et peut produire une erreur/encodage invalide dans le script. Le nom exact est `if_most_jamming_move`.
- **Scripts avec corrections selon `BUGFIX` dont le chemin historique peut rester actif.** Plusieurs scripts inversent `if_appeal_num`, `if_used_combo_starter` ou utilisent des constantes selon `BUGFIX`; avec `BUGFIX` désactivé, les variantes historiques peuvent conserver des comportements discutés dans les commentaires. Exemples: `data/contest_ai_scripts.s:398-424,500-530`.
- **Macro script non bornée côté cible.** Les macros écrivent des pointeurs branchements vers des labels sans vérification locale que le label appartient au script courant; un label absent est une erreur d’assemblage, mais une boucle/cycle mauvais reste possible au runtime si mal résolu.

## 5. Oublis & parties incomplètes
- `AI_CheckTiming`, `AI_AvoidStartle`, `AI_PreferMostAppealingMove`, `AI_CheckOrder` et plusieurs branches sont explicitement inutilisées ou conservées hors table active. `data/contest_ai_scripts.s:39-216,217-216,500-550`.
- Les 25 scripts dummy pointent tous vers `AI_Nothing`, ce qui confirme qu’ils sont réservés mais sans comportement distinct.

## 6. Code bizarre / à revoir
- La table contient un mélange de scripts actifs, non utilisés et dummy dans un même ensemble de 32 flags, avec commentaires locaux expliquant les intentions. `data/contest_ai_scripts.s:17-37`.
- Plusieurs scripts utilisent des branches aléatoires avec seuils littéraux 50/125/127/150/220 sans constantes nommées. `data/contest_ai_scripts.s:217-680`.
