# `item_descriptions.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/item_descriptions.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — l’historique disponible montre surtout le compactage upstream des descriptions et le nettoyage des objets historiques; aucune modification SDL2 spécifique identifiable.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier définit les chaînes descriptives des objets utilisées par le sac, les boutiques, le PC, le stockage Pokémon et l’écran Battle Pyramid. Chaque objet de `gItems[]` pointe vers une de ces chaînes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les chaînes sont incluses depuis `src/data/items.h`; `GetItemDescription` (`src/item.c:906-909`) retourne `gItems[SanitizeItemId(itemId)].description`.
- **Structures & état global :** Le fichier contient 310 chaînes `s*Desc`, dont `sDummyDesc = "?????"`. Les pointeurs sont référencés par le champ `description` des entrées de `gItems[]`.
- **Fonctions clés :** `GetItemDescription` sert aux afficheurs du sac, des boutiques, du PC, du stockage Pokémon et du sac Battle Pyramid. Les chaînes sont encodées avec `_()` et peuvent contenir des sauts de ligne entre trois lignes typiques de menu.
- **Interactions avec le reste du dépôt :** Dépend des identifiants objets dans `gItems[]`/`ITEM_*`; consommé par `src/item_menu.c`, `src/shop.c`, `src/battle_pyramid_bag.c`, `src/player_pc.c` et `src/pokemon_storage_system.c`.

```mermaid
flowchart LR
    A[gItems[].description] --> B[GetItemDescription]
    B --> C[Bag / Shop]
    B --> D[Player PC / Storage]
    B --> E[Battle Pyramid Bag]
    F[item_descriptions.h] --> A
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/text/item_descriptions.h:1-2`, `src/data/items.h:3-4167`, symbole `sDummyDesc`: 68 entrées de `gItems[]` utilisent explicitement `?????` comme description, dont des objets réservés/NULL et plusieurs ajouts modernes étendus. Elles affichent donc une information placeholder au lieu d’une description propre.

## 5. Oublis & parties incomplètes
- Faible — Les 68 usages de `sDummyDesc` montrent des descriptions indisponibles pour certains IDs objet: `src/data/items.h:687-797,909,1039,1099-1466,2156-2178,2782-3079,3252,4167-4178`.

## 6. Code bizarre / à revoir
Rien à signaler. Le fichier réutilise une chaîne placeholder unique pour les objets inconnus/réservés, ce qui est cohérent avec `ITEM_NONE` et les trous du catalogue mais masque les objets modernes étendus sans couverture dédiée.
