# `mystery_gift.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_gift.c`, `include/mystery_gift.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — pointeurs/envoyeurs historiques ont été ajustés avec le port PC; l’audit confirme surtout la suppression de branches GBA dans les fichiers proches, sans changement majeur recensé dans l’historique récent de ce fichier.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère la sauvegarde et la validation des Wonder Cards/News, les flags de réception, les stamps, les statistiques Battle/Trade et les données locales transmises à un serveur/client Mystery Gift. Il sert de couche de persistance/sécurité logique entre le menu Mystery Gift, les scripts, les cartes reçues et la sauvegarde.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ClearMysteryGift` initialise la zone à neuf jeu. `SaveWonderNews/SaveWonderCard` sont appelés lors de la réception; les getters servent aux menus/scripts. Les fonctions Link sont utilisées par `mystery_gift_client.c`/`mystery_gift_server.c` pour préparer, comparer et valider les données échangées. Les statistiques sont incrémentées par les chemins Trade/battle lorsque `sStatsEnabled` est actif.
- **Structures & état global :** `sStatsEnabled` garde l’autorisation temporaire d’incrément; `gSaveBlock1Ptr->mysteryGift` contient News/Card, CRC, métadonnées, questionnaire et deux historiques de trainer IDs. `MysteryGiftLinkGameData` copie les champs de validation, carte métadonnée, stamps, nom/TID, profil easy chat et ROM header.
- **Fonctions clés :** `Save/Validate` CRC + validation sémantique; `ClearSaved*` remet les zones/flags/scripts à zéro; `IsSavedWonderCardGiftNotReceived` mappe le flag de carte vers la table de reçus; `MysteryGift_TrySaveStamp` dépose un stamp libre; `MysteryGift_ValidateLinkGameData` teste les marqueurs Link; `MysteryGift_CheckStamps/CompareCardFlags` produisent les réponses serveur; `RecordTrainerId`/`IncrementCardStatForNewTrainer` évitent les doublons d’entraîneur.
- **Interactions avec le reste du dépôt :** appelé par `mystery_gift_menu.c`, `mystery_gift_view.c`, `mystery_gift_client.c`, `mystery_gift_server.c`, `wonder_news.c`, `field_specials.c`, `trade.c`, `union_room.c`, `script.c`, `event_data.c` et les écrans E-Reader/QR.

```mermaid
flowchart TD
    A[Réception Card/News] --> B[SaveWonderCard/News]
    B --> C[Validation type/ID/bg/send]
    C --> D[Clear anciennes données liées]
    D --> E[Copie struct + CRC]
    F[Serveur/client Link] --> G[Load/Validate LinkGameData]
    G --> H[Compare flags / Check stamps]
    E --> I[Menu/Script vérifie / active stats]
    I --> J[Record trainer IDs + increment capped stat]
```

## 4. Défauts, bugs & risques techniques
- **Stub `MysteryGift_LoadLinkGameData` confirmé.** La fonction retourne immédiatement sans remplir `data`, alors que `mystery_gift_client.c:201` l’appelle avant l’envoi Link. `src/mystery_gift.c:346-349`, symbole `MysteryGift_LoadLinkGameData`. Le résultat dépend donc d’un buffer déjà rempli ou reste zéro/non défini selon le chemin d’allocation.
- **Validation Link incomplète sur stamps/metadata.** `MysteryGift_ValidateLinkGameData` valide seulement quelques champs magiques et `isWonderNews`, sans vérifier `maxStamps`, les bornes des espèces dans `cardMetadata.stampData`, ni le CRC/forme des métadonnées reçues. `src/mystery_gift.c:351-372`, symbole `MysteryGift_ValidateLinkGameData`. `MysteryGift_CheckStamps` passe ensuite `data->maxStamps` à une boucle de tableau `[MAX_STAMP_CARD_STAMPS]` et peut lire hors des 7 entrées si cette valeur reçue est >7. `src/mystery_gift.c:390-405`.
- **Fonctions serveur acceptent des pointeurs externes sans garde locale.** `MysteryGift_CompareCardFlags` déréférence `flagId`; `MysteryGift_CheckStamps` déréférence `stamp` et `data`; `MysteryGift_DoesQuestionnaireMatch` lit exactement `NUM_QUESTIONNAIRE_WORDS` depuis `words`. `src/mystery_gift.c:374-408,410-416`, symboles associés. Les appelants doivent garantir la taille, sans contrat visible dans ces fonctions.
- **Mapping de flags à taille implicite.** `IsSavedWonderCardGiftNotReceived` vérifie uniquement une plage puis indexe `sReceivedGiftFlags[value - WONDER_CARD_FLAG_OFFSET]`. `NUM_WONDER_CARD_FLAGS` doit correspondre à la taille du tableau; aucune vérification de cohérence compile-time n’est présente. `src/mystery_gift.c:223-267`, symbole `IsSavedWonderCardGiftNotReceived`.
- **Stat trainer dédupliquée mais tailles hardcodées.** `RecordTrainerId` accepte `size` sans validation positive, puis insère `trainerIds[0]` même si `size==0` et `i==size`; `trainerIds[0]` existe mais l’absence d’entrée peut néanmoins produire une logique invalide pour les appels futurs. `src/mystery_gift.c:574-627`, symboles `RecordTrainerId`/`IncrementCardStatForNewTrainer`.

## 5. Oublis & parties incomplètes
- `MysteryGift_LoadLinkGameData` est explicitement un stub no-op. `src/mystery_gift.c:346-349`.
- `MysteryGift_CheckStamps` documente que ses valeurs de retour ne sont jamais vérifiées par l’instruction serveur active. `src/mystery_gift.c:388-405`.
- `sReceivedGiftFlags` contient 17 slots `UNUSED_1..17` sans comportement spécial distinct, signalant des flags réservés plutôt qu’implémentés. `src/mystery_gift.c:232-250`.
- Le paramètre `unused` de plusieurs fonctions Link reste sans rôle. `include/mystery_gift.h:51-52`, `src/mystery_gift.c:374-390`.

## 6. Code bizarre / à revoir
- Les validations utilisent de nombreuses constantes magiques `0x101`, `(1 << 2)`, `(1 << 9)`, `0x180` pour reconstruire les marqueurs de disque/game data. `src/mystery_gift.c:342-365`, symboles `GAME_DATA_VALID_*` et `MysteryGift_ValidateLinkGameData`.
- `ClearSavedWonderNewsAndRelated` a une implémentation documentée comme équivalente à ClearCard mais ne fait que ClearNews; le commentaire révèle une convention historique. `src/mystery_gift.c:51-55`.
- Les IDs trainer sont conservés dans deux buffers fixes de cinq entrées avec insertion/reclassement manuel, sans abstraction ni longueur explicite au-delà de `ARRAY_COUNT`. `src/mystery_gift.c:574-627`, structure `gSaveBlock1Ptr->mysteryGift.trainerIds`.
