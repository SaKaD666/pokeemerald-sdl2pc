# `crt0.s`

## 1. Carte d'identité
- **Fichiers :** `src/crt0.s`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` uniquement ; non compilé dans le portage SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/crt0.s` est le code de démarrage et le répartiteur d'interruptions matériel (ARM7TDMI) de la version GBA d'origine :
- **`Init` (`src/crt0.s:8-25`) :** initialise les pointeurs de pile IRQ (`sp_irq`) et système (`sp_sys`), enregistre `IntrMain` dans `INTR_VECTOR`, puis appelle `AgbMain`.
- **`IntrMain` (`src/crt0.s:35-122`) :** lit `REG_IE`/`REG_IF`/`REG_IME`, identifie l'interruption prioritaire (`VCOUNT`, `SERIAL`, `TIMER3`, `HBLANK`, `VBLANK`, `TIMER0..2`, `DMA0..3`, `KEYPAD`, `GAMEPAK`) et appelle le handler correspondant dans `gIntrTable`.

Dans le portage PC/SDL2, `src/crt0.s` n'est pas compilé (absent du `Makefile`) : le point d'entrée est fourni par la couche SDL2 et `IntrMain` est remplacé par un tableau factice dans `src/stub.c:15`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Non exécuté sur PC/SDL2. Sur GBA, `Init` est le point d'entrée matériel au boot et `IntrMain` est appelé à chaque interruption matérielle.
- **Dépendances :** `constants/gba_constants.inc`, `gIntrTable`, `gSTWIStatus`, `AgbMain`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte (fichier assembleur GBA non utilisé dans le build PC/SDL2).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
