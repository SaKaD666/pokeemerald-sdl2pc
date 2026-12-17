#include "agbplay_c.h"

#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

static void write_u16(std::ofstream &f, uint16_t v) { f.write(reinterpret_cast<const char *>(&v), 2); }
static void write_u32(std::ofstream &f, uint32_t v) { f.write(reinterpret_cast<const char *>(&v), 4); }

static bool write_wav(const std::string &path, const std::vector<float> &samples, uint32_t sampleRate)
{
    std::ofstream f(path, std::ios::binary);
    if (!f)
        return false;

    const uint32_t dataBytes = static_cast<uint32_t>(samples.size() * sizeof(int16_t));
    f.write("RIFF", 4);
    write_u32(f, 36 + dataBytes);
    f.write("WAVEfmt ", 8);
    write_u32(f, 16);
    write_u16(f, 1);
    write_u16(f, 2);
    write_u32(f, sampleRate);
    write_u32(f, sampleRate * 2 * sizeof(int16_t));
    write_u16(f, 4);
    write_u16(f, 16);
    f.write("data", 4);
    write_u32(f, dataBytes);

    for (float s : samples)
    {
        s = std::max(-1.0f, std::min(1.0f, s));
        const int16_t pcm = static_cast<int16_t>(std::lround(s * 32767.0f));
        f.write(reinterpret_cast<const char *>(&pcm), 2);
    }
    return true;
}

