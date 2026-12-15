# `follower_helper.c`

## 1. Carte d'identité
- **Fichiers :** `include/follower_helper.h`, `src/follower_helper.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui — ajouté par le commit `23cc9d1c93e310cda82ff0d25099cbfcfc5160c8` pour porter les messages de followers de merrp, sans DOWP.
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Ces deux fichiers décrivent les bibliothèques de dialogues des Pokémon followers : une liste de messages conditionnels selon l'espèce, les types, la carte, la météo, la musique ou le comportement du sol, et onze pools de messages génériques associés à une émotion. Ils référencent également des scripts événementiels pour produire des animations ou réactions du follower.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichiers purement statiques : aucune fonction n'est définie dans `src/follower_helper.c`. Les tables sont des données globales `const`, initialisées au chargement de l'exécutable. La liste des fichiers du dépôt ne contient actuellement aucun appelateur des deux symboles exportés.
- **Structures & état global :** `struct FollowerMsgInfoExtended` porte texte, script optionnel, émotion, mode de tirage aléatoire, drapeau OR et jusqu'à cinq conditions `MsgCondition`; `struct FollowerMessagePool` porte une table de messages, son script générique et sa longueur. Les unions packées de `MsgConditionData` représentent trois octets de données soit comme octets, soit comme u16+u8, soit comme un entier 24 bits.
- **Fonctions clés :** Aucun code exécutable ou fonction clé dans cette paire. `gFollowerConditionalMessages` rassemble 31 entrées conditionnelles dans `src/follower_helper.c:85-308`; `gFollowerBasicMessages` assemble les pools génériques dans `src/follower_helper.c:311-323`.
- **Interactions avec le reste du dépôt :** Les textes génériques proviennent de `src/data/text/follower_messages.h`; les scripts correspondent aux symboles de `data/scripts/follower.inc` et `include/event_scripts.h`. Les routines de follower dans `src/scrcmd.c` et `src/field_control_avatar.c` utilisent le script `EventScript_Follower`, mais aucun symbole de ce fichier ne reçoit actuellement de consommateur identifié par `git grep`.
- Les enregistrements conditionnels sont empilés à partir de macros comme `MATCH_SPECIES`, `MATCH_TYPES`, `MATCH_MAP` et `MATCH_NEAR_MB` définies dans `include/follower_helper.h:45-61`.

```mermaid
graph LR
    A[Tables follower_helper.c] --> B[Texte et données externes]
    C[FollowerMsgInfoExtended] --> D[Condition/espace/map/météo/musique]
    C --> E[Script événementiel optionnel]
    F[FollowerMessagePool] --> G[Message par émotion]
    G --> H[Script générique]
```

## 4. Défauts, bugs & risques techniques
- **À vérifier / incomplet confirmé :** `src/follower_helper.c:85-323` expose deux tableaux globaux complets, mais aucune occurrence externe de `gFollowerConditionalMessages` ou `gFollowerBasicMessages` n'existe dans les sources C/H selon `git grep`. Les données sont donc probablement non consommées par le runtime actuel : le symbole `FollowerMsgInfoExtended` reste une description passive plutôt qu'un mécanisme actif. Aucun défaut mémoire immédiat n'est identifiable dans les initialisateurs lus.
- **Risque de représentation :** `include/follower_helper.h:24-31` utilise des champs bitfield et une union `__attribute__((packed))` pour les conditions. Le domaine exact des pads, du choix de représentation et de l'ordre des champs n'est pas consommé dans ce dépôt [À VÉRIFIER : aucune routine ne lit encore ces structures].

## 5. Oublis & parties incomplètes
- Aucun moteur de sélection, aucune évaluation des conditions et aucun dispatch des pools ne sont présents dans cette paire : les seuls appels externes connus sont ceux des scripts de follower, pas ceux des tableaux définis ici. `src/follower_helper.c:85-323` contient uniquement des données.
- Le drapeau `orFlag` est défini dans `include/follower_helper.h:39-42` et utilisé sur `COND_MSG_MACHINES` dans `src/follower_helper.c:141-151`, mais aucun consommateur de ce champ n'est visible dans le dépôt.

## 6. Code bizarre / à revoir
- `MATCH_NOT_TYPES` encode une convention spéciale `TYPE_NONE | 1` dans `include/follower_helper.h:53-54`; elle implique une sémantique négative d'un champ nommé union dont le véritable interprète n'est pas présent ici et doit rester [À VÉRIFIER].
- Plusieurs initialisateurs convertissent des tableaux de pointeurs `const u8* const[]` en `const u8 *` via `(u8*)` pour les valeurs `text`, par exemple `src/follower_helper.c:119-125,186-190,294-305`. C'est une représentation polymorphique implicite qui n'est pas vérifiable sans consommateur actif.
