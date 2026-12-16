# `battle_anim_fight.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_fight.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration des pointeurs sprite vers stockage `intptr_t`, remplacement des accès tile par `OffsetSpriteTile`/`FreeSpriteOamMatrix`, et adaptation des bornes Superpower/Sky Uppercut à `DISPLAY_WIDTH/HEIGHT`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets Fighting/génériques de coups: mains/pieds, kick, coups tournants, stomp, Dizzy Punch, Brick Break, Superpower, Arm Thrust, Revenge, Focus Punch et Sky Uppercut.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont instanciés depuis `data/battle_anim_scripts.s`; `AnimTask_MoveSkyUppercutBg` est lancé comme visual task. Les callbacks lisent `gBattleAnimArgs` puis déplacent/affinent les sprites vers attacker/target.
- **Structures & état global :** `gBattleAnimArgs`, `gTasks`, `gSprites`, battlers/partenaires, matrices OAM, registres `gBattle_BG3_*`, hit splat externe et compteurs move-turn.
- **Fonctions clés :** déplacements diagonaux, frappes aléatoires, cross chop, sliding kick, spinning punch, stomp, ducker, mur/shards, orbe/rock/fireball Superpower, Arm Thrust, Revenge, Focus Punch et scroll Sky Uppercut.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_normal.c](battle_anim_normal.c.md) pour hit splat, `battle_anim_mons.c` pour translations, `gpu_regs.h`, `trig.h`, scripts/macros battle.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Template[SpriteTemplate fight]
  Script --> Task[MoveSkyUppercut]
  Template --> Args[gBattleAnimArgs]
  Args --> Callback[Callback frappe/impact]
  Callback --> Target[Position battler/translation]
  Callback --> Cleanup[Destroy/free matrix]
  Task --> Bg3[Scroll gBattle_BG3_*]
```

## 4. Défauts, bugs & risques techniques
- Faible — `src/battle_anim_fight.c:838-886` : `AnimSuperpowerRock` encode la hauteur dans `sprite->ptr.intPtr` comme entier fixe via `sprite->y << 8`, puis soustrait un argument sans borne sur 32/64 bits. Sur PC, `intptr_t` est utilisé comme stockage fixe; tout dépassement arithmétique peut masquer une valeur négative, même si les bornes finales sont faites.
- Faible — `src/battle_anim_fight.c:490-520` : le hit splat de `AnimFistOrFootRandomPos` et son nettoyage sont correctement protégés par `MAX_SPRITES`; aucune autre création de ce chemin n’a été trouvée sans garde.

## 5. Oublis & parties incomplètes
- `src/battle_anim_fight.c:42-51,412-419` : `sUnusedHumanoidFootSpriteTemplate` et `AnimUnusedHumanoidFoot` sont explicitement unused et sans référence active.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_fight.c:835-886` : migration native d’un ancien void-pointer via `ptr.intPtr` reste cryptique et mélange vertical fixed point, battler coordinates et bounds SDL2 dans un seul callback.
- Faible — `src/battle_anim_fight.c:990-1027` : Sky Uppercut utilise fixed-point accumulators puis observe `gBattleAnimArgs[7] == -1` pour terminer, reprenant le pattern implicite des autres modules battle.