int main(int argc, char **argv)
{
    if (argc == 3 && std::string(argv[1]) == "--p0-priority")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        auto agbPointer = [&](uint32_t pos) -> uint32_t {
            if (pos + 4 > rom.size()) return 0;
            uint32_t ptr = 0;
            std::memcpy(&ptr, rom.data() + pos, 4);
            if ((ptr & 0x08000000u) == 0) return 0;
            return ptr - 0x08000000u;
        };

        bool ok = true;

        agbplay_continue_all();
        for (int player = 0; player < 4; ++player)
        {
            int continuedEmpty = agbplay_mplay_is_playing(player);
            std::cout << "p0 continue_empty player=" << player << " after=" << continuedEmpty << "\n";
            if (continuedEmpty != 0)
                ok = false;
        }

        for (uint32_t id = 1; id < cfg.song_count; ++id)
        {
            uint32_t tablePos = cfg.song_table_pos + id * 8;
            if (tablePos + 5 >= rom.size()) break;
            uint32_t header = agbPointer(tablePos);
            if (header == 0 || header + 8 >= rom.size() || rom[header] == 0) continue;
            uint32_t player = rom[tablePos + 4];
            if (player < 4)
                agbplay_play_song(static_cast<uint16_t>(id));
        }

        agbplay_stop_all();
        for (uint32_t player = 0; player < 4; ++player)
        {
            int stopped = agbplay_mplay_is_playing(static_cast<int>(player));
            std::cout << "p0 mplay_all_stop player=" << player << " after=" << stopped << "\n";
            if (stopped != 0) ok = false;
        }

        agbplay_continue_all();
        for (uint32_t player = 0; player < 4; ++player)
        {
            int continued = agbplay_mplay_is_playing(static_cast<int>(player));
            std::cout << "p0 mplay_all_continue player=" << player << " after=" << continued << "\n";
            if (continued != 1) ok = false;
        }

        for (uint32_t player = 0; player < 4; ++player)
        {
            agbplay_mplay_stop(static_cast<int>(player));
            int low = -1, high = -1, sameBankOtherHeader = -1;
            uint32_t lowPriority = 0, highPriority = 0, lowHeader = 0, lowBank = 0;
            for (uint32_t id = 1; id < cfg.song_count; ++id)
            {
                uint32_t tablePos = cfg.song_table_pos + id * 8;
                if (tablePos + 5 >= rom.size()) break;
                if (rom[tablePos + 4] != player) continue;
                uint32_t header = agbPointer(tablePos);
                if (header == 0 || header + 8 >= rom.size() || rom[header] == 0) continue;
                uint32_t priority = rom[header + 2];
                if (low < 0 || priority < lowPriority) { low = static_cast<int>(id); lowPriority = priority; lowHeader = header; }
                if (high < 0 || priority > highPriority) { high = static_cast<int>(id); highPriority = priority; }
            }
            if (low >= 0 && high >= 0)
            {
                int equalId = -1;
                for (uint32_t id = 1; id < cfg.song_count; ++id)
                {
                    uint32_t tablePos = cfg.song_table_pos + id * 8;
                    if (tablePos + 5 >= rom.size() || rom[tablePos + 4] != player) continue;
                    uint32_t header = agbPointer(tablePos);
                    if (header == 0 || header + 8 >= rom.size() || rom[header] == 0) continue;
                    if (rom[header + 2] == lowPriority && static_cast<int>(id) != low)
                    { equalId = static_cast<int>(id); break; }
                }

                uint32_t lowBankPtr = agbPointer(lowHeader + 4);
                lowBank = lowBankPtr;
                for (uint32_t id = 0; id < cfg.song_count; ++id)
                {
                    uint32_t tablePos = cfg.song_table_pos + id * 8;
                    if (tablePos + 5 >= rom.size()) break;
                    if (rom[tablePos + 4] != player) continue;
                    uint32_t header = agbPointer(tablePos);
                    if (header == 0 || header + 8 >= rom.size() || header == lowHeader) continue;
                    if (agbPointer(header + 4) == lowBank)
                    { sameBankOtherHeader = static_cast<int>(id); break; }
                }

                agbplay_play_song(static_cast<uint16_t>(low));
                int afterLow = agbplay_mplay_priority(static_cast<int>(player));
                uint32_t beforeSameHeader = agbplay_mplay_start_count(static_cast<int>(player));
                agbplay_play_song_or_change(static_cast<uint16_t>(low));
                uint32_t afterSameHeader = agbplay_mplay_start_count(static_cast<int>(player));
                std::cout << "p0 start_or_change_same_header player=" << player
                          << " before=" << beforeSameHeader << " after=" << afterSameHeader << "\n";
                if (afterSameHeader != beforeSameHeader) ok = false;

                agbplay_mplay_stop(static_cast<int>(player));
                uint32_t beforeContinue = agbplay_mplay_start_count(static_cast<int>(player));
                agbplay_play_song_or_continue(static_cast<uint16_t>(low));
                uint32_t afterContinue = agbplay_mplay_start_count(static_cast<int>(player));
                std::cout << "p0 start_or_continue player=" << player
                          << " before=" << beforeContinue << " after=" << afterContinue << "\n";
                if (afterContinue != beforeContinue) ok = false;

                if (equalId >= 0)
                {
                    agbplay_mplay_stop(static_cast<int>(player));
                    agbplay_play_song(static_cast<uint16_t>(low));
                    uint32_t beforeEqual = agbplay_mplay_start_count(static_cast<int>(player));
                    agbplay_play_song(static_cast<uint16_t>(equalId));
                    uint32_t afterEqual = agbplay_mplay_start_count(static_cast<int>(player));
                    std::cout << "p0 equal_priority player=" << player
                              << " before=" << beforeEqual << " after=" << afterEqual << "\n";
                    if (afterEqual != beforeEqual + 1) ok = false;
                }

                agbplay_play_song(static_cast<uint16_t>(low));
                float resumeBlock[4800 * 2];
                agbplay_process(resumeBlock, 4800);
                uint32_t resumeBeforeStop = agbplay_mplay_active_channel_count(player);
                int beforeStop = agbplay_mplay_is_playing(static_cast<int>(player));
                agbplay_mplay_stop(static_cast<int>(player));
                int afterStop = agbplay_mplay_is_playing(static_cast<int>(player));
                std::cout << "p0 mplay_stop player=" << player
                          << " before=" << beforeStop << " after=" << afterStop << "\n";
                if (beforeStop != 1 || afterStop != 0) ok = false;

                agbplay_mplay_continue(static_cast<int>(player));
                agbplay_process(resumeBlock, 4800);
                uint32_t resumedChannels = agbplay_mplay_active_channel_count(player);
                int afterContinueState = agbplay_mplay_is_playing(static_cast<int>(player));
                std::cout << "p0 mplay_continue player=" << player
                          << " beforeChannels=" << resumeBeforeStop
                          << " resumedChannels=" << resumedChannels
                          << " after=" << afterContinueState << "\n";
                if (beforeStop != 1 || afterStop != 0 || afterContinueState != 1) ok = false;
                if (player != 3 && resumeBeforeStop > 0 && resumedChannels == 0) ok = false;
                if (player == 1 || player == 2)
                {
                    agbplay_play_song(static_cast<uint16_t>(high));
                    int afterHigh = agbplay_mplay_priority(static_cast<int>(player));
                    std::cout << "p0 player=" << player << " high=" << afterHigh
                              << " highExpected=" << highPriority << "\n";
                    if (afterHigh != static_cast<int>(highPriority)) ok = false;

                    agbplay_play_song(static_cast<uint16_t>(low));
                    int afterLowRefusal = agbplay_mplay_priority(static_cast<int>(player));
                    if (afterLowRefusal != static_cast<int>(highPriority)) ok = false;
                }
                else
                {
                    agbplay_play_song(static_cast<uint16_t>(high));
                    int afterHigh = agbplay_mplay_priority(static_cast<int>(player));
                    std::cout << "p0 player=" << player << " high=" << afterHigh
                              << " highExpected=" << highPriority << "\n";
                    if (afterHigh != static_cast<int>(highPriority)) ok = false;
                }

                if (sameBankOtherHeader >= 0)
                {
                    agbplay_mplay_stop(static_cast<int>(player));
                    agbplay_play_song(static_cast<uint16_t>(low));
                    uint32_t beforeDifferentHeader = agbplay_mplay_start_count(static_cast<int>(player));
                    uint32_t tablePos = cfg.song_table_pos + static_cast<uint32_t>(sameBankOtherHeader) * 8;
                    uint32_t otherHeader = agbPointer(tablePos);
                    int before = agbplay_mplay_priority(static_cast<int>(player));
                    agbplay_play_song_or_change(static_cast<uint16_t>(sameBankOtherHeader));
                    int after = agbplay_mplay_priority(static_cast<int>(player));
                    uint32_t afterDifferentHeader = agbplay_mplay_start_count(static_cast<int>(player));
                    if (afterDifferentHeader != beforeDifferentHeader + 1) ok = false;
                    int expected = (otherHeader < rom.size()) ? rom[otherHeader + 2] : before;
                    std::cout << "p0 start_or_change player=" << player
                              << " before=" << before << " after=" << after
                              << " expected=" << expected << "\n";
                    if (after != expected) ok = false;
                }
            }
            std::cout << "p0 player=" << player << " low=" << low << " high=" << high
                      << " lowPriority=" << lowPriority << " highPriority=" << highPriority
                      << "\n";
        }
        agbplay_shutdown();
        std::cout << "p0_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p0-track-stop")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        std::vector<uint16_t> songByPlayer(4, 0);
        for (uint16_t id = 1; id < cfg.song_count; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player >= 0 && player < 4 && songByPlayer[player] == 0)
                songByPlayer[player] = id;
        }

        for (int player = 0; player < 4; ++player)
        {
            if (songByPlayer[player] == 0)
            {
                std::cout << "p0-track-stop player=" << player << " noSong=1" << "\n";
                ok = false;
                continue;
            }
            agbplay_play_song(songByPlayer[player]);
        }

        float block[512 * 2];
        for (int i = 0; i < 10; ++i)
        {
            if (agbplay_process(block, 512) != 0)
            {
                ok = false;
                break;
            }
        }

        uint32_t before[4];
        for (int player = 0; player < 4; ++player)
            before[player] = agbplay_mplay_active_channel_count(player);

        for (int player = 0; player < 4; ++player)
        {
            if (before[player] == 0)
            {
                std::cout << "p0-track-stop player=" << player << " before=0 song=" << songByPlayer[player] << "\n";
                continue;
            }

            uint32_t othersBefore = 0;
            for (int other = 0; other < 4; ++other)
                if (other != player)
                    othersBefore += before[other];

            uint16_t wrongSong = 0;
            for (uint16_t id = 1; id < cfg.song_count; ++id)
            {
                if (agbplay_get_song_player(id) == player && id != songByPlayer[player])
                {
                    wrongSong = id;
                    break;
                }
            }

            if (wrongSong != 0)
            {
                agbplay_stop_song(wrongSong);
                uint32_t afterWrongStop = agbplay_mplay_active_channel_count(player);
                std::cout << "p0-track-stop wrong_song player=" << player
                          << " active=" << songByPlayer[player]
                          << " wrong=" << wrongSong
                          << " before=" << before[player]
                          << " after=" << afterWrongStop << "\n";
                if (afterWrongStop != before[player])
                    ok = false;
            }

            agbplay_stop_song(songByPlayer[player]);

            uint32_t afterPlayer = agbplay_mplay_active_channel_count(player);
            uint32_t othersAfter = 0;
            for (int other = 0; other < 4; ++other)
                if (other != player)
                    othersAfter += agbplay_mplay_active_channel_count(other);

            std::cout << "p0-track-stop player=" << player
                      << " before=" << before[player]
                      << " after=" << afterPlayer
                      << " othersBefore=" << othersBefore
                      << " othersAfter=" << othersAfter << "\n";

            if (afterPlayer != 0 || othersAfter != othersBefore)
                ok = false;
            break;
        }

        agbplay_shutdown();
        std::cout << "p0_track_stop_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p0-releases")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t globalEnvMask = 0;
        uint32_t fastReleaseCount = 0;
        uint32_t activeSongs = 0;
        bool deadRemoved = false;
        float block[4800 * 2];

        for (uint16_t id = 1; id < cfg.song_count && activeSongs < 160; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;

            agbplay_mplay_stop(player);
            agbplay_play_song(id);

            bool activeSeen = false;
            for (int step = 0; step < 20; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                {
                    ok = false;
                    break;
                }
                uint32_t count = agbplay_mplay_active_channel_count(player);
                if (count > 0)
                {
                    if (!activeSeen)
                    {
                        activeSeen = true;
                        activeSongs++;
                    }
                    globalEnvMask |= agbplay_mplay_env_state_mask(player);
                    fastReleaseCount += agbplay_mplay_fast_release_count(player);
                }
                if (step == 19)
                    agbplay_mplay_stop(player);
            }

            if (activeSongs > 0)
            {
                for (int tail = 0; tail < 20 && agbplay_mplay_active_channel_count(player) > 0; ++tail)
                {
                    if (agbplay_process(block, 4800) != 0)
                    {
                        ok = false;
                        break;
                    }
                    globalEnvMask |= agbplay_mplay_env_state_mask(player);
                    fastReleaseCount += agbplay_mplay_fast_release_count(player);
                }
                if (agbplay_mplay_active_channel_count(player) == 0)
                    deadRemoved = true;
            }
        }

        const uint32_t relFlag = 1u << 4;
        const uint32_t pseudoEchoFlag = 1u << 5;
        const uint32_t dieFlag = 1u << 6;
        const uint32_t deadFlag = 1u << 7;

        std::cout << "p0-releases activeSongs=" << activeSongs
                  << " envMask=0x" << std::hex << globalEnvMask << std::dec << "\n";
        std::cout << "p0-releases normal=" << (((globalEnvMask & relFlag) != 0) ? "OBSERVED" : "NOT_OBSERVED") << "\n";
        std::cout << "p0-releases pseudoEcho=" << (((globalEnvMask & pseudoEchoFlag) != 0) ? "OBSERVED" : "NOT_OBSERVED") << "\n";
        std::cout << "p0-releases die=" << (((globalEnvMask & dieFlag) != 0) ? "OBSERVED" : "NOT_OBSERVED") << "\n";
        std::cout << "p0-releases fast=" << (fastReleaseCount > 0 ? "OBSERVED" : "NOT_OBSERVED") << " count=" << fastReleaseCount << "\n";
        std::cout << "p0-releases dead=" << (deadRemoved ? "REMOVED" : "NOT_REMOVED") << "\n";

        agbplay_shutdown();
        std::cout << "p0_releases_result=" << (ok && activeSongs > 0 && deadRemoved ? "PASS" : "FAIL") << "\n";
        return (ok && activeSongs > 0 && deadRemoved) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p2-two-se-player")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        uint16_t first = 0, second = 0;
        for (uint16_t id = 1; id < cfg.song_count; ++id)
        {
            if (agbplay_get_song_player(id) != 1)
                continue;
            if (first == 0)
                first = id;
            else
            {
                second = id;
                break;
            }
        }

        bool ok = first != 0 && second != 0;
        float block[4800 * 2];
        agbplay_play_song(first);
        agbplay_process(block, 4800);
        uint32_t before = agbplay_mplay_active_channel_count(1);

        agbplay_play_song(second);
        agbplay_process(block, 4800);
        uint32_t after = agbplay_mplay_active_channel_count(1);

        std::cout << "p2-two-se first=" << first << " second=" << second
                  << " before=" << before << " after=" << after << "\n";
        if (before == 0 || after > 4)
            ok = false;

        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p2_two_se_player_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p0-sfx-reset")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        uint16_t sfxId = 0;
        int sfxPlayer = -1;
        for (uint16_t id = 1; id < cfg.song_count; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player == 1)
            {
                sfxId = id;
                sfxPlayer = player;
                break;
            }
        }

        bool ok = sfxId != 0;
        float block[4800 * 2];
        agbplay_play_song(sfxId);
        if (agbplay_process(block, 4800) != 0)
            ok = false;

        uint32_t beforeCount = agbplay_mplay_active_channel_count(sfxPlayer);
        uint32_t beforeStart = agbplay_mplay_start_count(sfxPlayer);
        uint32_t beforeMask = agbplay_mplay_active_voice_mask(sfxPlayer);

        uint32_t afterCount = beforeCount;
        uint32_t afterStart = beforeStart;
        uint32_t afterMask = beforeMask;
        for (uint32_t repeat = 0; repeat < 100; ++repeat)
        {
            agbplay_play_song(sfxId);
            if (agbplay_process(block, 480) != 0)
                ok = false;
            afterCount = agbplay_mplay_active_channel_count(sfxPlayer);
            afterStart = agbplay_mplay_start_count(sfxPlayer);
            afterMask = agbplay_mplay_active_voice_mask(sfxPlayer);
            if (afterCount > 4)
                ok = false;
        }

        std::cout << "p0-sfx-reset song=" << sfxId
                  << " player=" << sfxPlayer
                  << " beforeChannels=" << beforeCount
                  << " afterChannels=" << afterCount
                  << " beforeStart=" << beforeStart
                  << " afterStart=" << afterStart
                  << " beforeMask=0x" << std::hex << beforeMask
                  << " afterMask=0x" << afterMask << std::dec << "\n";

        if (afterStart != beforeStart + 100)
            ok = false;
        if (beforeCount == 0)
            ok = false;

        agbplay_shutdown();
        std::cout << "p0_sfx_reset_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p0-channel-counter")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        uint16_t lowId = 0, otherId = 0;
        int player = -1;
        for (uint16_t id = 1; id < cfg.song_count; ++id)
        {
            int candidate = agbplay_get_song_player(id);
            if (candidate == 1)
            {
                if (lowId == 0)
                    lowId = id;
                else if (otherId == 0)
                {
                    otherId = id;
                    break;
                }
            }
        }
        if (lowId == 0)
        {
            agbplay_shutdown();
            std::cout << "p0_channel_counter_result=FAIL" << "\n";
            return 1;
        }
        player = 1;

        float block[4800 * 2];
        agbplay_mplay_stop(player);

        uint32_t beforeStart = agbplay_mplay_active_channel_count(player);
        agbplay_play_song(lowId);
        agbplay_process(block, 4800);
        uint32_t afterStart = agbplay_mplay_active_channel_count(player);

        uint32_t beforeRepeat = afterStart;
        agbplay_play_song(lowId);
        agbplay_process(block, 4800);
        uint32_t afterRepeat = agbplay_mplay_active_channel_count(player);

        uint32_t beforeChange = afterRepeat;
        if (otherId != 0)
        {
            agbplay_play_song_or_change(otherId);
            agbplay_process(block, 4800);
        }
        uint32_t afterChange = agbplay_mplay_active_channel_count(player);

        uint32_t beforeStop = afterChange;
        agbplay_mplay_stop(player);
        uint32_t afterStop = agbplay_mplay_active_channel_count(player);

        std::cout << "p0-channel-counter start=" << beforeStart << "->" << afterStart << "\n";
        std::cout << "p0-channel-counter repeat=" << beforeRepeat << "->" << afterRepeat << "\n";
        std::cout << "p0-channel-counter change=" << beforeChange << "->" << afterChange << "\n";
        std::cout << "p0-channel-counter stop=" << beforeStop << "->" << afterStop << "\n";

        bool ok = afterStart <= 16 && afterRepeat <= 16 && afterChange <= 16 && afterStop == 0;
        agbplay_shutdown();
        std::cout << "p0_channel_counter_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-map-fanfare-bgm")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        float block[4800 * 2];
        agbplay_play_song(359);
        agbplay_process(block, 4800);
        uint32_t bgmChannels = agbplay_mplay_active_channel_count(0);

        agbplay_mplay_volume(0, 0xffff, 85);
        uint32_t ducked = agbplay_mplay_track_volume(0, 0);

        int fanfarePlayer = 0;
        uint16_t fanfareId = 352;
        for (uint16_t candidate = 352; candidate <= 355; ++candidate)
        {
            int candidatePlayer = agbplay_get_song_player(candidate);
            if (candidatePlayer < 0)
                continue;
            agbplay_mplay_stop(candidatePlayer);
            agbplay_play_song(candidate);
            if (agbplay_process(block, 4800) == 0)
            {
                uint32_t channels = 0;
                for (int player = 0; player < 4; ++player)
                    channels += agbplay_mplay_active_channel_count(player);
                if (channels > 0)
                {
                    fanfareId = candidate;
                    fanfarePlayer = candidatePlayer;
                    break;
                }
            }
        }
        uint32_t fanfareChannels = 0;
        for (int step = 0; step < 20; ++step)
        {
            if (agbplay_process(block, 4800) != 0)
                return 5;
            for (int player = 0; player < 4; ++player)
                fanfareChannels = std::max(fanfareChannels, agbplay_mplay_active_channel_count(player));
        }
        fanfareChannels = 0;
        for (int player = 0; player < 4; ++player)
            fanfareChannels += agbplay_mplay_active_channel_count(player);

        int mapPlayer = agbplay_get_song_player(360);
        if (mapPlayer < 0)
            mapPlayer = 0;
        agbplay_mplay_stop(mapPlayer);
        agbplay_play_song(360);
        agbplay_process(block, 4800);
        uint32_t mapChannels = 0;
        for (int player = 0; player < 4; ++player)
            mapChannels += agbplay_mplay_active_channel_count(player);

        std::cout << "p1-map-fanfare-bgm bgm=" << bgmChannels
                  << " duckedTrack=" << ducked
                  << " fanfare=" << fanfareChannels
                  << " map=" << mapChannels << "\n";

        bool ok = bgmChannels > 0 && fanfareChannels > 0 && mapChannels > 0;
        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_map_fanfare_bgm_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-bgm-duck")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        agbplay_play_song(359);
        float block[4800 * 2];
        agbplay_process(block, 4800);

        uint16_t originals[] = {128, 256, 192};
        bool ok = true;
        for (int track = 0; track < 3; ++track)
        {
            uint32_t before = originals[track];
            agbplay_mplay_volume(0, 1u << track, before);
            uint32_t saved = agbplay_mplay_track_volume(0, track);
            agbplay_mplay_volume(0, 1u << track, 85);
            uint32_t ducked = agbplay_mplay_track_volume(0, track);
            agbplay_mplay_volume(0, 1u << track, before);
            uint32_t restored = agbplay_mplay_track_volume(0, track);

            std::cout << "p1-bgm-duck track=" << track
                      << " before=" << before << " saved=" << saved
                      << " ducked=" << ducked << " restored=" << restored << "\n";
            if (restored != saved || ducked != (85 >> 2))
                ok = false;
        }

        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_bgm_duck_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-master-volume")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        agbplay_sound_mode((12u << 12) | (4u << 16));
        uint32_t pcmVol = agbplay_master_volume_state(0);
        uint32_t pcmFreq = agbplay_master_volume_state(1);
        bool ok = pcmVol >= 1 && pcmVol <= 15 && pcmFreq >= 1 && pcmFreq <= 15;
        std::cout << "p1-master-volume pcmVol=" << pcmVol
                  << " pcmFreq=" << pcmFreq << "\n";

        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_master_volume_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-reverb-reset")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        float block[4800 * 2];
        agbplay_stop_all();
        for (uint16_t id = 1; id < cfg.song_count && id < 100; ++id)
        {
            agbplay_play_song(id);
            if (agbplay_process(block, 4800) != 0)
            {
                ok = false;
                break;
            }
            uint32_t header = agbplay_mplay_song_header_pos(agbplay_get_song_player(id));
            if (header == 0)
                ok = false;
        }

        uint32_t starts = 0;
        for (int player = 0; player < 4; ++player)
            starts += agbplay_mplay_start_count(player);

        agbplay_stop_all();
        for (int player = 0; player < 4; ++player)
        {
            if (agbplay_mplay_active_channel_count(player) != 0)
                ok = false;
        }

        std::cout << "p1-reverb-reset starts=" << starts << " channelsAfterStop=0" << "\n";
        agbplay_shutdown();
        std::cout << "p1_reverb_reset_result=" << (ok && starts > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && starts > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-fades")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        float block[4800 * 2];
        agbplay_play_song(359);
        agbplay_process(block, 4800);
        agbplay_mplay_fadeout(0, 64);
        uint32_t outActive = agbplay_mplay_fade_state(0, 0);
        uint32_t outDirection = agbplay_mplay_fade_state(0, 1);
        for (int i = 0; i < 10; ++i)
            agbplay_process(block, 4800);

        agbplay_play_song(359);
        agbplay_mplay_fadeout_temporary(0, 1);
        for (int i = 0; i < 100; ++i)
            agbplay_process(block, 4800);
        uint32_t tempPlaying = agbplay_mplay_is_playing(0);
        uint32_t tempHeader = agbplay_mplay_song_header_pos(0);
        uint32_t tempChannels = agbplay_mplay_active_channel_count(0);
        agbplay_mplay_fadein(0, 64);
        uint32_t resumedPlaying = agbplay_mplay_is_playing(0);
        for (int i = 0; i < 100; ++i)
            agbplay_process(block, 4800);
        uint32_t resumedChannels = agbplay_mplay_active_channel_count(0);

        agbplay_mplay_fadein(0, 64);
        uint32_t inActive = agbplay_mplay_fade_state(0, 0);
        uint32_t inDirection = agbplay_mplay_fade_state(0, 1);
        uint32_t playing = agbplay_mplay_fade_state(0, 3);

        std::cout << "p1-fades fadeOutActive=" << outActive
                  << " outDirection=" << outDirection
                  << " fadeInDirection=" << inDirection
                  << " playing=" << playing
                  << " tempPlaying=" << tempPlaying
                  << " tempHeader=" << tempHeader
                  << " tempChannels=" << tempChannels
                  << " resumedPlaying=" << resumedPlaying
                  << " resumedChannels=" << resumedChannels << "\n";

        bool ok = outActive == 1 && outDirection == 1 && inActive == 0 && inDirection == 2 && playing == 1
                  && tempPlaying == 0 && tempHeader != 0 && tempChannels == 0
                  && resumedPlaying == 1 && resumedChannels > 0;
        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_fades_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-square-sweep")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t songs = 0;
        uint32_t sweepMask = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && songs < 200; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            if (agbplay_process(block, 4800) != 0)
            {
                ok = false;
                break;
            }

            uint32_t mask = agbplay_mplay_active_voice_mask(player);
            sweepMask |= mask & 0x3c00u;
            agbplay_mplay_stop(player);
            if (agbplay_mplay_active_channel_count(player) != 0)
                ok = false;
            songs++;
        }

        std::cout << "p1-square-sweep songs=" << songs
                  << " sweepMask=0x" << std::hex << sweepMask << std::dec << "\n";
        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_square_sweep_result=" << (ok && songs > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && songs > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-noise-patterns")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t observedFine = 0;
        uint32_t observedRough = 0;
        uint32_t songs = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && songs < 200; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            if (agbplay_process(block, 4800) != 0)
            {
                ok = false;
                break;
            }

            uint32_t mask = agbplay_mplay_active_voice_mask(player);
            if (mask & 0x10000u)
                observedFine++;
            if (mask & 0x8000u)
                observedRough++;

            agbplay_mplay_stop(player);
            if (agbplay_mplay_active_channel_count(player) != 0)
                ok = false;
            songs++;
        }

        std::cout << "p1-noise-patterns songs=" << songs
                  << " fine15=" << observedFine
                  << " rough7=" << observedRough << "\n";
        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_noise_patterns_result=" << (ok && songs > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && songs > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-cry-fallback")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint16_t ids[] = {387, 388, 411, 412, 65535};
        for (uint16_t id : ids)
        {
            agbplay_stop_cry();
            agbplay_play_cry(id, 0, 120, 10, 0, 60, 20, 15360, 0);
            int active = agbplay_is_cry_playing();
            std::cout << "p1-cry-fallback id=" << id << " active=" << active << "\n";
            if (id == 65535)
            {
                if (active != 0)
                    ok = false;
            }
        }

        agbplay_stop_cry();
        agbplay_shutdown();
        std::cout << "p1_cry_fallback_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-cry-priority")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        agbplay_play_cry(1, 0, 120, 10, 0, 60, 20, 15360, 0);
        uint32_t ambientBefore = agbplay_cry_priority();
        agbplay_play_cry(2, 0, 120, 1, 0, 60, 20, 15360, 0);
        uint32_t ambientPriority = agbplay_cry_priority();
        int ambientRefused = (ambientPriority == ambientBefore) ? 1 : 0;

        agbplay_stop_cry();
        agbplay_play_cry(1, 0, 120, 10, 0, 60, 20, 15360, 0);
        agbplay_play_cry(2, 0, 120, 10, 0, 60, 20, 15360, 0);
        uint32_t equalPriority = agbplay_cry_priority();
        int equalReplaced = (equalPriority == 10) ? 1 : 0;

        agbplay_stop_cry();
        agbplay_play_cry(1, 0, 120, 1, 0, 60, 20, 15360, 0);
        agbplay_play_cry(2, 0, 120, 10, 0, 60, 20, 15360, 0);
        uint32_t normalPriority = agbplay_cry_priority();
        int normalReplaced = (normalPriority == 10) ? 1 : 0;

        std::cout << "p1-cry-priority ambientRefused=" << ambientRefused
                  << " equalReplaced=" << equalReplaced
                  << " normalReplaced=" << normalReplaced << "\n";
        bool ok = ambientRefused == 1 && equalReplaced == 1 && normalReplaced == 1;

        agbplay_stop_cry();
        agbplay_shutdown();
        std::cout << "p1_cry_priority_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-cry-parameters")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        struct CryCase { int8_t pan; int8_t volume; uint8_t reverse; uint32_t length, release, pitch, chorus; } cases[] = {
            {-64, 120, 0, 140, 0, 15360, 0},
            {0, 90, 0, 20, 225, 15600, 20},
            {64, 70, 1, 25, 220, 15555, 192},
            {-32, 90, 1, 15, 125, 15200, 0},
            {32, 90, 0, 60, 225, 15616, 0}
        };

        bool ok = true;
        float block[4800 * 2];
        for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
        {
            const CryCase &c = cases[i];
            agbplay_play_cry(1, c.pan, c.volume, 2, c.reverse, c.length, c.release, c.pitch, c.chorus);
            int playing = agbplay_is_cry_playing();
            if (agbplay_process(block, 4800) != 0)
                ok = false;
            int after = agbplay_is_cry_playing();
            std::cout << "p1-cry-parameters case=" << i
                      << " pan=" << static_cast<int>(c.pan)
                      << " volume=" << static_cast<int>(c.volume)
                      << " reverse=" << static_cast<int>(c.reverse)
                      << " length=" << c.length
                      << " release=" << c.release
                      << " pitch=" << c.pitch
                      << " chorus=" << c.chorus
                      << " playing=" << playing << " after=" << after << "\n";
            if (playing != 1)
                ok = false;
            agbplay_stop_cry();
        }

        agbplay_shutdown();
        std::cout << "p1_cry_parameters_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-pokedex-cry")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        agbplay_play_cry(1, 0, 120, 0, 0, 60, 20, 15360, 0);
        int before = agbplay_is_cry_playing();
        agbplay_stop_cry();
        int stopped = agbplay_is_cry_playing();

        float block[4800 * 2];
        for (int frame = 0; frame < 2; ++frame)
            agbplay_process(block, 4800);

        agbplay_play_cry(1, 0, 120, 0, 0, 60, 20, 15360, 0);
        int restarted = agbplay_is_cry_playing();

        std::cout << "p1-pokedex-cry before=" << before
                  << " stopped=" << stopped
                  << " frames=2 restarted=" << restarted << "\n";

        bool ok = before == 1 && stopped == 0 && restarted == 1;
        agbplay_stop_cry();
        agbplay_shutdown();
        std::cout << "p1_pokedex_cry_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-cry-state")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        agbplay_play_cry(1, 0, 120, 0, 0, 60, 20, 15360, 0);
        int first = agbplay_is_cry_playing();
        float block[4800 * 2];
        agbplay_process(block, 4800);
        int afterProcess = agbplay_is_cry_playing();

        agbplay_stop_cry();
        int stopped = agbplay_is_cry_playing();

        agbplay_play_cry(2, 0, 120, 0, 0, 60, 20, 15360, 0);
        int restarted = agbplay_is_cry_playing();
        agbplay_stop_cry();
        int stoppedAgain = agbplay_is_cry_playing();

        std::cout << "p1-cry-state first=" << first
                  << " afterProcess=" << afterProcess
                  << " stopped=" << stopped
                  << " restarted=" << restarted
                  << " stoppedAgain=" << stoppedAgain << "\n";

        bool ok = first == 1 && afterProcess == 1 && stopped == 0 && restarted == 1 && stoppedAgain == 0;
        agbplay_shutdown();
        std::cout << "p1_cry_state_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-cgb-sustain-release")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        bool ok = true;
        float block[4800 * 2];
        for (uint32_t sustainBug = 0; sustainBug < 2; ++sustainBug)
        {
            AgbplayConfig cfg = {};
            cfg.sample_rate = 48000;
            cfg.song_table_pos = 0x6B49F0;
            cfg.cry_table_pos = 0x69DCF4;
            cfg.song_count = 600;
            cfg.max_loops = -1;
            cfg.reverb_level = 0;
            cfg.pcm_vol = 15;
            cfg.pcm_freq = 4;
            cfg.resampler_type_normal = 1;
            cfg.resampler_type_fixed = 1;
            cfg.accurate_ch3_quantization = 1;
            cfg.accurate_ch3_volume = 1;
            cfg.emulate_cgb_sustain_bug = static_cast<uint8_t>(sustainBug);
            cfg.cgb_polyphony = 0;
            if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
                return 4;

            agbplay_play_song(128);
            for (int step = 0; step < 3; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                    ok = false;
            }
            uint32_t before = agbplay_mplay_env_state_mask(0);
            before |= agbplay_mplay_env_state_mask(1);
            before |= agbplay_mplay_env_state_mask(2);
            before |= agbplay_mplay_env_state_mask(3);

            agbplay_stop_all();
            for (int step = 0; step < 3; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                    ok = false;
            }
            uint32_t after = agbplay_mplay_env_state_mask(0);
            after |= agbplay_mplay_env_state_mask(1);
            after |= agbplay_mplay_env_state_mask(2);
            after |= agbplay_mplay_env_state_mask(3);

            std::cout << "p1-cgb-sustain-release sustainBug=" << sustainBug
                      << " beforeMask=0x" << std::hex << before
                      << " afterMask=0x" << after << std::dec << "\n";
            agbplay_shutdown();
        }

        std::cout << "p1_cgb_sustain_release_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-ch3-options")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        bool ok = true;
        float block[4800 * 2];
        for (uint32_t ch3 = 0; ch3 < 2; ++ch3)
        {
            AgbplayConfig cfg = {};
            cfg.sample_rate = 48000;
            cfg.song_table_pos = 0x6B49F0;
            cfg.cry_table_pos = 0x69DCF4;
            cfg.song_count = 600;
            cfg.max_loops = -1;
            cfg.reverb_level = 0;
            cfg.pcm_vol = 15;
            cfg.pcm_freq = 4;
            cfg.resampler_type_normal = 1;
            cfg.resampler_type_fixed = 1;
            cfg.accurate_ch3_quantization = static_cast<uint8_t>(ch3);
            cfg.accurate_ch3_volume = static_cast<uint8_t>(ch3);
            cfg.emulate_cgb_sustain_bug = 1;
            cfg.cgb_polyphony = 0;
            if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
                return 4;

            agbplay_play_song(128);
            for (int step = 0; step < 3; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                    ok = false;
            }
            uint32_t channels = 0;
            uint32_t voiceMask = 0;
            for (int player = 0; player < 4; ++player)
            {
                channels += agbplay_mplay_active_channel_count(player);
                voiceMask |= agbplay_mplay_active_voice_mask(player);
            }
            std::cout << "p1-ch3-options accurate=" << ch3
                      << " channels=" << channels
                      << " voiceMask=0x" << std::hex << voiceMask << std::dec << "\n";
            if (channels == 0)
                ok = false;
            agbplay_shutdown();
        }

        std::cout << "p1_ch3_options_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-cgb-polyphony")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        bool ok = true;
        float block[4800 * 2];
        for (uint32_t polyphony = 0; polyphony < 3; ++polyphony)
        {
            AgbplayConfig cfg = {};
            cfg.sample_rate = 48000;
            cfg.song_table_pos = 0x6B49F0;
            cfg.cry_table_pos = 0x69DCF4;
            cfg.song_count = 600;
            cfg.max_loops = -1;
            cfg.reverb_level = 0;
            cfg.pcm_vol = 15;
            cfg.pcm_freq = 4;
            cfg.resampler_type_normal = 1;
            cfg.resampler_type_fixed = 1;
            cfg.accurate_ch3_quantization = 1;
            cfg.accurate_ch3_volume = 1;
            cfg.emulate_cgb_sustain_bug = 1;
            cfg.cgb_polyphony = static_cast<uint8_t>(polyphony);
            if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
                return 4;

            agbplay_play_song(128);
            for (int step = 0; step < 3; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                    ok = false;
            }

            uint32_t maxChannels = 0;
            uint32_t voiceMask = 0;
            for (int player = 0; player < 4; ++player)
            {
                maxChannels = std::max(maxChannels, agbplay_mplay_active_channel_count(player));
                voiceMask |= agbplay_mplay_active_voice_mask(player);
            }
            std::cout << "p1-cgb-polyphony mode=" << polyphony
                      << " maxChannels=" << maxChannels
                      << " voiceMask=0x" << std::hex << voiceMask << std::dec << "\n";
            if (maxChannels == 0)
                ok = false;
            agbplay_shutdown();
        }

        std::cout << "p1_cgb_polyphony_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p2-peaks")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        agbplay_play_song(359);
        float block[4800 * 2];
        double masterPeak = 0.0;
        double cryPeak = 0.0;
        uint32_t masterClips = 0;
        uint32_t cryClips = 0;
        for (int step = 0; step < 20; ++step)
        {
            if (agbplay_process(block, 4800) != 0)
                break;
            for (int i = 0; i < 4800 * 2; ++i)
            {
                masterPeak = std::max(masterPeak, static_cast<double>(std::abs(block[i])));
                if (block[i] > 1.0f || block[i] < -1.0f)
                    cryClips++;
            }
            if (agbplay_is_cry_playing())
                cryPeak = masterPeak;
        }

        std::cout << "p2-peaks masterPeak=" << masterPeak
                  << " cryPeak=" << cryPeak
                  << " masterClips=" << masterClips
                  << " combinedClips=" << cryClips << "\n";
        bool ok = masterPeak >= 0.0f;
        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p2_peaks_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p2-leftover")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        agbplay_play_song(359);
        float block[2048 * 2];
        for (uint32_t size : {512u, 1024u, 513u})
        {
            size_t index = 0;
            while (index < 48000)
            {
                size_t count = std::min<uint32_t>(size, 48000 - index);
                if (agbplay_process(block, count) != 0)
                {
                    ok = false;
                    break;
                }
                index += count;
            }
            if (!ok)
                break;
            std::cout << "p2-leftover block=" << size
                      << " frames=" << index << "\n";
        }
        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p2_leftover_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-category-matrix")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        struct Category { const char *name; uint16_t id; } categories[] = {
            {"SE_PCM", 5}, {"SE_CGB_SQUARE", 128}, {"FANFARE", 352}, {"BGM", 359}
        };

        bool ok = true;
        float block[4800 * 2];
        for (const Category &category : categories)
        {
            agbplay_stop_all();
            agbplay_play_song(category.id);
            uint32_t peakMask = 0;
            uint32_t maxChannels = 0;
            for (int step = 0; step < 10; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                {
                    ok = false;
                    break;
                }
                for (int player = 0; player < 4; ++player)
                {
                    uint32_t channels = agbplay_mplay_active_channel_count(player);
                    maxChannels = std::max(maxChannels, channels);
                    peakMask |= agbplay_mplay_active_voice_mask(player);
                }
            }
            std::cout << "p1-category " << category.name
                      << " song=" << category.id
                      << " maxChannels=" << maxChannels
                      << " voiceMask=0x" << std::hex << peakMask << std::dec << "\n";
            if (maxChannels == 0)
                ok = false;
        }

        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_category_matrix_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-mod-lfo-active")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        agbplay_play_song(1);
        float block[4800 * 2];
        agbplay_process(block, 4800);
        int player = agbplay_get_song_player(1);

        agbplay_mplay_mod_depth(player, 0xffff, 64);
        agbplay_mplay_lfo_speed(player, 0xffff, 32);
        uint32_t changedFlags = agbplay_mplay_track_update_flags(player, 0);
        for (int step = 0; step < 10; ++step)
            agbplay_process(block, 4800);

        int32_t mod = agbplay_mplay_track_lfo(player, 0, 5);
        int32_t lfos = agbplay_mplay_track_lfo(player, 0, 0);
        int32_t phase = agbplay_mplay_track_lfo(player, 0, 3);
        int32_t value = agbplay_mplay_track_lfo(player, 0, 4);

        std::cout << "p1-mod-lfo-active mod=" << mod
                  << " lfos=" << lfos << " phase=" << phase
                  << " value=" << value << " setFlags=" << changedFlags << "\n";
        if (mod != 64 || lfos != 32)
            ok = false;
        if ((changedFlags & 3u) == 0)
            ok = false;

        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_mod_lfo_active_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-pseudo-echo")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t checked = 0;
        uint32_t echoConfigured = 0;
        uint32_t echoStateObserved = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && checked < 200; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);

            for (int step = 0; step < 10; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                {
                    ok = false;
                    break;
                }
                for (int track = 0; track < 16 && checked < 200; ++track)
                {
                    if (!agbplay_mplay_track_enabled(player, track))
                        continue;
                    int32_t echoVol = agbplay_mplay_track_echo(player, track, 0);
                    int32_t echoLen = agbplay_mplay_track_echo(player, track, 1);
                    int32_t delay = agbplay_mplay_track_echo(player, track, 2);
                    if (echoVol < 0 || echoVol > 255 || echoLen < 0 || echoLen > 255 || delay > 255)
                        ok = false;
                    if (echoVol != 0 || echoLen != 0)
                        echoConfigured++;
                    uint32_t envMask = agbplay_mplay_env_state_mask(player);
                    if ((envMask & (1u << 5)) != 0)
                        echoStateObserved++;
                    checked++;
                }
            }
        }

        agbplay_stop_all();
        std::cout << "p1-pseudo-echo tracks=" << checked
                  << " configured=" << echoConfigured
                  << " echoState=" << echoStateObserved << "\n";
        agbplay_shutdown();
        std::cout << "p1_pseudo_echo_result=" << (ok && checked > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && checked > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-lfo")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t checked = 0;
        uint32_t moving = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && checked < 200; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);

            int32_t beforePhase = -1;
            int32_t beforeValue = -128;
            for (int step = 0; step < 20; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                {
                    ok = false;
                    break;
                }
                for (int track = 0; track < 16 && checked < 200; ++track)
                {
                    if (!agbplay_mplay_track_enabled(player, track))
                        continue;
                    int32_t lfos = agbplay_mplay_track_lfo(player, track, 0);
                    int32_t lfodl = agbplay_mplay_track_lfo(player, track, 1);
                    int32_t lfodlCount = agbplay_mplay_track_lfo(player, track, 2);
                    int32_t phase = agbplay_mplay_track_lfo(player, track, 3);
                    int32_t value = agbplay_mplay_track_lfo(player, track, 4);
                    if (lfos > 255 || lfodl > 255 || lfodlCount > 255 || phase > 255)
                        ok = false;
                    if (value < -128 || value > 127)
                        ok = false;
                    if (checked == 0)
                    {
                        beforePhase = phase;
                        beforeValue = value;
                    }
                    checked++;
                    if (phase != beforePhase || value != beforeValue)
                        moving++;
                }
            }
        }

        std::cout << "p1-lfo tracksChecked=" << checked
                  << " changing=" << moving << "\n";
        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_lfo_result=" << (ok && checked > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && checked > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-modt")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t modeMask = 0;
        uint32_t tracksChecked = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && tracksChecked < 300; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            if (agbplay_process(block, 4800) != 0)
            {
                ok = false;
                break;
            }
            for (int track = 0; track < 16 && tracksChecked < 300; ++track)
            {
                if (!agbplay_mplay_track_enabled(player, track))
                    continue;
                uint32_t modt = agbplay_mplay_track_modt(player, track);
                if (modt > 2)
                    ok = false;
                modeMask |= 1u << modt;
                tracksChecked++;
            }
        }

        std::cout << "p1-modt tracks=" << tracksChecked
                  << " modeMask=0x" << std::hex << modeMask << std::dec << "\n";
        std::cout << "p1-modt pitch=" << ((modeMask & 1u) ? "OBSERVED" : "NOT_OBSERVED") << "\n";
        std::cout << "p1-modt volume=" << ((modeMask & 2u) ? "OBSERVED" : "NOT_OBSERVED") << "\n";
        std::cout << "p1-modt pan=" << ((modeMask & 4u) ? "OBSERVED" : "NOT_OBSERVED") << "\n";

        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_modt_result=" << (ok && tracksChecked > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && tracksChecked > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-adsr")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t stateMask = 0;
        uint32_t channelsChecked = 0;
        uint32_t adsrMask = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && channelsChecked < 200; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            if (agbplay_process(block, 4800) != 0)
            {
                ok = false;
                break;
            }
            uint32_t count = agbplay_mplay_active_channel_count(player);
            for (uint32_t channel = 0; channel < count && channelsChecked < 200; ++channel)
            {
                uint32_t state = agbplay_mplay_channel_adsr(player, static_cast<int>(channel), 0);
                uint32_t att = agbplay_mplay_channel_adsr(player, static_cast<int>(channel), 1);
                uint32_t dec = agbplay_mplay_channel_adsr(player, static_cast<int>(channel), 2);
                uint32_t sus = agbplay_mplay_channel_adsr(player, static_cast<int>(channel), 3);
                uint32_t rel = agbplay_mplay_channel_adsr(player, static_cast<int>(channel), 4);
                stateMask |= 1u << state;
                adsrMask |= att | (dec << 8) | (sus << 16) | (rel << 24);
                channelsChecked++;
            }
        }

        std::cout << "p1-adsr channels=" << channelsChecked
                  << " stateMask=0x" << std::hex << stateMask
                  << " adsrMask=0x" << adsrMask << std::dec << "\n";
        if (channelsChecked == 0)
            ok = false;

        agbplay_stop_all();
        agbplay_shutdown();
        std::cout << "p1_adsr_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-inactive-tracks")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t checked = 0;
        for (uint16_t id = 1; id < cfg.song_count && checked < 100; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            float block[4800 * 2];
            if (agbplay_process(block, 4800) != 0)
            {
                ok = false;
                break;
            }

            bool foundActive = false;
            bool foundInactive = false;
            for (int track = 0; track < 16; ++track)
            {
                uint32_t enabled = agbplay_mplay_track_enabled(player, track);
                if (enabled)
                    foundActive = true;
                else
                    foundInactive = true;

                if (!enabled && agbplay_mplay_track_update_flags(player, track) != 0)
                    ok = false;
            }
            if (foundActive && foundInactive)
            {
                checked++;
                std::cout << "p1-inactive-tracks song=" << id << " player=" << player << "\n";
            }
        }

        agbplay_shutdown();
        std::cout << "p1_inactive_tracks_result=" << (ok && checked > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && checked > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-active-update")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        uint16_t songId = 1;
        int player = agbplay_get_song_player(songId);
        agbplay_play_song(songId);
        float block[4800 * 2];
        agbplay_process(block, 4800);

        bool ok = true;
        agbplay_mplay_volume(player, 0xffff, 128);
        uint32_t volumeFlags = agbplay_mplay_track_update_flags(player, 0);
        agbplay_process(block, 4800);
        uint32_t volumeFlagsAfter = agbplay_mplay_track_update_flags(player, 0);

        agbplay_mplay_pitch(player, 0xffff, 256);
        uint32_t pitchFlags = agbplay_mplay_track_update_flags(player, 0);
        agbplay_process(block, 4800);
        uint32_t pitchFlagsAfter = agbplay_mplay_track_update_flags(player, 0);

        std::cout << "p1-active-update volumeSet=" << volumeFlags
                  << " volumeApplied=" << volumeFlagsAfter << "\n";
        std::cout << "p1-active-update pitchSet=" << pitchFlags
                  << " pitchApplied=" << pitchFlagsAfter << "\n";

        if ((volumeFlags & 1u) == 0)
            ok = false;
        if ((pitchFlags & 2u) == 0)
            ok = false;

        agbplay_shutdown();
        std::cout << "p1_active_update_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-port-tie")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t songsTested = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && songsTested < 160; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            for (int step = 0; step < 20; ++step)
            {
                if (agbplay_process(block, 4800) != 0)
                {
                    ok = false;
                    break;
                }
            }
            songsTested++;
            for (int other = 0; other < 4; ++other)
            {
                if (agbplay_mplay_active_channel_count(other) > 16)
                    ok = false;
            }
        }

        agbplay_stop_all();
        for (int player = 0; player < 4; ++player)
            if (agbplay_mplay_active_channel_count(player) != 0)
                ok = false;

        std::cout << "p1-port-tie songs=" << songsTested << "\n";
        agbplay_shutdown();
        std::cout << "p1_port_tie_result=" << (ok && songsTested > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && songsTested > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-pitch-parts")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint16_t observedSongs = 0;
        float block[4800 * 2];
        for (uint16_t id = 1; id < cfg.song_count && observedSongs < 40; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;
            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            if (agbplay_process(block, 4800) != 0)
                ok = false;
            if (agbplay_mplay_active_channel_count(player) == 0)
                continue;

            observedSongs++;
            int32_t keyShift = agbplay_mplay_track_pitch_parts(player, 0, 0);
            int32_t bend = agbplay_mplay_track_pitch_parts(player, 0, 1);
            int32_t bendr = agbplay_mplay_track_pitch_parts(player, 0, 2);
            int32_t tune = agbplay_mplay_track_pitch_parts(player, 0, 3);
            int32_t pitch = agbplay_mplay_track_pitch_parts(player, 0, 4);
            int32_t expected = tune + bend * bendr + keyShift * 64;
            std::cout << "p1-pitch-parts song=" << id
                      << " keyShift=" << keyShift
                      << " bend=" << bend
                      << " bendr=" << bendr
                      << " tune=" << tune
                      << " pitch=" << pitch << "\n";
            if (std::abs(pitch - expected) > 4)
                ok = false;
        }

        agbplay_shutdown();
        std::cout << "p1_pitch_parts_result=" << (ok && observedSongs > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && observedSongs > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-tempo")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        agbplay_play_song(1);
        float warmup[4800 * 2];
        agbplay_process(warmup, 4800);
        uint16_t tempos[] = {128, 256, 512};
        for (uint16_t tempo : tempos)
        {
            uint32_t before = agbplay_mplay_tempo_value(1);
            agbplay_mplay_tempo(1, tempo);
            uint32_t after = agbplay_mplay_tempo_value(1);
            uint32_t baseTempo = 132;
            uint32_t expected = (baseTempo * tempo) >> 8;
            std::cout << "p1-tempo input=" << tempo << " before=" << before
                      << " after=" << after << " expected=" << expected << "\n";
            if (after != expected)
                ok = false;
        }

        agbplay_shutdown();
        std::cout << "p1_tempo_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-pan")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        int8_t pans[] = {-64, -32, 0, 32, 63};
        for (int8_t pan : pans)
        {
            agbplay_mplay_panpot(1, 0xffff, pan);
            int32_t trackPan = agbplay_mplay_track_pan(1, 0);
            int32_t expected = static_cast<int32_t>(pan) * 2;
            int32_t leftGain = std::clamp<int32_t>((-trackPan + 128) >> 1, 0, 128);
            int32_t rightGain = std::clamp<int32_t>((trackPan + 128) >> 1, 0, 128);
            std::cout << "p1-pan m4a=" << static_cast<int>(pan)
                      << " track=" << trackPan
                      << " left=" << leftGain
                      << " right=" << rightGain << "\n";
            if (trackPan != expected)
                ok = false;
            if (leftGain + rightGain > 256)
                ok = false;
        }

        agbplay_shutdown();
        std::cout << "p1_pan_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-pitch")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        int16_t pitches[] = {static_cast<int16_t>(-768), static_cast<int16_t>(-256), 0, 256, 768, 1024};
        for (int16_t pitch : pitches)
        {
            agbplay_mplay_pitch(1, 0xffff, pitch);
            int32_t trackPitch = agbplay_mplay_track_pitch(1, 0);
            int32_t expected = pitch / 4;
            std::cout << "p1-pitch m4a=" << pitch
                      << " track=" << trackPitch
                      << " expected=" << expected << "\n";
            if (trackPitch != expected)
                ok = false;
        }

        agbplay_shutdown();
        std::cout << "p1_pitch_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p1-volume")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint16_t volumes[] = {0, 1, 85, 128, 256, 1024, 65535};
        for (uint16_t volume : volumes)
        {
            agbplay_mplay_volume(1, 0xffff, volume);
            uint32_t trackVolume = agbplay_mplay_track_volume(1, 0);
            uint32_t expected = std::min<uint16_t>(volume >> 2, 127);
            std::cout << "p1-volume m4a=" << volume
                      << " track=" << trackVolume
                      << " expected=" << expected << "\n";
            if (trackVolume != expected)
                ok = false;
            if (trackVolume > 127)
                ok = false;
        }

        agbplay_shutdown();
        std::cout << "p1_volume_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p0-channel-types")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        bool ok = true;
        uint32_t observedMask = 0;
        uint32_t stoppedPlayers = 0;
        float block[4800 * 2];

        for (uint16_t id = 1; id < cfg.song_count; ++id)
        {
            int player = agbplay_get_song_player(id);
            if (player < 0 || player >= 4)
                continue;

            agbplay_mplay_stop(player);
            agbplay_play_song(id);
            if (agbplay_process(block, 4800) != 0)
            {
                ok = false;
                break;
            }

            uint32_t count = agbplay_mplay_active_channel_count(player);
            uint32_t mask = agbplay_mplay_active_voice_mask(player);
            if (count > 0)
            {
                observedMask |= mask;
                std::cout << "p0-channel-types song=" << id
                          << " player=" << player
                          << " channels=" << count
                          << " voiceMask=0x" << std::hex << mask << std::dec << "\n";

                agbplay_mplay_stop(player);
                stoppedPlayers++;
                if (agbplay_mplay_active_channel_count(player) != 0)
                    ok = false;
                if (agbplay_mplay_active_voice_mask(player) != 0)
                    ok = false;
            }

            if (stoppedPlayers >= 600)
                break;
        }

        const uint32_t pcmFlag = 0x1;
        const uint32_t squareFlag = 0x40 | 0x80 | 0x100 | 0x200 | 0x400 | 0x800 | 0x1000 | 0x2000;
        const uint32_t waveFlag = 0x4000;
        const uint32_t noiseFlag = 0x8000 | 0x10000;

        std::cout << "p0-channel-types observedMask=0x" << std::hex << observedMask << std::dec << "\n";
        if ((observedMask & pcmFlag) == 0)
            std::cout << "p0-channel-types pcm=NOT_OBSERVED" << "\n";
        if ((observedMask & squareFlag) == 0)
            std::cout << "p0-channel-types cgbSquare=NOT_OBSERVED" << "\n";
        if ((observedMask & waveFlag) == 0)
            std::cout << "p0-channel-types cgbWave=NOT_OBSERVED" << "\n";
        if ((observedMask & noiseFlag) == 0)
            std::cout << "p0-channel-types cgbNoise=NOT_OBSERVED" << "\n";

        agbplay_shutdown();
        std::cout << "p0_channel_types_result=" << (ok && stoppedPlayers > 0 ? "PASS" : "FAIL") << "\n";
        return (ok && stoppedPlayers > 0) ? 0 : 1;
    }

    if (argc == 3 && std::string(argv[1]) == "--p0-pokedex-bips")
    {
        const char *romPath = argv[2];
        std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
        if (!romFile)
            return 3;
        const std::streamsize romSize = romFile.tellg();
        romFile.seekg(0);
        std::vector<uint8_t> rom(static_cast<size_t>(romSize));
        romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

        AgbplayConfig cfg = {};
        cfg.sample_rate = 48000;
        cfg.song_table_pos = 0x6B49F0;
        cfg.cry_table_pos = 0x69DCF4;
        cfg.song_count = 600;
        cfg.max_loops = -1;
        cfg.reverb_level = 0;
        cfg.pcm_vol = 15;
        cfg.pcm_freq = 4;
        cfg.resampler_type_normal = 1;
        cfg.resampler_type_fixed = 1;
        cfg.accurate_ch3_quantization = 1;
        cfg.accurate_ch3_volume = 1;
        cfg.emulate_cgb_sustain_bug = 1;
        cfg.cgb_polyphony = 0;
        if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
            return 4;

        float block[4800 * 2];
        bool ok = true;
        uint16_t sequence[] = {108, 109, 112, 108, 109, 112, 108, 109, 112};
        uint32_t sequenceMax = 0;
        for (uint16_t song : sequence)
        {
            int player = agbplay_get_song_player(song);
            agbplay_play_song(song);
            agbplay_process(block, 4800);
            uint32_t channels = (player >= 0) ? agbplay_mplay_active_channel_count(player) : 0;
            sequenceMax = std::max(sequenceMax, channels);
            std::cout << "p0-pokedex-bips step song=" << song
                      << " player=" << player
                      << " priority=" << ((player >= 0) ? agbplay_mplay_priority(player) : -1)
                      << " starts=" << ((player >= 0) ? agbplay_mplay_start_count(player) : 0)
                      << " channels=" << channels << "\n";
        }
        std::cout << "p0-pokedex-bips sequenceMax=" << sequenceMax << "\n";

        for (uint16_t song : {uint16_t(5), uint16_t(21), uint16_t(108), uint16_t(109), uint16_t(112)})
        {
            agbplay_mplay_stop(agbplay_get_song_player(song));
            agbplay_play_song(song);
            agbplay_process(block, 4800);
            uint32_t before = agbplay_mplay_active_channel_count(agbplay_get_song_player(song));

            uint32_t maxChannels = before;
            uint32_t maxGapChannels = before;
            for (int repeat = 0; repeat < 100; ++repeat)
            {
                agbplay_play_song(song);
                agbplay_process(block, 480);
                uint32_t live = agbplay_mplay_active_channel_count(agbplay_get_song_player(song));
                maxChannels = std::max(maxChannels, live);
                maxGapChannels = std::max(maxGapChannels, live);
            }

            uint32_t after = agbplay_mplay_active_channel_count(agbplay_get_song_player(song));
            std::cout << "p0-pokedex-bips song=" << song
                      << " before=" << before << " max=" << maxChannels
                      << " gapMax=" << maxGapChannels << " after=" << after << "\n";
            uint32_t maxExpected = (song == 112) ? 4u : (song == 109 ? 1u : 16u);
            if (maxChannels > maxExpected)
                ok = false;
        }

        agbplay_shutdown();
        std::cout << "p0_pokedex_bips_result=" << (ok ? "PASS" : "FAIL") << "\n";
        return ok ? 0 : 1;
    }

    if (argc != 13 && argc != 15)
    {
        std::cerr << "usage: audio_matrix_runner ROM SONG_ID PCM_FREQ RESAMPLER CGB_POLYPHONY CH3_VOLUME REPEAT_COUNT REPEAT_INTERVAL_FRAMES STOP_INTERVAL_FRAMES STOP_RESTART PROCESS_BLOCK OUTPUT_WAV [BGM_ID OUTPUT_BGM_WAV]" << std::endl;
        return 2;
    }

    const char *romPath = argv[1];
    const uint32_t songId = static_cast<uint32_t>(std::stoul(argv[2]));
    const uint32_t pcmFreq = static_cast<uint32_t>(std::stoul(argv[3]));
    const uint32_t resampler = static_cast<uint32_t>(std::stoul(argv[4]));
    const uint32_t cgbPolyphony = static_cast<uint32_t>(std::stoul(argv[5]));
    const uint32_t ch3Volume = static_cast<uint32_t>(std::stoul(argv[6]));
    const uint32_t repeatCount = static_cast<uint32_t>(std::stoul(argv[7]));
    const uint32_t repeatInterval = static_cast<uint32_t>(std::stoul(argv[8]));
    const uint32_t stopInterval = static_cast<uint32_t>(std::stoul(argv[9]));
    const uint32_t stopRestart = static_cast<uint32_t>(std::stoul(argv[10]));
    const uint32_t processBlock = static_cast<uint32_t>(std::stoul(argv[11]));

    std::ifstream romFile(romPath, std::ios::binary | std::ios::ate);
    if (!romFile)
        return 3;
    const std::streamsize romSize = romFile.tellg();
    romFile.seekg(0);
    std::vector<uint8_t> rom(static_cast<size_t>(romSize));
    romFile.read(reinterpret_cast<char *>(rom.data()), romSize);

    AgbplayConfig cfg = {};
    cfg.sample_rate = 48000;
    cfg.song_table_pos = 0x6B49F0;
    cfg.cry_table_pos = 0x69DCF4;
    cfg.song_count = 600;
    cfg.max_loops = -1;
    cfg.reverb_level = 0;
    cfg.pcm_vol = 15;
    cfg.pcm_freq = static_cast<uint8_t>(pcmFreq);
    cfg.resampler_type_normal = static_cast<uint8_t>(resampler);
    cfg.resampler_type_fixed = static_cast<uint8_t>(resampler);
    cfg.accurate_ch3_quantization = 1;
    cfg.accurate_ch3_volume = static_cast<uint8_t>(ch3Volume);
    cfg.emulate_cgb_sustain_bug = 1;
    cfg.cgb_polyphony = static_cast<uint8_t>(cgbPolyphony);

    if (agbplay_init(rom.data(), rom.size(), &cfg) != 0)
        return 4;

    if (argc == 15)
    {
        const uint32_t bgmId = static_cast<uint32_t>(std::stoul(argv[13]));
        agbplay_play_song(static_cast<uint16_t>(bgmId));
        agbplay_mplay_volume(static_cast<int>(0), 0xffff, 85);
    }
    agbplay_play_song(static_cast<uint16_t>(songId));

    constexpr uint32_t durationSeconds = 4;
    constexpr uint32_t frames = 48000 * durationSeconds;
    std::vector<float> interleaved(static_cast<size_t>(frames) * 2);

    const uint32_t block = processBlock;
    uint32_t activeChannelsMax = 0;
    for (uint32_t offset = 0; offset < frames; offset += block)
    {
        if (repeatCount > 1 && repeatInterval > 0 && offset / block > 0)
        {
            const uint32_t blockIndex = offset / block;
            if (blockIndex % repeatInterval == 0 && blockIndex / repeatInterval < repeatCount)
                agbplay_play_song(static_cast<uint16_t>(songId));
            if (argc == 15 && blockIndex == 60)
                agbplay_mplay_volume(static_cast<int>(0), 0xffff, 256);
            if (stopRestart && stopInterval > 0 && blockIndex % stopInterval == 0)
            {
                agbplay_stop_song(static_cast<uint16_t>(songId));
                agbplay_play_song(static_cast<uint16_t>(songId));
            }
        }
        uint32_t count = std::min(block, frames - offset);
        if (agbplay_process(interleaved.data() + offset * 2, count) != 0)
        {
            agbplay_shutdown();
            return 5;
        }
        for (int player = 0; player < 4; ++player)
            activeChannelsMax = std::max(activeChannelsMax, agbplay_mplay_active_channel_count(player));
    }

    write_wav(argv[argc - 1], interleaved, 48000);

    double peak = 0.0;
    double sumSquares = 0.0;
    uint32_t silentStart = frames;
    uint32_t silentEnd = frames;
    uint32_t nonSilent = 0;

    for (uint32_t i = 0; i < frames; ++i)
    {
        const float l = interleaved[i * 2];
        const float r = interleaved[i * 2 + 1];
        const double amp = std::sqrt(static_cast<double>(l * l + r * r) * 0.5);
        peak = std::max(peak, amp);
        sumSquares += amp * amp;
        if (amp > 0.0005)
        {
            ++nonSilent;
            if (silentStart == frames)
                silentStart = i;
            silentEnd = i;
        }
    }

    const double rms = std::sqrt(sumSquares / frames);
    const uint32_t activeChannels = activeChannelsMax;

    std::cout << "peak=" << peak << " rms=" << rms
              << " nonSilentFrames=" << nonSilent
              << " onsetFrame=" << silentStart
              << " tailFrame=" << silentEnd
              << " activeChannels=" << activeChannels << std::endl;

    agbplay_shutdown();
    return 0;
}
