# M6-CP3-DEFN-P13-A5-WEDGE-REGION-OWNER-VERIFICATION

Frozen by `M6-CP3-TB-REV-248-R1`, 2026-12-09 UTC. This completes the Review Agent's corrective definition. **Next is CB-290 implementation/build, not another discovery or definition turn.** Product/test source remains unchanged in this Review; the exact diff is an unapplied planning artifact.

## 1. Problem, owner and limits

[BE-1 in the adversarial review](Architecture_M6_CP3_TB_REV_248_R1_Adversarial_Review_20261209.md#be-1--p1-a5-occurrence-region-ownership-is-not-independently-established) identifies one missing independent A0→A5 predicate. `SurfaceProductVerifier::verify_records` validates wedge support/sheet records, then dereferences `occurrence.topologyRegion` without checking that it exists in the supplied A0 authority or owns all wedge faces. A different existing region can survive on a seam-free occurrence; a larger-extent typed ID can throw; an empty binding/sheet pair can satisfy the current union check.

This repairs the independent verifier only. The existing A5 producer already checks each face's region in `binding_for_row`, rejects empty wedges, and publishes `cell.sourceTopologyRegion` with the wedge. Frozen M6 R2 (`Architecture_M6_Frozen_Definitions.md`, R2 corner-wedge contract) requires a wedge within one topology region/chart component. CB-290 implements only the region portion; chart/component ownership is BE-2's separate boundary.

The owner remains A0's immutable `SourceTopologyRegions`. A5 records are claims to verify, not an alternative authority. Do not infer ownership from a face row number, output ordinal, coordinate, representative face, hash, or a single sample in a multi-binding wedge.

## 2. Exact predicate and refusal

Place the check **after** the existing `a5:wedge-bindings` support/sheet check succeeds and **before** `sourceAuthority.region(occurrence->topologyRegion)`.

All three conditions are required:

1. `occurrence.topologyRegion.index()` is in `sourceAuthority.regions()`, and that indexed region's typed ID equals the claimed owner.
2. `occurrence.cornerWedgeBindings` is nonempty.
3. Every binding resolves by exact face topology to an A0 row, and `sourceAuthority.region_for_row(row)` equals the occurrence owner.

Use short-circuit evaluation before indexing; use the already checked immutable row/region authority. Do not scan the entire source, construct chart graphs, mutate A0/A5/A6/A7, add a new identity type, or change certificates or projections.

Failure is exactly one added occurrence finding at this boundary:

| Field | Frozen value |
|---|---|
| code | `VerificationFailureCode::SourceIncidenceMismatch` |
| locus.stage | `VerificationStage::A5` |
| locus.site | `a5:wedge-region-owner` |
| locus.cell | mutated occurrence ID's `cell()` |
| locus.occurrence | exact mutated occurrence ID |
| locus.relation / locus.quotientClass | empty |

Continue to the next occurrence on failure. Existing malformed source/support/sheet failures retain their current precedence and sites. Overall `VerificationReport` sorting/deduplication and independent later-stage checks remain unchanged. The frozen negative witnesses establish a sole complete finding, not merely `verified()==false`.

**RA-28b is preserved:** the selected representative face for an edge/vertex support may be outside the occurrence wedge. Never add `point.face`/`placement.selectedFace` membership in the wedge or owner region. A valid HardRail quotient class can contain occurrences from different regions; the predicate is per occurrence, not one region per class.

## 3. Complete frozen witnesses and discriminating assertions

All baselines use existing producer fixtures and `make_m6cp2_verification_fixture`; they construct A5, A6 and A7 and require independent verification to succeed before a record-view mutation. Negative mutations do not rewrite the production fixture or teach the oracle to agree with the changed record. The fifth witness uses an actual cross-region HardRail class, not invented adjacency.

| New exact filter, under `M6CP3` | Producer and mutation | Independent discriminator / counterfactual |
|---|---|---|
| `VerifierRejectsOccurrenceRegionOwnerMismatch` | `overlap_fixture`: two real disconnected regions; select a nonempty seam-free occurrence, verify all original bindings' real owner, change only its owner to another existing A0 region. | Complete singleton finding. Reverse occurrence storage and require identical findings. A range-only check or trusting the producer fails. |
| `VerifierRejectsOutOfRangeOccurrenceRegionOwner` | `square_fixture`; create a typed ID using a larger extent whose index is this A0 authority's region count; change only occurrence owner. | `ASSERT_NO_THROW` plus exact singleton finding. An unchecked `.at()` or owner equality without bound protection fails. |
| `VerifierRejectsEmptyCornerWedgeAuthority` | `square_fixture`; require original nonempty bindings/sheets, then clear both on a seam-free occurrence. | Exact singleton finding. Empty-union equality or vacuous all-of semantics without nonempty evidence fails. |
| `VerifierPreservesRegionBindingUnderSourceFacePermutation` | Regenerate the actual square and the existing reversed-face-square fixture through all producers. | Prove source rows changed and both products verify; compare sorted multisets of `(SourceSupport, TopologyRegionId, sorted wedge face topologies)` with multiplicity. No row number may enter the owner decision. This proves only the owner/wedge/support relationship, not full occurrence-ID source invariance. |
| `VerifierRejectsForeignRegionAfterValidWedgeBinding` | `hard_rail_fixture`; select actual A6 members with equal exact support and different existing A0 regions. Independently establish donor face incidence/row owner/sheet. Append its foreign binding after all original valid bindings and update only the derived sheet union. | Preserve a valid first binding and prove every original binding belonged to the victim owner; support/sheet validation still passes. Exact singleton owner finding kills a first-binding-only check. Certified cross-region quotient membership itself stays legal. |

Existing CP2 hard-rail positive paths and representative-scope test remain in the 14 appended controls. No new fixture definition or synthetic sheet relabelling is permitted. If a declared fixture precondition fails, preserve that evidence and return to Review; do not substitute a different test or weaken assertions inside CB/TB.

No counterfactual mutant was executed in this Review. The complete patch was independently checked statically against current types, producer origins and verifier readers, and `git apply --check` passes. Compilation and all new runtime expectations are prospective.

## 4. Exact implementation and test surface

Apply the [frozen two-file diff](Architecture_M6_CP3_CB290_P13_A5_Wedge_Region_Owner_Verification_Exact.diff), **16,984 bytes**, SHA-256 `b80eef21f0b4b78b611f13a8d6a1b3331f861ed2f33941165c52355ba6f4b700`. The [exact manifest](gates/Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Exact_Manifest.md) supplies both pre/post Git blobs, execution authority and control-plane constraints. The diff adds **19 product lines** and **301 appended test lines** with zero deletions; the existing test file is a byte-identical prefix.

The [prospective selector](gates/Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Slice_Case_Manifest.tsv) has **105 exact rows**, 23,465 bytes, SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`. Its complete first 19,672 bytes are the entire accepted TB248 86-row selector (SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`), followed by 12 existing M6CP2 tests, two existing A5 controls and five new tests. Owning binaries: 66 compiled API, 10 completion, 29 producer cases. No required-green selector or membership changes.

