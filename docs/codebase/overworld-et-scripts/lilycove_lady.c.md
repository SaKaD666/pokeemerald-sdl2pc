# `lilycove_lady.c`

## 1. Carte d'identité
- **Fichiers :** `include/lilycove_lady.h`, `src/lilycove_lady.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui — les modifications du fork concernent surtout les appels du portage et l'architecture SDL2 autour du fichier; aucun changement historique spécifique au fork n'est visible dans `git log -n 5` sur ces deux fichiers. Le contenu central est du port `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module gère les trois variantes de la dame de Lilycove: la dame de quiz, la dame des favoris et la dame des concours. Il initialise son identité au début d'une partie, conserve son état dans `gSaveBlock1Ptr->lilycoveLady`, prépare ses questions/items/Pokéblocks, alimente les scripts avec les noms et prix, et participe au mélange d'enregistrement.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitLilycoveLady` est appelé depuis `src/new_game.c:204` après la nouvelle partie. Le script du Centre Pokémon lit l'identifiant via `Script_GetLilycoveLadyId` dans `data/scripts/lilycove_lady.inc`, puis branche vers une sous-machine de dame. `ResetLilycoveLadyForRecordMix` est appelé depuis `src/record_mixing.c:703` après réception des données mélangées. Les fonctions Buffer/State sont enregistrées comme specials scripts dans `data/specials.inc`.
- **Structures & état global :** Union `LilycoveLady` en sauvegarde contenant `LilycoveLadyQuiz`, `LilycoveLadyFavor` et `LilycoveLadyContest`; pointeurs EWRAM temporaires `sFavorLadyPtr`, `sQuizLadyPtr`, `sContestLadyPtr`. Les données textuelles/quiz sont déclarées dans `src/data/lilycove_lady.h`.
- **Fonctions clés :** `InitLilycoveLady` choisit une des trois dames à partir des deux octets faibles de l'ID entraîneur; `Init*Lady` initialise chacune dans le bloc de sauvegarde. Les fonctions `FavorLady*` gèrent demande, objet aimé, seuil cinq cadeaux et prix. Les fonctions `QuizLady*` gèrent Easy Chat, auteur, réponse, prix et challenger. Les fonctions `ContestLady*` gèrent catégorie, saveur des Pokéblocks, noms du Pokémon, seuils et TV.
- **Interactions avec le reste du dépôt :** `src/new_game.c`, `src/record_mixing.c`, `src/tv.c`, `src/pokeblock.c`, `src/easy_chat.c`, `src/item_menu.c`, scripts Lilycove, specials, union de sauvegarde `include/global.h:852-902` et données `src/data/lilycove_lady.h`.

```mermaid
flowchart TD
    A[New Game] --> B[InitLilycoveLady]
    B --> C{ID entraîneur modulo 6}
    C --> D[Quiz Lady]
    C --> E[Favor Lady]
    C --> F[Contest Lady]
    G[Script Lilycove] --> H[GetLilycoveLadyId]
    H --> D
    H --> E
    H --> F
    I[Record Mix] --> J[ResetLilycoveLadyForRecordMix]
```

## 4. Défauts, bugs & risques techniques
- Risque confirmé sur faible mémoire dans `src/record_mixing.c:688-704`, couplé à `QuizLadyClearQuestionForRecordMix` dans `src/lilycove_lady.c:547-568`: si la dame courante est la dame de quiz, `ReceiveLilycoveLadyData` alloue `LilycoveLady`; en cas d'échec `Alloc` retourne immédiatement avant de copier les données reçues et avant `ResetLilycoveLadyForRecordMix`. La réinitialisation normale du mélange est donc court-circuitée.
- `InitLilycoveLady` sélectionne une dame via `(trainerId[1] << 8 | trainerId[0]) % 6 >> 1` dans `src/lilycove_lady.c:61-77`. Les trois dames sont donc des paires d'indices modulo six; aucune validation n'est faite sur `id`, mais les branches donnent exactement 0,1,2 après `%6 >>1`.
- `ContestLadySavePlayerNameIfHighSheen` utilise `<=` dans `src/lilycove_lady.c:655-662`: elle remplace le nom du détenteur du meilleur sheen à égalité. Le nom précédent est volontairement écrasé par la première valeur de même score reçue en dernier; aucune règle sur l'origine n'est vérifiée. Comportement à confirmer comme prévu.

## 5. Oublis & parties incomplètes
- `InitLilycoveLadyRandomly` est explicitement marquée `// Unused` dans `src/lilycove_lady.c:96-113`; elle ne semble avoir aucun appel externe dans le dépôt.
- Plusieurs fonctions publiques du header minimal ne sont pas toutes déclarées malgré leur utilisation comme specials C: les déclarations manquantes sont générées indirectement par les scripts ou des headers plus larges. [À VÉRIFIER : cohérence du registre `def_special`/prototypes à l'échelle globale].

## 6. Code bizarre / à revoir
- `BufferQuizAuthorName` contient une boucle et une vérification de longueur redondantes dans `src/lilycove_lady.c:340-361`: elle compare les longueurs puis parcourt encore chaque caractère sans réutiliser `nameLen` dans le bloc externe.
- `QuizLadyClearQuestionForRecordMix` fait jusqu'à quatre essais aléatoires puis une correction modulo, dans `src/lilycove_lady.c:547-568`, pour éviter que deux quiz consécutifs aient la même question.
- `ResetContestLadyContestData` réinitialise aléatoirement catégorie et compteurs dans `src/lilycove_lady.c:563-609`; elle est appelée depuis plusieurs états distincts de reset, ce qui concentre plusieurs modalités de mélange dans une seule fonction.
