# `battle_anim_smokescreen.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_smokescreen.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — remplacement de la sentinelle `0xFFFF` par `SPRITE_TILE_NONE` dans la vérification du sheet Smokescreen.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Charge dynamiquement les tiles/palette de l’impact Smokescreen, crée quatre sprites 16x16 avec flips complémentaires, suit leur fin d’animation et libère les ressources. Contient aussi la table Battle Palace nature → cible de move et le template Shadow ennemie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AnimTask_SmokescreenImpact` dans `battle_anim_effects_3.c` appelle `SmokescreenImpact` avec les coordonnées cible; la fonction peut aussi être utilisée par un appelant externe.
- **Structures & état global :** Sheet/palette compressés, OAM/animations Smokescreen, sprite invisible maître, compteurs `sActiveSprites`, flag `sPersist`, tableau Battle Palace nature, sheet shadow ennemi.
- **Fonctions clés :** `SmokescreenImpact` charge ressources, crée le maître et quatre quarts d’impact; `SpriteCB_SmokescreenImpactMain` décrémente/libère les ressources et conserve ou détruit le maître; `SpriteCB_SmokescreenImpact` décrémente le maître puis détruit chaque quart.
- **Interactions avec le reste du dépôt :** `src/battle_anim_effects_3.c`, `src/battle_gfx_sfx_util.c`, `sprite.c`, `decompress.h`, `graphics.h`, `constants/battle_palace.h`.

```mermaid
flowchart TD
  Task[AnimTask_SmokescreenImpact] --> Main[SmokescreenImpact]
  Main --> Load[Load sheet/palette]
  Load --> Four[4 sprites impact]
  Main --> Master[sprite maître/compteur]
  Four --> End[animEnded]
  End --> Count[--sActiveSprites]
  Count --> Free[free sheet/palette]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_smokescreen.c:165-211` : `SmokescreenImpact` ne vérifie aucune allocation pour le sprite maître ni les quatre sprites; une saturation de `MAX_SPRITES` peut produire des accès sur l’entrée sentinelle dans `gSprites[spriteId]....`.
- Faible — `src/battle_anim_smokescreen.c:214-220` : si `persist == TRUE`, le sprite maître passe en `SpriteCallbackDummy` mais conserve son état sans destruction ni seconde stratégie de libération identifiée; les ressources restent théoriquement dans le pool jusqu’à un autre chemin ou le prochain chargement.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_smokescreen.c:20-44` : `gBattlePalaceNatureToMoveTarget` appartient visuellement/architecturalement à `battle_gfx_sfx_util.c` et le commentaire du fichier l’indique; sa présence ici constitue un découpage de fichier surprenant mais elle reste liée à l’appel Battle Palace.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_smokescreen.c:165-226` : le suivi du cycle de vie repose sur un sprite maître invisible qui compte les quatre sprites enfants par simple décrémentation; toute destruction externe ou exception laisse le compteur non nul et bloque la libération des ressources.
