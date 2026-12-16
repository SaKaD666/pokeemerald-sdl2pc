# `battle_anim_poison.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_poison.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — fichier essentiellement hérité pret, sans modification fork récente identifiable au-delà des adaptations globales des coordonnées/affines utilisées par les helpers communs.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets visuels de Poison: bulles Toxic, projectiles Sludge, bulles Acid, particules d’impact Sludge Bomb, gouttes Acid, bulles poison après statut et bulles partagées avec les attaques eau/bulle.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont instanciés depuis `data/battle_anim_scripts.s`; les callbacks lisent `gBattleAnimArgs`, calculent les positions battler et pilotent les trajectoires/affines.
- **Structures & état global :** Tables d’animations/affines, `gBattleAnimArgs`, `gSprites`, coordonnées battler, positions moyennes doubles, matrices OAM et sinus/translation fixed-point.
- **Fonctions clés :** `AnimSludgeProjectile` lance l’arc Sludge; `AnimAcidPoisonBubble` vise la cible ou son partenaire moyen; `AnimSludgeBombHitParticle` éclate en translation fixe; `AnimAcidPoisonDroplet` projette les gouttes; `AnimBubbleEffect` fait monter/ondule/larger les bulles.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](battle_anim_mons.c.md), [battle_anim_ice.c](battle_anim_ice.c.md), `src/battle_anim_water.c`, `trig.h`, `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Template[SpriteTemplate poison]
  Template --> Args[gBattleAnimArgs]
  Args --> Path[Arc/linear/sinus]
  Path --> Sprite[gSprites]
  Sprite --> Cleanup[DestroyAnimSprite/sprite/matrix]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_poison.c:227-250` : `AnimSludgeBombHitParticle` utilise `gBattleAnimArgs[2]` comme durée dans `InitSpriteDataForLinearTranslation` puis comme diviseur pour `sprite->data[5]`/`[6]`. Un argument zéro provoque une division entière par zéro; le script connu fournit 20, mais aucun garde local n’existe.
- Faible — `src/battle_anim_poison.c:173-221` : `AnimSludgeProjectile` et `AnimAcidPoisonBubble` délèguent durées/arc à `InitAnimArcTranslation`; une durée `gBattleAnimArgs[2] == 0` peut produire la division commune `0x8000 / data[0]` dans le helper central.

## 5. Oublis & parties incomplètes
- Rien à signaler. Toutes les fonctions de ce petit fichier correspondent à des templates actifs ou à des callbacks vérifiés dans les scripts.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_poison.c:227-250` : `AnimSludgeBombHitParticle` calcule une vitesse fixe avec deux divisions et décrémente ensuite deux champs `data[]` à chaque frame; la terminaison dépend entièrement de `sprite->data[0]`, décrémenté par `TranslateSpriteLinearFixedPoint` sans compteur local explicite.
