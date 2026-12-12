# M6-CP3-TB-REV-248-R1 — adversarial architecture and completeness review

2026-12-09 UTC. Review and bounded corrective definition only. No Directional executable, compiler, benchmark or CI workload was run. No product, test, fixture, build or accepted-selector source was changed. The proposed CB-290 patch is an **unapplied planning artifact**.

## Verdict

**Retain TB-REV-248's acceptance of BD-1 on supplied source-topology row binding. Supersede its immediate PhaseFront vertex-publication successor.** The six-line recovery guard and its real positive/negative witness satisfy the frozen repair contract. The proposed next turn assumes source-owner and lineage authority that the independent verifier does not currently establish. Publishing identity from those fields would perpetuate the authority gap.

The review completes the prerequisite definition now: **NEXT_TURN is `M6-CP3-CB-290-P13-A5-WEDGE-REGION-OWNER-VERIFICATION`**, with one exact two-file patch, five narrowly scoped tests and a frozen 105-case focused follow-up. Implementation is not asked to discover a witness, design an owner rule, repair all of A5–A7, or implement a new identity system in one turn.

## Architecture and reviewed authority

Directional's branch is building Pipeline B: deterministic, source-attached, manifold pure-quad construction without global coordinate integration. A0 owns exact source authority; A3 owns globally shared rail decisions; A4 constructs each accepted region; A5 publishes corner/side occurrences; A6 owns certified quotient equivalence; A7 embeds its vertices; A8 independently verifies the products; A9 projects verified data. `DESIGN.md` §§2.1, 5, 6.2, 7.1, 8–10 and 14 require single semantic ownership, separate representation handles, exact source attachment, independent verification, and invariance under source/output enumeration. A green focused guard test does not establish the complete production path or M7 disposition.

The requested branch was fetched from `origin` before local substantive review. Reviewed remote head: `d91ab8a5e7fc483ca52ef0daa9b1d03fd5c98bb5`; the review bootstrap `bcc6630623c6702e7bde5be5e6bece4d3bc845d3` changed only `STATUS`. CB289 semantic source is `06bc06147d36d254230d49d46f10453193b48210`. Local `review_check.py authority` proves that source exists, is an ancestor and has no drift in `src`, `include`, `tests`, `benchmarks`, `cmake` or `CMakeLists.txt`. The result artifact's source inventory independently matches all 443 current files on those surfaces.

### Re-derived primary runtime evidence

Compact [independently recomputed receipt](evidence/Architecture_M6_CP3_TB_REV_248_R1_Recomputed_Evidence_20261209.json); raw execution authority remains the named immutable artifacts.

