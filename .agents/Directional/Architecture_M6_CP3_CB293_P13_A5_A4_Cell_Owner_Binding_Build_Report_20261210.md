# M6-CP3-CB-293 — actual A4 cell-owner binding build report

2026-12-10 UTC. **IN PROGRESS; exact source committed, compile/package CI running. No Directional runtime. BF-1 unaccepted.**

## Exact applied source

- [Frozen manifest](gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Exact_Manifest.md) and [approved definition review](Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Adversarial_Review_20261210.md).
- Pinned pre-source `07ceb5695e6e805e33e50ee5700c614da8065b49`; entry beacon `16ed4244cfc2fd93fb2fe269615dd8d75b34841c`. The 533 semantic Git entries (path/mode/blob, excluding .agents and CHANGELOG/STATUS/TODO) were identical to the pin before application.
- Verified patch exactly 39,160 UTF-8 bytes, SHA-256 `bcf91bf1a0ea1e4ee92af1c0defedb294ee8ec1dfef0c4a744a7f440e7822463`, Git blob `a9ec21a305c12dfdbf9754c66e0ada66071fcd02`. Connector-side byte-level forward and reverse replay verified context and all hunk counts; SHA-1 and SHA-256 implementations checked against standard abc vectors. All three exact pre/post Git blobs independently computed. Returned Git tree checked before commit; exact semantic delta verified after publication.
- Source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`; tree `eebd1b6f1ecff42761e7192a619899a0f929ee2e`. Only three prescribed semantic paths changed:

| Path | Preimage | Postimage | Delta |
|---|---|---|---|
| include/directional/pipeline/RemeshPipeline.h | ae207321e45ffb32ed346c0fac3a29bc690285fb | ef5bf099ae77d15cd9237454ce63e926910ec8c0 | +14/-4 |
| src/pipeline/RemeshPipeline.cpp | 141e748c32155c808df033a9a620c1e5d5765fdb | 2838a37efe31430550e30abda348b6594f8303f9 | +93/-8 |
| tests/SurfaceCellTransitionQuotientTests.cpp | 2923c2774c1568c88140df6941c0d9094e2f5911 | cba653d25145928b672dcf7bb76de399209fff4b | +468/-15 |

Prospective case TSV independently checked: 26,656 bytes, SHA-256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`; exact prior header+117 rows (25,827 bytes, SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`), 122 unique filters, 66 API/10 completion/46 producer. Unregistered.

## Compile request and resume authority

Dispatcher event `618dad814081c6fefea4f5795fe00cf22914df90`; [run 48444187187](https://github.com/akashskypatel/Directional/actions/runs/48444187187) observed in_progress. Mailbox key `m6-cp3-cb-293-compile` on `workflow-mailbox` only. Durable dispatcher request targets exactly directional_compiled_api_tests, directional_surface_cell_completion_tests, directional_surface_cell_producer_tests; unchanged reusable compile workflow, durable cache key, GMP ON/GMPXX and PRE_TEST configuration. Actual exit/link/package evidence is pending. No local compile, runtime, discovery or benchmarks. No temporary repository files or modified workflows.

**Resume this same CB, not a successor.** Do not reapply or redispatch. Open terminal mailbox/run and exact package. Verify archive bytes and Git inventory against pinned source, 25-entry non-self checksum manifest, source statuses, compiled target order, GMP/GMPXX evidence and PRE_TEST, and static symbols for the 122 filters. Reopen original TB251 result 16343474438, run 48421613650; independently verify ZIP/355-entry manifest, raw and normalized hashes, receipt, all 117 actual inherited predictions (including the four formerly unpredicted). Adapt the existing executable a5_chart_component_artifact_harness.sh mechanically, preserving normalizer, resources, runner, inventory/dependency checks and failure classification, and pin actual new package/source hashes and old source/result. Freeze executor commit and harness digest. Do not claim the package or harness is verified before completing these steps; do not execute Directional runtime in CB. Then update report, handoff, TODO and CHANGELOG, audit and close CB before independent TB-EXEC-252 and TB-REV-252.

## Preserved state

BE-1/BE-2a/BE-2b/BD-1 scoped; ISO-1 early refusal only. BF-1 runtime/review pending; BF-2, BG-1, BE-3/4/5, HF-2/ISO-2 and M7 separate. Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false. No full gate, registration, activation, or promotion.

## Partial closeout

Entry beacon published; source and dispatcher commits verified; no temporary state or workflow changes. Handoff and TODO retain the same canonical CB and resume pins. No durable heading removed. Full candidate-tree document drift audit and immutable package/harness verification remain due at formal CB closeout.
