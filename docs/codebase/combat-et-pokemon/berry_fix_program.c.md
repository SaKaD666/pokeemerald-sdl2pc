# `berry_fix_program.c`

## 1. Carte d'identité
- **Fichiers :** `include/berry_fix_program.h`, `src/berry_fix_program.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — migrations SDL2 récentes de VRAM vers les allocations modernes et `LoadBgTiles`/`LoadBgTilemap`, ajout de decompression temporaire; historique basé sur la multiboot originelle pret.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
L’écran Berry Fix transmet un petit programme multiboot vers une Game Pak Pokémon Ruby/Sapphire afin de corriger le défaut de baies des anciennes cartouches. Il fournit les écrans d’instructions, initialise la liaison multiboot et passe à une instruction de redémarrage après succès.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** déclenché depuis [`title_screen.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/title_screen.c:990) après la combinaison secrète définie dans l’écran titre. `CB2_InitBerryFixProgram` initialise les fonds, fenêtres, sprites/tâches et la machine d’état.
- **Structures & état global :** `sBerryFix` est une allocation EWRAM contenant l’état principal, la scène courante, le timer et `struct MultiBootParam mb`; les scènes sont décrites par `sBerryFixGraphics[]`; les textes utilisent quatre fenêtres fixes.
- **Fonctions clés :** `BerryFix_Main` pilote les états init/begin/connexion/multiboot/transmission/sortie/échec; `BerryFix_GpuSet` initialise BG0/BG1 et les fenêtres; `BerryFix_TrySetScene` cache une ancienne scène puis en charge une nouvelle; `BerryFix_SetScene` décompresse les tuiles et tilemaps en Wram puis les charge dans les couches modernes.
- **Interactions avec le reste du dépôt :** appelée depuis `title_screen.c`; lit les assets `src/data/graphics/berry_fix.h`; utilise `multiboot.h`, `malloc.c`, `bg.c`, `window.c` et les APIs SDL2 GFX; le code image du multiboot vient de `data/multiboot_berry_glitch_fix.s`.

```mermaid
stateDiagram-v2
    [*] --> INIT
    INIT --> BEGIN: GpuSet
    BEGIN --> CONNECT: A
    CONNECT --> INIT_MULTIBOOT: A
    INIT_MULTIBOOT --> MULTIBOOT: scène logo + MultiBootInit
    MULTIBOOT --> TRANSMIT: sonde 180 frames
    TRANSMIT --> EXIT: MultiBootCheckComplete
    TRANSMIT --> FAILED: client absent
    EXIT --> [*]: A + soft reset
    FAILED --> BEGIN: A
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/stub.c:222-226`, `src/berry_fix_program.c:234-263` — toutes les fonctions multiboot utilisées par ce programme sont des stubs SDL2 sans implémentation ni retour utile. Sur une session PC, `CB2_InitBerryFixProgram` affiche les écrans mais ne peut jamais sonder/transmettre, donc la fonctionnalité centrale reste inaccessible.
- Haute — `src/berry_fix_program.c:215` — `sBerryFix = AllocZeroed(sizeof(*sBerryFix));` n’est pas vérifié. Si l’allocation échoue, le premier passage dans `BerryFix_Main` derefère un pointeur NULL dans `sBerryFix->state`.
- Moyenne — `src/berry_fix_program.c:374-390` — les allocations temporaires des tuiles/tilemaps ne sont pas vérifiées avant `LZ77UnCompWram`; en cas d’échec mémoire, le code affiche simplement une scène vide/sans ces données et continue sans état d’échec.
- Moyenne — `src/berry_fix_program.c:247-255` — `(u32)(gMultiBootProgram_BerryGlitchFix_End - (...))` se comporte comme une différence de pointeurs avant conversion; sur cette cible native, elle reste dépendante du modèle pointeur/layout du binaire et doit être validée avec les symboles réellement exportés.

## 5. Oublis & parties incomplètes
- Haute — `data/multiboot_berry_glitch_fix.s:4` — l’incbin de `data/mb_berry_fix.gba` est commenté, donc `gMultiBootProgram_BerryGlitchFix_Start/End` ne sont actuellement pas alimentés par un vrai programme binaire.
- Faible — `src/berry_fix_graphics.c:41` — une seconde implémentation graphique `LoadBerryFixGraphics` est conservée comme `UNUSED`; elle duplique `sBerryFixGraphics` et n’est pas le chemin actif de `BerryFix_SetScene`.

## 6. Code bizarre / à revoir
- Moyenne — `src/berry_fix_program.c:150-181` — `sBerryFixGraphics` duplique indépendamment la table globale du fichier `berry_fix_graphics.c`; une modification d’une scène peut les désynchroniser.
- Faible — `src/berry_fix_program.c:374-390` — décompression moderne réalisée en deux allocations temporaires au lieu d’un helper GFX, conformément à la migration récente mais avec gestion mémoire plus répétitive que nécessaire.
