# `bard_music.c`

## 1. Carte d'identité
- **Fichiers :** `src/bard_music.c`, `include/bard_music.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — le fichier a reçu l'implémentation documentée des gabarits phonétiques et de leur calcul; le changement d'API et les commentaires descriptifs sont visibles dans l'historique `2f67b1757` (« Document bard music »). Aucun changement SDL2 direct n'a été identifié dans cette paire.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu

Fournit les données et le calcul des phonèmes chantés par le vieil homme de Lavandia. À partir d'un mot Easy Chat, `GetWordSoundTemplates` sélectionne jusqu'à six phonèmes; `CalcWordSounds` calcule leur durée et leur hauteur. La lecture audio et l'ordonnancement de la chanson sont effectués par `src/mauville_old_man.c`, pas par ce module.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** La tâche `Task_BardSong` de `src/mauville_old_man.c` obtient les gabarits avec `GetWordSoundTemplates`, puis appelle `CalcWordSounds` avant d'enchaîner les phonèmes (`src/mauville_old_man.c:482-508`). Le module ne crée ni tâche ni callback.
- **Structures & état global :** `include/bard_music.h` définit `BardSoundTemplate` (identifiant de chanson phonétique et réglages), `BardSound` (durée et hauteur calculées) et `BardSong` (indices, paroles, sons et pointeur vers les gabarits). Pas de buffer global mutable dans `bard_music.c`; les tables et durées sont `static const`. Les nombres de mots Pokémon et capacités sont exposés par les tables de données dédiées.
- **Fonctions clés :**
  - `GetWordSoundTemplates` retourne le tableau de six gabarits du groupe Easy Chat, avec des cas dédiés aux groupes Pokémon et capacités; un mot invalide reçoit un tableau sentinelle silencieux.
  - `CalcWordSounds` initialise la durée totale, calcule durée et hauteur pour chacun des six emplacements, puis remet `soundIndex` et `voiceInflection` à zéro.
  - `GetWordPitch` sélectionne une valeur dans une table statique de hauteur.
- **Interactions avec le reste du dépôt :** `src/mauville_old_man.c` orchestre la lecture et pilote le moteur M4A; `src/easy_chat.c` implémente `IsBardWordInvalid`, utilisé pour valider groupe et index. Les gabarits par groupe viennent des fichiers `src/data/bard_music/*.h`; les identifiants de sons sont définis dans `include/constants/songs.h`.

## 4. Défauts, bugs & risques techniques

Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes

Rien à signaler.

## 6. Code bizarre / à revoir

- Les tables contiennent sept tailles de motif alors que le commentaire indique que seules les tables de taille sept sont utilisées; `BASE_PITCH_TABLE_INDEX` fixe leur sélection à partir de la taille maximale (`src/bard_music.c:64-67, 117-120`). C'est une redondance/documentation de données à clarifier, sans défaut de fonctionnement démontré.
- Le dernier emplacement de chaque table de hauteur n'est pas consommé par la boucle (qui calcule six sons); le choix historique d'un motif de taille maximale +1 est expliqué dans le commentaire de `src/bard_music.c:61-63`. À conserver cohérent si les limites de sons évoluent.
