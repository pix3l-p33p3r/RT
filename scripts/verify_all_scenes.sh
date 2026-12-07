#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

echo "=== 1. Norminette ==="
if norminette Image Material Matrix Objects Parallel Transformation gpu libft parsing \
  camera.c cleanup.c help.c launcher.c launcher_scan.c launcher_draw.c launcher_ui.c launcher_opt.c audio.c audio_synth.c audio_song.c audio_song2.c controls.c hud.c hud_sys.c main.c main.h mouse.c pick.c raytrace.c raytrace_utils.c \
  vector.c vector1.c vector2.c | grep -v ': OK!'; then
  exit 1
fi
echo "Norminette: 100% OK"

echo "=== 2. Build + 8 Unit Tests ==="
make re >/dev/null
make mt >/dev/null
for t in tests/test_*.c; do
  bin="${t%.c}"
  gcc -Wall -Wextra -Werror -std=gnu11 -Ofast -o "$bin" "$t" -lm
  "$bin" >/dev/null
  rm -f "$bin"
done
echo "All 8 unit tests: OK"

echo "=== 3. Smoke-test all .rt scenes (CPU 20 threads) ==="
RT_MAX_FRAMES=1 ./rt scenes/scene1.rt >/dev/null
count=0
for f in scenes/*.rt; do
  RT_MAX_FRAMES=1 ./rt-mt "$f" >/dev/null
  count=$((count + 1))
done
echo "All $count scenes rendered cleanly on CPU (exit 0)"
