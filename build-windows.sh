#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT_DIR"

EXECUTABLE_NAME="Botis"
SDL2_DIR="${SDL2_DIR:-$ROOT_DIR/build/deps/SDL2}"
VULKAN_DIR="${VULKAN_DIR:-$ROOT_DIR/build/deps/Vulkan}"
LIBRASHADER_SRC_DIR="${LIBRASHADER_SRC_DIR:-$ROOT_DIR/deps/librashader}"
LIBRASHADER_DIR="${LIBRASHADER_DIR:-$ROOT_DIR/build/deps/librashader}"

CLEAN_BUILD=0
case "${1:-}" in
    "") ;;
    --clean) CLEAN_BUILD=1 ;;
    --help|-h)
        printf 'Usage: [BITS=64|32|all] %s [--clean]\n' "${0##*/}"
        printf '  BITS=64 (default): build %s64.exe\n' "$EXECUTABLE_NAME"
        printf '  BITS=32:           build %s32.exe\n' "$EXECUTABLE_NAME"
        printf '  BITS=all:          build both %s64.exe and %s32.exe\n' "$EXECUTABLE_NAME" "$EXECUTABLE_NAME"
        printf '  --clean:           clear selected Windows object cache(s) and executable(s) before building.\n'
        exit 0
        ;;
    *)
        printf 'Unknown option: %s\nUsage: [BITS=64|32|all] %s [--clean]\n' "$1" "${0##*/}" >&2
        exit 2
        ;;
esac
if (($# > 1)); then
    printf 'Usage: [BITS=64|32|all] %s [--clean]\n' "${0##*/}" >&2
    exit 2
fi

BITS="${BITS:-64}"
case "$BITS" in
    64|32|all) ;;
    *)
        printf 'Unsupported BITS: %s (expected 64, 32, or all)\n' "$BITS" >&2
        exit 2
        ;;
esac

TILE_RENDERER="${TILE_RENDERER:-RENDERER_LARGE_DRAW}"
if [[ "$TILE_RENDERER" != RENDERER_LARGE_DRAW ]]; then
    printf 'Unsupported TILE_RENDERER: %s. Only RENDERER_LARGE_DRAW is supported.\n' \
        "$TILE_RENDERER" >&2
    exit 2
fi

JOBS="${JOBS:-}"
if [[ -z "$JOBS" ]]; then
    if command -v nproc >/dev/null 2>&1; then
        JOBS="$(nproc)"
    else
        JOBS=1
    fi
fi

if [[ ! "$JOBS" =~ ^[1-9][0-9]*$ ]]; then
    printf 'JOBS must be a positive integer (got: %s)\n' "$JOBS" >&2
    exit 2
fi

