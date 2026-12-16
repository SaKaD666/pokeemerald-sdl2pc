# `contest_link_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/contest_link_util.c`, `include/contest_link.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu pour les changements fonctionnels SDL2; aucune modification fonctionnelle identifiable dans les cinq derniers commits du fichier. Le fichier provient du code `pret` et a surtout été renommé/commenté dans l’historique, puis nettoyé des espaces en fin de ligne.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier met en place une compétition Contest reliée exclusivement entre joueurs Emerald. Il échange les données des Pokémon participants, synchronise le RNG, choisit le leader du lien, communique les catégories, puis initialise les concours et l’ordre des tours.

Il n’est utilisé que si aucun joueur Ruby/Sapphire n’est détecté dans la liaison; le chemin RS est géré dans `contest_link.c` et `contest_util.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ContestLinkTransfer()` dans `contest_util.c` crée la task principale. `Task_StartCommunication()` détecte les versions liées et affecte `Task_LinkContest_StartCommunicationEm` comme point d’entrée Emerald. Chaque phase utilise une task principale dont la fonction courante échange les données puis passe à sa fonction de suivi via `SetTaskFuncWithFollowupFunc()`/`SwitchTaskToFollowupFunc()`.
- **Structures & état global :** manipule `gTasks`, `gContestMons[CONTESTANT_COUNT]`, `gNumLinkContestPlayers`, `gContestPlayerMonIndex`, `gContestMonPartyIndex`, `gHighestRibbonRank`, `gRngValue`, `gContestRngValue`, `gContestLinkLeaderIndex`, `gBlockRecvBuffer` et les variables de script `gSpecialVar_0x8004`/`gSpecialVar_ContestCategory`. Le champ task `data[9]` porte la catégorie via la macro `tCategory`; `data[12]` porte l’état de standby et `data[0]` l’état de chaque protocole.
- **Fonctions clés :**
  - `Task_LinkContest_StartCommunicationEm()` lit le rang du ruban correspondant à la catégorie et initialise les données du Pokémon local.
  - `Task_LinkContest_CommunicateMonsEm()` envoie puis reçoit `struct ContestPokemon` pour tous les joueurs humains.
  - `Task_LinkContest_CommunicateRngEm()` fait envoyer la graine RNG uniquement par le joueur 0, puis la copie partout.
  - `Task_LinkContest_CommunicateLeaderIdsEm()` synchronise la valeur de leader reçue de chaque joueur.
  - `Task_LinkContest_CommunicateCategoryEm()` synchronise le choix de catégorie de chaque joueur.
  - `Task_LinkContest_SetUpContestEm()` détecte les catégories divergentes, génère éventuellement les participants IA, puis détermine le leader.
  - `Task_LinkContest_CommunicateAIMonsEm()` permet au leader d’envoyer les Pokémon IA nécessaires lorsque la liaison compte moins de quatre participants humains.
  - `Task_LinkContest_CalculateRound1Em()`/`Task_LinkContest_CalculateTurnOrderEm()` servent de transitions vers le calcul des points, l’ordre des tours et la finalisation.
- **Interactions avec le reste du dépôt :** appelé depuis `src/contest_util.c`; utilise les helpers de protocole définis dans `src/contest_link.c` et le routage final partagé par `Task_LinkContest_CommunicateRound1Points`, `Task_LinkContest_CommunicateTurnOrder` et `Task_LinkContest_FinalizeConnection`. Les structures viennent de `include/contest.h`, tandis que les déclarations publiques sont dans `include/contest_link.h`.

```mermaid
flowchart TD
    A[ContestLinkTransfer] --> B[Task_StartCommunication]
    B -->|Pas de joueur RS| C[Task_LinkContest_StartCommunicationEm]
    C --> D[Échange Pokémon]
    D --> E[Échange RNG]
    E --> F[Échange IDs leader]
    F --> G[Échange catégories]
    G --> H[Configuration / IA]
    H -->|moins de 4 humains| I[Échange Pokémon IA]
    H --> J[Calcul round 1]
    I --> J
    J --> K[Ordre des tours]
    K --> L[Finalisation liaison]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Valeur protocolaire magique `0x6E` dans `Task_LinkContest_CommunicateLeaderIdsEm`.** Tous les joueurs envoient un identifiant de leader constant sans aucune constante nommée ni commentaire expliquant sa sémantique; `src/contest_link_util.c:229-237`. Cette valeur peut simplement être un marqueur historique Emerald, mais elle rend le protocole difficile à auditer. Sévérité faible.
