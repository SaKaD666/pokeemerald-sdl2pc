# `include/constants/field_poison.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/field_poison.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non identifié — le fichier est inchangé dans l'historique récent visible et provient du modèle pret.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header donne les codes retournés par le traitement du poison en overworld et les codes du résultat de white out. Ils sont utilisés entre `field_control_avatar.c`, `field_poison.c` et les scripts `data/scripts/field_poison.inc`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoPoisonFieldEffect` retourne `FLDPSN_NONE`, `FLDPSN_PSN` ou `FLDPSN_FNT` tous les quatre pas. `TryFieldPoisonWhiteOut` écrit `gSpecialVar_Result` avec `FLDPSN_NO_WHITEOUT`, `FLDPSN_WHITEOUT` ou `FLDPSN_FRONTIER_WHITEOUT`.
- **Structures & état global :** aucune structure. Les valeurs sont consommées par le switch de `field_control_avatar.c` et par les comparaisons `goto_if_eq` du script de poison. Le retour est propagé par `s32` ou `gSpecialVar_Result` selon le chemin.
- **Fonctions clés :** aucune fonction. `FLDPSN_*` décrit uniquement les états numériques du poison et du white out.
- **Interactions avec le reste du dépôt :** [`field_poison.c`](./field_poison.c.md) produit les codes, [`field_control_avatar.c`](./field_control_avatar.c.md) déclenche les dégâts tous les quatre pas, `data/scripts/field_poison.inc` choisit le chemin de white out normal ou Frontier.

```mermaid
flowchart LR
    A[DoPoisonFieldEffect] --> B[FLDPSN_NONE / PSN / FNT]
    B --> C[field_control_avatar.c]
    D[TryFieldPoisonWhiteOut] --> E[NO_WHITEOUT / WHITEOUT / FRONTIER_WHITEOUT]
    E --> F[VAR_RESULT script]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Les deux familles utilisent les mêmes nombres 0, 1 et 2 pour des résultats différents (`include/constants/field_poison.h:4-10`). Elles sont employées dans des fonctions/variables séparées (`DoPoisonFieldEffect` vs `gSpecialVar_Result`), donc les collisions ne sont pas ambigües dans l'exécution actuelle, mais une éventuelle comparaison croisée serait trompeuse.
