# M6-CP3-TB-REV-249-R1 — adversarial code, design and architecture review

2026-12-09 UTC. **Retain BE-1's scoped acceptance. The complete A5 verification boundary remains incomplete.** The 19-line owner predicate and five tests establish the contract that TB-REV-249 actually accepted. They do not establish which A4 cell owns an otherwise authentic wedge, or that the wedge is a complete ordered fan. Those are separate correctness obligations before semantic identity publication.

The next definition work is completed within this review. The immediate implementation assignment is **M6-CP3-CB-291-P13-A5-CHART-BINDING-VERIFICATION**: bind the actual chart inputs and independently compare each wedge binding's exact typed chart. Full component identity, A4 cell binding, fan validity, A7 projections and output identity remain separate turns. An input-forwarding-only patch is not a useful behavioral slice because the existing verifier never consumes valid hard features for chart decisions.

## Architecture and exact review authority

Pipeline B constructs deterministic, source-attached pure quads without global coordinate integration. A4 owns accepted cells, A5 their corner/side occurrences, A6 certified equivalence and A7 geometry; A8 checks the actual immutable products independently. `DESIGN.md` §§5, 6.2, 7.3, 8–10 and the frozen M6 R2 definitions require actual source/cell ownership, exact typed identity and complete lineage. A consistent collection of copied labels is insufficient. The existing architecture is appropriate; the missing checks belong at its established producer-to-verifier boundaries.

Origin was fetched first. The clean configured branch was fast-forwarded from `1566a020f` to reviewed head `7565bb340`; the entry beacon changes only `STATUS`. Semantic source is `c60253ba3ead46c09b92105c20246639de80c39e`. `review_check.py authority` confirms that it is an ancestor with no code/build/test/fixture drift. The packaged source independently matches all 443 current files on those surfaces. Static findings below therefore apply to the executed package, not a later implementation.

### Independently rederived primary evidence

[Recomputed receipt](evidence/Architecture_M6_CP3_TB_REV_249_R1_Recomputed_Evidence_20261209.json). The original artifacts remain the runtime authority. This review ran no Directional executable, compiler, new test, benchmark, mutant or CI job.

| Evidence | Independently checked result |
|---|---|
| CB290 package `16240304248`, run `48210918663` | 42,132,347 bytes; ZIP SHA-256 `b0af5ec7fb23a3c5bd4133347cab5a0451b9f16f547196e20fab8f9aec709793`; 25/25 manifest entries, exact coverage. GMP/GMPXX metadata and `runtimeExecution=false` retained. |
| TB249 result `16241733867`, run `48213697563` | 779,600 bytes; ZIP SHA-256 `2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d`; 304/304 manifest entries, exact coverage. |
| TB248 result `16232438478` | 751,881 bytes; ZIP SHA-256 `53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d`; 262/262 entries, exact coverage. Reopened the prior downloaded archive and verified its bytes. |
| TB249 selections | 105 distinct sequential identities, each exactly one RUN/OK/PASSED, no skip, zero process and GNU resource exits. 66 API / 10 completion / 29 producer cases. |
| Inherited execution | 86/86 actual TB248 raw logs independently normalized and compared with TB249 actual logs and prediction files. Only frozen CRLF and numeric Google Test timings normalized. No predictions exist for the 19 appended rows. |
| Frozen selector | 23,465 bytes, SHA-256 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`; complete 19,672-byte TB248 prefix is exact, SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`. |
| Source and immutability | Source archive SHA-256 `d2c11cd982642750518f632d91399f8c5cba3b5d9cc8df5ba592bf860e3152b6`; PAX commit matches; 1,701 archived files independently match the inventory; 443/443 live product files match archived bytes. Pre/post inventories are identical. |
| Exact change | Only +19 lines in `RemeshPipeline.cpp` and +301 in `SurfaceCellTransitionQuotientTests.cpp`; original 597,343-byte test prefix retained. Frozen patch SHA-256 `b80eef21f0b4b78b611f13a8d6a1b3331f861ed2f33941165c52355ba6f4b700`; reverse application check succeeds. |

The workflow mailbox was read on `workflow-mailbox` and matches source, run, request event and result artifact. Row82 retains the scoped torus early refusal at CornerSides, `unsupported-arc-kind`, region 0, with no admission/products. It is not evidence of sheet discrimination. No full gate, registration, timing improvement or production acceptance is inferred.

## What REV-249 proves correctly

