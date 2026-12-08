# TB-EXEC-246 — Chain hard-feature decline execution (2026-12-08 UTC)

## Situation

IN PROGRESS — runtime evidence pending. Do not start TB-REV-246. Root STATUS governs the canonical turn. CB-287 completed; its frozen definition prohibited CB documentation closeout, so the older handoff remains unchanged until TB-246 evidence is verified.

## Background

- Definition: [chain hard-feature decline](Architecture_M6_CP3_DEFN_P13_Chain_Hard_Feature_Decline_20261208.md). [Exact manifest](gates/Architecture_M6_CP3_CB287_TB246_Chain_Hard_Feature_Decline_Exact_Manifest.md) SHA-256 `fa25b75ccb659120506b27abf1b866487c5e5f172fba6ef4f23e3304ac7c1c73`; [case manifest](gates/Architecture_M6_CP3_CB287_TB246_Chain_Hard_Feature_Decline_Slice_Case_Manifest.tsv) SHA-256 `fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984`. Frozen diff `e86c98071310c9ae104d60bf21fc8d9af34fb493ca67cc885a94664f86f4d60b`. Rows 1–79 are byte-identical to TB245.
- CB287 compile run 48124477395, job 147684000412, artifact 16197377154; exact source `656393435c28849af5706f75a27fc9a404e399fe`. ZIP SHA-256 `00f9960a5c5fb8e01810412e1ec1cf2ca143b50958c0a2c2d456e47047fc588b`, manifest `fb337896080fa7d2af270ee338d6a2156dd8991c7e69d29194e59bfe97d1448b`, source archive `c002655f758e2edef45c645d205ac9d29ef77b37de2a128d970530a113795ed1`. All 25 hashes match; three executables have mode 755; GNU Multiple Precision (GMP) linkage; five empty source status files; build/preflight exit 0; compile boundary runtimeExecution=false. Both frozen post blobs match (`b73e98a329962ee65e2034241a6f69c076c86858`, `1f8945dca01a19fb00e44cc77b420f8edd27c823`).
- Inspection snapshot: run 48128550037, job 147698301352, artifact 16196664903, exact commit `f8a5060705b495b0e114f15923cd4620d1fb734d`, ZIP `33bb233f299c7b23b9beba25d482ed9890b9c7f6173fb4b230b440f601fac0f7`, 6358/6358 file checks.
- Prior TB245 result artifact 16187046585, ZIP `a163fd231e83412271c2c0969f786ed6404931d561853ed5ff9272a880b0a6ef`, manifest `f6e0ec9f21aa476e320d5c5803b6dbe789114b478a86f8bd242d7fbd704bd5ab`, 242/242 hashes. Prior 79 PASS and log matches verified. All 81 frozen normalized predictions reproduced locally from prior evidence; this is not runtime execution.

## Assessment

Artifact-only harness [chain_hard_feature_decline_artifact_harness.sh](tools/chain_hard_feature_decline_artifact_harness.sh) is committed at executor `d0c7827cb253e7a0397bdafd2647a881e1e58e71`; blob `aa7dea6de5b9b1dacd5e6874ddccc78da0979a54`; SHA-256 `045f9f8ee0935782bbff8f5ff8b5278e111f2bb913be8638d7a80c59bcb29125`. Shell syntax and embedded Python syntax checks passed; remote blob matches. No product, test or build edits.

Dispatch event `ae0db7c67432e803b8599f8d33d0f83b8501a1ef`; request and mailbox key `m6-cp3-tb-exec-246-runtime`; [run 48129441469](https://github.com/akashskypatel/Directional/actions/runs/48129441469), runtime job 147701679403. Both schema validations and parse succeeded. Runtime job passed executor checkout and harness validation; execution step in progress at last observation. Compile, Drive apply and noop jobs skipped. No runtime verdict yet. Do not dispatch again.

Row 80: `RegionQuadMeshChainHardFeatures.BoundaryRailSquareIsDeclinedAtCornerSides`; prediction `3bf0f591a67841bbb48888aa27302779bf76c7979cc298e9cbcf75683b972081`. Row 81: `RegionQuadMeshChain.SphereChainInputHasNoMandatoryEdgeAndCompletes`; prediction `c7e6c0265f11efe30ee1db0c43b6db0e58e496c2ffd7dff764cff1765c62fc99`. No registered tests or production acceptance. Membership 1215; stable 67/17/50, debt1/deferred81; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; TB213 RED; route B open.

## Recommendation — resume this same turn

1. Read STATUS and set Resumed at, preserving Started at. Read this report and the frozen authority. Do not begin the successor.
2. Observe the existing run through `.workflow-mailbox/m6-cp3-tb-exec-246-runtime/latest.json` on the `workflow-mailbox` ref. Verify the run, event/source, terminal conclusions and artifact inventory. Download result and harness/wrapper logs once. No rebuild, repair, re-pin or rerun merely because the mailbox is pending.
3. Independently verify outer ZIP and all internal checksums, raw logs, each exact test filter, one RUN/OK/PASS per executed row, normalized predictions and resource records. Require preflight/postflight true and compile/configure/relink/repair/benchmark false; no unexecuted rows for success. Apply STOP routing in the exact manifest for any mismatch; row 80 PASS with log-only mismatch is a prediction defect. No silent re-pin.
4. Replace this WIP report with verified results. Update handoff, TODO, CHANGELOG and regression tracker coherently using the Drive patch process. Preserve frozen counts and no registration/promotion. Independent review owns acceptance.
5. Remove the temporary snapshot marker `.agents/connector-triggers/source-snapshot/tb-exec-246-20261208.txt` through the authorized cleanup manifest after terminal evidence is verified. Retain dispatcher and request slot; no workflow YAML change. Verify hygiene and final STATUS as last repository mutation. Do not start TB-REV-246.

Procedural deviations: initial connector reads preceded the snapshot-mode selection; corrected by verifying the exact snapshot before harness preparation. Initial instruction retrieval preceded the timer initialization; the earlier response boundary controls. Some initial checklist reads were incomplete. Local document drift audit: zero errors, three existing size warnings (handoff, orientation, roadmap). Tool-call ledger unavailable after context compaction. No uncommitted semantic edits.