The implementation turn can mechanically adapt `.agents/Directional/tools/source_grid_authority_binding_artifact_harness.sh` into `.agents/Directional/tools/a5_wedge_region_owner_artifact_harness.sh` under the exact manifest. Only package/source/archive binding becomes concrete after the build. No new workflow, test semantics, diagnostic fallback or runtime repair is authorized by that control-plane allowance.

## 5. Narrow execution and acceptance sequence

- **CB-290:** apply the exact diff; prove source blobs; compile/package the three named targets with GMP and GMPXX and `runtimeExecution=false`; preserve immutable package metadata. No Directional executable, benchmark or generated runtime discovery. Record a long-running build ID and end the turn instead of waiting.
- **TB-EXEC-249:** use only that immutable package and the 105-row selector; each exact filter runs in a fresh process. All 86 inherited normalized logs must match actual TB248 artifact bytes; the 19 appended rows are unpredicted exact assertion results. Preserve inventories/logs, report every RED and do not repair/rebuild/rerun semantically within TB.
- **TB-REV-249:** independently review only BE-1's corrected boundary and the carried controls. Accepting this slice does not accept all A5 authority, A7 lineage, PhaseFront identity, source-grid eligibility, ISO-2, CP3 or production.

A changed old diagnostic, missing selected test, malformed package, fixture-precondition failure or unexpected source drift is a stop to Review. No arbitrary runtime cutoff, full-gate run or registration is added.

