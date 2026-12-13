#include "global.h"
#include "graphics.h"
#include "mail.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "constants/pokemon_icon.h"

#define INVALID_ICON_SPECIES SPECIES_OLD_UNOWN_J // Oddly specific, used when an icon should be a ?. Any of the 'old unown' would work

struct MonIconSpriteTemplate
{
    const struct OamData *oam;
    const u8 *image;
    const union AnimCmd *const *anims;
    const union AffineAnimCmd *const *affineAnims;
    void (*callback)(struct Sprite *);
    u16 paletteTag;
};

static u8 CreateMonIconSprite(struct MonIconSpriteTemplate *, s16, s16, u8);
static void FreeAndDestroyMonIconSprite_(struct Sprite *sprite);

const u8 *gMonIconTable[] =
{
    [SPECIES_NONE] = NULL,
    [SPECIES_BULBASAUR] = NULL,
    [SPECIES_IVYSAUR] = NULL,
    [SPECIES_VENUSAUR] = NULL,
    [SPECIES_CHARMANDER] = NULL,
    [SPECIES_CHARMELEON] = NULL,
    [SPECIES_CHARIZARD] = NULL,
    [SPECIES_SQUIRTLE] = NULL,
    [SPECIES_WARTORTLE] = NULL,
    [SPECIES_BLASTOISE] = NULL,
    [SPECIES_CATERPIE] = NULL,
    [SPECIES_METAPOD] = NULL,
    [SPECIES_BUTTERFREE] = NULL,
    [SPECIES_WEEDLE] = NULL,
    [SPECIES_KAKUNA] = NULL,
    [SPECIES_BEEDRILL] = NULL,
    [SPECIES_PIDGEY] = NULL,
    [SPECIES_PIDGEOTTO] = NULL,
    [SPECIES_PIDGEOT] = NULL,
    [SPECIES_RATTATA] = NULL,
    [SPECIES_RATICATE] = NULL,
    [SPECIES_SPEAROW] = NULL,
    [SPECIES_FEAROW] = NULL,
    [SPECIES_EKANS] = NULL,
    [SPECIES_ARBOK] = NULL,
    [SPECIES_PIKACHU] = NULL,
    [SPECIES_RAICHU] = NULL,
    [SPECIES_SANDSHREW] = NULL,
    [SPECIES_SANDSLASH] = NULL,
    [SPECIES_NIDORAN_F] = NULL,
    [SPECIES_NIDORINA] = NULL,
    [SPECIES_NIDOQUEEN] = NULL,
    [SPECIES_NIDORAN_M] = NULL,
    [SPECIES_NIDORINO] = NULL,
    [SPECIES_NIDOKING] = NULL,
    [SPECIES_CLEFAIRY] = NULL,
    [SPECIES_CLEFABLE] = NULL,
    [SPECIES_VULPIX] = NULL,
    [SPECIES_NINETALES] = NULL,
    [SPECIES_JIGGLYPUFF] = NULL,
    [SPECIES_WIGGLYTUFF] = NULL,
    [SPECIES_ZUBAT] = NULL,
    [SPECIES_GOLBAT] = NULL,
    [SPECIES_ODDISH] = NULL,
    [SPECIES_GLOOM] = NULL,
    [SPECIES_VILEPLUME] = NULL,
    [SPECIES_PARAS] = NULL,
    [SPECIES_PARASECT] = NULL,
    [SPECIES_VENONAT] = NULL,
    [SPECIES_VENOMOTH] = NULL,
    [SPECIES_DIGLETT] = NULL,
    [SPECIES_DUGTRIO] = NULL,
    [SPECIES_MEOWTH] = NULL,
    [SPECIES_PERSIAN] = NULL,
    [SPECIES_PSYDUCK] = NULL,
    [SPECIES_GOLDUCK] = NULL,
    [SPECIES_MANKEY] = NULL,
    [SPECIES_PRIMEAPE] = NULL,
    [SPECIES_GROWLITHE] = NULL,
    [SPECIES_ARCANINE] = NULL,
    [SPECIES_POLIWAG] = NULL,
    [SPECIES_POLIWHIRL] = NULL,
    [SPECIES_POLIWRATH] = NULL,
    [SPECIES_ABRA] = NULL,
    [SPECIES_KADABRA] = NULL,
    [SPECIES_ALAKAZAM] = NULL,
    [SPECIES_MACHOP] = NULL,
    [SPECIES_MACHOKE] = NULL,
    [SPECIES_MACHAMP] = NULL,
    [SPECIES_BELLSPROUT] = NULL,
    [SPECIES_WEEPINBELL] = NULL,
    [SPECIES_VICTREEBEL] = NULL,
    [SPECIES_TENTACOOL] = NULL,
    [SPECIES_TENTACRUEL] = NULL,
    [SPECIES_GEODUDE] = NULL,
    [SPECIES_GRAVELER] = NULL,
    [SPECIES_GOLEM] = NULL,
    [SPECIES_PONYTA] = NULL,
    [SPECIES_RAPIDASH] = NULL,
    [SPECIES_SLOWPOKE] = NULL,
    [SPECIES_SLOWBRO] = NULL,
    [SPECIES_MAGNEMITE] = NULL,
    [SPECIES_MAGNETON] = NULL,
    [SPECIES_FARFETCHD] = NULL,
    [SPECIES_DODUO] = NULL,
    [SPECIES_DODRIO] = NULL,
    [SPECIES_SEEL] = NULL,
    [SPECIES_DEWGONG] = NULL,
    [SPECIES_GRIMER] = NULL,
    [SPECIES_MUK] = NULL,
    [SPECIES_SHELLDER] = NULL,
    [SPECIES_CLOYSTER] = NULL,
    [SPECIES_GASTLY] = NULL,
    [SPECIES_HAUNTER] = NULL,
    [SPECIES_GENGAR] = NULL,
    [SPECIES_ONIX] = NULL,
    [SPECIES_DROWZEE] = NULL,
    [SPECIES_HYPNO] = NULL,
    [SPECIES_KRABBY] = NULL,
    [SPECIES_KINGLER] = NULL,
    [SPECIES_VOLTORB] = NULL,
    [SPECIES_ELECTRODE] = NULL,
    [SPECIES_EXEGGCUTE] = NULL,
    [SPECIES_EXEGGUTOR] = NULL,
    [SPECIES_CUBONE] = NULL,
    [SPECIES_MAROWAK] = NULL,
    [SPECIES_HITMONLEE] = NULL,
    [SPECIES_HITMONCHAN] = NULL,
    [SPECIES_LICKITUNG] = NULL,
    [SPECIES_KOFFING] = NULL,
    [SPECIES_WEEZING] = NULL,
    [SPECIES_RHYHORN] = NULL,
    [SPECIES_RHYDON] = NULL,
    [SPECIES_CHANSEY] = NULL,
    [SPECIES_TANGELA] = NULL,
    [SPECIES_KANGASKHAN] = NULL,
    [SPECIES_HORSEA] = NULL,
    [SPECIES_SEADRA] = NULL,
    [SPECIES_GOLDEEN] = NULL,
    [SPECIES_SEAKING] = NULL,
    [SPECIES_STARYU] = NULL,
    [SPECIES_STARMIE] = NULL,
    [SPECIES_MR_MIME] = NULL,
    [SPECIES_SCYTHER] = NULL,
    [SPECIES_JYNX] = NULL,
    [SPECIES_ELECTABUZZ] = NULL,
    [SPECIES_MAGMAR] = NULL,
    [SPECIES_PINSIR] = NULL,
    [SPECIES_TAUROS] = NULL,
    [SPECIES_MAGIKARP] = NULL,
    [SPECIES_GYARADOS] = NULL,
    [SPECIES_LAPRAS] = NULL,
    [SPECIES_DITTO] = NULL,
    [SPECIES_EEVEE] = NULL,
    [SPECIES_VAPOREON] = NULL,
    [SPECIES_JOLTEON] = NULL,
    [SPECIES_FLAREON] = NULL,
    [SPECIES_PORYGON] = NULL,
    [SPECIES_OMANYTE] = NULL,
    [SPECIES_OMASTAR] = NULL,
    [SPECIES_KABUTO] = NULL,
    [SPECIES_KABUTOPS] = NULL,
    [SPECIES_AERODACTYL] = NULL,
    [SPECIES_SNORLAX] = NULL,
    [SPECIES_ARTICUNO] = NULL,
    [SPECIES_ZAPDOS] = NULL,
    [SPECIES_MOLTRES] = NULL,
    [SPECIES_DRATINI] = NULL,
    [SPECIES_DRAGONAIR] = NULL,
    [SPECIES_DRAGONITE] = NULL,
    [SPECIES_MEWTWO] = NULL,
    [SPECIES_MEW] = NULL,
    [SPECIES_CHIKORITA] = NULL,
    [SPECIES_BAYLEEF] = NULL,
    [SPECIES_MEGANIUM] = NULL,
    [SPECIES_CYNDAQUIL] = NULL,
    [SPECIES_QUILAVA] = NULL,
    [SPECIES_TYPHLOSION] = NULL,
    [SPECIES_TOTODILE] = NULL,
    [SPECIES_CROCONAW] = NULL,
    [SPECIES_FERALIGATR] = NULL,
    [SPECIES_SENTRET] = NULL,
    [SPECIES_FURRET] = NULL,
    [SPECIES_HOOTHOOT] = NULL,
    [SPECIES_NOCTOWL] = NULL,
    [SPECIES_LEDYBA] = NULL,
    [SPECIES_LEDIAN] = NULL,
    [SPECIES_SPINARAK] = NULL,
    [SPECIES_ARIADOS] = NULL,
    [SPECIES_CROBAT] = NULL,
    [SPECIES_CHINCHOU] = NULL,
    [SPECIES_LANTURN] = NULL,
    [SPECIES_PICHU] = NULL,
    [SPECIES_CLEFFA] = NULL,
    [SPECIES_IGGLYBUFF] = NULL,
    [SPECIES_TOGEPI] = NULL,
    [SPECIES_TOGETIC] = NULL,
    [SPECIES_NATU] = NULL,
    [SPECIES_XATU] = NULL,
    [SPECIES_MAREEP] = NULL,
    [SPECIES_FLAAFFY] = NULL,
    [SPECIES_AMPHAROS] = NULL,
    [SPECIES_BELLOSSOM] = NULL,
    [SPECIES_MARILL] = NULL,
    [SPECIES_AZUMARILL] = NULL,
    [SPECIES_SUDOWOODO] = NULL,
    [SPECIES_POLITOED] = NULL,
    [SPECIES_HOPPIP] = NULL,
    [SPECIES_SKIPLOOM] = NULL,
    [SPECIES_JUMPLUFF] = NULL,
    [SPECIES_AIPOM] = NULL,
    [SPECIES_SUNKERN] = NULL,
    [SPECIES_SUNFLORA] = NULL,
    [SPECIES_YANMA] = NULL,
    [SPECIES_WOOPER] = NULL,
    [SPECIES_QUAGSIRE] = NULL,
    [SPECIES_ESPEON] = NULL,
    [SPECIES_UMBREON] = NULL,
    [SPECIES_MURKROW] = NULL,
    [SPECIES_SLOWKING] = NULL,
    [SPECIES_MISDREAVUS] = NULL,
    [SPECIES_UNOWN] = NULL,
    [SPECIES_WOBBUFFET] = NULL,
    [SPECIES_GIRAFARIG] = NULL,
    [SPECIES_PINECO] = NULL,
    [SPECIES_FORRETRESS] = NULL,
    [SPECIES_DUNSPARCE] = NULL,
    [SPECIES_GLIGAR] = NULL,
    [SPECIES_STEELIX] = NULL,
    [SPECIES_SNUBBULL] = NULL,
    [SPECIES_GRANBULL] = NULL,
    [SPECIES_QWILFISH] = NULL,
    [SPECIES_SCIZOR] = NULL,
    [SPECIES_SHUCKLE] = NULL,
    [SPECIES_HERACROSS] = NULL,
    [SPECIES_SNEASEL] = NULL,
    [SPECIES_TEDDIURSA] = NULL,
    [SPECIES_URSARING] = NULL,
    [SPECIES_SLUGMA] = NULL,
    [SPECIES_MAGCARGO] = NULL,
    [SPECIES_SWINUB] = NULL,
    [SPECIES_PILOSWINE] = NULL,
    [SPECIES_CORSOLA] = NULL,
    [SPECIES_REMORAID] = NULL,
    [SPECIES_OCTILLERY] = NULL,
    [SPECIES_DELIBIRD] = NULL,
    [SPECIES_MANTINE] = NULL,
    [SPECIES_SKARMORY] = NULL,
    [SPECIES_HOUNDOUR] = NULL,
    [SPECIES_HOUNDOOM] = NULL,
    [SPECIES_KINGDRA] = NULL,
    [SPECIES_PHANPY] = NULL,
    [SPECIES_DONPHAN] = NULL,
    [SPECIES_PORYGON2] = NULL,
    [SPECIES_STANTLER] = NULL,
    [SPECIES_SMEARGLE] = NULL,
    [SPECIES_TYROGUE] = NULL,
    [SPECIES_HITMONTOP] = NULL,
    [SPECIES_SMOOCHUM] = NULL,
    [SPECIES_ELEKID] = NULL,
    [SPECIES_MAGBY] = NULL,
    [SPECIES_MILTANK] = NULL,
    [SPECIES_BLISSEY] = NULL,
    [SPECIES_RAIKOU] = NULL,
    [SPECIES_ENTEI] = NULL,
    [SPECIES_SUICUNE] = NULL,
    [SPECIES_LARVITAR] = NULL,
    [SPECIES_PUPITAR] = NULL,
    [SPECIES_TYRANITAR] = NULL,
    [SPECIES_LUGIA] = NULL,
    [SPECIES_HO_OH] = NULL,
    [SPECIES_CELEBI] = NULL,
    [SPECIES_OLD_UNOWN_B] = NULL,
    [SPECIES_OLD_UNOWN_C] = NULL,
    [SPECIES_OLD_UNOWN_D] = NULL,
    [SPECIES_OLD_UNOWN_E] = NULL,
    [SPECIES_OLD_UNOWN_F] = NULL,
    [SPECIES_OLD_UNOWN_G] = NULL,
    [SPECIES_OLD_UNOWN_H] = NULL,
    [SPECIES_OLD_UNOWN_I] = NULL,
    [SPECIES_OLD_UNOWN_J] = NULL,
    [SPECIES_OLD_UNOWN_K] = NULL,
    [SPECIES_OLD_UNOWN_L] = NULL,
    [SPECIES_OLD_UNOWN_M] = NULL,
    [SPECIES_OLD_UNOWN_N] = NULL,
    [SPECIES_OLD_UNOWN_O] = NULL,
    [SPECIES_OLD_UNOWN_P] = NULL,
    [SPECIES_OLD_UNOWN_Q] = NULL,
    [SPECIES_OLD_UNOWN_R] = NULL,
    [SPECIES_OLD_UNOWN_S] = NULL,
    [SPECIES_OLD_UNOWN_T] = NULL,
    [SPECIES_OLD_UNOWN_U] = NULL,
    [SPECIES_OLD_UNOWN_V] = NULL,
    [SPECIES_OLD_UNOWN_W] = NULL,
    [SPECIES_OLD_UNOWN_X] = NULL,
    [SPECIES_OLD_UNOWN_Y] = NULL,
    [SPECIES_OLD_UNOWN_Z] = NULL,
    [SPECIES_TREECKO] = NULL,
    [SPECIES_GROVYLE] = NULL,
    [SPECIES_SCEPTILE] = NULL,
    [SPECIES_TORCHIC] = NULL,
    [SPECIES_COMBUSKEN] = NULL,
    [SPECIES_BLAZIKEN] = NULL,
    [SPECIES_MUDKIP] = NULL,
    [SPECIES_MARSHTOMP] = NULL,
    [SPECIES_SWAMPERT] = NULL,
    [SPECIES_POOCHYENA] = NULL,
    [SPECIES_MIGHTYENA] = NULL,
    [SPECIES_ZIGZAGOON] = NULL,
    [SPECIES_LINOONE] = NULL,
    [SPECIES_WURMPLE] = NULL,
    [SPECIES_SILCOON] = NULL,
    [SPECIES_BEAUTIFLY] = NULL,
    [SPECIES_CASCOON] = NULL,
    [SPECIES_DUSTOX] = NULL,
    [SPECIES_LOTAD] = NULL,
    [SPECIES_LOMBRE] = NULL,
    [SPECIES_LUDICOLO] = NULL,
    [SPECIES_SEEDOT] = NULL,
    [SPECIES_NUZLEAF] = NULL,
    [SPECIES_SHIFTRY] = NULL,
    [SPECIES_NINCADA] = NULL,
    [SPECIES_NINJASK] = NULL,
    [SPECIES_SHEDINJA] = NULL,
    [SPECIES_TAILLOW] = NULL,
    [SPECIES_SWELLOW] = NULL,
    [SPECIES_SHROOMISH] = NULL,
    [SPECIES_BRELOOM] = NULL,
    [SPECIES_SPINDA] = NULL,
    [SPECIES_WINGULL] = NULL,
    [SPECIES_PELIPPER] = NULL,
    [SPECIES_SURSKIT] = NULL,
    [SPECIES_MASQUERAIN] = NULL,
    [SPECIES_WAILMER] = NULL,
    [SPECIES_WAILORD] = NULL,
    [SPECIES_SKITTY] = NULL,
    [SPECIES_DELCATTY] = NULL,
    [SPECIES_KECLEON] = NULL,
    [SPECIES_BALTOY] = NULL,
    [SPECIES_CLAYDOL] = NULL,
    [SPECIES_NOSEPASS] = NULL,
    [SPECIES_TORKOAL] = NULL,
    [SPECIES_SABLEYE] = NULL,
    [SPECIES_BARBOACH] = NULL,
    [SPECIES_WHISCASH] = NULL,
    [SPECIES_LUVDISC] = NULL,
    [SPECIES_CORPHISH] = NULL,
    [SPECIES_CRAWDAUNT] = NULL,
    [SPECIES_FEEBAS] = NULL,
    [SPECIES_MILOTIC] = NULL,
    [SPECIES_CARVANHA] = NULL,
    [SPECIES_SHARPEDO] = NULL,
    [SPECIES_TRAPINCH] = NULL,
    [SPECIES_VIBRAVA] = NULL,
    [SPECIES_FLYGON] = NULL,
    [SPECIES_MAKUHITA] = NULL,
    [SPECIES_HARIYAMA] = NULL,
    [SPECIES_ELECTRIKE] = NULL,
    [SPECIES_MANECTRIC] = NULL,
    [SPECIES_NUMEL] = NULL,
    [SPECIES_CAMERUPT] = NULL,
    [SPECIES_SPHEAL] = NULL,
    [SPECIES_SEALEO] = NULL,
    [SPECIES_WALREIN] = NULL,
    [SPECIES_CACNEA] = NULL,
    [SPECIES_CACTURNE] = NULL,
    [SPECIES_SNORUNT] = NULL,
    [SPECIES_GLALIE] = NULL,
    [SPECIES_LUNATONE] = NULL,
    [SPECIES_SOLROCK] = NULL,
    [SPECIES_AZURILL] = NULL,
    [SPECIES_SPOINK] = NULL,
    [SPECIES_GRUMPIG] = NULL,
    [SPECIES_PLUSLE] = NULL,
    [SPECIES_MINUN] = NULL,
    [SPECIES_MAWILE] = NULL,
    [SPECIES_MEDITITE] = NULL,
    [SPECIES_MEDICHAM] = NULL,
    [SPECIES_SWABLU] = NULL,
    [SPECIES_ALTARIA] = NULL,
    [SPECIES_WYNAUT] = NULL,
    [SPECIES_DUSKULL] = NULL,
    [SPECIES_DUSCLOPS] = NULL,
    [SPECIES_ROSELIA] = NULL,
    [SPECIES_SLAKOTH] = NULL,
    [SPECIES_VIGOROTH] = NULL,
    [SPECIES_SLAKING] = NULL,
    [SPECIES_GULPIN] = NULL,
    [SPECIES_SWALOT] = NULL,
    [SPECIES_TROPIUS] = NULL,
    [SPECIES_WHISMUR] = NULL,
    [SPECIES_LOUDRED] = NULL,
    [SPECIES_EXPLOUD] = NULL,
    [SPECIES_CLAMPERL] = NULL,
    [SPECIES_HUNTAIL] = NULL,
    [SPECIES_GOREBYSS] = NULL,
    [SPECIES_ABSOL] = NULL,
    [SPECIES_SHUPPET] = NULL,
    [SPECIES_BANETTE] = NULL,
    [SPECIES_SEVIPER] = NULL,
    [SPECIES_ZANGOOSE] = NULL,
    [SPECIES_RELICANTH] = NULL,
    [SPECIES_ARON] = NULL,
    [SPECIES_LAIRON] = NULL,
    [SPECIES_AGGRON] = NULL,
    [SPECIES_CASTFORM] = NULL,
    [SPECIES_VOLBEAT] = NULL,
    [SPECIES_ILLUMISE] = NULL,
    [SPECIES_LILEEP] = NULL,
    [SPECIES_CRADILY] = NULL,
    [SPECIES_ANORITH] = NULL,
    [SPECIES_ARMALDO] = NULL,
    [SPECIES_RALTS] = NULL,
    [SPECIES_KIRLIA] = NULL,
    [SPECIES_GARDEVOIR] = NULL,
    [SPECIES_BAGON] = NULL,
    [SPECIES_SHELGON] = NULL,
    [SPECIES_SALAMENCE] = NULL,
    [SPECIES_BELDUM] = NULL,
    [SPECIES_METANG] = NULL,
    [SPECIES_METAGROSS] = NULL,
    [SPECIES_REGIROCK] = NULL,
    [SPECIES_REGICE] = NULL,
    [SPECIES_REGISTEEL] = NULL,
    [SPECIES_KYOGRE] = NULL,
    [SPECIES_GROUDON] = NULL,
    [SPECIES_RAYQUAZA] = NULL,
    [SPECIES_LATIAS] = NULL,
    [SPECIES_LATIOS] = NULL,
    [SPECIES_JIRACHI] = NULL,
    [SPECIES_DEOXYS] = NULL,
    [SPECIES_CHIMECHO] = NULL,
    [SPECIES_EGG] = NULL,
    [SPECIES_UNOWN_B] = NULL,
    [SPECIES_UNOWN_C] = NULL,
    [SPECIES_UNOWN_D] = NULL,
    [SPECIES_UNOWN_E] = NULL,
    [SPECIES_UNOWN_F] = NULL,
    [SPECIES_UNOWN_G] = NULL,
    [SPECIES_UNOWN_H] = NULL,
    [SPECIES_UNOWN_I] = NULL,
    [SPECIES_UNOWN_J] = NULL,
    [SPECIES_UNOWN_K] = NULL,
    [SPECIES_UNOWN_L] = NULL,
    [SPECIES_UNOWN_M] = NULL,
    [SPECIES_UNOWN_N] = NULL,
    [SPECIES_UNOWN_O] = NULL,
    [SPECIES_UNOWN_P] = NULL,
    [SPECIES_UNOWN_Q] = NULL,
    [SPECIES_UNOWN_R] = NULL,
    [SPECIES_UNOWN_S] = NULL,
    [SPECIES_UNOWN_T] = NULL,
    [SPECIES_UNOWN_U] = NULL,
    [SPECIES_UNOWN_V] = NULL,
    [SPECIES_UNOWN_W] = NULL,
    [SPECIES_UNOWN_X] = NULL,
    [SPECIES_UNOWN_Y] = NULL,
    [SPECIES_UNOWN_Z] = NULL,
    [SPECIES_UNOWN_EMARK] = NULL,
    [SPECIES_UNOWN_QMARK] = NULL,
};

