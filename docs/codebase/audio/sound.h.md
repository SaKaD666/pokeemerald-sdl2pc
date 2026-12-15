# `sound.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/sound.h`
- **Module :** `audio`
- **Modifié dans le fork :** Non. Le fichier conserve les constantes upstream de fanfares, modes de cri, priorité et volume.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header définit les constantes symboliques utilisées par le système sonore pour les fanfares, les modes de cris Pokémon, les valeurs particulières des doubles cris, ainsi que les volumes et priorités des cries. Il évite que scripts, combats, écrans et effets dispersent des valeurs numériques magiques.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Constantes préprocesseur entièrement résolues à la compilation. Elles sont incluses directement par `include/sound.h`, `data/battle_anim_scripts.s` et `data/event_scripts.s`.
- **Structures & état global :** Aucun état ou structure globale n’est déclaré. Les groupes principaux sont les indices `FANFARE_*`, les modes `CRY_MODE_*`, les constantes `DOUBLE_CRY_*`, les priorités de cri et les volumes `CRY_VOLUME`/`CRY_VOLUME_RS`.
- **Fonctions clés :** Les constantes sont consommées par `src/sound.c` pour construire `sFanfares[]` et appeler `PlayCryInternal()`. Les scripts utilisent les modes de cri pour sélectionner `PlayCry_ByMode`/`PlayCry_...`; les animations utilisent `DOUBLE_CRY_ROAR` et `DOUBLE_CRY_GROWL`.
- **Interactions avec le reste du dépôt :** `src/sound.c` est le principal consommateur C. [m4a.c](./m4a.c.md) joue les chansons de fanfare/effets désignées par les indices de `constants/songs.h`. Les scripts assembly reçoivent les mêmes valeurs via le préprocesseur de l’outil assembly.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Les commentaires documentent que `CRY_VOLUME_RS` est utilisé dans certains écrans et effets alors que `CRY_VOLUME` vaut 120; ce choix reflète le comportement Emerald/RSE conservé, pas un branchement incompatible (`include/constants/sound.h:44-46`, `src/sound.c:323-382`, `src/field_effect.c:3143`, `src/pokedex.c:3792`).