`SurfaceProductVerifier::verify_records` at `RemeshPipeline.cpp:8334–8355` checks actual region-vector membership before dereference, explicitly rejects an empty wedge, and inspects every face binding. Short-circuit evaluation makes the out-of-range path safe. `SourceTopologyRegions::make` at `SurfaceCellTracing.cpp:9498–9573` establishes dense IDs, unique topology and total region binding, so canonical face lookup is adequate for this elementary predicate.

The five witnesses are non-vacuous on their stated scope:

| Witness | Supported conclusion and limit |
|---|---|
| Wrong existing owner | The unchanged producer wedge belongs to its original A0 region; changing only the region yields the exact singleton A5 / SourceIncidenceMismatch / `a5:wedge-region-owner` finding. Record reversal preserves the full finding. |
| Out-of-range owner | An ID valid for a larger extent is outside this A0 object; verification refuses without exception at the exact owner locus. Constructibility is not membership. |
| Empty wedge and sheets | Clearing both exposes the old empty-equals-empty sheet projection. The new owner guard rejects it after a verified, nonempty baseline. |
| Source-face row permutation | Both square source rows genuinely move; products are rebuilt and support/owner/wedge-topology multisets compare with multiplicity. This is not full occurrence identity or multi-region permutation evidence. |
| Foreign binding after a valid prefix | Actual same-support, different-region quotient members supply a real foreign binding. Original bindings remain intact and the sheet union is updated, so the owner guard must inspect beyond the first face. The fixture has hard rails, but the test does not independently assert relation kind. |

The complete singleton findings compare all locus fields, including absent relation and quotient-class fields. Fourteen older controls pass. Earlier support/sheet precedence is supported by code placement and the older individual falsifiers; no simultaneous-mutant execution is claimed.

Retain both exclusions: representative `point.face`/`placement.selectedFace` need not lie inside the wedge, and a certified HardRail quotient class may contain occurrences from different regions. Neither is a repair for the findings below.

## New substantive findings

### BF-1 — P1: an authentic wedge can be attributed to the wrong A4 cell

**Missing relationship:** the occurrence's claimed region is checked against its claimed wedge, but neither is checked against the actual A4 cell named by `OccurrenceId::cell()`.

The A4 `SurfacePhaseFrontCell` carries the authoritative `id` and `sourceTopologyRegion` (`SurfaceCellTracing.h:2108–2118`). The A5 `SurfaceOccurrenceCell` carries IDs/cycles/sides but no independently bound A4 owner (`RemeshPipeline.h:846–861`). The verifier takes A0 and A5/A6/A7, with no A4 product (`1634–1641`). In contrast, the A5 producer resolves the actual cell region at `RemeshPipeline.cpp:4248–4253` and publishes its wedge/region at `4673–4678`.

**Concrete falsifier, statically derived:** use the real same-support/different-region pair that executed TB249 row105 already establishes. Retain the victim's ID, point, support, placement and all A6/A7 records; copy the donor's complete tuple `topologyRegion`, `chartComponent`, `cornerWedgeBindings`, `cornerWedgeSheets`, `cornerWedgeIsolation`. Every copied face, sheet, region and seam remains authentic and incident to the identical support. The existing A5 checks pass, and no later verifier partition reads these occurrence fields. This predicts acceptance of the splice from complete control flow; it is not a newly executed mutant.

The splice violates the actual cell-interior fan and canonical corner ownership in `Architecture_M6_Frozen_Definitions.md:4904,4923,4935`. Exact chart/component equality also accepts this authentic donor tuple, so BE-2 cannot discharge BF-1. Later A7 set checks are not a substitute for binding the A5 occurrence to its cell.

**Bounded owner:** `DEFN-P13-A5-A4-CELL-OWNER-BINDING`, followed by its own CB/TB/REV. The adapter already has the immutable `SurfacePhaseFrontProduct` at `RemeshPipeline.cpp:9287,9302,9439`. Supply that product or a constrained cell-owner view bound to its same A0 authority. Check actual cell existence and region equality; freeze the coherent donor-splice and missing/foreign-cell negatives. Do not introduce another unchecked owner vector, decode an owner from ordinal/hash, use the representative face, or restrict all quotient members to one region. Complete side/fan proof remains a separate slice.

### BF-2 — P1: per-face validity does not prove a complete ordered wedge

`RemeshPipeline.cpp:8315–8354` checks each face's incidence, sheet and region, and deduplicates the sheet projection. It does not check duplicate faces, fan order, contiguity or completeness. No subsequent partition reads the wedge sequence.

**Smallest falsifier, statically derived:** take the accepted seam-free, nonempty square occurrence from row103 and insert a second copy of its first `CornerWedgeFaceBinding`, changing nothing else. All incidence, region and sheet checks remain true; the sorted unique sheet set is unchanged; all counts and downstream records are unchanged. A correct future per-binding chart/component check also accepts the two identical authentic bindings. No runtime mutation was performed in this review.

