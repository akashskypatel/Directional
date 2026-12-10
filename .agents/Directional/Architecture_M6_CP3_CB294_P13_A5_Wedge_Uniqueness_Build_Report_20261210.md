# M6-CP3-CB-294 — BF-2a wedge uniqueness build record

2026-12-10 UTC. **IN PROGRESS: exact semantic patch applied; compile/package-only CI queued.** No compile success, package identity, harness finalization or runtime result is claimed.

## Applied source

- Authority: [DEFN](Architecture_M6_CP3_DEFN_P13_A5_Wedge_Uniqueness_20261210.md), [exact manifest](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Exact_Manifest.md).
- Immutable pre-source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`; entry beacon `88407e925850f1cca94b887d3d30f5887a94b4b3`. Before application all 533 semantic path/mode/blob entries matched the pin exactly; no workflow/dependency drift.
- Exact patch `b70ecf72d981af65e45893c1ff0638b5f2dabe6b50e6d9ca002765b42f949b29`, 25,241 UTF-8 bytes. SHA-256 implementation verified against the standard abc vector. Exact forward and reverse replay passed with full context and counts; both original SHA-256/size and both resultant SHA-256/size matched the manifest. Full earlier test file is a byte-identical prefix.
- Applied source `7a646b59a8535d291a41be10082ccbb7683916bd`, tree `dc64ee32364c8c019f4d2af49f92c7772ba8cd52`. Returned Git tree verified exact path/mode/blob changes before commit; branch advanced via a non-forced expected-head update. Published compare against immutable pre-source confirms only +465/-0 semantic lines in these two paths:

| Path | Preimage Git blob | Postimage Git blob | Delta |
|---|---|---|---|
| src/pipeline/RemeshPipeline.cpp | 2838a37efe31430550e30abda348b6594f8303f9 | 4556b2e95fd052af2a21638f4a1f64cf3b0e9f9d | +18/-0 |
| tests/SurfaceCellTransitionQuotientTests.cpp | cba653d25145928b672dcf7bb76de399209fff4b | fbe3ba85136484615ba87e386130f546d96530d6 | +447/-0 |

Selector SHA-256, exact 122-row prefix, 127 unique row/identity/filter assignments (66 API, 10 completion, 51 producer), frozen inheritance JSON hash, all 122 mappings and ordered normalized hash digest verified against frozen inputs. This is a static authority check, **not** a new re-derivation from the original TB252 raw logs.

## Compile dispatch and resume

| Field | Exact value |
|---|---|
| Dispatcher event | `3d901ac985a164520404f45ba56d88770f2a8fe0` |
| Run | [48472100917](https://github.com/akashskypatel/Directional/actions/runs/48472100917), observed queued |
| Request blob | f5b5f2f6b3bae9e43c73ddcaffe3cba540046de8 |
| Mailbox key | m6-cp3-cb-294-compile, ref workflow-mailbox |
| Targets | directional_compiled_api_tests, directional_surface_cell_completion_tests, directional_surface_cell_producer_tests |
| Configuration | Existing reusable compile workflow: GMP ON, generated GMP/GMPXX link evidence, PRE_TEST; fixed reusable cache schema; no runtime |
| Package, source archive, executor/harness | Pending actual evidence |

Resume the same turn; do not reapply the patch, redispatch, or advance to TB. Verify terminal mailbox/run/job and actual package including archive SHA/PAX identity, all non-self checksums, exact inventory/modes/gitlinks/dependencies, preflight/compile exits, GMP/GMPXX, and no runtime. Reopen original TB252 result 16354933901 (run 48448343840) and independently rederive all 122 actual raw/normalized predictions, ordered digest, row82 and the original 117-predicted/5-unpredicted partition; preserve exact source/selector authority. Verify all 127 test bodies statically. Bind `tools/a5_wedge_uniqueness_artifact_harness.sh` only under DEFN §5, using actual CB294 package/source identities and frozen predecessor normalization/classification. Verify syntax, authority checks and exact adaptation before marking CB294 complete. Stop on mismatch or failure; no repair or assertion change. Full documentation drift audit remains due before formal closeout; the resume note preserves all existing durable headings and the same authorized NEXT_TURN.

No Directional runtime, discovery, benchmark, registration, promotion, workflow infrastructure or dependency edit. BF-2a remains unaccepted pending separate TB-EXEC-253 and TB-REV-253; BF-2b and BG-1 and all other carried obligations remain separate. Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.
