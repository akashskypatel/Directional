#!/bin/bash
# CLAUDE_ab_run.sh ARM MESH RATIO FIELD TAG (scratch only, round 17 A/B of the rim rule).
# ARM: ref = unmodified 478fd7a2b driver with no switches (product default, reference column only);
#      A = exact unchained rim (CHAIN_RIM unset); B = option (iv) 20 deg + rim-loop guard; C = option (iv) 10 deg + guard;
#      Bnog = option (iv) 20 deg without the guard (safeguard off test).
# Every non-ref arm uses the same common settings (the iv_run.sh set); only the rim rule differs.
# FIELD = auto or a rawfield path. Outputs: runs/ab/TAG/ (stdout, stderr, out.*, rc.txt, time.txt).
set -u
ARM="${1:?arm}"; MESH="${2:?mesh}"; RATIO="${3:?ratio}"; FIELD="${4:?field}"; TAG="${5:?tag}"
ROOT=/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region
DIR=$ROOT/runs/ab/$TAG
COMMON="CLAUDE_CHAIN_BALANCE=1 CLAUDE_CHAIN_VALIDATE=1 CLAUDE_SQMAP_ALWAYS_BINARY64=1 CLAUDE_SQMAP_WEIGHT_BITS=48 CLAUDE_SQMAP_TIME=1 CLAUDE_FIX_A=1 CLAUDE_FIX_P=1 CLAUDE_BOUNDED_MODE=wide CLAUDE_FIX_U2=1 CLAUDE_TF_TANGENT=1 CLAUDE_TRIAL_RAIL_CORNER_FACTS=1 CLAUDE_TRIAL_CORNER_REPORT=1 CLAUDE_BOUNDED_R2=1 CLAUDE_OPEN_RIM_CHAIN=1 CLAUDE_STAGE_TIMES=1"
case "$ARM" in
  ref)  DRV=$ROOT/bin/CLAUDE_driver_ref; ENVSET="" ;;
  A)    DRV=$ROOT/bin/CLAUDE_driver_work; ENVSET="$COMMON CLAUDE_CHAIN_RULE_TRACE=1" ;;
  B)    DRV=$ROOT/bin/CLAUDE_driver_work; ENVSET="$COMMON CLAUDE_CHAIN_RIM=1 CLAUDE_CHAIN_RULE=iv CLAUDE_CHAIN_GUARD=1 CLAUDE_CHAIN_RULE_TRACE=1" ;;
  C)    DRV=$ROOT/bin/CLAUDE_driver_work; ENVSET="$COMMON CLAUDE_CHAIN_RIM=1 CLAUDE_CHAIN_RULE=iv CLAUDE_CHAIN_BEND_DEG=10 CLAUDE_CHAIN_GUARD=1 CLAUDE_CHAIN_RULE_TRACE=1" ;;
  Bnog) DRV=$ROOT/bin/CLAUDE_driver_work; ENVSET="$COMMON CLAUDE_CHAIN_RIM=1 CLAUDE_CHAIN_RULE=iv CLAUDE_CHAIN_RULE_TRACE=1" ;;
  *) echo "CLAUDE_RUN_FAIL arm" >&2; exit 2 ;;
esac
[ -x "$DRV" ] || { echo "CLAUDE_RUN_FAIL no driver $DRV" >&2; exit 1; }
mkdir -p "$DIR" || exit 1
start=$(date +%s)
env $ENVSET perl -e 'alarm 1500; exec @ARGV' "$DRV" "$MESH" curv "$RATIO" 1 0 1 "$DIR/out" "$FIELD" \
  > "$DIR/stdout.txt" 2> "$DIR/stderr.txt"
rc=$?
echo "rc=$rc" > "$DIR/rc.txt"
echo "seconds=$(( $(date +%s) - start ))" > "$DIR/time.txt"
echo "$TAG arm=$ARM rc=$rc $(grep -h '^RESULT' "$DIR/stdout.txt" | head -1)"
