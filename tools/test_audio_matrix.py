#!/usr/bin/env python3
import argparse
import pathlib
import shlex
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
AGBPLAY_LIB = ROOT / "deps/agbplay/build-linux64/src/agbplay/libagbplay.a"
RUNNER_CPP = ROOT / "tools/audio_matrix_runner.cpp"
RUNNER_BIN = ROOT / "build/pc64/audio-matrix-runner"
WAV_DIR = ROOT / "build/audio-matrix"

RESAMPLERS = ("nearest", "linear", "sinc", "blep", "blamp")
PCM_FREQS = (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12)


def build_runner():
    RUNNER_BIN.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([
        "g++", "-std=c++23", "-O2",
        "-I", str(ROOT / "deps/agbplay/src/agbplay"),
        str(RUNNER_CPP), str(AGBPLAY_LIB),
        "-pthread", "-o", str(RUNNER_BIN),
    ], check=True)


def find_rom():
    preferred = ROOT / "Pokemon - Emerald Version (USA, Europe).gba"
    if preferred.exists():
        return preferred
    roms = sorted(ROOT.glob("*.gba"))
    if not roms:
        raise FileNotFoundError("Aucune ROM BPEE .gba trouvée à la racine")
    return roms[0]


def parse_metrics(text):
    values = {}
    for token in text.strip().split():
        if "=" in token:
            key, value = token.split("=", 1)
            values[key] = float(value)
    return values


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--freq", action="append", type=int)
    parser.add_argument("--resampler", action="append", choices=RESAMPLERS)
    parser.add_argument("--rom")
    parser.add_argument("--cgb-matrix", action="store_true")
    parser.add_argument("--p0-priority", action="store_true")
    parser.add_argument("--p0-track-stop", action="store_true")
    parser.add_argument("--p0-channel-types", action="store_true")
    parser.add_argument("--p0-releases", action="store_true")
    parser.add_argument("--p0-sfx-reset", action="store_true")
    parser.add_argument("--p0-pokedex-bips", action="store_true")
    parser.add_argument("--p2-repeat-same-se", action="store_true")
    parser.add_argument("--p2-two-se-player", action="store_true")
    parser.add_argument("--p0-channel-counter", action="store_true")
    parser.add_argument("--p1-volume", action="store_true")
    parser.add_argument("--p1-pitch", action="store_true")
    parser.add_argument("--p1-pan", action="store_true")
    parser.add_argument("--p1-tempo", action="store_true")
    parser.add_argument("--p1-pitch-parts", action="store_true")
    parser.add_argument("--p1-port-tie", action="store_true")
    parser.add_argument("--p1-active-update", action="store_true")
    parser.add_argument("--p1-inactive-tracks", action="store_true")
    parser.add_argument("--p1-adsr", action="store_true")
    parser.add_argument("--p1-modt", action="store_true")
    parser.add_argument("--p1-lfo", action="store_true")
    parser.add_argument("--p1-pseudo-echo", action="store_true")
    parser.add_argument("--p1-mod-lfo-active", action="store_true")
    parser.add_argument("--p1-category-matrix", action="store_true")
    parser.add_argument("--p2-leftover", action="store_true")
    parser.add_argument("--p2-peaks", action="store_true")
    parser.add_argument("--p1-cgb-polyphony", action="store_true")
    parser.add_argument("--p1-ch3-options", action="store_true")
    parser.add_argument("--p1-cgb-sustain-release", action="store_true")
    parser.add_argument("--p1-cry-state", action="store_true")
    parser.add_argument("--p1-pokedex-cry", action="store_true")
    parser.add_argument("--p1-cry-parameters", action="store_true")
    parser.add_argument("--p1-cry-priority", action="store_true")
    parser.add_argument("--p1-cry-fallback", action="store_true")
    parser.add_argument("--p1-noise-patterns", action="store_true")
    parser.add_argument("--p1-square-sweep", action="store_true")
    parser.add_argument("--p1-fades", action="store_true")
    parser.add_argument("--p1-reverb-reset", action="store_true")
    parser.add_argument("--p1-master-volume", action="store_true")
    parser.add_argument("--p1-bgm-duck", action="store_true")
    parser.add_argument("--p1-map-fanfare-bgm", action="store_true")
    args = parser.parse_args()

    freqs = args.freq or list(PCM_FREQS)
    resamplers = args.resampler or list(RESAMPLERS)
    rom = pathlib.Path(args.rom).resolve() if args.rom else find_rom()

    subprocess.run([str(ROOT / "deps/agbplay/build-lib.sh"), "linux64"], cwd=ROOT, check=True)
    build_runner()
    WAV_DIR.mkdir(parents=True, exist_ok=True)

    if args.p0_priority:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p0-priority", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P0 priority/start-or-change test")
            return 1
        print("PASS P0 priority/start-or-change test")
        return 0

    if args.p0_track_stop:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p0-track-stop", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P0 track stop test")
            return 1
        print("PASS P0 track stop test")
        return 0

    if args.p0_releases:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p0-releases", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P0 releases test")
            return 1
        print("PASS P0 releases test")
        return 0

    if args.p1_map_fanfare_bgm:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-map-fanfare-bgm", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 map/fanfare/BGM test")
            return 1
        print("PASS P1 map/fanfare/BGM test")
        return 0

    if args.p1_bgm_duck:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-bgm-duck", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 BGM duck test")
            return 1
        print("PASS P1 BGM duck test")
        return 0

    if args.p1_master_volume:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-master-volume", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 master volume test")
            return 1
        print("PASS P1 master volume test")
        return 0

    if args.p1_reverb_reset:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-reverb-reset", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 reverb reset test")
            return 1
        print("PASS P1 reverb reset test")
        return 0

    if args.p1_fades:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-fades", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 fade test")
            return 1
        print("PASS P1 fade test")
        return 0

    if args.p1_square_sweep:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-square-sweep", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 square sweep test")
            return 1
        print("PASS P1 square sweep test")
        return 0

    if args.p1_noise_patterns:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-noise-patterns", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 noise patterns test")
            return 1
        print("PASS P1 noise patterns test")
        return 0

    if args.p1_cry_fallback:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-cry-fallback", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 cry fallback test")
            return 1
        print("PASS P1 cry fallback test")
        return 0

    if args.p1_cry_priority:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-cry-priority", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 cry priority test")
            return 1
        print("PASS P1 cry priority test")
        return 0

    if args.p1_cry_parameters:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-cry-parameters", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 cry parameters test")
            return 1
        print("PASS P1 cry parameters test")
        return 0

    if args.p1_pokedex_cry:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-pokedex-cry", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 Pokedex cry test")
            return 1
        print("PASS P1 Pokedex cry test")
        return 0

    if args.p1_cry_state:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-cry-state", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 cry state test")
            return 1
        print("PASS P1 cry state test")
        return 0

    if args.p1_cgb_sustain_release:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-cgb-sustain-release", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 CGB sustain/release test")
            return 1
        print("PASS P1 CGB sustain/release test")
        return 0

    if args.p1_ch3_options:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-ch3-options", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 CH3 options test")
            return 1
        print("PASS P1 CH3 options test")
        return 0

    if args.p1_cgb_polyphony:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-cgb-polyphony", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 CGB polyphony test")
            return 1
        print("PASS P1 CGB polyphony test")
        return 0

    if args.p2_peaks:
        proc = subprocess.run([str(RUNNER_BIN), "--p2-peaks", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P2 peak test")
            return 1
        print("PASS P2 peak test")
        return 0

    if args.p2_leftover:
        proc = subprocess.run([str(RUNNER_BIN), "--p2-leftover", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P2 leftover split test")
            return 1
        print("PASS P2 leftover split test")
        return 0

    if args.p1_category_matrix:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-category-matrix", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 category matrix test")
            return 1
        print("PASS P1 category matrix test")
        return 0

    if args.p1_mod_lfo_active:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-mod-lfo-active", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 mod/LFO active test")
            return 1
        print("PASS P1 mod/LFO active test")
        return 0

    if args.p1_pseudo_echo:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-pseudo-echo", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 pseudo echo test")
            return 1
        print("PASS P1 pseudo echo test")
        return 0

    if args.p1_lfo:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-lfo", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 LFO test")
            return 1
        print("PASS P1 LFO test")
        return 0

    if args.p1_modt:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-modt", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 MODT test")
            return 1
        print("PASS P1 MODT test")
        return 0

    if args.p1_adsr:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-adsr", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 ADSR test")
            return 1
        print("PASS P1 ADSR test")
        return 0

    if args.p1_inactive_tracks:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-inactive-tracks", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 inactive tracks test")
            return 1
        print("PASS P1 inactive tracks test")
        return 0

    if args.p1_active_update:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-active-update", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 active update test")
            return 1
        print("PASS P1 active update test")
        return 0

    if args.p1_port_tie:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-port-tie", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 portamento/tie test")
            return 1
        print("PASS P1 portamento/tie test")
        return 0

    if args.p1_pitch_parts:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-pitch-parts", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 pitch parts test")
            return 1
        print("PASS P1 pitch parts test")
        return 0

    if args.p1_tempo:
        proc = subprocess.run([str(RUNNER_BIN), "--p1-tempo", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 tempo test")
            return 1
        print("PASS P1 tempo test")
        return 0

    if args.p1_pan:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p1-pan", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 pan conversion test")
            return 1
        print("PASS P1 pan conversion test")
        return 0

    if args.p1_pitch:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p1-pitch", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 pitch conversion test")
            return 1
        print("PASS P1 pitch conversion test")
        return 0

    if args.p1_volume:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p1-volume", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P1 volume conversion test")
            return 1
        print("PASS P1 volume conversion test")
        return 0

    if args.p0_channel_counter:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p0-channel-counter", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P0 channel counter test")
            return 1
        print("PASS P0 channel counter test")
        return 0

    if args.p2_two_se_player:
        proc = subprocess.run([str(RUNNER_BIN), "--p2-two-se-player", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P2 two SE same player test")
            return 1
        print("PASS P2 two SE same player test")
        return 0

    if args.p2_repeat_same_se:
        proc = subprocess.run([str(RUNNER_BIN), "--p0-sfx-reset", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P2 repeat same SE test")
            return 1
        print("PASS P2 repeat same SE test")
        return 0

    if args.p0_pokedex_bips:
        proc = subprocess.run([str(RUNNER_BIN), "--p0-pokedex-bips", str(rom)], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P0 Pokédex bips test")
            return 1
        print("PASS P0 Pokédex bips test")
        return 0

    if args.p0_sfx_reset:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p0-sfx-reset", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P0 SFX reset test")
            return 1
        print("PASS P0 SFX reset test")
        return 0

    if args.p0_channel_types:
        proc = subprocess.run([
            str(RUNNER_BIN), "--p0-channel-types", str(rom)
        ], text=True, capture_output=True)
        sys.stdout.write(proc.stdout)
        if proc.stderr:
            sys.stderr.write(proc.stderr)
        if proc.returncode != 0:
            print("FAIL P0 channel type test")
            return 1
        print("PASS P0 channel type test")
        return 0

    rows = []
    for resampler in resamplers:
        resampler_id = RESAMPLERS.index(resampler)
        for freq in freqs:
            if freq < 1 or freq > 12:
                continue
            wav = WAV_DIR / f"se_select_{resampler}_freq{freq}.wav"
            proc = subprocess.run([
                str(RUNNER_BIN), str(rom), "5", str(freq), str(resampler_id),
                "0", "1", "1", "1", "0", "0", "800", str(wav)
            ], text=True, capture_output=True)
            if proc.returncode != 0:
                print(f"FAIL resampler={resampler} freq={freq} rc={proc.returncode} {proc.stderr.strip()}")
                continue
            metrics = parse_metrics(proc.stdout)
            row = {"resampler": resampler, "freq": freq, "wav": wav.name, **metrics}
            rows.append(row)

    if args.cgb_matrix:
        for polyphony in range(3):
            for ch3_volume in (0, 1):
                label = f"poly{polyphony}_ch3v{ch3_volume}"
                wav = WAV_DIR / f"se_select_{label}.wav"
                proc = subprocess.run([
                    str(RUNNER_BIN), str(rom), "4", "1",
                    str(polyphony), str(ch3_volume), "20", "1", "0", "0", "800", str(wav)
                ], text=True, capture_output=True)
                if proc.returncode != 0:
                    print(f"FAIL cgb {label} rc={proc.returncode} {proc.stderr.strip()}")
                    continue
                metrics = parse_metrics(proc.stdout)
                row = {"resampler": label, "freq": 4, "wav": wav.name, **metrics}
                rows.append(row)

    if args.cgb_matrix:
        for stopInterval in (1, 10, 50):
            wav = WAV_DIR / f"se_select_stop_restart_interval{stopInterval}.wav"
            proc = subprocess.run([
                str(RUNNER_BIN), str(rom), "4", "1",
                "0", "1", "1", "1", str(stopInterval), "1", "800", str(wav)
            ], text=True, capture_output=True)
            if proc.returncode == 0:
                metrics = parse_metrics(proc.stdout)
                row = {"resampler": f"stop_restart_{stopInterval}", "freq": 4, "wav": wav.name, **metrics}
                rows.append(row)

    print("\nresampler freq peak rms activeFrames onsetFrame tailFrame activeChannels wav")
    for r in rows:
        print(f"{r['resampler']:7} {r['freq']:4} {r['peak']:0.6f} {r['rms']:0.6f} "
              f"{r['nonSilentFrames']:12.0f} {r['onsetFrame']:10.0f} {r['tailFrame']:9.0f} "
              f"{r.get('activeChannels', 0):14.0f} {r['wav']}")

    report = WAV_DIR / "matrix.txt"
    with report.open("w") as f:
        f.write("resampler freq peak rms nonSilentFrames onsetFrame tailFrame activeChannels wav\n")
        for r in rows:
            f.write(f"{r['resampler']} {r['freq']} {r['peak']} {r['rms']} "
                    f"{r['nonSilentFrames']} {r['onsetFrame']} {r['tailFrame']} "
                    f"{r.get('activeChannels', 0)} {r['wav']}\n")
    print(f"\nWAV: {WAV_DIR}")
    print(f"Report: {report}")


if __name__ == "__main__":
    main()