| Evidence | This review's independent result |
|---|---|
| TB248 result `16232438478`, run `48194652003` | 751,881-byte ZIP, SHA-256 `53c08e34adcfb753e96ace72c7d5bc4c43897142ccccbe8befa4bcb818d6aa2d`; 262/262 internal hashes and exact manifest coverage. |
| TB247 result `16214789945`, run `48159367183` | 482,204-byte ZIP, SHA-256 `31dcb49469d846241e114db1eff58b0cf5e4d7f537eeba5ae99a98b98463cb1f`; 250/250 internal hashes and exact coverage. |
| TB248 frozen selector | 86 rows; SHA-256 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`. Its first 18,788 bytes are the exact TB247 82-row file, SHA-256 `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0`. |
| Actual selected execution | 86 distinct row numbers, identities and test names; 86 exact RUN/OK/PASSED receipts, zero process/resource exits, no skip or zero selection. Distribution: 66 compiled API, 10 producer, 10 completion. |
| Actual inherited outputs | 82/82 logs match independently normalized prior artifact bytes. Only the frozen numeric Google Test timing fields were normalized; diagnostic/semantic text was retained. The runner's prediction files also match those independent prior bytes. |
| Immutable source evidence | Pre/post inventory files are byte-identical; 1,690 source entries; all 443 current code/build/test/fixture files match recorded size/SHA-256. |
| Decisive new witness | Row83 raw SHA-256 `169e9f6bac0de289972f9309872e327f7ba3112ced3f678727ef62fa11addcc1`. Its raw log prints the exact Google Test pass, while matching test-source assertions establish the mismatch string, one binding check and empty products. |

CB289 package `16231586273` and its 25/25 package checks remain carried from the retained build report and predecessor review; this R1 did **not** redownload/re-extract the build package or repeat its reverse-patch reconstruction. The 443-file comparison above is against the runtime artifact's recorded packaged-source inventory. No fresh mutant or product runtime result is claimed.

## Findings

### BE-1 — P1: A5 occurrence region ownership is not independently established

**Code:** `SurfaceProductVerifier::verify_records`, `src/pipeline/RemeshPipeline.cpp:8293–8337`; `SourceTopologyRegions::region`, `include/directional/geometry/SourceTopologyRegions.h:213–215`.

The A5 verifier resolves each wedge face and checks source support and sheet. It does not compare that face's actual A0 topology region with `occurrence.topologyRegion`. It then calls `sourceAuthority.region(occurrence->topologyRegion)` without first validating membership in this authority.

Three discriminating cases follow directly from the source:

1. On a seam-free occurrence, replace the owner with a different **existing** A0 region. The region lookup succeeds and the empty isolation-transition loop does no work; no later verifier predicate reads that changed owner. The occurrence's source facts and its claimed region can disagree while verification succeeds.
2. Construct a valid typed ID against a larger extent and use its out-of-range index in this A0 object. `regions_.at` throws instead of publishing a typed verification finding. A typed integer's constructibility is not membership in a particular immutable authority.
3. Clear both wedge bindings and wedge sheets. Their sorted union comparison becomes empty-equals-empty, and no actual wedge establishes ownership.

The correction is already determined by the normative and production contracts: frozen M6 R2 (`Architecture_M6_Frozen_Definitions.md:4911`) requires every admissible wedge to remain within one topology region. The A5 producer checks region membership in `binding_for_row` (`RemeshPipeline.cpp:4063–4075`), refuses an empty wedge (`4633–4638`), and publishes that checked wedge with `cell.sourceTopologyRegion` (`4673–4678`). A8 must independently check this elementary A0/A5 relationship; it must not reconstruct or repair the wedge.

**Immediate owner:** exact CB-290 → TB-EXEC-249 → TB-REV-249. New refusal is A5 / `SourceIncidenceMismatch` / `a5:wedge-region-owner`, with exact cell/occurrence locus. Preserve old support/sheet refusal precedence. Check actual region existence, nonempty binding evidence and **every** binding's owner before `region()`.

**Critical exclusion:** do not require representative `point.face` or `placement.selectedFace` membership in the wedge. Frozen RA-28b (`5931–5945`) expressly withdraws that predicate for edge/vertex supports. Do not require one topology region across a quotient class: a certified HardRail relation may join different regions.

### BE-2 — P1: A5 chart and chart-component authority is also outside the verifier's checks

**Code:** occurrence fields in `RemeshPipeline.h:816–843`; A5 verifier partition `RemeshPipeline.cpp:8293–8378`; producer `binding_component` at `4077–4087` and wedge-component checks at `4639–4650`.

The verifier checks `binding.face` and `binding.sheet` but does not read `binding.chart` or `occurrence.chartComponent`. These are distinct semantic domains under DESIGN §§6.1 and 7.1. On a record view with no dependent relation changes, a chart/component-only mutation cannot be detected by the current checks merely because support and sheets remain correct.

**Separate owner:** `M6-CP3-DEFN-P13-A5-CHART-OWNER-VERIFICATION`, after the first bounded correction. Enumerate the existing checked graph/typed chart authority and exact live reader surface; define wrong face/chart/component and missing-binding negatives plus a genuine multi-face positive. Do not construct an ad hoc owner from a representative face, numeric coincidence, or a hash. This is not part of CB-290. If the necessary independent input is absent, freeze that specific producer-to-verifier input contract, without an A0–A7 envelope rewrite.

### BE-3 — P1: A7 publishes lineage projections that its verifier never examines

**Code:** A7 writer `RemeshPipeline.cpp:7722–7727`; A7 verifier `8890–9104`; output projection `9165–9167,9177`; `SourceAttachedGeometryVertex` at `RemeshPipeline.h:1390–1401`.

A7 writes `sourceTopologyRegions`, `sourceCharts`, `sourceIsolationSheets` and `equivalences`; output projection copies them into public lineage. None of those four A7 fields is read anywhere in `verify_records`. Changing only one of those vectors therefore cannot affect its decision. Certificate counts, a checked representative position and an exact source-support record do not certify these other fields.

This is a static verifier-blind-spot finding, not a claimed executed tamper or proof that the current producer has emitted a corrupt vector. It is nevertheless a blocker to relying on the wrapper as an independent certificate for those fields.

**Separate slices:** BE-3a independently derives the sorted, unique region/chart/sheet projections from the exact A6 class's checked A5 members and compares complete A7 values, with omission, substitution and duplication for each field family. BE-3b separately inventories and verifies A6 equivalence provenance and its A7 projection against already checked relation/wedge evidence. Simply comparing A7 equivalences to unchecked A6 copies is insufficient. Neither slice closes BE-2 or the full isolation-seam inventory obligation.

### BE-4 — P2: the successor assumes a retained authority set and identity proof that do not exist

**Code:** `VerifiedSurfaceProducts` (`RemeshPipeline.h:1591–1618`) retains only A5 occurrences, A6 quotient, A7 geometry and the verification report. A0 source arrays/topology and the A3 plan are verifier inputs or earlier products, not retained members of this wrapper. `project_verified_surface_products` creates `lineage.quotientClass` from `outputVertex` (`RemeshPipeline.cpp:9169–9175`), despite the lineage header's canonical-owner description (`PureQuadCompletion.h:305–306`). That is a representation handle.

There is a viable existing owner to investigate: `SurfaceQuotientClassId` is an exact vector of typed occurrences (`RemeshPipeline.h:1050–1053`), and the verifier checks class identity, disjoint/exhaustive membership and relation-class consistency (`8469–8503`). Do not discard that design and introduce another identity authority. Its upstream source invariance still needs meaningful evidence.

`M6CP1.SourceFaceRowPermutationPreservesOccurrenceIdentity` (`SurfaceCellTransitionQuotientTests.cpp:4675–4713`) compares lists of IDs. Equal enumeration does not prove each ID still names the same source-attached corner. Later identity publication must compare semantic counterparts under owner-preserving source rebinding and, separately, emission-order permutation. `canonical_lineage_stitch_identity` is not a remedy: its helper includes local vertex/patch values (`PureQuadCompletion.cpp:2831–2867`).

**Decision:** withdraw the immediate publication-only assignment. First repair the actual verification boundaries. Later publication must name which retained, checked typed product supplies each fact, preserve semantic occurrence/quotient ownership, distinguish representation remapping, and refuse missing/wrong origins or genuine semantic collisions. No coordinate-based or hash-only fallback and no broad authority-envelope project are authorized.

### BE-5 — P2, carried eligibility blocker: the source-grid seam limitation has a concrete mechanism

**Code:** recovery candidate construction `RemeshPipeline.cpp:11208–11224,11390–11405`; merge keys `11747–11749`; representative source-face selection `11903–11922`; label copying `11761–11770`. The function's only source-authority reads are the new ingress binding check and those later label reads. It does not consume the owned isolation-seam inventory or certified occurrence relations. Source-vertex and edge-sample keys omit that authority.

A real producer-built falsifier is available: the square with an explicit isolation-barrier diagonal in `SurfaceCellsPhase10Tests.cpp:469–490` obtains sheets from `classify_source_surface_labels`; `build_source_topology_regions` publishes the resulting internal seam (`SurfaceCellTracing.cpp:11335–11342,11442–11455,11482–11485`). The recovery algorithm has no corresponding seam-eligibility decision. TB248 row84 gives every face the same component/sheet pair; it cannot discriminate this issue.

**Scope:** this is an explicit refinement of BD-2/BD-4 eligibility debt, not a reason to revoke BD-1 or a newly observed regression. Different local sheets are not universally incompatible: certified adjacency may be valid. The later source-grid eligibility definition must choose checked seam/occurrence consumption or conservative unsupported-input refusal; it must not replace that obligation with scalar sheet inequality. Keep the default-off recovery path, A3 conformity and M7 degraded construction separately owned.

## What TB-REV-248 got right

- The recovery guard runs after `InvalidSourceGridInput`, exactly once for supplied non-null authority, and before candidate/product allocation.
- `matches_source_faces` checks row-to-canonical-unordered-face topology through the checked immutable owner; equal count is insufficient. `SourceTopologyRegions::make` establishes the row/member bijection.
- The new real-plane positive and same-count foreign-row negative are non-vacuous. Guard deletion/count-only replacement or reversed predicate would fail those assertions (static counterfactual, not executed mutants).
- Geometry-wide identity, oriented-face binding, null-path certification, malformed-plus-foreign runtime precedence, multi-sheet discrimination and production readiness are explicitly excluded. Those exclusions are accurate.
- The 86-case slice, unchanged 82-case inherited logs and ISO-1 early torus refusal do not establish Mesh-stage sheet handling or the full strict gate.

The completeness defect is the assumed readiness of the next identity authority boundary, not the accepted six-line source-binding repair.

## Completed corrective definition and turn sequence

The [A5 wedge-region definition](Architecture_M6_CP3_DEFN_P13_A5_Wedge_Region_Owner_Verification_20261209.md) freezes the exact product predicate, existing positive fixtures, five test identities, complete findings, immutable execution rules and stop conditions. The [two-file diff](Architecture_M6_CP3_CB290_P13_A5_Wedge_Region_Owner_Verification_Exact.diff) is not applied; [exact manifest](gates/Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Exact_Manifest.md) binds its source blobs and [105-row TSV](gates/Architecture_M6_CP3_CB290_TB249_A5_Wedge_Region_Owner_Verification_Slice_Case_Manifest.tsv). New tests are appended, preserving every old test-source byte and assertion line.

1. **CB-290:** apply only the frozen product/test diff; compile/package the three named GMP/GMPXX test targets; prepare the mechanically parameterized immutable follow-up harness. No Directional runtime. Stop/yield when the compile job is long-running, preserving its run ID.
2. **TB-EXEC-249:** execute only the frozen 105-case focused plan against that immutable package: exact TB248 86-row prefix, 12 existing M6CP2 tests, two existing A5 binding controls, five new tests. No rebuild, repair, registration or acceptance promotion. All 86 inherited normalized logs must match actual TB248 bytes; all 19 appended rows must execute their exact assertions. Record every RED and return to Review.
3. **TB-REV-249:** independently adjudicate only BE-1's owner boundary, old failure precedence, both existing and absent owners, nonempty evidence, later foreign binding, representative-face exclusions, permutation behavior and carried controls. This is not full A5 or identity acceptance.
4. **A5 chart/component owner definition → its own CB/TB/REV** (BE-2).
5. **A7 region/chart/sheet projection definition → its own CB/TB/REV** (BE-3a).
6. **A6 equivalence authority and A7 projection definition**, split at its two producer/consumer boundaries into separate CB/TB/REV slices (BE-3b).
7. **PhaseFront vertex identity publication definition → its own CB/TB/REV** (BE-4/BD-2), using the actual retained typed owner and independent semantic correspondence.
8. **PhaseFront quad-cycle publication definition → its own CB/TB/REV**. Rotations equivalent, reversal distinct, missing/invalid corner identity refused.
9. **Source-grid eligibility/containment definition → its own focused CB/TB/REV** (BE-5/BD-2), with a producer-built seam negative and owner-preserving source-row permutation. This is not M7 degradation.
10. **HF-2/CA-6b** remains a separate interior-rail authority slice. **ISO-2 reachable-input census** is separate; HF-2 is not a proved universal prerequisite. A0 isolation-seam inventory, occurrence/quotient consumption and independent verifier each receive their own scoped follow-up.

Only row 1 is the current implementation assignment; later work is conditional on the intervening evidence and definitions. The full sequence is copied consistently into handoff and TODO. Existing downstream owners remain: Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch, with route B/QR5, precision and quality obligations carried.

## Obligation and acceptance disposition

| Obligation | Disposition / owner |
|---|---|
| BD-1 | Discharged only on supplied source-topology row binding; retained by this review. No additional CB for unchanged null/malformed behavior. |
| BE-1 | Open static correctness defect; exact CB-290 / TB-EXEC-249 / TB-REV-249 frozen here. |
| BE-2 / BE-3a / BE-3b | Open independent source/chart and projection checks; separate definitions and slices above. |
| BE-4 / BD-2 | Immediate publication successor superseded; typed vertex identity, quad cycles, source-grid eligibility and M7 degraded A4 construction remain distinct owners. |
| BE-5 / BD-4 | Source-grid seam eligibility/containment and explicit A0 isolation-seam inventory/consumption remain separate from BD-1 and the A5 region repair. |
| BD-3 | Real producer-built reachability census; no universal inference from one early torus refusal or assumed HF-2 dependency. |
| BD-5 | Row82 relational oracle limit carried; exact future refusal/arc attribution requires a separately frozen test slice if claimed. |
| Other obligations | BC-1/ISO-1 scoped refusal retained; BC-2/3, BB/BA/AZ, AX-2 remainder, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a/6b, H/V, R5d, D7, general-input D11, HH1/HH2, HF-2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality REDs, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50 and O41/switch retain their existing evidence/owners. No new closure is inferred. |

**Stable accounting is unchanged:** 67 events / 17 categories / 50 recurrences; debt 1 / deferred 81; membership 1215. Historical CP2 491/491 and TB220 strict 1127/1127 remain accepted gate facts; TB221 remains prospective and TB213 RED. BE-1–BE-5 are static findings/obligations, not measured accepted-green loss. CP3 and production acceptance remain false; no D0 or degraded-producer promotion and no timing claim.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB248 `2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521`; exact 18,788-byte TB247 prefix `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0`; actual 82 inherited logs rederived. New prospective selector preserves all 86 TB248 rows byte-for-byte; see exact manifest for final hash. |
| Decisive claims independently re-derived | Both runtime ZIPs, 262/262 and 250/250 internal hashes, distinct exact execution records, timing-only comparison, immutable inventories, 443 source files; complete relevant producer/verifier/projection dataflow and frozen wedge/representative contracts inspected. Prior 25/25 build-package proof is carried, not newly reproduced. |
| Non-vacuity checked | Real source-binding positive/negative retained; new five owner tests frozen on existing producer-built positives with exact findings, foreign existing owner, absent owner, empty evidence, foreign later binding and semantic owner/wedge permutation. No proposed test or mutant executed in Review. |
| Prior obligations discharged/carried | BD-1 retained discharged; BD-2–5 and enumerated prior obligations carried; BE-1–5 added with owners and falsifiers. |
| Stable accounting | 67/17/50, debt1/deferred81, membership1215; CP2 491/491, TB220 strict 1127/1127; TB221 prospective, TB213 RED; production=false. |
| New candidates/obligations recorded | BE-1–5 in tracker; static/non-stable, no new runtime RED or accepted-green loss. |
| ORIENTATION currency line | TB-REV-248-R1, 2026-12-09 UTC; narrow BD-1 preserved, verifier correction first. |
| ORIENTATION §3 / §4 / §7 / §8 | Current evidence/limits and priority updated; fixture reference distinguishes proposed witnesses from executed evidence; recurring verifier-authority gap instance recorded. Superseded current successor replaced. |
| CHANGELOG | Newest-first R1 verdict, source/evidence scope, frozen corrective and preservation entry added. |
| ROADMAP | Inspected; no milestone or checkpoint moved, so no edit. M6-CP3 remains open and M7 planned. |
| Selector manifest | Existing required-green selectors/index unchanged; 105-row focused planning TSV and exact manifest added, unregistered and unexecuted. |
| LESSONS | Existing “Each semantic fact has one producing authority”, “A typed product must carry every condition it claims”, “A test's actual assertion is its scope”, “A Review freezes the test”, and “Split a patch at the stage boundary” govern; no new general lesson needed. |
| Consolidation under CLEAN_UP_POLICY | Predecessor TB-REV-248 preserved byte-for-byte in volume D3, exact filename/hash/preimage indexed, live links repaired; current CB289 build/TB248 execution/source-binding definition and all selectors retained. Historical orientation references relocated intact to the fixture/reference document to keep the landing page concise. |
| Successor frozen | Exactly one CB-290 A5 wedge-region owner correction; all falsifiers, exact diff/source blobs and focused follow-up are frozen in the linked definition/manifest and handoff/TODO. |
| Turn boundary held | No Directional runtime/compile/CI, product/test/fixture/build or accepted-selector edits. The proposed diff remains unapplied. |
| review_check.py boundary | 44 PASS / 4 FAIL, exit 1. All four failures concern historical baseline `8b7299b43764a6ba3444e5bc774a2f1b65e99731` absent from the shallow local graph (ancestry check and three baseline-file reads). GitHub comparison independently confirms that baseline as ancestor (11,151 ahead / 0 behind); direct baseline-file retrieval and final comparison preserve all five protected headings across the three files. This supplements the unavailable local-history checks; it is **not** a claim that the helper passed. Product/build/test/fixture source and accepted selectors are unchanged. |
| Documentation drift and preservation | `document_drift_audit.py --base d91ab8a5e7fc483ca52ef0daa9b1d03fd5c98bb5 --json`: **0 errors, 4 warnings**. Two protected-change warnings are authorized by this user-requested review/handoff update and the standing Review orientation duty. Two size warnings: handoff 25,739 B (pre-existing over-budget document, current bounded plan added) and unchanged ROADMAP 16,876 B. ORIENTATION is 23,511 B, within 24,000 B; 5,194 bytes of historical navigation are preserved exactly in its reference. No audit rule/budget was weakened. `git diff --check` passes for document content. The staged all-file check flags only the frozen diff's required single-space blank context line (line 37); this exact unified-diff syntax is retained and `git apply --check` passes. Exact preimage checks, 105-row frozen selector, equal handoff/TODO next-turn/sequence, live link targets and verbatim 72-line predecessor fold pass. Compact evidence receipt records the supplemental checks. |
| `STATUS` lifecycle maintained | Entry IN_PROGRESS via GitHub connector; final COMPLETE beacon preserves start timestamp and names CB-290; final repository write after documentation publication. |
| Pushed to origin, branch in sync | Final publication is followed by fetch/fast-forward and `git status -sb` confirmation of no ahead/behind. Do not treat documentation commits as product execution evidence. |