check_tools() {
    local tools=(make sha256sum zstd)
    if [[ "$BITS" == 64 || "$BITS" == all ]]; then
        tools+=(
            x86_64-w64-mingw32-gcc x86_64-w64-mingw32-g++ x86_64-w64-mingw32-cpp
            x86_64-w64-mingw32-as x86_64-w64-mingw32-objcopy x86_64-w64-mingw32-windres
        )
    fi
    if [[ "$BITS" == 32 || "$BITS" == all ]]; then
        tools+=(
            i686-w64-mingw32-gcc i686-w64-mingw32-g++ i686-w64-mingw32-cpp
            i686-w64-mingw32-as i686-w64-mingw32-objcopy i686-w64-mingw32-windres
        )
    fi

    local missing=()
    local tool
    for tool in "${tools[@]}"; do
        if ! command -v "$tool" >/dev/null 2>&1; then
            missing+=("$tool")
        fi
    done

    if ((${#missing[@]} > 0)); then
        printf 'Missing build tools:\n' >&2
        printf '  %s\n' "${missing[@]}" >&2
        printf 'Install the prerequisites described in INSTALL_PC.md.\n' >&2
        exit 1
    fi
}

ensure_librashader() {
    local arch="$1"
    local archive="$LIBRASHADER_SRC_DIR/lib/$arch/liblibrashader_capi.a.zst"
    local header="$LIBRASHADER_SRC_DIR/include/librashader.h"
    local out_lib="$LIBRASHADER_DIR/lib/$arch/liblibrashader_capi.a"
    local out_header="$LIBRASHADER_DIR/include/librashader.h"

    if [[ ! -f "$archive" || ! -f "$header" ]]; then
        printf 'Missing vendored librashader file(s) in %s\n' "$LIBRASHADER_SRC_DIR" >&2
        exit 1
    fi

    mkdir -p "$LIBRASHADER_DIR/include" "$LIBRASHADER_DIR/lib/$arch"
    if [[ ! -f "$out_header" || "$header" -nt "$out_header" ]]; then
        cp -f "$header" "$out_header"
    fi
    if [[ ! -f "$out_lib" || "$archive" -nt "$out_lib" ]]; then
        zstd -dc "$archive" > "$out_lib.tmp"
        mv -f "$out_lib.tmp" "$out_lib"
    fi
}

check_windows_deps() {
    local target_arch="$1"
    if [[ ! -f "$SDL2_DIR/$target_arch/lib/libSDL2.a" || ! -f "$VULKAN_DIR/$target_arch/lib/libvulkan-1.dll.a" ]]; then
        printf 'Missing Windows SDK dependencies for %s in %s / %s.\n' "$target_arch" "$SDL2_DIR" "$VULKAN_DIR" >&2
        printf 'Run ./build-all.sh once to download/populate Windows dependencies.\n' >&2
        exit 1
    fi
}

cache_fingerprint() {
    local width="$1"
    local target_os="$2"
    local target_arch="x86_64-w64-mingw32"
    if [[ "$width" == 32 ]]; then
        target_arch="i686-w64-mingw32"
    fi
    local prefix="${target_arch}-"
    local tools=("${prefix}gcc" "${prefix}cpp" "${prefix}as" "${prefix}objcopy" "${prefix}windres")

    {
        printf 'target=winwsl\nwidth=%s\ntarget_os=%s\n' "$width" "$target_os"
        printf 'renderer=%s\nDINFO=%s\nLTO=%s\nO_LEVEL=%s\n' \
            "$TILE_RENDERER" "${DINFO:-0}" "${LTO:-0}" "${O_LEVEL:-2}"
        printf 'CFLAGS=%s\nCPPFLAGS=%s\nASFLAGS=%s\nLDFLAGS=%s\n' \
            "${CFLAGS:-}" "${CPPFLAGS:-}" "${ASFLAGS:-}" "${LDFLAGS:-}"

        for tool in "${tools[@]}"; do
            printf '\n[%s]\n' "$tool"
            command -v "$tool"
            "$tool" --version | sed -n '1p'
        done

        local sdk="$SDL2_DIR/$target_arch"
        sha256sum "$sdk/lib/libSDL2.a" "$sdk/lib/libSDL2main.a" \
            "$VULKAN_DIR/$target_arch/lib/libvulkan-1.dll.a"
        find "$sdk/include" "$VULKAN_DIR/include" -type f -print0 \
            | sort -z | xargs -0 sha256sum

        sha256sum "$ROOT_DIR/Makefile" "$ROOT_DIR"/*.mk "$ROOT_DIR/charmap.txt"
        find "$ROOT_DIR/tools" -type f \
            \( -name '*.c' -o -name '*.cpp' -o -name '*.h' -o -name Makefile \) -print0 \
            | sort -z | xargs -0 sha256sum
    } | sha256sum | awk '{print $1}'
}

build_windows() {
    local is64bit="$1"
    local width="$2"
    local target_os=WINDOWS
    local renderer="$TILE_RENDERER"
    local dinfo="${DINFO:-0}"
    local mode=release
    local executable="$ROOT_DIR/${EXECUTABLE_NAME}${width}.exe"
    local object_dir
    local config_stamp
    local fingerprint

    if [[ "$dinfo" == 1 ]]; then
        mode=debug
    fi
    object_dir="$ROOT_DIR/build/pc$width/$target_os/$renderer/$mode"
    config_stamp="$object_dir/.build-config"

    if [[ "$CLEAN_BUILD" == 1 ]]; then
        printf 'Clearing %s-bit Windows object cache and executable.\n' "$width"
        rm -rf -- "$object_dir"
        rm -f -- "$executable"
    fi

    printf '\n==> Building winwsl %s-bit\n' "$width"
    fingerprint="$(cache_fingerprint "$width" "$target_os")"
    if [[ -d "$object_dir" ]]; then
        if [[ ! -f "$config_stamp" ]] || [[ "$(<"$config_stamp")" != "$fingerprint" ]]; then
            printf 'Build configuration changed; invalidating %s-bit %s cache.\n' "$width" "$target_os"
            rm -rf -- "$object_dir"
            rm -f -- "$executable"
        fi
    fi
    mkdir -p "$object_dir"
    printf '%s\n' "$fingerprint" > "$config_stamp"

    if ! make -j"$JOBS" "IS64BIT=$is64bit" "TILE_RENDERER=$renderer" "DINFO=$dinfo" "LTO=${LTO:-0}" \
        "SDL2_DIR=$SDL2_DIR" "VULKAN_DIR=$VULKAN_DIR" "LIBRASHADER_DIR=$LIBRASHADER_DIR" winwsl; then
        rm -f -- "$executable"
        return 1
    fi
}

check_tools

if [[ "$BITS" == 64 || "$BITS" == all ]]; then
    check_windows_deps x86_64-w64-mingw32
    # librashader replaced by native lcd_perfect Vulkan pipeline
    build_windows 1 64
fi

if [[ "$BITS" == 32 || "$BITS" == all ]]; then
    check_windows_deps i686-w64-mingw32
    # librashader replaced by native lcd_perfect Vulkan pipeline
    build_windows 0 32
fi

printf '\nWindows build(s) completed:\n'
if [[ "$BITS" == 64 || "$BITS" == all ]]; then
    printf '  %s64.exe\n' "$EXECUTABLE_NAME"
fi
if [[ "$BITS" == 32 || "$BITS" == all ]]; then
    printf '  %s32.exe\n' "$EXECUTABLE_NAME"
fi
