#!/usr/bin/env bash
# Rebuild the soundtrack without changing the published performance in assets/.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$root/build/audio"
cd "$root/build/audio"
export OPENBLAS_NUM_THREADS="${OPENBLAS_NUM_THREADS:-1}"
python3 "$root/audio/vocals.py"
python3 "$root/audio/saz.py"
python3 "$root/audio/mix.py"
ffmpeg -nostdin -v error -y -i mix.wav -c:a flac Fidayda.flac
python3 "$root/tests/check.py" .
