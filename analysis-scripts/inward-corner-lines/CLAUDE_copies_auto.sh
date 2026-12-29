#!/bin/bash
# CLAUDE_copies_auto.sh NAME SOURCE_DIR RATIO OUTDIR: one auto-field run and independent check (scratch).
set -u
S=/private/tmp/claude-501/s/404426591759/scratchpad
ART=$S/CLAUDE_inward_trial_runs/art
name=$1; src=$2; ratio=$3; d=$4
mkdir -p "$d"
env CLAUDE_TRIAL_CORNER_NODES=1 CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED=1 CLAUDE_TRIAL_RAIL_CORNER_FACTS=1 CLAUDE_TRIAL_JUNCTION_SECTORS=1 CLAUDE_TRIAL_CENSUS=1 CLAUDE_TRIAL_INWARD_LAUNCH=1 CLAUDE_TRIAL_EDGE_CHORD=1 CLAUDE_TRIAL_RAIL_TREE=1 CLAUDE_TRIAL_CHOICE=1 CLAUDE_FIX_P=1 CLAUDE_REASON_SITE=1 \
  timeout 240 "$ART/CLAUDE_inward_drive" "$src/genus_two.obj" curv "$ratio" 1 0 1 "$d/out" auto > "$d/stdout.txt" 2> "$d/stderr.txt"
rc=$?
res=$(grep -a '^RESULT' "$d/stdout.txt" | cut -c1-120)
grep -a '^CLAUDE_TRIAL_HARD_EDGE' "$d/stderr.txt" | awk '{print $2, $3}' > "$d/hard.txt"
args=(--chi -2)
[ -s "$d/hard.txt" ] && args+=(--hard-edges "$d/hard.txt")
if [ -f "$d/out.quad.obj" ]; then
  python3 -I $S/CLAUDE_inward_tools/CLAUDE_trial_check.py check --source "$src/genus_two.obj" --quads "$d/out.quad.obj" "${args[@]}" --field "$d/out.field.rawfield" > "$d/check.txt" 2>&1
  verdict=$(grep '^VERDICT' "$d/check.txt")
  fails=$(grep '^GATE' "$d/check.txt" | grep -c FAIL)
  echo "$name ratio=$ratio rc=$rc $res | $verdict gate_fails=$fails"
else
  echo "$name ratio=$ratio rc=$rc $res | NO MESH"
fi
