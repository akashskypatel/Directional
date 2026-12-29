#!/bin/bash
# CLAUDE_solver_one.sh ARM MESH RATIO FIELD DIR [STUB] [EXACT]   (scratch only)
# ARM: ref = unmodified 478fd7a2b driver (product 32 weight bits, exact); ex48 / ex32 = exact square maps at 48 / 32
# weight bits; bn48 / bn32 = binary64 square maps for every region (one refinement step) at 48 / 32 weight bits, timing
# arms without the snap probe; bn48s / bn32s = the same with CLAUDE_SQMAP_SNAP=1 (statistics; the probe adds one residual pass).
# STUB=1 sets CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED=1 (torus). EXACT=1 (snap arms only) adds the exact-solution error probe.
set -u
ARM="${1:?arm}"; MESH="${2:?mesh}"; RATIO="${3:?ratio}"; FIELD="${4:?field}"; DIR="${5:?dir}"; STUB="${6:-0}"; EXACT="${7:-0}"
ROOT=/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region
COMMON="CLAUDE_FIX_A=1 CLAUDE_FIX_P=1 CLAUDE_BOUNDED_MODE=wide CLAUDE_FIX_U2=1 CLAUDE_TF_TANGENT=1 CLAUDE_TRIAL_RAIL_CORNER_FACTS=1 CLAUDE_BOUNDED_R2=1 CLAUDE_OPEN_RIM_CHAIN=1 CLAUDE_STAGE_TIMES=1"
[ "$STUB" = 1 ] && COMMON="$COMMON CLAUDE_TRIAL_OFFER_CHAIN_ON_REJECTED=1"
DRV=$ROOT/bin/CLAUDE_driver_work
case "$ARM" in
  ref)  DRV=$ROOT/bin/CLAUDE_driver_ref; ENVSET="" ;;
  ex48) ENVSET="$COMMON CLAUDE_SQMAP_WEIGHT_BITS=48 CLAUDE_SQMAP_TIME=1" ;;
  ex32) ENVSET="$COMMON CLAUDE_SQMAP_WEIGHT_BITS=32 CLAUDE_SQMAP_TIME=1" ;;
  bn48) ENVSET="$COMMON CLAUDE_SQMAP_WEIGHT_BITS=48 CLAUDE_SQMAP_ALWAYS_BINARY64=1 CLAUDE_SQMAP_TIME=1" ;;
  bn32) ENVSET="$COMMON CLAUDE_SQMAP_WEIGHT_BITS=32 CLAUDE_SQMAP_ALWAYS_BINARY64=1 CLAUDE_SQMAP_TIME=1" ;;
  bn48s) ENVSET="$COMMON CLAUDE_SQMAP_WEIGHT_BITS=48 CLAUDE_SQMAP_ALWAYS_BINARY64=1 CLAUDE_SQMAP_TIME=1 CLAUDE_SQMAP_SNAP=1" ;;
  bn32s) ENVSET="$COMMON CLAUDE_SQMAP_WEIGHT_BITS=32 CLAUDE_SQMAP_ALWAYS_BINARY64=1 CLAUDE_SQMAP_TIME=1 CLAUDE_SQMAP_SNAP=1" ;;
  *) echo "CLAUDE_RUN_FAIL arm $ARM" >&2; exit 2 ;;
esac
[ "$EXACT" = 1 ] && ENVSET="$ENVSET CLAUDE_SQMAP_SNAP_EXACT=1"
[ -x "$DRV" ] || { echo "CLAUDE_RUN_FAIL no driver $DRV" >&2; exit 1; }
mkdir -p "$DIR" || exit 1
env $ENVSET perl -e 'alarm 1200; exec @ARGV' "$DRV" "$MESH" curv "$RATIO" 1 0 1 "$DIR/out" "$FIELD" \
  > "$DIR/stdout.txt" 2> "$DIR/stderr.txt"
echo "rc=$?" > "$DIR/rc.txt"
grep -h '^RESULT' "$DIR/stdout.txt" | head -1
