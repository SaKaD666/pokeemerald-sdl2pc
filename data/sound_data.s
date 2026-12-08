	.section .rodata

	.include "asm/macros/bit_width.inc"
	.include "asm/macros/m4a.inc"
	.include "asm/macros/music_voice.inc"

#ifndef REQUIRE_BPEE_ROM
	.include "sound/voice_groups.inc"
	.include "sound/keysplit_tables.inc"
	.include "sound/programmable_wave_data.inc"
#endif
	.include "sound/music_player_table.inc"
#ifndef REQUIRE_BPEE_ROM
	.include "sound/song_table.inc"
	.include "sound/direct_sound_data.inc"
#endif

	.align 2
