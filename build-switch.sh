#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT_DIR"

SWITCH_DEPS_DIR="${SWITCH_DEPS_DIR:-$ROOT_DIR/build/deps/switch}"
SWITCH_VULKAN_DIR="${SWITCH_VULKAN_DIR:-$ROOT_DIR/deps/switch-vulkan}"
LIBRASHADER_SRC_DIR="${LIBRASHADER_SRC_DIR:-$ROOT_DIR/deps/librashader}"
LIBRASHADER_DIR="${LIBRASHADER_DIR:-$ROOT_DIR/build/deps/librashader}"
DOWNLOAD_TMP=""
cleanup() {
    if [[ -n "$DOWNLOAD_TMP" ]]; then
        rm -rf -- "$DOWNLOAD_TMP"
    fi
}
trap cleanup EXIT

CLEAN_BUILD=0
DEPS_ONLY=0
PERF_LOG=0
LTO="${LTO:-0}"
for arg in "$@"; do
    case "$arg" in
        --clean) CLEAN_BUILD=1 ;;
        --deps-only) DEPS_ONLY=1 ;;
        --perf) PERF_LOG=1 ;;
        --lto) LTO=1 ;;
        --help|-h)
            printf 'Usage: %s [--clean] [--deps-only] [--perf]\n' "${0##*/}"
            printf '  --clean: clear Switch object cache and NRO before building.\n'
            printf '  --deps-only: fetch Switch toolchain/libs into build/deps/switch without compiling.\n'
            printf '  --perf: build separate Botis-perf.nro with per-subsystem timing logs.\n'
            exit 0
            ;;
        *)
            printf 'Unknown option: %s\n' "$arg" >&2
            exit 2
            ;;
    esac
done

JOBS="${JOBS:-}"
if [[ -z "$JOBS" ]]; then
    if command -v nproc >/dev/null 2>&1; then
        JOBS="$(nproc)"
    else
        JOBS=1
    fi
fi

for tool in make gcc g++ curl sha256sum zstd tar python3; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        printf 'Missing host tool: %s\n' "$tool" >&2
        exit 1
    fi
done

if [[ ! -f "$SWITCH_VULKAN_DIR/lib/libvulkan.a.zst" || ! -f "$SWITCH_VULKAN_DIR/include/vulkan/vulkan.h" ]]; then
    printf 'Missing staged Switch Vulkan SDK in %s\n' "$SWITCH_VULKAN_DIR" >&2
    exit 1
fi

DEVKITPRO_STAGE="$SWITCH_DEPS_DIR/opt/devkitpro"
SWITCH_VULKAN_LIB_STAGE="$SWITCH_DEPS_DIR/vulkan/lib"

ensure_switch_vulkan() {
    local out_lib="$SWITCH_VULKAN_LIB_STAGE/libvulkan.a"
    local src_zst="$SWITCH_VULKAN_DIR/lib/libvulkan.a.zst"
    if [[ ! -f "$out_lib" || "$src_zst" -nt "$out_lib" ]]; then
        mkdir -p "$SWITCH_VULKAN_LIB_STAGE"
        printf 'Extracting Switch Vulkan static library...\n'
        zstd -d -f -q "$src_zst" -o "$out_lib"
    fi
}

