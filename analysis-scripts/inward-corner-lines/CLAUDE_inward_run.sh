#!/bin/bash
# CLAUDE_inward_run.sh: scratch run of the inward-corner trial. Not repository code. Never run while a build of
# CLAUDE_inward_trial_bld is in progress. Stages: lib (ninja, one slot), drv (driver), ctl (16 controls, off and on),
# gen (genus_two, off and on), tor (torus), mec (mechanical_feature). Usage: CLAUDE_inward_run.sh STAGE [STAGE...]
set -u
S=/private/tmp/claude-501/s/404426591759/scratchpad
WT=$S/CLAUDE_inward_trial
BLD=$S/CLAUDE_inward_trial_bld
TOOLS=$S/CLAUDE_inward_tools/CLAUDE_trial_tools.py
CHECK=$S/CLAUDE_inward_tools/CLAUDE_trial_check.py
REF=$S/CLAUDE_bounded_138/tools/CLAUDE_bounded_drive.cpp
DATA=$S/CLAUDE_inward_trial_data
BASE=$S/CLAUDE_torus_study/trial/runs/base
OUT=$S/CLAUDE_inward_trial_runs
ART=$OUT/art
NINJA=/opt/homebrew/bin/ninja
CXX=/Library/Developer/CommandLineTools/usr/bin/clang++
SDK=/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk
GMPLIBS="/opt/homebrew/opt/gmp/lib/libgmpxx.dylib /opt/homebrew/opt/gmp/lib/libgmp.dylib"
CAP=240
mkdir -p "$OUT" "$ART"
SUMMARY=$OUT/summary.tsv

# limited SECS NAME PROG ARGS...: runs PROG in its own process group under argv0 NAME; TERM then KILL on timeout.
limited() {
  local secs=$1 name=$2
  shift 2
  perl -e '
    my ($secs, $name) = (shift @ARGV, shift @ARGV);
    my $pid = fork();
    die "fork failed\n" unless defined $pid;
    if ($pid == 0) { setpgrp(0, 0); exec { $ARGV[0] } $name, @ARGV[1 .. $#ARGV] or exit 127; }
    my $timed = 0;
    $SIG{ALRM} = sub { $timed = 1; kill "TERM", -$pid; sleep 3; kill "KILL", -$pid; };
    alarm $secs;
    my $r;
    do { $r = waitpid($pid, 0) } until ($r == $pid || ($r == -1 && $! != 4));
    alarm 0;
    exit 142 if $timed;
    exit 128 + ($? & 127) if ($? & 127);
    exit($? >> 8);
  ' "$secs" "$name" "$@"
}

stage_lib() {
  # One build at a time: the caller checks the slot first. Ninja runs under a CLAUDE_ argv0 with a 1500 s cap.
  limited 1500 CLAUDE_inward_ninja "$NINJA" -C "$BLD" -j2 -k 0 directional_pipeline directional_cli_io directional_core
  local rc=$?
  echo "LIB ninja rc=$rc"
  [ "$rc" = 0 ] || return 1
}

stage_drv() {
  mkdir -p "$OUT/drive"
  python3 -I "$TOOLS" driver-src "$REF" "$WT/src/gui" "$OUT/drive/CLAUDE_inward_drive_src.cpp" || return 1
  local flags
  flags=$(python3 -I "$TOOLS" flags "$BLD/compile_commands.json") || return 1
  (cd "$BLD" && sh -c "$CXX $flags -I$WT/src/cli -I$WT/src/gui -c '$OUT/drive/CLAUDE_inward_drive_src.cpp' -o '$ART/CLAUDE_inward_drive.o'") || return 1
  cp "$BLD/libdirectional_pipeline.a" "$BLD/libdirectional_cli_io.a" "$BLD/libdirectional_core.a" "$ART/" || return 1
  "$CXX" -arch arm64 -isysroot "$SDK" -O3 "$ART/CLAUDE_inward_drive.o" -o "$ART/CLAUDE_inward_drive" \
    "$ART/libdirectional_pipeline.a" "$ART/libdirectional_cli_io.a" "$ART/libdirectional_core.a" $GMPLIBS || return 1
  echo "DRV built $ART/CLAUDE_inward_drive"
}

# run_case STATE SHAPE MODE RATIO REP: STATE is off or on; off unsets the three switches, on sets all three.
run_case() {
  local st=$1 shape=$2 mode=$3 ratio=$4 rep=$5
  local d=$OUT/runs/${st}_${shape}_${mode}_r${ratio}_rep${rep}
  local src=auto
  [ "$mode" = upl ] && src=$DATA/$shape.rawfield
  mkdir -p "$d"
  if [ "$st" = on ]; then
    export CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED=1 CLAUDE_TRIAL_RAIL_CORNER_FACTS=1 CLAUDE_TRIAL_JUNCTION_SECTORS=1 CLAUDE_TRIAL_CENSUS=1 CLAUDE_TRIAL_INWARD_LAUNCH=1 CLAUDE_TRIAL_EDGE_CHORD=1 CLAUDE_TRIAL_RAIL_TREE=1 CLAUDE_TRIAL_CORNER_NODES=1
  else
    unset CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED CLAUDE_TRIAL_RAIL_CORNER_FACTS CLAUDE_TRIAL_JUNCTION_SECTORS CLAUDE_TRIAL_CENSUS CLAUDE_TRIAL_INWARD_LAUNCH CLAUDE_TRIAL_EDGE_CHORD CLAUDE_TRIAL_RAIL_TREE CLAUDE_TRIAL_CORNER_NODES
  fi
  limited "$CAP" CLAUDE_inward_drive "$ART/CLAUDE_inward_drive" "$DATA/$shape.obj" curv "$ratio" 1 0 1 "$d/out" "$src" \
    > "$d/stdout.txt" 2> "$d/stderr.txt"
  local rc=$?
  unset CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED CLAUDE_TRIAL_RAIL_CORNER_FACTS CLAUDE_TRIAL_JUNCTION_SECTORS CLAUDE_TRIAL_CENSUS CLAUDE_TRIAL_INWARD_LAUNCH CLAUDE_TRIAL_EDGE_CHORD CLAUDE_TRIAL_RAIL_TREE CLAUDE_TRIAL_CORNER_NODES
  echo "$rc" > "$d/rc.txt"
  local cls
  cls=$(python3 -I "$TOOLS" classify "$rc" "$d/stdout.txt" "$d/out.quad.obj")
  local chk=-
  case "$cls" in
    PRODUCED*)
      local args=()
      case "$shape" in sphere_prescribed) args+=(--chi 2) ;; torus) args+=(--chi 0) ;; genus_two) args+=(--chi -2) ;; esac
      grep '^CLAUDE_TRIAL_HARD_EDGE' "$d/stderr.txt" | awk '{print $2, $3}' > "$d/hard.txt"
      [ -s "$d/hard.txt" ] && args+=(--hard-edges "$d/hard.txt")
      [ "$mode" = upl ] && args+=(--field "$d/out.field.rawfield")
      chk=$(python3 -I "$CHECK" check --source "$DATA/$shape.obj" --quads "$d/out.quad.obj" "${args[@]}" 2>&1 | tr '\n' ' ')
      ;;
  esac
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$st" "$shape" "$mode" "$ratio" "$rep" "$rc" "$cls" "$chk" >> "$SUMMARY"
  echo "RUN $(basename "$d") rc=$rc $cls"
}

