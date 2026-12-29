#!/bin/bash
# CLAUDE_iv_batch.sh (scratch, round 17 task 2): sequential vase runs, one at a time (8 GB machine). Log: runs/iv/CLAUDE_batch_stdout.txt
set -u
ROOT=/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region
cd "$ROOT" || exit 1
mkdir -p "$ROOT/runs/iv" || exit 1
for spec in "iv_010 0.10 iv" "iv_005 0.05 iv" "iv_020 0.20 iv" "prod_010 0.10 product" "iv_010_rep 0.10 iv"; do
  set -- $spec
  echo "CLAUDE_IV_START tag=$1 ratio=$2 rule=$3 utc=$(date -u +%H:%M:%S)"
  bash "$ROOT/tools/CLAUDE_iv_run.sh" "$1" "$2" "$3"
  echo "CLAUDE_IV_DONE tag=$1 utc=$(date -u +%H:%M:%S)"
done
echo CLAUDE_IV_BATCH_DONE
