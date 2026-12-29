#!/bin/bash
# CLAUDE_mesh_auto.sh: scratch runs of the auto-field genus_two mesh at 0.10 and 0.20, twice each, with the independent checker.
set -u
S=/private/tmp/claude-501/s/404426591759/scratchpad
ART=$S/CLAUDE_inward_trial_runs/art
OUT=$S/CLAUDE_inward_trial_runs/runs
DATA=$S/CLAUDE_inward_trial_data
TOOLS=$S/CLAUDE_inward_tools/CLAUDE_trial_tools.py
CHECK=$S/CLAUDE_inward_tools/CLAUDE_trial_check.py
MESHES=$S/CLAUDE_inward_trial/meshes
mkdir -p "$MESHES"
for ratio in 0.10 0.20; do
  for rep in 1 2; do
    d=$OUT/mesh_auto_r${ratio}_rep${rep}
    mkdir -p "$d"
    env CLAUDE_TRIAL_CORNER_NODES=1 CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED=1 CLAUDE_TRIAL_RAIL_CORNER_FACTS=1 CLAUDE_TRIAL_JUNCTION_SECTORS=1 CLAUDE_TRIAL_CENSUS=1 CLAUDE_TRIAL_INWARD_LAUNCH=1 CLAUDE_TRIAL_EDGE_CHORD=1 CLAUDE_TRIAL_RAIL_TREE=1 CLAUDE_TRIAL_CHOICE=1 CLAUDE_FIX_P=1 CLAUDE_REASON_SITE=1 \
      timeout 240 "$ART/CLAUDE_inward_drive" "$DATA/genus_two.obj" curv "$ratio" 1 0 1 "$d/out" auto > "$d/stdout.txt" 2> "$d/stderr.txt"
    rc=$?
    echo "$rc" > "$d/rc.txt"
    cls=$(python3 -I "$TOOLS" classify "$rc" "$d/stdout.txt" "$d/out.quad.obj")
    grep -a '^CLAUDE_TRIAL_HARD_EDGE' "$d/stderr.txt" | awk '{print $2, $3}' > "$d/hard.txt"
    args=(--chi -2)
    [ -s "$d/hard.txt" ] && args+=(--hard-edges "$d/hard.txt")
    chk=$(python3 -I "$CHECK" check --source "$DATA/genus_two.obj" --quads "$d/out.quad.obj" "${args[@]}" --field "$d/out.field.rawfield" 2>&1)
    echo "RUN ratio=$ratio rep=$rep rc=$rc class=$cls"
    echo "$chk" > "$d/check.txt"
    if [ -f "$d/out.quad.obj" ]; then cp "$d/out.quad.obj" "$MESHES/genus_two_auto_r${ratio}_rep${rep}.quad.obj"; fi
  done
  if cmp -s "$OUT/mesh_auto_r${ratio}_rep1/out.quad.obj" "$OUT/mesh_auto_r${ratio}_rep2/out.quad.obj"; then echo "BYTES ratio=$ratio IDENTICAL"; else echo "BYTES ratio=$ratio DIFFER"; fi
done
echo ALLDONE
