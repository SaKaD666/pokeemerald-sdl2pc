# `dynamic_placeholder_text_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/dynamic_placeholder_text_util.c`, `include/dynamic_placeholder_text_util.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — correction de `DynamicPlaceholderTextUtil_Reset` vers une boucle bornée sur `sStringPointers` en 2026 (`git e82d0df9e`) pour un comportement plus fiable sur le port.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Cet utilitaire conserve jusqu'à huit chaînes de remplacement dynamiques et développe les séquences `CHAR_DYNAMIC + index` dans une chaîne texte. Il sert notamment aux noms de joueurs, messages du Union Room, quiz Easy Chat, résultats Pokénav, écrans Berry Crush et écrans de minijeux.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** un appelant appelle `Reset`, puis `SetPlaceholderPtr` pour associer les indices 0–7 à des chaînes, puis `ExpandPlaceholders(dest, src)` pour produire le texte final. `text.c` lit également `GetPlaceholderPtr` lorsqu'il rencontre `CHAR_DYNAMIC` pendant le rendu.
- **Structures & état global :** un tableau EWRAM statique `sStringPointers[8]` contient les pointeurs vers des chaînes externes. Il ne possède pas de copie des chaînes, donc les chaînes sources doivent rester valides pendant l'expansion/rendu.
- **Fonctions clés :** `Reset` remet les huit pointeurs à `NULL`. `SetPlaceholderPtr` borne l'index avant l'écriture. `ExpandPlaceholders` copie les octets normaux, développe les substitutions et termine `dest` par `EOS`. `GetPlaceholderPtr` retourne directement un pointeur enregistré.
- **Interactions avec le reste du dépôt :** utilisé par `union_room.c`, `union_room_chat.c`, `easy_chat.c`, `text.c`, `berry_crush.c`, `dodrio_berry_picking.c`, `pokenav_*`, `wireless_communication_status_screen.c` et d'autres écrans. Les textes viennent des charmaps/scripts/strings avec `CHAR_DYNAMIC`.

```mermaid
flowchart TD
    A[Reset] --> B[SetPlaceholderPtr index pointer]
    B --> C[ExpandPlaceholders dest src]
    C --> D{Byte == CHAR_DYNAMIC?}
    D -- non --> E[Copy byte]
    D -- oui --> F[Read next byte as index]
    F --> G{Pointer registered?}
    G -- oui --> H[StringCopy into dest]
    G -- non --> I[Skip substitution]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — index dynamique non borné à l'expansion** (`src/dynamic_placeholder_text_util.c:23-40`) : `sStringPointers[*src]` et `DynamicPlaceholderTextUtil_GetPlaceholderPtr` indexent le tableau sans contrôle. Un texte contenant `CHAR_DYNAMIC` suivi d'un octet supérieur à 7 provoque une lecture hors tableau. `SetPlaceholderPtr` contient bien un garde, mais tous les lecteurs de texte peuvent recevoir une valeur depuis des données variables/carte.
- **Faible — terminaison malformée après `CHAR_DYNAMIC`** (`src/dynamic_placeholder_text_util.c:23-40`) : si `CHAR_DYNAMIC` est immédiatement suivi par `EOS`, le code traite `EOS = 0xFF` selon sa valeur comme index sans vérification, puis avance encore. Cela peut lire hors tableau avant d'ajouter `EOS` à la destination.

## 5. Oublis & parties incomplètes
Rien à signaler pour les valeurs normales 0–7. Aucun garde n'est nécessaire côté `Reset` et le tableau est toujours complètement initialisé.

## 6. Code bizarre / à revoir
- **Faible — aucun paramètre de capacité** (`src/dynamic_placeholder_text_util.c:23-40`) : `ExpandPlaceholders` peut augmenter fortement la taille après substitution mais ne connaît pas la taille de `dest`; elle suppose que tous les appelants ont réservé assez d'octets. `StringCopy` retourne cependant une position après copie.
