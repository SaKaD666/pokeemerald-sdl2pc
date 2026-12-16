# `battle_anim_electric.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_electric.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — suppression des chemins GBA sous `PLATFORM_SDL2` et adaptation des bornes/coordonnées Volt Tackle à `DISPLAY_WIDTH`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les effets électriques spécialisés: éclairs verticaux, étincelles de Zap Cannon/Thunderbolt, orbes, vagues, particules de charge, Volt Tackle et Shock Wave.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont instanciés depuis les scripts battle; les tâches publiques sont lancées par `createvisualtask` pour bolts, charges, Volt Tackle et Shock Wave.
- **Structures & état global :** Lit `gBattleAnimArgs`, `gTasks`, `gSprites`, les coordonnées des battlers, les palettes/offsets tile, les matrices OAM et le panning sonore.
- **Fonctions clés :** `AnimLightning`, `AnimSparkElectricity`, `AnimZapCannonSpark`, `AnimThunderboltOrb`, `AnimElectricBoltSegment`, `AnimThunderWave`, `AnimTask_ElectricChargingParticles`, `AnimVoltTackleOrbSlide`, `CreateVoltTackleBolt`, `AnimTask_ShockWaveProgressingBolt`, `AnimTask_ShockWaveLightning`.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), fonctions communes de translation/sprite, `trig.h`, `sound.h`, scripts/macros battle.

```mermaid
flowchart TD
  Scripts[data/battle_anim_scripts.s] --> Templates[Templates électriques]
  Scripts --> Tasks[AnimTask_*]
  Templates --> Args[gBattleAnimArgs]
  Tasks --> Args
  Args --> SpriteMotion[Orbes/étincelles/éclairs]
  Tasks --> Bolts[Segments/progression bolts]
  Bolts --> SpriteCount[Compteurs gTasks]
  SpriteMotion --> Cleanup[Destroy/free matrix]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_electric.c:691-756` : `AnimTask_ElectricBolt_Step` appelle `CreateSprite` puis `OffsetSpriteTile(&gSprites[spriteId])`/callback sans vérifier que `spriteId != MAX_SPRITES`; un échec d’allocation peut indexer hors de `gSprites` dans les cinq phases verticales.
- Faible — `src/battle_anim_electric.c:945-957` : le seuil de sortie Volt Tackle utilise `(u16)(sprite->x + 80) > DISPLAY_WIDTH + 160`. Le cast unsigned peut masquer un dépassement signé `x+80` négatif lors d’un débordement, changeant le moment de destruction de l’orbe/battler.

## 5. Oublis & parties incomplètes
- `src/battle_anim_electric.c:79-116,476-492` : les templates spinning fist/circling shock sont explicitement unused, ainsi que leurs callbacks affines.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_electric.c:1019-1123` : les bolts Volt Tackle utilisent des compteurs croisés dans `task->data[7]`, `sprite->data[6]` et `sprite->data[7]`; l’arrêt dépend du contrepartie sprite/task décrémentée à la fin de chaque bolt.
- Faible — `src/battle_anim_electric.c:1151-1326` : Shock Wave répartit les positions, sons panning et compteurs de plusieurs familles de sprites dans une même task; une création échouée peut rester silencieuse dans la logique de progression.