This is not an alternative legal representation. Frozen R2 requires an ordered contiguous fan (`Architecture_M6_Frozen_Definitions.md:4889`), the exact arc between that cell's incoming/outgoing sides (`4904`), and the complete ordered binding tuple set (`4911`). The producer walks that fan at `RemeshPipeline.cpp:4491–4630` and refuses a repeated face at `4607`; publication sorts top-level records, not wedge contents (`3724–3735`). An authentic wrong-cell wedge (BF-1) and an invalid sequence within the right cell (BF-2) are different defects.

**Separate owners:** first `DEFN-P13-A5-WEDGE-UNIQUENESS` may freeze a small repeated-face guard with the exact duplicate negative and unchanged real multi-binding positives. Then `DEFN-P13-A5-CELL-INTERIOR-FAN-VERIFICATION` must identify independently checked incoming/outgoing side anchors and verify the complete oriented fan and crossed-seam inventory. Its omission/reversal/disconnected-fan negatives require actual producer-built multi-binding premises. A uniqueness check alone does not close completeness, and full fan proof must not reconstruct an owner from `point.face` or `placement.selectedFace`.

## BE-2 correction: one meaningful boundary at a time

The caller census confirms that the needed chart inputs already exist. A5 constructs `SourceChartTransitionGraph` from actual source rows, `phaseFront.sourceTopologyRegions()` and `phaseFront.hardFeatureEdges()` (`RemeshPipeline.cpp:3956–3959`). The adapter validates an explicitly supplied feature set against that PhaseFront (`9296–9299`) but substitutes an empty set for null when verifying (`9435–9443`). Public and diagnostic wrappers use null (`9481–9495`); the CP2 record helper also supplies empty features (`SurfaceCellTransitionQuotientTests.cpp:11183–11190`). Production's explicit-feature route is checked, but these other routes are not equivalent chart inputs.

The current verifier reads hard features only to reject keys absent from the source mesh (`8231–8237`). Thus forwarding actual valid features alone has no observable effect on its present decision. Splitting off that inert patch would create an acceptance step without a behavioral falsifier. The completed definition instead couples the required input forwarding with the first reader: independently check **every binding's full `SourceProjectionChart`**, including its topology face and typed chart ID, using one bound graph per verification after existing A5 source checks. Reject unavailable graph authority and exact mismatches; never repair labels.

The real hard-rail fixture supplies a discriminating control: its two internal midline edges split the eight source triangles into two chart components; removing those features joins the graph. The frozen tests must prove that distinction from actual source topology, require the real public and diagnostic routes to verify, and reject mismatched bindings without relying on copied A5 expectations. Full `SourceChartComponentIdentity` verification is BE-2b, a later separate turn with invalid, foreign, truncated, reordered and duplicated complete-member-set negatives.

The [completed definition](Architecture_M6_CP3_DEFN_P13_A5_Chart_Owner_Verification_20261209.md), exact unapplied patch and prospective slice bind the next CB. They are planning artifacts, not implemented or executed evidence. No A4 input-envelope change, fan traversal, A7 projection, identity publication or source-grid eligibility change is part of CB-291.

## Ordered continuation and obligation disposition

Handoff and TODO contain identical NEXT_TURN and complete bounded sequence. Immediate sequence: CB-291 chart binding and its necessary inputs → immutable TB-EXEC-250 → independent TB-REV-250. Every later boundary receives its own definition and CB/TB/REV: BE-2b full component identity; BF-1 actual A4 cell ownership; BF-2a wedge uniqueness; BF-2b full cell-interior fan; BE-3a A7 region/chart/sheet sets; BE-3b A6 equivalence authority then its A7 projection; BE-4 typed vertex identity then quad cycles; BE-5 source-grid eligibility. Identity publication must wait for the new A5 obligations as well as the previously named projections/equivalences.

| Obligation | Disposition |
|---|---|
| BE-1 | Discharged only for actual A0 region existence, nonempty wedge and every binding's region before dereference; retained by this review. |
| BE-2 | Open; exact chart binding and necessary input forwarding frozen as BE-2a/CB-291. Full component membership identity remains BE-2b. |
| BF-1 / BF-2 | New static, non-stable verification gaps; bounded owners and discriminating falsifiers above. Neither is a newly observed producer failure or accepted-green loss. |
| BD-1 / BC-1 / ISO-1 | Prior supplied-source row binding and scoped early torus refusal retained. No geometric source identity or sheet-discrimination promotion. |
| BE-3a / BE-3b / BE-4 / BD-2 | Exact lineage sets, equivalence ownership, typed vertex identity and quad cycles remain separate. New A5 obligations precede relying on them as certified identity. |
| BE-5 / BD-4 / BD-3 / BD-5 | Source-grid eligibility, A0 seam inventory/consumption, actual multi-sheet reachability and relational refusal attribution retain their owners. HF-2 is not a proved universal ISO prerequisite. |
| Other carried obligations | BC-2/3, BB/BA/AZ, AX-2 remainder, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a/6b, H/V, R5d, D7, general-input D11, HH1/HH2, HF-2, ISO-2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality REDs, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50 and O41/switch retain their existing evidence and owners. M7 degradation is distinct. |