stage_ctl() {
  local dir name shape mode ratio
  for dir in "$BASE"/*/; do
    name=$(basename "$dir")
    case "$name" in torus_*) continue ;; esac
    shape=$(echo "$name" | sed -E 's/_(auto|upl)_r.*//')
    mode=$(echo "$name" | sed -E 's/.*_(auto|upl)_r.*/\1/')
    ratio=$(echo "$name" | sed -E 's/.*_r([0-9.]+)_rep.*/\1/')
    for st in off on; do
      run_case "$st" "$shape" "$mode" "$ratio" 1
      if cmp -s "$OUT/runs/${st}_${shape}_${mode}_r${ratio}_rep1/out.quad.obj" "$dir/out.quad.obj"; then
        echo "CONTROL $st IDENTICAL $name"
      else
        echo "CONTROL $st DIFFERS_OR_MISSING $name"
      fi
    done
  done
}

stage_gen() {
  for mode in auto upl; do
    for st in off on; do run_case "$st" genus_two "$mode" 0.10 1; done
  done
}

stage_tor() {
  for mode in auto upl; do
    for ratio in 0.10 0.20; do
      for rep in 1 2; do run_case on torus "$mode" "$ratio" "$rep"; done
    done
  done
  run_case off torus auto 0.10 1
  run_case off torus upl 0.10 1
}

stage_mec() {
  for mode in auto upl; do
    for st in off on; do run_case "$st" mechanical_feature "$mode" 0.10 1; done
  done
}

for stage in "$@"; do
  case "$stage" in
    lib) stage_lib ;;
    drv) stage_drv ;;
    ctl) stage_ctl ;;
    gen) stage_gen ;;
    tor) stage_tor ;;
    mec) stage_mec ;;
    *) echo "unknown stage $stage"; exit 2 ;;
  esac || { echo "STAGE $stage FAILED"; exit 1; }
done
echo "DONE $*"
