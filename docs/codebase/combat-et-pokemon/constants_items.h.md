# `items.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/items.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — capacité du sac portée de 99 à 999 en décembre 2026, puis catalogue étendu à 503 IDs avec les objets modernes et Méga-Kristaux ajoutés en `ITEM_DEVON_PARTS`–`ITEM_GLIMMORANITE`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Le header est le catalogue central des identifiants numériques des objets. Il fournit les plages de balles, baies, objets tenus, objets clés, CT/CS, ainsi que `ITEMS_COUNT`, les indices de fin de liste, les conversions baies/mails, les limites de capacité du sac/PC et les fonctions classifiant les objets utilisables.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont utilisées à la compilation comme indices dans `gItems[]`, les tables d'icônes, les scripts et les systèmes de sac/PC. Les valeurs sont persistées dans les structures `ItemSlot` et les sauvegardes; elles ne sont pas résolues dynamiquement.
- **Structures & état global :** `ITEMS_COUNT=503` borne les IDs valides 0–502; `ITEM_LIST_END=0xFFFF` est une sentinelle d'affichage. `ITEM_NONE=0` représente l'emplacement vide. Les tableaux `gItems[ITEMS_COUNT]` et les tables d'icônes utilisent directement ces IDs comme index.
- **Fonctions clés :** aucune fonction n'est déclarée ici. Les macros de classification `ITEM_TO_BERRY`, `ITEM_TO_MAIL` et `ITEM_HAS_EFFECT` traduisent des plages continues; `FIRST_BALL`/`LAST_BALL`, `FIRST_BERRY_INDEX`/`LAST_BERRY_INDEX` et les plages du Berry Master servent aux conversions et recherches.
- **Interactions avec le reste du dépôt :** `src/data/items.h` définit les métadonnées correspondantes dans `gItems[]`; `src/item.c:872-875` protège les getters via `SanitizeItemId`; `src/data/item_icon_table.h:1-405` fournit une table étendue à `ITEMS_COUNT+1`; `src/item_icon.c:179-183` réserve l'icône flèche à `ITEMS_COUNT`.

```mermaid
flowchart LR
  ItemsHeader[include/constants/items.h] --> ItemData[src/data/items.h]
  ItemsHeader --> Scripts[Scripts / data]
  ItemData --> Getters[src/item.c]
  ItemsHeader --> Icons[src/data/item_icon_table.h]
  Getters --> Bag[Bag / PC]
  Icons --> SDL[item_icon.c]
```

## 4. Défauts, bugs & risques techniques
- Faible — les capacités sont des constantes manuelles sans garde centrale garantissant `ITEMS_COUNT == nombre réel d'entrées gItems[]`. `SanitizeItemId` vérifie seulement `itemId >= ITEMS_COUNT` dans `src/item.c:872-875`; un trou ou une entrée absente dans `gItems[]` peut rester indexable sur des données valant zéro, sans détection compile-time.
- Faible — les IDs ajoutés récemment ont tous été insérés en fin de plage sans enum ni vérification que les données, scripts, sauvegardes et assets utilisent exactement 503 entrées. Toute insertion au milieu décale durablement toutes les valeurs suivantes et la compatibilité des sauvegardes.

## 5. Oublis & parties incomplètes
- De nombreux objets ajoutés dans la fourchette moderne 377–502 utilisent encore des métadonnées génériques dans `src/data/items.h`: prix fixe `1000`, poche `POCKET_ITEMS`, `.type=ITEM_USE_BAG_MENU` et description commune `"A held item."`, sans fonctions ou effets spécifiques visibles pour les objets concernés.
- Certaines longues étiquettes sont tronquées dans `src/data/items.h` (ex. `AUSPICIOUS ARM`, `BIG BAMBOO SHO`, `MALICIOUS ARMO`, `SCROLL OF DARK`), probablement pour respecter une limite de 12 caractères, mais aucune constante centrale ne confirme la taille effective affichée ni l'intégralité des noms.
- Les nombreux IDs historiques `ITEM_034`, `ITEM_069`, `ITEM_0F9`, etc. restent réservés/placeholder sans noms publics, selon l'organisation prétagée d'origine.

## 6. Code bizarre / à revoir
- Faible — les nouveaux IDs sont placés après `ITEM_OLD_SEA_MAP` et mélangent objets modernes, clés héritées, pierres Téra, objets mécaniques et Méga-Kristaux dans une même liste numérique. Ils ne suivent pas encore clairement une sous-catégorie homogène dans `include/constants/items.h:377-545`.
- Faible — `ITEM_HAS_EFFECT` considère tous les IDs de `ITEM_POTION` à `MAX_BERRY_INDEX` comme pouvant avoir un effet, même si les objets ajoutés modernement peuvent être hors de cette plage. Cette borne historique doit être recoupée avec `gItemEffectTable` dans `src/pokemon.c:6100-6110` lors d'audits ultérieurs.
