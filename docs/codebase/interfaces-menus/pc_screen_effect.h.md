# `pc_screen_effect.h`

## 1. Carte d'identité
- **Fichiers :** `include/pc_screen_effect.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Non — fichier historique inchangé; aucun code moderne ne l’utilise directement.
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Ce header déclare `PCScreenEffectStruct`, une ancienne/latente structure décrivant des tags de tiles/palettes, quatre champs numériques inconnus, un indice signé `unk0C` et un masque de palettes pour un effet d’écran du PC Pokémon.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Aucun usage vérifié dans les fichiers `.c`/`.h` du dépôt. La structure ne possède donc ni constructeur, ni initialiseur, ni tâche connue qui la lit ou l’écrit.
- **Structures & état global :** `PCScreenEffectStruct` contient `tileTag`, `paletteTag`, `unk04`, `unk06`, `unk08`, `unk0A`, `unk0C` et `selectedPalettes`. Tous les champs sont des valeurs simples sans constantes nommées associées.
- **Fonctions clés :** Aucune fonction déclarée ou définie dans ce fichier.
- **Interactions avec le reste du dépôt :** aucune référence à `PCScreenEffectStruct` ou à `pc_screen_effect.h` hors de l’inclusion du garde lui-même n’a été trouvée. Les effets PC actifs sont implémentés ailleurs dans `pokemon_storage_system.c`.

```mermaid
flowchart TD
  A[pc_screen_effect.h] --> B[PCScreenEffectStruct]
  B --> C[Aucune référence trouvée]
  C --> D[Code PCStorage actif sépare dans pokemon_storage_system.c]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut mémoire ou de logique identifiable: il n’existe aucun code actif qui instancie ou manipule `PCScreenEffectStruct`. Aucune preuve de défaut technique après vérification du dépôt.

## 5. Oublis & parties incomplètes
- `PCScreenEffectStruct` est totalement isolé: aucun `.c` ne référence son type dans `include/pc_screen_effect.h:4-15`; la structure semble incompletement intégrée ou héritée d’une ancienne implémentation.
- Les noms `unk04`, `unk06`, `unk08`, `unk0A` et `unk0C` ne sont reliés à aucune sémantique, constante ou fonction vérifiable dans `include/pc_screen_effect.h:9-13`.

## 6. Code bizarre / à revoir
- La présence d’un commentaire de taille `/*0x10*/` sur `selectedPalettes` alors que les champs précédents utilisent aussi des offsets GBA laisse supposer une ancienne structure d’effet PC dont certains champs ont été supprimés ou renommés.
