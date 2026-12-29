#!/bin/bash
# CLAUDE_vase_build.sh TAG   TAG: work = CLAUDE_vase_region/src (prototype + region trial, 48 weight bits, probe);
# ref = CLAUDE_vase_region/src_ref478 (unmodified 478fd7a2b archive). Static libraries, ninja -j2, capped at 1500 s.
# Any failing step exits 1 with CLAUDE_BUILD_FAIL on stderr; the exit code is real.
set -u
TAG="${1:-}"
ROOT=/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region
case "$TAG" in
  work) SRC=$ROOT/src ;;
  ref) SRC=$ROOT/src_ref478 ;;
  *) echo "CLAUDE_BUILD_FAIL bad tag" >&2; exit 2 ;;
esac
BLD=$ROOT/bld_$TAG; BIN=$ROOT/bin; LOGS=$ROOT/logs
SDK=/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk
CXX=/Library/Developer/CommandLineTools/usr/bin/clang++
CLOSED=/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_closed/bld/CMakeCache.txt
DRVSRC=$ROOT/tools/CLAUDE_bounded_drive.cpp
CAP=1500
GMPLIBS="/opt/homebrew/opt/gmp/lib/libgmpxx.dylib /opt/homebrew/opt/gmp/lib/libgmp.dylib"
fail() { echo "CLAUDE_BUILD_FAIL $TAG: $1" >&2; exit 1; }
mkdir -p "$BIN" "$LOGS" || fail "mkdir"
if [ ! -f "$BLD/CMakeCache.txt" ]; then
  CC=$(grep '^CMAKE_C_COMPILER:' "$CLOSED" | cut -d= -f2); [ -n "$CC" ] || CC=/Library/Developer/CommandLineTools/usr/bin/clang
  cmake -S "$SRC" -B "$BLD" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DCMAKE_CXX_COMPILER="$CXX" -DCMAKE_C_COMPILER="$CC" -DCMAKE_OSX_SYSROOT="$SDK" \
    -DBUILD_SHARED_LIBS=OFF -DDIRECTIONAL_ENABLE_GMP=ON -DGMP_ROOT=/opt/homebrew/opt/gmp \
    -DDIRECTIONAL_BUILD_CLI=ON -DDIRECTIONAL_BUILD_GUI=OFF -DDIRECTIONAL_BUILD_TESTS=OFF \
    -DDIRECTIONAL_BUILD_BENCHMARKS=OFF -DDIRECTIONAL_BUILD_FUZZERS=OFF \
    -DDIRECTIONAL_ENABLE_CUDSS=OFF -DDIRECTIONAL_ENABLE_PARDISO=OFF -DDIRECTIONAL_ENABLE_SUITESPARSE=OFF \
    -DDIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED=OFF -DDIRECTIONAL_SANITIZE_THREAD=OFF \
    -DDIRECTIONAL_WARNINGS_AS_ERRORS=OFF -DBUILD_PYTHON=OFF -DBUILD_TUTORIALS=OFF \
    > "$LOGS/CLAUDE_configure_$TAG.log" 2>&1 || fail "configure (logs/CLAUDE_configure_$TAG.log)"
fi
perl -e 'alarm shift @ARGV; exec @ARGV' "$CAP" ninja -k 0 -C "$BLD" -j2 directional_cli > "$LOGS/CLAUDE_build_$TAG.log" 2>&1
rc=$?
[ "$rc" -eq 0 ] || fail "ninja exit $rc (cap $CAP s; logs/CLAUDE_build_$TAG.log)"
mkdir -p "$BIN/${TAG}_libs" || fail "libs dir"
for lib in libdirectional_pipeline.a libdirectional_cli_io.a libdirectional_core.a; do
  [ -f "$BLD/$lib" ] || fail "missing $lib"
  cp "$BLD/$lib" "$BIN/${TAG}_libs/" || fail "copy $lib"
done
for f in GuiBackend.cpp GuiField.cpp GuiRemesh.cpp RemeshRunMapping.cpp; do [ -f "$SRC/src/gui/$f" ] || fail "missing src/gui/$f"; done
DRVCOPY=$BIN/CLAUDE_driver_src_$TAG.cpp
python3 -I - "$DRVSRC" "$DRVCOPY" "$SRC/src/gui" <<'PY' || fail "driver copy"
import sys
src, dst, gui = sys.argv[1:4]
text = open(src).read()
old = '/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_bounded_trace/src/src/gui'
assert text.count(old) >= 1, "gui prefix not found"
text = text.replace(old, gui)
assert 'CLAUDE_bounded_trace/src' not in text
open(dst, 'w').write(text)
PY
FLAGS=$(python3 -I - "$BLD/compile_commands.json" <<'PY'
import json, shlex, sys
for entry in json.load(open(sys.argv[1])):
    if entry['file'].endswith('src/pipeline/RemeshPipeline.cpp'):
        args = shlex.split(entry['command'])
        out, skip = [], False
        for a in args[1:]:
            if skip:
                skip = False
                continue
            if a in ('-o', '-MT', '-MF', '-MQ'):
                skip = True
                continue
            if a in ('-c', '-MD', '-MMD') or a.endswith('RemeshPipeline.cpp') or a.endswith('.o'):
                continue
            out.append(a)
        print(' '.join(shlex.quote(a) for a in out))
        break
PY
) || fail "flags"
[ -n "$FLAGS" ] || fail "no compile command for RemeshPipeline.cpp"
(cd "$BLD" && eval "$CXX $FLAGS -I$SRC/src/cli -I$SRC/src/gui -c $DRVCOPY -o $BIN/CLAUDE_driver_$TAG.o") > "$LOGS/CLAUDE_driver_compile_$TAG.log" 2>&1 || fail "driver compile (logs/CLAUDE_driver_compile_$TAG.log)"
$CXX -arch arm64 -isysroot "$SDK" -O3 "$BIN/CLAUDE_driver_$TAG.o" -o "$BIN/CLAUDE_driver_$TAG" \
  "$BIN/${TAG}_libs/libdirectional_pipeline.a" "$BIN/${TAG}_libs/libdirectional_cli_io.a" \
  "$BIN/${TAG}_libs/libdirectional_core.a" $GMPLIBS > "$LOGS/CLAUDE_link_$TAG.log" 2>&1 || fail "driver link (logs/CLAUDE_link_$TAG.log)"
echo "CLAUDE_BUILD_OK $TAG"