**Unchanged acceptance:** membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67 events /17 categories /50 recurrences; debt 1/deferred 81; TB213 RED; route B open; production `accepted=false`. No new required-green registration, CP3 promotion, D0 claim or performance attribution.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB249 `0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6`; entire TB248 prefix `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`; all 86 actual inherited normalized logs compared. |
| Decisive claims independently re-derived | Three original archives; 25/304/262 exact manifest coverage; 105/105 execution identities; 1,701 source inventory entries and 443 current source files; exact patch and preserved test prefix; actual caller and field-reader census. |
| Non-vacuity checked | All five BE-1 falsifiers and controls independently inspected; BF-1 coherent donor splice and BF-2 duplicate binding derived from existing executed premises. New mutations are static deductions, not claimed runtime. |
| Prior obligations discharged/carried | Dispositions and owners in the table above; no silent closure. |
| Stable accounting | 67/17/50; debt 1/deferred 81; membership 1215; CP2 491/491, TB220 strict 1127/1127; TB221 prospective, TB213 RED; production=false. |
| New candidates/obligations recorded | BF-1/BF-2 in tracker; BE-2 split into chart/input and full-component scopes. No stable event. |
| ORIENTATION currency line | TB-REV-249-R1, 2026-12-09 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Scoped acceptance retained; witness reference distinguishes executed BE-1 and prospective chart tests; current priority and new A5 obligations updated; new defect instances recorded in reference. |
| CHANGELOG | R1 entry records acceptance, new findings, completed definition and bounded sequence. |
| ROADMAP | Checked; no checkpoint or milestone moved, so no edit. |
| Selector manifest | No required-green registration/promotion; prospective focused TSV only. Existing selector files unchanged. |
| LESSONS | Existing titles cited: Each semantic fact has one producing authority; Partition and relation assertions must check structure; A test exercises a change only if its execution path reaches the changed code; Split a patch at the stage boundary, and re-review your own freeze. No duplicate lesson added. |
| Consolidation under CLEAN_UP_POLICY | Original REV-249 retained verbatim in volume D3, exact preimage/hash indexed and live links repaired. Current CB290/TB249 authority and unresolved R1 findings retained. |
| Successor frozen | CB-291 only, exact definition/patch/manifest and identical NEXT_TURN in handoff/TODO; later slices conditional. |
| Turn boundary held | Runtime-free; no product/test/fixture/build or existing selector bytes changed. Proposed diff remains unapplied. |
| review_check.py boundary | PASS: product/test/fixture/build and existing selectors unchanged; rewrite-baseline ancestry and all durable headings preserved. The initially shallow local history was extended before the successful ancestry check. |
| Documentation drift audit | Zero errors. Four warnings: existing handoff/ROADMAP budget warnings and two protected-document edit notices. The user explicitly requests this Review and handoff/TODO realignment; required orientation currency edits are within that scope. No policy rewrite or durable-section loss. NEXT_TURN matches in handoff/TODO/definition; the complete 18-row sequence matches in handoff/TODO. |
| Exact prospective artifacts | Patch applicability, pre/post blobs, 279-line appended test suffix, 113 unique selections and complete 105-row prefix independently checked. Final patch statically peer-reviewed; no compile/runtime claim. |
| STATUS lifecycle maintained | Turn M6-CP3-TB-REV-249-R1; entry IN_PROGRESS published through connector at 2026-12-09T16:33:21Z, Resumed at empty. Final COMPLETE publication preserves that start, sets actual closeout UTC end and names only M6-CP3-CB-291-P13-A5-CHART-BINDING-VERIFICATION after all durable documentation is pushed. |
| Pushed to origin, branch in sync | Published the reviewed tree to origin's configured branch through the connected GitHub account after command-line push reported missing credentials. Every remote blob and the complete tree matched the local review. Fetched the published commit; git status -sb showed no ahead/behind (0/0) and a clean worktree. The closeout-record and final-beacon commits are checked again before the turn response. |
