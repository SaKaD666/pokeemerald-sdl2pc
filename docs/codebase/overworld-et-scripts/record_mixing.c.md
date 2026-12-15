# `record_mixing.c`

## 1. Carte d'identité
- **Fichiers :** `src/record_mixing.c`, `include/record_mixing.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — les pointeurs stockés dans les tâches ont été adaptés des mots GBA vers le stockage natif `genericPtr`/pointeurs C; plusieurs tableaux et travaux historiques devenus inutilisés ont été supprimés.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier orchestre le mélange de records dans les secteurs secrets: collecte les données locales de bases secrètes, émissions TV, PokeNews, Mauville Old Man, Day Care, Battle Tower, Lilycove Lady, apprentis et Hall of Records, les transmet par blocs sur la liaison câblée/sans-fil, puis applique aux participants les données mélangées reçues.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `RecordMixingPlayerSpotTriggered` installe `Task_RecordMixing_Main` via la tâche d'entrée du Cable Club. Cette tâche prépare les buffers, échange les packets par chunks de 200 octets, lance `Task_DoRecordMixing`, effectue éventuellement une sauvegarde complète et rétablit la liaison.
- **Structures & état global :** `sSentRecord`/`sReceivedRecords` sont des unions de structures `PlayerRecordRS` ou `PlayerRecordEmerald` allouées en heap. Plusieurs pointeurs d'EWRAM donnent accès aux sauvegardes locales. `sRecordStructSize` sélectionne la taille du packet selon la présence de partenaires Ruby/Sapphire.
- **Fonctions clés :** `PrepareExchangePacket` construit les données locales; `Task_MixingRecordsRecv`, `Task_SendPacket` et `Task_CopyReceiveBuffer` transportent les blocs; `ReceiveExchangePacket` distribue chaque catégorie aux fonctions de réception; `Task_DoRecordMixing` applique les effets et sauvegarde; `ShufflePlayerIndices` décide quelles records partenaires sont attribuées à chaque joueur.
- **Interactions avec le reste du dépôt :** Appelé depuis les scripts/PC des bases secrètes via `RecordMixingPlayerSpotTriggered`. Utilise `link.c`/`link_rfu.c`, `secret_base.c`, `tv.c`, `lilycove_lady.c`, `record_mixing.c`, `mystery_event_script.c` pour les cadeaux, `battle_tower.c`, `daycare.c`, `frontier_util.c` et les effets de liaison.

```mermaid
flowchart LR
  A[PC record mixing] --> B[Task_RecordMixing_Main]
  B --> C[PrepareExchangePacket]
  C --> D[Task_SendPacket]
  D --> E[Liaison par chunks 200]
  E --> F[Task_CopyReceiveBuffer]
  F --> G[ReceiveExchangePacket]
  G --> H[Task_DoRecordMixing]
  H --> I[Sauvegarde et retour field]
```

## 4. Défauts, bugs & risques techniques
- **Risque moyen confirmé — allocations non vérifiées :** `Task_RecordMixing_Main` alloue `sSentRecord` et `sReceivedRecords` dans `src/record_mixing.c:317-320` puis les utilise ensuite sans vérifier `NULL`. Une pression mémoire ou une allocation échouée peut produire une déréférence/crash.
- **Risque moyen — allocation Lilycove Lady avec retour partiel :** `ReceiveLilycoveLadyData` alloue `lilycoveLady` dans `src/record_mixing.c:688-704`, mais si l'allocation échoue elle retourne avant toute copie; le mélange reste partiellement appliqué, déjà signalé dans l'audit lié à Lilycove Lady.

## 5. Oublis & parties incomplètes
- Plusieurs chemins Ruby/Sapphire utilisent des fonctions de conversion/sanitization historiques; dans `src/record_mixing.c:220-266`, la compatibilité dépend de détections `Link_AnyPartnersPlayingRubyOrSapphire` et `LinkDummy_Return2`, dont les limites exactes restent dépendantes du transport actif.
- `sBattleTowerSave_Duplicate` est assigné mais n'a pas de distinction fonctionnelle apparente avec `sBattleTowerSave` dans `src/record_mixing.c:96-101,129-133`; il semble redondant.

## 6. Code bizarre / à revoir
- Le fichier concentre plus de 1395 lignes de transport, conversion, mélange de plusieurs sous-systèmes et machines à états; `src/record_mixing.c:46-100,315-588,974-1044` illustre un fort couplage structurel.
- Les pointeurs sont maintenant stockés directement dans `genericPtr`, remplacant l'ancien découpage en deux `u16`, ce qui améliore PC mais masque des hypothèses d'alignement dans `src/record_mixing.c:376-388,580-588`.
