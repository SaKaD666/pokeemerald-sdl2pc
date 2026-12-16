# `battle_anim_bug.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_bug.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajouté/modifié récemment via la migration battle normale du fork, avec portage moderne des symboles et de l’affichage natif; l’historique récent contient aussi un correctif upstream de rotation pour `AnimTranslateStinger`/`AnimMissileArc_Step`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les effets sprite spécialisés des types Insecte, Glace et quelques moves génériques. Il implante Megahorn, Leech Life, String Shot, Spider Web, les aiguilles linéaires, Pin Missile/Icicle Spear en arc, et l’orbe de Tail Glow. Les effets sont des callbacks créés depuis `data/battle_anim_scripts.s` et partagent les battler positions, rotations affines, translations et compteurs de fin du moteur battle.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont instanciés par les macros assembleur `megahorn`, `leechlife`, `webthread`, `stringwrap`, `linearstinger`, `pinmissile` et `tailglow` de `asm/macros/battle_anim_script.inc`, à partir des scripts battle en `data/battle_anim_scripts.s`. Les fonctions callbacks sont appelées après `CreateSprite` et lisent leurs paramètres dans `gBattleAnimArgs`.
- **Structures & état global :** Aucun état global propre n’est déclaré. Le fichier manipule `gBattleAnimArgs`, `gBattleAnimAttacker`, `gBattleAnimTarget`, `gSprites`, les coordonnées battler, les registres GBA `REG_OFFSET_BLDCNT/BLDALPHA`, les tables affines locales et les champs `data[]` des sprites.
- **Fonctions clés :** `AnimMegahornHorn` et `AnimLeechLifeNeedle` positionnent une aiguille/corne et lancent une translation linéaire; `AnimTranslateWebThread` trace une trajectoire sinusoïdale entre attacker/target; `AnimStringWrap`/`AnimSpiderWeb` gèrent les phases filet; `AnimTranslateStinger` calcule une rotation vers le target; `AnimMissileArc`/`Step` effectue une translation horizontale en arc puis corrige la rotation; `AnimTailGlowOrb` place l’orbe autour du battler sélectionné.
- **Interactions avec le reste du dépôt :** Dépend de [battle_anim_internal.h](battle_anim_internal.h.md) pour `CMD_ARGS`, de [battle_anim.c](battle_anim.c.md) pour la création et le nettoyage des sprites/tasks, des fonctions communes de translation dans `battle_anim.c`/`battle_anim_mons.c`, des registrers GBA via `gpu_regs.h`, de `trig.h` pour Sin/ArcTan2, et des scripts/macros battle.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Macro[Macros battle_anim]
  Macro --> Template[SpriteTemplate du fichier]
  Template --> Callback[Callback CMD_ARGS]
  Callback --> Position[Coordonnées battler]
  Callback --> Motion[Translation/arc/rotation]
  Callback --> Cleanup[DestroyAnimSprite]
  SpiderWeb[AnimSpiderWeb] --> Blend[REG_OFFSET_BLD*]
```

## 4. Défauts, bugs & risques techniques
- Faible — `src/battle_anim_bug.c:417-418` : `AnimTranslateStinger` utilise le nom historique mal orthographié `intialY` dans `CMD_ARGS`; c’est cohérent avec les arguments scripts réels, mais toute lecture directe du macro avec une intention orthographique correcte serait trompeuse et fragile à la maintenance.
- Faible — `src/battle_anim_bug.c:441-466` : `AnimMissileArc_Step` traduit deux fois l’arc pour estimer la rotation puis restaure les huit champs `sprite->data[]`. Le correctif récent `9424eaf6` a corrigé les décalages de rotation, mais cette double simulation reste sensible aux modifications de `TranslateAnimHorizontalArc` et mérite un test visuel ciblé.

## 5. Oublis & parties incomplètes
Rien à signaler. Tous les templates exportés sont reliés à au moins un macro/script ou une utilisation directe vérifiée; les callbacks ont chacun un chemin de nettoyage sprite ou une transition vers un callback terminal.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_bug.c:416-419` : `intialY` est conservé comme faute d’orthographe dans l’API locale `CMD_ARGS`, alors que `initialX` est correctement écrit. C’est compatible avec les scripts mais augmente le risque d’argument mal lu/refactorisé.
- Faible — `src/battle_anim_bug.c:441-466` : la logique de recalcul de rotation du missile sauvegarde/restaure manuellement huit valeurs `s16`; une modification du format interne de translation peut rendre cette liste obsolète.