ensure_switch_deps() {
    local marker="$SWITCH_DEPS_DIR/.ready"
    if [[ -f "$marker" \
        && -x "$DEVKITPRO_STAGE/devkitA64/bin/aarch64-none-elf-gcc" \
        && -x "$DEVKITPRO_STAGE/tools/bin/elf2nro" \
        && -x "$DEVKITPRO_STAGE/tools/bin/nacptool" \
        && -f "$DEVKITPRO_STAGE/libnx/lib/libnx.a" \
        && -f "$DEVKITPRO_STAGE/portlibs/switch/lib/libSDL2.a" \
        && -f "$DEVKITPRO_STAGE/portlibs/switch/lib/libexpat.a" \
        && -f "$DEVKITPRO_STAGE/portlibs/switch/lib/libz.a" \
        && -f "$DEVKITPRO_STAGE/portlibs/switch/lib/libzstd.a" ]]; then
        return
    fi

    DOWNLOAD_TMP="$(mktemp -d)"
    mkdir -p "$SWITCH_DEPS_DIR"

    local linux_db="$DOWNLOAD_TMP/dkp-linux.db"
    local libs_db="$DOWNLOAD_TMP/dkp-libs.db"
    local curl_ua="pacman/6.0.2 (Linux x86_64) libalpm/13.0.2"
    printf 'Fetching devkitPro package databases...\n'
    curl -A "$curl_ua" --fail --location --silent --show-error \
        "https://pkg.devkitpro.org/packages/linux/x86_64/dkp-linux.db" --output "$linux_db"
    curl -A "$curl_ua" --fail --location --silent --show-error \
        "https://pkg.devkitpro.org/packages/dkp-libs.db" --output "$libs_db"

    resolve_and_fetch() {
        local db_file="$1"
        local base_url="$2"
        local pkg_name="$3"
        local info
        info="$(python3 - "$db_file" "$pkg_name" <<'PY'
import sys, tarfile
db_path, target = sys.argv[1], sys.argv[2]
target_low = target.lower()
names = []
with tarfile.open(db_path, "r:*") as tf:
    for m in tf.getmembers():
        if not m.name.endswith("/desc"):
            continue
        data = tf.extractfile(m).read().decode("utf-8", errors="replace").splitlines()
        fields = {}
        cur = None
        for line in data:
            if line.startswith("%") and line.endswith("%"):
                cur = line.strip("%")
                fields[cur] = []
            elif cur and line.strip():
                fields[cur].append(line.strip())
        name = fields.get("NAME", [""])[0]
        if name:
            names.append(name)
        if name.lower() == target_low:
            print(fields["FILENAME"][0], fields["SHA256SUM"][0])
            sys.exit(0)
matches = [n for n in names if target_low.replace("switch-", "") in n.lower()]
sys.stderr.write(f"Candidates for {target}: {', '.join(sorted(matches)[:15])}\n")
sys.exit(1)
PY
)" || {
            printf 'Package %s not found in %s\n' "$pkg_name" "$db_file" >&2
            return 1
        }

        local filename expected_sha archive
        filename="${info%% *}"
        expected_sha="${info##* }"
        archive="$DOWNLOAD_TMP/$filename"
        printf 'Downloading %s (%s)...\n' "$pkg_name" "$filename"
        curl -A "$curl_ua" --fail --location --silent --show-error "$base_url/$filename" --output "$archive"
        if ! printf '%s  %s\n' "$expected_sha" "$archive" | sha256sum --check --status; then
            printf 'Checksum verification failed for %s\n' "$filename" >&2
            return 1
        fi
        tar --zstd -xf "$archive" -C "$SWITCH_DEPS_DIR" --exclude='.BUILDINFO' --exclude='.MTREE' --exclude='.PKGINFO'
    }

    local linux_url="https://pkg.devkitpro.org/packages/linux/x86_64"
    local libs_url="https://pkg.devkitpro.org/packages"

    for pkg in devkita64-binutils devkita64-gcc switch-tools; do
        resolve_and_fetch "$linux_db" "$linux_url" "$pkg"
    done
    for pkg in devkita64-newlib libnx switch-sdl2 switch-libexpat switch-zlib switch-libzstd; do
        resolve_and_fetch "$libs_db" "$libs_url" "$pkg"
    done

    touch "$marker"
    rm -rf -- "$DOWNLOAD_TMP"
    DOWNLOAD_TMP=""
    printf 'Switch dependencies ready in %s\n' "$SWITCH_DEPS_DIR"
}

ensure_librashader_switch() {
    local src_hdr="$LIBRASHADER_SRC_DIR/include/librashader.h"
    local dst_hdr="$LIBRASHADER_DIR/include/librashader.h"
    local src_zst="$LIBRASHADER_SRC_DIR/lib/switch/liblibrashader_capi.a.zst"
    local out_lib="$LIBRASHADER_DIR/lib/switch/liblibrashader_capi.a"

    if [[ ! -f "$src_hdr" || ! -f "$src_zst" ]]; then
        printf 'Missing staged Switch librashader dependency in %s\n' "$LIBRASHADER_SRC_DIR" >&2
        exit 1
    fi
    if [[ ! -f "$dst_hdr" || "$src_hdr" -nt "$dst_hdr" ]]; then
        mkdir -p "$LIBRASHADER_DIR/include"
        cp -a "$src_hdr" "$dst_hdr"
    fi
    if [[ ! -f "$out_lib" || "$src_zst" -nt "$out_lib" ]]; then
        mkdir -p "$LIBRASHADER_DIR/lib/switch"
        printf 'Extracting Switch librashader static library...\n'
        zstd -d -f -q "$src_zst" -o "$out_lib"
    fi
}

ensure_switch_deps
ensure_switch_vulkan
# librashader replaced by native lcd_perfect Vulkan pipeline

if [[ "$DEPS_ONLY" -eq 1 ]]; then
    exit 0
fi

if [[ "$CLEAN_BUILD" -eq 1 ]]; then
    rm -rf "$ROOT_DIR/build/switch64" "$ROOT_DIR/Botis64.elf" "$ROOT_DIR/Botis.nacp" "$ROOT_DIR/Botis.nro"
fi

export DEVKITPRO="$DEVKITPRO_STAGE"
exec make switch -j"$JOBS" \
    PERF_LOG="$PERF_LOG" \
    LTO="$LTO" \
    SWITCH_DEPS_DIR="$SWITCH_DEPS_DIR" \
    SWITCH_VULKAN_DIR="$SWITCH_VULKAN_DIR" \
    LIBRASHADER_DIR="$LIBRASHADER_DIR"
