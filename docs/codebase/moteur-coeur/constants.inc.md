# `constants/constants.inc`

## 1. Carte d'identité
- **Fichiers :** `constants/constants.inc`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (le fichier courant est identique au point de base `537dee8` ; son historique contient des évolutions provenant du dépôt de base du fork, notamment l'ajout de `constants/tms_hms.inc`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fichier agrégateur pour les sources assembleur. Il centralise trois ensembles de constantes nécessaires aux données assemblées, scripts et routines multiboot : les constantes matérielles GBA, les constantes globales générales et l'équivalence numérique des CT/CS vers les identifiants d'objets.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le préprocesseur GNU Assembler ajoute ce fichier lorsque les sources `.s` exécutent `.include "constants/constants.inc"`. Il est inclus directement par onze fichiers de données/assembleur, dont les scripts de combat, les scripts de map, les scripts d'événements et `src/libgcnmultiboot.s`.
- **Structures & état global :** Aucun état mémoire ni structure C. Le fichier agit uniquement comme point d'entrée `.include` pour des symboles assembleur `.set`, des macros preprocessor et des gardes définies dans `constants/gba_constants.inc` et `constants/global.inc`.
- **Fonctions clés :** Aucun symbole fonctionnel n'est défini dans ce fichier. Ses trois directives sont les unités clés : `constants/gba_constants.inc` fournit les constantes de mémoire, registres GBA, interruptions et DMA ; `constants/global.inc` fournit `TRUE`, `FALSE`, `NULL` et les encodages de taille/forme OAM ; `constants/tms_hms.inc` génère les identifiants CT/CS à partir de `include/constants/tms_hms.h`.
- **Interactions avec le reste du dépôt :** Appelé depuis `data/battle_ai_scripts.s`, `data/battle_anim_scripts.s`, `data/battle_scripts_1.s`, `data/battle_scripts_2.s`, `data/contest_ai_scripts.s`, `data/event_scripts.s`, `data/field_effect_scripts.s`, `data/map_events.s`, `data/maps.s`, `data/mystery_gift.s` et `src/libgcnmultiboot.s`. Ces onze sources incluent `asm/macros.inc` avant ce fichier; `constants/tms_hms.inc` s'appuie donc sur `enum_start` et `enum`, définis dans [asm.inc](../../../asm/macros/asm.inc). Les dépendances directes sont [gba_constants.inc](../../../constants/gba_constants.inc), [global.inc](../../../constants/global.inc) et [tms_hms.inc](../../../constants/tms_hms.inc).

```mermaid
flowchart LR
  A[Sources .s de données] --> B[constants/constants.inc]
  C[src/libgcnmultiboot.s] --> B
  B --> D[constants/gba_constants.inc]
  B --> E[constants/global.inc]
  B --> F[constants/tms_hms.inc]
  F --> G[include/constants/tms_hms.h]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale du fichier et vérification de ses trois dépendances et des onze appelants assembleur.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler. Les trois lignes sont des inclusions simples sans logique ni chemin dynamique ; elles constituent l'API agrégeante attendue pour les sources `.s`.
