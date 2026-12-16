# `battle_anim_mon_movement.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_mon_movement.c`, `include/battle_anim.h` (déclarations des visual tasks utilisées par les scripts)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — correction ciblée dans `SlideMonToOriginalPos_Step`: l'identifiant du sprite Pokémon est maintenant extrait depuis `sprite->data[7]` comme `u8/u16`, évitant que la valeur étendue SDL2 soit traitée comme un `s8` négatif.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente les mouvements spécialisés des sprites Pokémon pendant les animations de combat: secousses, arcs elliptiques, plongeons, lunges, glissements hors écran, balancements, rotations/scalings et secousses proportionnelles à la puissance ou aux dégâts.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les visual tasks sont créées depuis `data/battle_anim_scripts.s` puis exécutées par `battle_anim.c`; les trois templates de sprite sont instanciés pour les glissements et lunges à partir du même langage de scripts.
- **Structures & état global :** Utilise `gBattleAnimArgs`, `gTasks`, `gSprites`, `gBattlerSpriteIds`, `gBattleAnimAttacker`, `gBattleAnimTarget`, les positions des battlers et les fonctions trigonométriques/fixed-point de `trig.c`.
- **Fonctions clés :** `AnimTask_ShakeMon*` gèrent les secousses; `AnimTask_TranslateMonElliptical*` produit les arcs; `AnimTask_WindUpLunge` combine translation horizontale et sinus; `SlideMonToOffset*` déplace les Pokémon avec orientation joueur/adversaire; `AnimTask_SwayMon`, `AnimTask_ScaleMonAndRestore` et les fonctions de rotation modifient les offsets ou matrices; `AnimTask_SlideOffScreen` pousse un sprite hors de l'écran.
- **Interactions avec le reste du dépôt :** Dépend de [battle_anim_mons.c](battle_anim_mons.c.md) pour les sprites battler, les conversions de coordonnées et les helpers fixed-point/rotation, de `battle_anim.c` pour la boucle visual task, de `trig.c` pour les valeurs sinus/cosinus, et de `sprite.c`/`task.c` pour les callbacks et l'état des tâches. Les commandes sont majoritairement lancées par `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> VisualTask[Visual task / template]
  VisualTask --> Args[gBattleAnimArgs]
  Args --> Movement[Secousse, arc, glissement, scale, rotation]
  Movement --> Sprite[gSprites / gBattlerSpriteIds]
  Sprite --> Result[Position, offsets ou matrice]
  Result --> Cleanup[DestroyAnimVisualTask / DestroyAnimSprite]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_mon_movement.c:637-646` : `AnimTask_WindUpLunge` calcule `0x8000 / gBattleAnimArgs[3]` puis `(gBattleAnimArgs[5] << 8) / gBattleAnimArgs[6]` sans vérifier que les durées sont non nulles. Un argument `3` ou `6` à zéro issu d'un script mal formé déclenche une division entière par zéro.
- Moyenne — `src/battle_anim_mon_movement.c:318-327,359-377,644,690-728,750-769,822-833,861-940,1001-1007` : plusieurs visual tasks récupèrent `SPRITE_NONE` ou ne vérifient pas le résultat de `GetAnimBattlerSpriteId` avant d'indexer `gSprites`/garder un spriteId invalide. Une animation sur un battler invisible ou avec un argument externe invalide peut indexer la sentinelle `0xFF` ou écrire dans une entrée inexistante.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_mon_movement.c:318,363,644,756,824,864,908,1001` : les fonctions de ce bloc ne suivent pas toutes le garde `SPRITE_NONE` déjà présent dans `AnimTask_ShakeMon`, `AnimTask_ShakeMon2` et `AnimTask_ShakeMonInPlace`; les chemins invisibles restent donc incomplets selon l'animation.
- Rien à signaler pour les fonctions non utilisées conservées hors des chemins de mouvements ci-dessus.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_mon_movement.c:636-677,943-968` : les vitesses fixed-point mélangent `<<8`, divisions de durée, quantités sinus stockées en `s16`, puis additionnement dans `task->data`; la cohérence dépend entièrement des arguments scripts historiques.
- Faible — `src/battle_anim_mon_movement.c:943-966` : `AnimTask_RotateMonSpriteToSide_Step` utilise un `case 1` sans `break` pour réinitialiser la rotation avant le `DestroyAnimVisualTask`; c'est intentionnel mais dépend du flux switch et peut sembler être une omission à une relecture.