## 6. Later obligations and unchanged acceptance

BE-2 chart/component verification; BE-3a A7 region/chart/sheet projection; BE-3b A6 equivalence authority then A7 projection; BE-4 PhaseFront semantic identity; BE-5 source-grid eligibility are separate future definitions and bounded CB/TB/REV sequences. Handoff and TODO own the complete ordered sequence. M7 degradation and isolation-seam inventory/consumption remain distinct.

BD-1 remains accepted for supplied source-topology row binding only. TB248 86/86 and 82/82 inherited matches, CP2 491/491, TB220 strict 1127/1127, TB221 prospective, stable 67/17/50, debt1/deferred81, membership1215, TB213 RED, route B open and production `accepted=false` are unchanged. These static findings do not increment accepted-green regression accounting.

## 7. Exact next turn

```text
NEXT_TURN: M6-CP3-CB-290-P13-A5-WEDGE-REGION-OWNER-VERIFICATION
Owner: Implementation Agent; one Code + Build turn, no Directional runtime.
Authority: TB-REV-248-R1 BE-1 and the completed DEFN-P13-A5-WEDGE-REGION-OWNER-VERIFICATION; exact diff and CB290/TB249 manifest in .agents/Directional.
Do: apply only the frozen two-file diff (SHA-256 b80eef21f0b4b78b611f13a8d6a1b3331f861ed2f33941165c52355ba6f4b700); add the 19-line A5 wedge-region ownership check and append its five tests. Preserve existing support/sheet refusal precedence. Require an existing A0 owner, a nonempty wedge, and that every binding's actual A0 region equals the occurrence owner before region() is called.
Verify: exact pre/post blobs and unchanged old test-source prefix; compile/package directional_compiled_api_tests, directional_surface_cell_completion_tests and directional_surface_cell_producer_tests with GMP/GMPXX and runtimeExecution=false. Prepare only the mechanically adapted immutable TB249 harness specified in the exact manifest.
Falsifiers frozen: different existing region; out-of-range owner without exception; empty bindings plus empty sheets; genuine source-face row permutation positive; foreign-region binding appended after valid bindings. Exact negative finding: A5 / SourceIncidenceMismatch / a5:wedge-region-owner, with the mutated cell/occurrence and no relation/quotient locus.
STOP: unexpected source drift, missing fixture preconditions or compile failure returns to Review; do not redesign the patch or weaken assertions. If compilation is long-running, record the run ID and end the turn rather than wait.
Next: M6-CP3-TB-EXEC-249 runs only the frozen 105-case immutable slice (86 inherited + 14 existing controls + 5 new tests); then M6-CP3-TB-REV-249 adjudicates BE-1 only.
Preserve: BD-1 scoped acceptance, TB248 86/86 and 82/82 inherited matches, CP2 491/491, TB220 strict 1127/1127, stable 67/17/50, membership 1215, TB213 RED and production accepted=false.
Out of scope: chart/component verification, A7 lineage/equivalence repair, PhaseFront vertex/quad identities, source-grid eligibility, HF-2/ISO-2, M7 degradation, test registration, full-gate or production promotion. Do not require representative point.face/selectedFace membership in the wedge or a single region across a HardRail quotient class.
```