const u8 gMonIconPaletteIndices[] =
{
    [SPECIES_NONE] = 0,
    [SPECIES_BULBASAUR] = 1,
    [SPECIES_IVYSAUR] = 1,
    [SPECIES_VENUSAUR] = 1,
    [SPECIES_CHARMANDER] = 0,
    [SPECIES_CHARMELEON] = 0,
    [SPECIES_CHARIZARD] = 0,
    [SPECIES_SQUIRTLE] = 0,
    [SPECIES_WARTORTLE] = 2,
    [SPECIES_BLASTOISE] = 2,
    [SPECIES_CATERPIE] = 1,
    [SPECIES_METAPOD] = 1,
    [SPECIES_BUTTERFREE] = 0,
    [SPECIES_WEEDLE] = 1,
    [SPECIES_KAKUNA] = 2,
    [SPECIES_BEEDRILL] = 2,
    [SPECIES_PIDGEY] = 0,
    [SPECIES_PIDGEOTTO] = 0,
    [SPECIES_PIDGEOT] = 0,
    [SPECIES_RATTATA] = 2,
    [SPECIES_RATICATE] = 1,
    [SPECIES_SPEAROW] = 0,
    [SPECIES_FEAROW] = 0,
    [SPECIES_EKANS] = 2,
    [SPECIES_ARBOK] = 2,
    [SPECIES_PIKACHU] = 2,
    [SPECIES_RAICHU] = 0,
    [SPECIES_SANDSHREW] = 2,
    [SPECIES_SANDSLASH] = 2,
    [SPECIES_NIDORAN_F] = 2,
    [SPECIES_NIDORINA] = 2,
    [SPECIES_NIDOQUEEN] = 2,
    [SPECIES_NIDORAN_M] = 2,
    [SPECIES_NIDORINO] = 2,
    [SPECIES_NIDOKING] = 2,
    [SPECIES_CLEFAIRY] = 0,
    [SPECIES_CLEFABLE] = 0,
    [SPECIES_VULPIX] = 2,
    [SPECIES_NINETALES] = 1,
    [SPECIES_JIGGLYPUFF] = 0,
    [SPECIES_WIGGLYTUFF] = 0,
    [SPECIES_ZUBAT] = 2,
    [SPECIES_GOLBAT] = 2,
    [SPECIES_ODDISH] = 1,
    [SPECIES_GLOOM] = 0,
    [SPECIES_VILEPLUME] = 0,
    [SPECIES_PARAS] = 0,
    [SPECIES_PARASECT] = 0,
    [SPECIES_VENONAT] = 0,
    [SPECIES_VENOMOTH] = 2,
    [SPECIES_DIGLETT] = 2,
    [SPECIES_DUGTRIO] = 2,
    [SPECIES_MEOWTH] = 1,
    [SPECIES_PERSIAN] = 1,
    [SPECIES_PSYDUCK] = 1,
    [SPECIES_GOLDUCK] = 2,
    [SPECIES_MANKEY] = 1,
    [SPECIES_PRIMEAPE] = 2,
    [SPECIES_GROWLITHE] = 0,
    [SPECIES_ARCANINE] = 0,
    [SPECIES_POLIWAG] = 0,
    [SPECIES_POLIWHIRL] = 0,
    [SPECIES_POLIWRATH] = 0,
    [SPECIES_ABRA] = 2,
    [SPECIES_KADABRA] = 2,
    [SPECIES_ALAKAZAM] = 2,
    [SPECIES_MACHOP] = 0,
    [SPECIES_MACHOKE] = 2,
    [SPECIES_MACHAMP] = 0,
    [SPECIES_BELLSPROUT] = 1,
    [SPECIES_WEEPINBELL] = 1,
    [SPECIES_VICTREEBEL] = 1,
    [SPECIES_TENTACOOL] = 2,
    [SPECIES_TENTACRUEL] = 2,
    [SPECIES_GEODUDE] = 1,
    [SPECIES_GRAVELER] = 1,
    [SPECIES_GOLEM] = 1,
    [SPECIES_PONYTA] = 0,
    [SPECIES_RAPIDASH] = 0,
    [SPECIES_SLOWPOKE] = 0,
    [SPECIES_SLOWBRO] = 0,
    [SPECIES_MAGNEMITE] = 0,
    [SPECIES_MAGNETON] = 0,
    [SPECIES_FARFETCHD] = 1,
    [SPECIES_DODUO] = 2,
    [SPECIES_DODRIO] = 2,
    [SPECIES_SEEL] = 2,
    [SPECIES_DEWGONG] = 2,
    [SPECIES_GRIMER] = 2,
    [SPECIES_MUK] = 2,
    [SPECIES_SHELLDER] = 2,
    [SPECIES_CLOYSTER] = 2,
    [SPECIES_GASTLY] = 2,
    [SPECIES_HAUNTER] = 2,
    [SPECIES_GENGAR] = 2,
    [SPECIES_ONIX] = 2,
    [SPECIES_DROWZEE] = 2,
    [SPECIES_HYPNO] = 1,
    [SPECIES_KRABBY] = 2,
    [SPECIES_KINGLER] = 2,
    [SPECIES_VOLTORB] = 0,
    [SPECIES_ELECTRODE] = 0,
    [SPECIES_EXEGGCUTE] = 0,
    [SPECIES_EXEGGUTOR] = 1,
    [SPECIES_CUBONE] = 1,
    [SPECIES_MAROWAK] = 1,
    [SPECIES_HITMONLEE] = 2,
    [SPECIES_HITMONCHAN] = 2,
    [SPECIES_LICKITUNG] = 1,
    [SPECIES_KOFFING] = 2,
    [SPECIES_WEEZING] = 2,
    [SPECIES_RHYHORN] = 1,
    [SPECIES_RHYDON] = 1,
    [SPECIES_CHANSEY] = 0,
    [SPECIES_TANGELA] = 0,
    [SPECIES_KANGASKHAN] = 1,
    [SPECIES_HORSEA] = 0,
    [SPECIES_SEADRA] = 0,
    [SPECIES_GOLDEEN] = 0,
    [SPECIES_SEAKING] = 0,
    [SPECIES_STARYU] = 2,
    [SPECIES_STARMIE] = 2,
    [SPECIES_MR_MIME] = 0,
    [SPECIES_SCYTHER] = 1,
    [SPECIES_JYNX] = 2,
    [SPECIES_ELECTABUZZ] = 1,
    [SPECIES_MAGMAR] = 0,
    [SPECIES_PINSIR] = 2,
    [SPECIES_TAUROS] = 2,
    [SPECIES_MAGIKARP] = 0,
    [SPECIES_GYARADOS] = 0,
    [SPECIES_LAPRAS] = 2,
    [SPECIES_DITTO] = 2,
    [SPECIES_EEVEE] = 2,
    [SPECIES_VAPOREON] = 0,
    [SPECIES_JOLTEON] = 0,
    [SPECIES_FLAREON] = 0,
    [SPECIES_PORYGON] = 0,
    [SPECIES_OMANYTE] = 0,
    [SPECIES_OMASTAR] = 0,
    [SPECIES_KABUTO] = 2,
    [SPECIES_KABUTOPS] = 2,
    [SPECIES_AERODACTYL] = 0,
    [SPECIES_SNORLAX] = 1,
    [SPECIES_ARTICUNO] = 0,
    [SPECIES_ZAPDOS] = 0,
    [SPECIES_MOLTRES] = 0,
    [SPECIES_DRATINI] = 0,
    [SPECIES_DRAGONAIR] = 0,
    [SPECIES_DRAGONITE] = 2,
    [SPECIES_MEWTWO] = 2,
    [SPECIES_MEW] = 0,
    [SPECIES_CHIKORITA] = 1,
    [SPECIES_BAYLEEF] = 1,
    [SPECIES_MEGANIUM] = 1,
    [SPECIES_CYNDAQUIL] = 1,
    [SPECIES_QUILAVA] = 1,
    [SPECIES_TYPHLOSION] = 1,
    [SPECIES_TOTODILE] = 2,
    [SPECIES_CROCONAW] = 2,
    [SPECIES_FERALIGATR] = 2,
    [SPECIES_SENTRET] = 2,
    [SPECIES_FURRET] = 2,
    [SPECIES_HOOTHOOT] = 2,
    [SPECIES_NOCTOWL] = 2,
    [SPECIES_LEDYBA] = 0,
    [SPECIES_LEDIAN] = 0,
    [SPECIES_SPINARAK] = 1,
    [SPECIES_ARIADOS] = 0,
    [SPECIES_CROBAT] = 2,
    [SPECIES_CHINCHOU] = 2,
    [SPECIES_LANTURN] = 0,
    [SPECIES_PICHU] = 0,
    [SPECIES_CLEFFA] = 0,
    [SPECIES_IGGLYBUFF] = 1,
    [SPECIES_TOGEPI] = 2,
    [SPECIES_TOGETIC] = 2,
    [SPECIES_NATU] = 0,
    [SPECIES_XATU] = 0,
    [SPECIES_MAREEP] = 2,
    [SPECIES_FLAAFFY] = 0,
    [SPECIES_AMPHAROS] = 0,
    [SPECIES_BELLOSSOM] = 1,
    [SPECIES_MARILL] = 2,
    [SPECIES_AZUMARILL] = 2,
    [SPECIES_SUDOWOODO] = 1,
    [SPECIES_POLITOED] = 1,
    [SPECIES_HOPPIP] = 1,
    [SPECIES_SKIPLOOM] = 1,
    [SPECIES_JUMPLUFF] = 2,
    [SPECIES_AIPOM] = 2,
    [SPECIES_SUNKERN] = 1,
    [SPECIES_SUNFLORA] = 1,
    [SPECIES_YANMA] = 1,
    [SPECIES_WOOPER] = 0,
    [SPECIES_QUAGSIRE] = 0,
    [SPECIES_ESPEON] = 2,
    [SPECIES_UMBREON] = 2,
    [SPECIES_MURKROW] = 2,
    [SPECIES_SLOWKING] = 0,
    [SPECIES_MISDREAVUS] = 0,
    [SPECIES_UNOWN] = 0,
    [SPECIES_WOBBUFFET] = 0,
    [SPECIES_GIRAFARIG] = 1,
    [SPECIES_PINECO] = 0,
    [SPECIES_FORRETRESS] = 2,
    [SPECIES_DUNSPARCE] = 2,
    [SPECIES_GLIGAR] = 2,
    [SPECIES_STEELIX] = 0,
    [SPECIES_SNUBBULL] = 0,
    [SPECIES_GRANBULL] = 2,
    [SPECIES_QWILFISH] = 0,
    [SPECIES_SCIZOR] = 0,
    [SPECIES_SHUCKLE] = 1,
    [SPECIES_HERACROSS] = 2,
    [SPECIES_SNEASEL] = 0,
    [SPECIES_TEDDIURSA] = 0,
    [SPECIES_URSARING] = 2,
    [SPECIES_SLUGMA] = 0,
    [SPECIES_MAGCARGO] = 0,
    [SPECIES_SWINUB] = 2,
    [SPECIES_PILOSWINE] = 2,
    [SPECIES_CORSOLA] = 0,
    [SPECIES_REMORAID] = 0,
    [SPECIES_OCTILLERY] = 0,
    [SPECIES_DELIBIRD] = 0,
    [SPECIES_MANTINE] = 2,
    [SPECIES_SKARMORY] = 0,
    [SPECIES_HOUNDOUR] = 0,
    [SPECIES_HOUNDOOM] = 0,
    [SPECIES_KINGDRA] = 0,
    [SPECIES_PHANPY] = 0,
    [SPECIES_DONPHAN] = 0,
    [SPECIES_PORYGON2] = 0,
    [SPECIES_STANTLER] = 2,
    [SPECIES_SMEARGLE] = 1,
    [SPECIES_TYROGUE] = 2,
    [SPECIES_HITMONTOP] = 2,
    [SPECIES_SMOOCHUM] = 1,
    [SPECIES_ELEKID] = 1,
    [SPECIES_MAGBY] = 1,
    [SPECIES_MILTANK] = 1,
    [SPECIES_BLISSEY] = 1,
    [SPECIES_RAIKOU] = 0,
    [SPECIES_ENTEI] = 2,
    [SPECIES_SUICUNE] = 0,
    [SPECIES_LARVITAR] = 1,
    [SPECIES_PUPITAR] = 0,
    [SPECIES_TYRANITAR] = 1,
    [SPECIES_LUGIA] = 0,
    [SPECIES_HO_OH] = 1,
    [SPECIES_CELEBI] = 1,
    [SPECIES_OLD_UNOWN_B] = 0,
    [SPECIES_OLD_UNOWN_C] = 0,
    [SPECIES_OLD_UNOWN_D] = 0,
    [SPECIES_OLD_UNOWN_E] = 0,
    [SPECIES_OLD_UNOWN_F] = 0,
    [SPECIES_OLD_UNOWN_G] = 0,
    [SPECIES_OLD_UNOWN_H] = 0,
    [SPECIES_OLD_UNOWN_I] = 0,
    [SPECIES_OLD_UNOWN_J] = 0,
    [SPECIES_OLD_UNOWN_K] = 0,
    [SPECIES_OLD_UNOWN_L] = 0,
    [SPECIES_OLD_UNOWN_M] = 0,
    [SPECIES_OLD_UNOWN_N] = 0,
    [SPECIES_OLD_UNOWN_O] = 0,
    [SPECIES_OLD_UNOWN_P] = 0,
    [SPECIES_OLD_UNOWN_Q] = 0,
    [SPECIES_OLD_UNOWN_R] = 0,
    [SPECIES_OLD_UNOWN_S] = 0,
    [SPECIES_OLD_UNOWN_T] = 0,
    [SPECIES_OLD_UNOWN_U] = 0,
    [SPECIES_OLD_UNOWN_V] = 0,
    [SPECIES_OLD_UNOWN_W] = 0,
    [SPECIES_OLD_UNOWN_X] = 0,
    [SPECIES_OLD_UNOWN_Y] = 0,
    [SPECIES_OLD_UNOWN_Z] = 0,
    [SPECIES_TREECKO] = 1,
    [SPECIES_GROVYLE] = 0,
    [SPECIES_SCEPTILE] = 1,
    [SPECIES_TORCHIC] = 0,
    [SPECIES_COMBUSKEN] = 0,
    [SPECIES_BLAZIKEN] = 0,
    [SPECIES_MUDKIP] = 0,
    [SPECIES_MARSHTOMP] = 0,
    [SPECIES_SWAMPERT] = 0,
    [SPECIES_POOCHYENA] = 2,
    [SPECIES_MIGHTYENA] = 2,
    [SPECIES_ZIGZAGOON] = 2,
    [SPECIES_LINOONE] = 2,
    [SPECIES_WURMPLE] = 0,
    [SPECIES_SILCOON] = 2,
    [SPECIES_BEAUTIFLY] = 0,
    [SPECIES_CASCOON] = 2,
    [SPECIES_DUSTOX] = 1,
    [SPECIES_LOTAD] = 1,
    [SPECIES_LOMBRE] = 1,
    [SPECIES_LUDICOLO] = 1,
    [SPECIES_SEEDOT] = 1,
    [SPECIES_NUZLEAF] = 1,
    [SPECIES_SHIFTRY] = 0,
    [SPECIES_NINCADA] = 1,
    [SPECIES_NINJASK] = 1,
    [SPECIES_SHEDINJA] = 1,
    [SPECIES_TAILLOW] = 2,
    [SPECIES_SWELLOW] = 2,
    [SPECIES_SHROOMISH] = 1,
    [SPECIES_BRELOOM] = 1,
    [SPECIES_SPINDA] = 1,
    [SPECIES_WINGULL] = 0,
    [SPECIES_PELIPPER] = 0,
    [SPECIES_SURSKIT] = 2,
    [SPECIES_MASQUERAIN] = 0,
    [SPECIES_WAILMER] = 2,
    [SPECIES_WAILORD] = 0,
    [SPECIES_SKITTY] = 0,
    [SPECIES_DELCATTY] = 2,
    [SPECIES_KECLEON] = 1,
    [SPECIES_BALTOY] = 1,
    [SPECIES_CLAYDOL] = 0,
    [SPECIES_NOSEPASS] = 0,
    [SPECIES_TORKOAL] = 1,
    [SPECIES_SABLEYE] = 2,
    [SPECIES_BARBOACH] = 0,
    [SPECIES_WHISCASH] = 0,
    [SPECIES_LUVDISC] = 0,
    [SPECIES_CORPHISH] = 0,
    [SPECIES_CRAWDAUNT] = 0,
    [SPECIES_FEEBAS] = 2,
    [SPECIES_MILOTIC] = 0,
    [SPECIES_CARVANHA] = 0,
    [SPECIES_SHARPEDO] = 0,
    [SPECIES_TRAPINCH] = 1,
    [SPECIES_VIBRAVA] = 1,
    [SPECIES_FLYGON] = 1,
    [SPECIES_MAKUHITA] = 2,
    [SPECIES_HARIYAMA] = 1,
    [SPECIES_ELECTRIKE] = 1,
    [SPECIES_MANECTRIC] = 0,
    [SPECIES_NUMEL] = 1,
    [SPECIES_CAMERUPT] = 0,
    [SPECIES_SPHEAL] = 2,
    [SPECIES_SEALEO] = 2,
    [SPECIES_WALREIN] = 0,
    [SPECIES_CACNEA] = 1,
    [SPECIES_CACTURNE] = 1,
    [SPECIES_SNORUNT] = 2,
    [SPECIES_GLALIE] = 0,
    [SPECIES_LUNATONE] = 1,
    [SPECIES_SOLROCK] = 0,
    [SPECIES_AZURILL] = 2,
    [SPECIES_SPOINK] = 0,
    [SPECIES_GRUMPIG] = 2,
    [SPECIES_PLUSLE] = 0,
    [SPECIES_MINUN] = 0,
    [SPECIES_MAWILE] = 2,
    [SPECIES_MEDITITE] = 0,
    [SPECIES_MEDICHAM] = 0,
    [SPECIES_SWABLU] = 0,
    [SPECIES_ALTARIA] = 0,
    [SPECIES_WYNAUT] = 0,
    [SPECIES_DUSKULL] = 0,
    [SPECIES_DUSCLOPS] = 0,
    [SPECIES_ROSELIA] = 0,
    [SPECIES_SLAKOTH] = 2,
    [SPECIES_VIGOROTH] = 2,
    [SPECIES_SLAKING] = 1,
    [SPECIES_GULPIN] = 1,
    [SPECIES_SWALOT] = 2,
    [SPECIES_TROPIUS] = 1,
    [SPECIES_WHISMUR] = 0,
    [SPECIES_LOUDRED] = 2,
    [SPECIES_EXPLOUD] = 2,
    [SPECIES_CLAMPERL] = 0,
    [SPECIES_HUNTAIL] = 0,
    [SPECIES_GOREBYSS] = 0,
    [SPECIES_ABSOL] = 0,
    [SPECIES_SHUPPET] = 0,
    [SPECIES_BANETTE] = 0,
    [SPECIES_SEVIPER] = 2,
    [SPECIES_ZANGOOSE] = 0,
    [SPECIES_RELICANTH] = 1,
    [SPECIES_ARON] = 2,
    [SPECIES_LAIRON] = 2,
    [SPECIES_AGGRON] = 2,
    [SPECIES_CASTFORM] = 0,
    [SPECIES_VOLBEAT] = 0,
    [SPECIES_ILLUMISE] = 2,
    [SPECIES_LILEEP] = 2,
    [SPECIES_CRADILY] = 0,
    [SPECIES_ANORITH] = 0,
    [SPECIES_ARMALDO] = 0,
    [SPECIES_RALTS] = 1,
    [SPECIES_KIRLIA] = 1,
    [SPECIES_GARDEVOIR] = 1,
    [SPECIES_BAGON] = 2,
    [SPECIES_SHELGON] = 2,
    [SPECIES_SALAMENCE] = 0,
    [SPECIES_BELDUM] = 0,
    [SPECIES_METANG] = 0,
    [SPECIES_METAGROSS] = 0,
    [SPECIES_REGIROCK] = 2,
    [SPECIES_REGICE] = 2,
    [SPECIES_REGISTEEL] = 2,
    [SPECIES_KYOGRE] = 2,
    [SPECIES_GROUDON] = 0,
    [SPECIES_RAYQUAZA] = 1,
    [SPECIES_LATIAS] = 0,
    [SPECIES_LATIOS] = 2,
    [SPECIES_JIRACHI] = 0,
    [SPECIES_DEOXYS] = 0,
    [SPECIES_CHIMECHO] = 0,
    [SPECIES_EGG] = 1,
    [SPECIES_UNOWN_B] = 0,
    [SPECIES_UNOWN_C] = 0,
    [SPECIES_UNOWN_D] = 0,
    [SPECIES_UNOWN_E] = 0,
    [SPECIES_UNOWN_F] = 0,
    [SPECIES_UNOWN_G] = 0,
    [SPECIES_UNOWN_H] = 0,
    [SPECIES_UNOWN_I] = 0,
    [SPECIES_UNOWN_J] = 0,
    [SPECIES_UNOWN_K] = 0,
    [SPECIES_UNOWN_L] = 0,
    [SPECIES_UNOWN_M] = 0,
    [SPECIES_UNOWN_N] = 0,
    [SPECIES_UNOWN_O] = 0,
    [SPECIES_UNOWN_P] = 0,
    [SPECIES_UNOWN_Q] = 0,
    [SPECIES_UNOWN_R] = 0,
    [SPECIES_UNOWN_S] = 0,
    [SPECIES_UNOWN_T] = 0,
    [SPECIES_UNOWN_U] = 0,
    [SPECIES_UNOWN_V] = 0,
    [SPECIES_UNOWN_W] = 0,
    [SPECIES_UNOWN_X] = 0,
    [SPECIES_UNOWN_Y] = 0,
    [SPECIES_UNOWN_Z] = 0,
    [SPECIES_UNOWN_EMARK] = 0,
    [SPECIES_UNOWN_QMARK] = 0,
};

