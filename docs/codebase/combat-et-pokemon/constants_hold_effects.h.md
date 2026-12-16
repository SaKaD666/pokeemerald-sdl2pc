# `include/constants/hold_effects.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/hold_effects.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — un commit récent du fork ajoute les effets 67–79 pour les objets modernes Gen 4–9; les effets 0–66 proviennent du catalogue pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les identifiants numériques des effets portés par les objets: soins, boosts temporaires, boost de statistique, effets power/type, choix d’objet, orbe, vestes, stollen EV, statuts et protections modernes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `GetItemHoldEffect`/`GetItemHoldEffectParam` lisent les champs `.holdEffect` des objets; les handlers battle comparent ensuite ces IDs dans les scripts, `battle_main.c`, `battle_util.c`, `pokemon.c` et le moteur IA.
- **Structures & état global :** aucune structure n’est déclarée. Les IDs servent comme index logique dans `struct Item`/`gItemsInfo` et sont lus depuis `gBattleMons[*].item` ou `gEnigmaBerries`.
- **Fonctions clés :** aucune fonction déclarée directement; les points actifs sont `GetItemHoldEffect`, `GetItemHoldEffectParam`, les branches de `CalculateMoveDamage`, `GetBattleMonMovePower`, `UpdateConfusionChance` et les scripts battle holding effect.
- **Interactions avec le reste du dépôt :** [`src/data/items.h`](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/items.h) définit les effets des objets historiques; [`src/pokemon.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/pokemon.c:4680) utilise Life Orb/Choice Specs/Muscle Band/Wise Glasses/Assault Vest; [`src/battle_main.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_main.c:4673) traite Choice Scarf; [`include/battle_ai_distill_compat.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/battle_ai_distill_compat.h:371) fournit des définitions de compatibilité pour plusieurs effets modernes.

```mermaid
flowchart LR
  A[gItemsInfo.holdEffect] --> B[GetItemHoldEffect]
  B --> C{HOLD_EFFECT_*}
  C --> D[Damage modifiers]
  C --> E[Speed modifiers]
  C --> F[Status/protection triggers]
  C --> G[AI hold-item rules]
```

## 4. Défauts, bugs & risques techniques
- Haute — `include/constants/hold_effects.h:67-83`, `src/data/items.h` — les nouveaux effets 67–79 sont définis mais aucune entrée `.holdEffect = HOLD_EFFECT_*` correspondante n’est visible dans `src/data/items.h` pour les objets modernes concernés; les branches battle modernes peuvent donc être mortes tant que les objets ne sont pas configurés avec ces effets.
- Moyenne — `include/constants/hold_effects.h:67-83`, `include/battle_ai_distill_compat.h:371-405` — une partie des noms modernes a deux sources de définition: le header canonique 67–79 et des fallbacks compatibility 4352–4363; si les headers sont inclus ensemble sans garde, la valeur canonique prévaut, sinon le fallback IA peut observer une autre palette numérique.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/hold_effects.h:67-83` — aucun sentinelle `NUM_HOLD_EFFECTS` ou contrôle compile-time ne couvre les valeurs 0–79.
- Faible — `include/constants/hold_effects.h:67-83` — les effets Expert Belt, Muscle Band, Wise Glasses, Air Balloon et Heavy-Duty Boots n’ont pas tous de consommateur actif identifiable dans le battle engine principal, hormis ceux explicitement ajoutés dans Pokémon/battle_util/IA.

## 6. Code bizarre / à revoir
- Faible — `include/constants/hold_effects.h:4-83` — les effets sont une suite numérique manuelle historique de 80 IDs couvrant des mécanismes très différents, sans catégories/enum typé.
- Faible — `include/constants/hold_effects.h:83` — l’ajout récent termine avec `HEAVY_DUTY_BOOTS=79`, sans sentinelle ni espace réservé explicite, tandis que le fichier de compatibilité ajoute aussi ses propres espaces 4352+ pour des modules IA externes.
