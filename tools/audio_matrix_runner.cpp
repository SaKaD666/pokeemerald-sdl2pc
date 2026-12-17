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
    std::cout << "peak=" << peak << " rms=" << rms
              << " nonSilentFrames=" << nonSilent
              << " onsetFrame=" << silentStart
              << " tailFrame=" << silentEnd << std::endl;

    agbplay_shutdown();
    return 0;
}