const struct SpritePalette gMonIconPaletteTable[] =
{
    { gMonIconPalettes[0], POKE_ICON_BASE_PAL_TAG + 0 },
    { gMonIconPalettes[1], POKE_ICON_BASE_PAL_TAG + 1 },
    { gMonIconPalettes[2], POKE_ICON_BASE_PAL_TAG + 2 },

// There are only 3 actual palettes. The following are unused
// and don't point to valid data.
    { gMonIconPalettes[3], POKE_ICON_BASE_PAL_TAG + 3 },
    { gMonIconPalettes[4], POKE_ICON_BASE_PAL_TAG + 4 },
    { gMonIconPalettes[5], POKE_ICON_BASE_PAL_TAG + 5 },
};

static const struct OamData sMonIconOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
};

// fastest to slowest

static const union AnimCmd sAnim_0[] =
{
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_1[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_2[] =
{
    ANIMCMD_FRAME(0, 14),
    ANIMCMD_FRAME(1, 14),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_3[] =
{
    ANIMCMD_FRAME(0, 22),
    ANIMCMD_FRAME(1, 22),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_4[] =
{
    ANIMCMD_FRAME(0, 29),
    ANIMCMD_FRAME(0, 29), // frame 0 is repeated
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sMonIconAnims[] =
{
    sAnim_0,
    sAnim_1,
    sAnim_2,
    sAnim_3,
    sAnim_4,
};

static const union AffineAnimCmd sAffineAnim_0[] =
{
    AFFINEANIMCMD_FRAME(0, 0, 0, 10),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sAffineAnim_1[] =
{
    AFFINEANIMCMD_FRAME(-2, -2, 0, 122),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sMonIconAffineAnims[] =
{
    sAffineAnim_0,
    sAffineAnim_1,
};

static const u16 sSpriteImageSizes[3][4] =
{
    [ST_OAM_SQUARE] =
    {
        [SPRITE_SIZE(8x8)]   =  8 * 8  / 2,
        [SPRITE_SIZE(16x16)] = 16 * 16 / 2,
        [SPRITE_SIZE(32x32)] = 32 * 32 / 2,
        [SPRITE_SIZE(64x64)] = 64 * 64 / 2,
    },
    [ST_OAM_H_RECTANGLE] =
    {
        [SPRITE_SIZE(16x8)]  = 16 * 8  / 2,
        [SPRITE_SIZE(32x8)]  = 32 * 8  / 2,
        [SPRITE_SIZE(32x16)] = 32 * 16 / 2,
        [SPRITE_SIZE(64x32)] = 64 * 32 / 2,
    },
    [ST_OAM_V_RECTANGLE] =
    {
        [SPRITE_SIZE(8x16)]  =  8 * 16 / 2,
        [SPRITE_SIZE(8x32)]  =  8 * 32 / 2,
        [SPRITE_SIZE(16x32)] = 16 * 32 / 2,
        [SPRITE_SIZE(32x64)] = 32 * 64 / 2,
    },
};

u8 CreateMonIcon(u16 species, void (*callback)(struct Sprite *), s16 x, s16 y, u8 subpriority, u32 personality, bool32 handleDeoxys)
{
    struct MonIconSpriteTemplate iconTemplate =
    {
        .oam = &sMonIconOamData,
        .image = GetMonIconPtr(species, personality, handleDeoxys),
        .anims = sMonIconAnims,
        .affineAnims = sMonIconAffineAnims,
        .callback = callback,
        .paletteTag = POKE_ICON_BASE_PAL_TAG + gMonIconPaletteIndices[species],
    };

    if (species > NUM_SPECIES)
        iconTemplate.paletteTag = POKE_ICON_BASE_PAL_TAG;

    return CreateMonIconSprite(&iconTemplate, x, y, subpriority);
}

u8 CreateMonIconNoPersonality(u16 species, void (*callback)(struct Sprite *), s16 x, s16 y, u8 subpriority, bool32 handleDeoxys)
{
    struct MonIconSpriteTemplate iconTemplate =
    {
        .oam = &sMonIconOamData,
        .image = NULL,
        .anims = sMonIconAnims,
        .affineAnims = sMonIconAffineAnims,
        .callback = callback,
        .paletteTag = POKE_ICON_BASE_PAL_TAG + gMonIconPaletteIndices[species],
    };

    iconTemplate.image = GetMonIconTiles(species, handleDeoxys);
    return CreateMonIconSprite(&iconTemplate, x, y, subpriority);
}

u16 GetIconSpecies(u16 species, u32 personality)
{
    u16 result;

    if (species == SPECIES_UNOWN)
    {
        u16 letter = GetUnownLetterByPersonality(personality);
        if (letter == 0)
            letter = SPECIES_UNOWN;
        else
            letter += (SPECIES_UNOWN_B - 1);
        result = letter;
    }
    else
    {
        if (species > NUM_SPECIES)
            result = INVALID_ICON_SPECIES;
        else
            result = species;
    }

    return result;
}

u16 GetUnownLetterByPersonality(u32 personality)
{
    if (!personality)
        return 0;
    else
        return GET_UNOWN_LETTER(personality);
}

u16 GetIconSpeciesNoPersonality(u16 species)
{
    u16 value;

    if (MailSpeciesToSpecies(species, &value) == SPECIES_UNOWN)
    {
        if (value == 0)
            value += SPECIES_UNOWN;
        else
            value += (SPECIES_UNOWN_B - 1);
        return value;
    }
    else
    {
        if (species > NUM_SPECIES)
            species = INVALID_ICON_SPECIES;
        return GetIconSpecies(species, 0);
    }
}

const u8 *GetMonIconPtr(u16 species, u32 personality, bool32 handleDeoxys)
{
    return GetMonIconTiles(GetIconSpecies(species, personality), handleDeoxys);
}

void FreeAndDestroyMonIconSprite(struct Sprite *sprite)
{
    FreeAndDestroyMonIconSprite_(sprite);
}

void LoadMonIconPalettes(void)
{
    u8 i;
    for (i = 0; i < ARRAY_COUNT(gMonIconPaletteTable); i++)
        LoadSpritePalette(&gMonIconPaletteTable[i]);
}

// unused
void SafeLoadMonIconPalette(u16 species)
{
    u8 palIndex;
    if (species > NUM_SPECIES)
        species = INVALID_ICON_SPECIES;
    palIndex = gMonIconPaletteIndices[species];
    if (IndexOfSpritePaletteTag(gMonIconPaletteTable[palIndex].tag) == 0xFF)
        LoadSpritePalette(&gMonIconPaletteTable[palIndex]);
}

void LoadMonIconPalette(u16 species)
{
    u8 palIndex = gMonIconPaletteIndices[species];
    if (IndexOfSpritePaletteTag(gMonIconPaletteTable[palIndex].tag) == 0xFF)
        LoadSpritePalette(&gMonIconPaletteTable[palIndex]);
}

void FreeMonIconPalettes(void)
{
    u8 i;
    for (i = 0; i < ARRAY_COUNT(gMonIconPaletteTable); i++)
        FreeSpritePaletteByTag(gMonIconPaletteTable[i].tag);
}

// unused
void SafeFreeMonIconPalette(u16 species)
{
    u8 palIndex;
    if (species > NUM_SPECIES)
        species = INVALID_ICON_SPECIES;
    palIndex = gMonIconPaletteIndices[species];
    FreeSpritePaletteByTag(gMonIconPaletteTable[palIndex].tag);
}

void FreeMonIconPalette(u16 species)
{
    u8 palIndex;
    palIndex = gMonIconPaletteIndices[species];
    FreeSpritePaletteByTag(gMonIconPaletteTable[palIndex].tag);
}

void SpriteCB_MonIcon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
}

const u8 *GetMonIconTiles(u16 species, bool32 handleDeoxys)
{
    const u8 *iconSprite = gMonIconTable[species];
    if (species == SPECIES_DEOXYS && handleDeoxys == TRUE)
    {
        iconSprite = (const u8 *)(0x400 + iconSprite); // use the specific Deoxys form icon (Speed in this case)
    }
    return iconSprite;
}

void TryLoadAllMonIconPalettesAtOffset(u16 offset)
{
    s32 i;
    if (offset <= BG_PLTT_ID(16 - ARRAY_COUNT(gMonIconPaletteTable)))
    {
        for (i = 0; i < (int)ARRAY_COUNT(gMonIconPaletteTable); i++)
        {
            LoadPalette(gMonIconPaletteTable[i].data, offset, PLTT_SIZE_4BPP);
            offset += 16;
        }
    }
}

u8 GetValidMonIconPalIndex(u16 species)
{
    if (species > NUM_SPECIES)
        species = INVALID_ICON_SPECIES;
    return gMonIconPaletteIndices[species];
}

u8 GetMonIconPaletteIndexFromSpecies(u16 species)
{
    return gMonIconPaletteIndices[species];
}

const u16 *GetValidMonIconPalettePtr(u16 species)
{
    if (species > NUM_SPECIES)
        species = INVALID_ICON_SPECIES;
    return gMonIconPaletteTable[gMonIconPaletteIndices[species]].data;
}

u8 UpdateMonIconFrame(struct Sprite *sprite)
{
    u8 result = 0;

    if (sprite->animDelayCounter == 0)
    {
        s16 frame = sprite->anims[sprite->animNum][sprite->animCmdIndex].frame.imageValue;

        switch (frame)
        {
        case -1:
            break;
        case -2:
            sprite->animCmdIndex = 0;
            break;
        default:
        {
            u16 size = sSpriteImageSizes[sprite->oam.shape][sprite->oam.size];
            u8 *dest = GetSpriteTileVram(sprite, 0, size / TILE_SIZE_4BPP);

            if (dest == NULL)
                return 0;

            // Icon frames are packed consecutively in the image data.
            RequestSpriteCopy((const u8 *)sprite->images + size * frame, dest, size);
            sprite->animDelayCounter = sprite->anims[sprite->animNum][sprite->animCmdIndex].frame.duration & 0xFF;
            sprite->animCmdIndex++;
            result = sprite->animCmdIndex;
            break;
        }
        }
    }
    else
    {
        sprite->animDelayCounter--;
    }
    return result;
}

static u8 CreateMonIconSprite(struct MonIconSpriteTemplate *iconTemplate, s16 x, s16 y, u8 subpriority)
{
    u8 spriteId;

    struct SpriteFrameImage image = { NULL, sSpriteImageSizes[iconTemplate->oam->shape][iconTemplate->oam->size] };

    struct SpriteTemplate spriteTemplate =
    {
        .tileTag = TAG_NONE,
        .paletteTag = iconTemplate->paletteTag,
        .oam = iconTemplate->oam,
        .anims = iconTemplate->anims,
        .images = &image,
        .affineAnims = iconTemplate->affineAnims,
        .callback = iconTemplate->callback,
    };

    spriteId = CreateSprite(&spriteTemplate, x, y, subpriority);
    if (spriteId >= MAX_SPRITES)
        return spriteId;

    gSprites[spriteId].animPaused = TRUE;
    gSprites[spriteId].animBeginning = FALSE;
    gSprites[spriteId].images = (const struct SpriteFrameImage *)iconTemplate->image;
    UpdateMonIconFrame(&gSprites[spriteId]);
    return spriteId;
}

static void FreeAndDestroyMonIconSprite_(struct Sprite *sprite)
{
    struct SpriteFrameImage image = { NULL, sSpriteImageSizes[sprite->oam.shape][sprite->oam.size] };
    sprite->images = &image;
    DestroySprite(sprite);
}

void SetPartyHPBarSprite(struct Sprite *sprite, u8 animNum)
{
    sprite->animNum = animNum;
    sprite->animDelayCounter = 0;
    sprite->animCmdIndex = 0;
}
