#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT_DIR"

export DINFO=1
export PERF_LOG="${PERF_LOG:-1}"
export EXECUTABLE_NAME="botisdebug"
./build-linux.sh "$@"
if [[ -f "$ROOT_DIR/botisdebug64" ]]; then
    mv -f "$ROOT_DIR/botisdebug64" "$ROOT_DIR/botisdebug"
fi
