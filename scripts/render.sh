#!/usr/bin/env bash
# Stream raw frames to the encoder. Render excerpts on the full subtitle clock.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
mode=${1:-film}
assets=${2:-assets}
fps=24
start=0
duration=107
case "$mode" in
  film) width=1920; height=1080; name=Fidayda_Ankara_Seymenleri ;;
  quick) width=960; height=540; name=preview ;;
  smoke) width=640; height=360; start=38; duration=2; name=chorus ;;
  *) echo 'Expected film, quick, or smoke' >&2; exit 2 ;;
esac
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-8}
output="$root/build/$name.mp4"
tmp=$(mktemp -d "$root/build/render.XXXXXXXX")
trap 'rm -f "$tmp/movie.mp4"; rmdir "$tmp"' EXIT
cd "$assets"
for item in Fidayda.ass Fidayda.flac cue.dat; do
  if [[ ! -s "$item" ]]; then echo "Missing $item in $PWD" >&2; exit 1; fi
done
filter="setpts=PTS+$start/TB,scale=iw:ih:out_color_matrix=bt709,format=yuv420p,ass=Fidayda.ass,settb=1/$fps,setpts=N"
"$root/build/film" "$width" "$height" "$fps" "$((fps*start))" "$((fps*(start+duration)))" | \
  ffmpeg -v error -nostdin -y -filter_threads 2 -f rawvideo -video_size "${width}x${height}" \
  -pixel_format rgb24 -framerate "$fps" -i pipe:0 \
  -ss "$start" -t "$duration" -i Fidayda.flac -map 0:v:0 -map 1:a:0 \
  -vf "$filter" -r "$fps" -fps_mode cfr -colorspace bt709 -color_primaries bt709 -color_trc bt709 \
  -c:v libx264 -preset veryfast -threads 4 -crf 18 -g 48 -c:a aac -b:a 224k \
  -movflags +faststart -metadata title='Fidayda • Ankara Seğmenleri' "$tmp/movie.mp4"
python3 "$root/tests/check.py" --video "$tmp/movie.mp4" "$width" "$height" "$duration"
mv "$tmp/movie.mp4" "$output"
echo "$output"
