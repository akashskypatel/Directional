# M6-CP3-TB-REV-247-R1 — adversarial code and architecture review

2026-12-08 UTC. Review-only: no product, test, fixture, build or accepted-selector mutation; no compilation or product runtime.

## Verdict

**Retain TB-REV-247's narrowly scoped ISO-1 acceptance; correct its architectural inference and successor.** The 82/82 execution and 81/81 inherited-log match are accurate. They prove that this authentic multi-sheet torus is refused before sheet access. They do not prove sheet discrimination, isolation-seam consumption, general-input support, or production integration. The new source-grid finding below is a static code defect, not a newly measured accepted-green regression.

The former one-turn request to census phase-front and source-grid identities, hashes and degraded construction is superseded by the bounded sequence below. Review has completed the first definition and frozen its exact corrective diff; Implementation starts with CB-289, not another broad investigation.

## Authority and independent evidence

- Initial origin branch authority: `54baff766121dbbdb98f19b4f3b3ad6945e06d52`. GitHub commit comparison from compile source `fa450ff09188ea0cfce09688e5450c07d88f1421` lists only documentation/control/harness changes; product/include/tests/fixtures/build sources are unchanged.
- Source archive: snapshot `7cfd0e8dc0f0bc0cdbd5e247f9946340cd4bbd5e`, artifact `16220612529`, ZIP `76fd0e5929d56ba9d0cb803186bc16e12a07fbffdfeb77fc4604cdfdfd571fab`; tar `0f9114060571eb628c9d72fa8df03d7f16b4b82e863c5312ecfa0020a598ccc8`; **6367/6367** hashes verified. Compare to initial origin shows only STATUS changed; **1684/1684** other repository blobs match the origin tree. Local Git is an analysis baseline, not repository ancestry. A new snapshot run `48177251934` separately succeeded on lifecycle/trigger commit `d410616f40977d3897800200008944932583c8ab`; its mailbox is control-plane confirmation, not a replacement semantic source.
- TB247 result `16214789945`: ZIP `31dcb49469d846241e114db1eff58b0cf5e4d7f537eeba5ae99a98b98463cb1f`, **250/250** internal hashes. TB246 result `16200776788`: ZIP `8164dd15a24d373007dffe71b7e23a337c5cbe58c8f74bbaaf930690d4291bbe`, **248/248** hashes.
- Independently counted **82 unique rows/identities/tests**, each raw log requests, runs and passes exactly one matching test; all 82 resource exits are zero. Distribution: 66 compiled API, 10 completion, six producer. **81/81** independently normalized raw logs match both current predictions and prior actual raw logs; only numeric Google Test timing values were normalized.
- Row82 exact receipt: `sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. Raw SHA `a8eb6a0651c172c838f7adff23e3a1227e0e70cdb4137a24d43736021c7db792`; normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`.
- Recomputed wall sum 520.52 s, maximum 37.03 s, peak RSS 106756 KiB; carried sum 520.43 versus 828.82 s. These uncontrolled observations do not establish a performance improvement.
- Frozen TB247 file `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0` preserves TB246's exact header+81 rows `fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984`. CP2 header+491 rows remains `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` prefixes prospective TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`.

## Findings

### BD-1 — supplied source-grid authority is never bound to its source (correctness; next repair)

`src/pipeline/RemeshPipeline.cpp:11177–11188` checks input/field dimensions, then begins recovery. At `:11755–11764`, it reads component and sheet from the supplied authority using source row and a face-count bound. There is no `matches_source_faces` call anywhere in this function. A same-count authority built from another face-row ordering can therefore enter recovery and supply unrelated ownership labels. This violates the existing authority-owned contract in `include/directional/geometry/SourceTopologyRegions.h:152–204`, which explicitly says face count alone is insufficient.

The production caller at `RemeshPipeline.cpp:14436` supplies retained authority; no observed production mismatch is claimed. The defect is the public producer's unchecked supplied-authority boundary. One production invocation and 14 test invocations were inspected; seven tests are historical/default-off. No null caller was found, but the implementation deliberately permits null, so this repair preserves that behavior.

Freeze a single entry check after existing `InvalidSourceGridInput`, before candidate allocation: non-null authority must pass its own exact row-binding predicate. Mismatch yields `SourceGridRecoverySourceAuthorityMismatch`, zero candidates/matches and no payload. Use a real committed plane positive control and a same-count swapped-row authority negative. Deleting the guard or substituting face count would permit the old successful construction and fail the new refusal assertions (static mutant inference, not an executed result). The independent review corrected the header to avoid claiming stored vertex-extent equality: nonzero extent bounds referenced IDs; unused extra vertices remain permitted; malformed empty geometry is outside this slice.

Frozen authority: [Architecture_M6_CP3_DEFN_P13_Source_Grid_Authority_Binding_20261208.md](Architecture_M6_CP3_DEFN_P13_Source_Grid_Authority_Binding_20261208.md), [Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Exact_Manifest.md](gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Exact_Manifest.md); exact diff `556915db98f548e211b6b9ba85b90d7cfb683f958354b9807ab0473faeff2aef`. No product file is changed by this Review.

### BD-2 — PhaseFront publication and source-grid degradation are different architectural problems

`project_verified_surface_products` (`RemeshPipeline.cpp:9135–9180`) receives `VerifiedSurfaceProducts` and retains regions, charts, sheets, support, occurrences, quotient information and equivalences. Its quad lineage publication at `:9221–9229` omits cycle caches. That is a publication/identity mapping issue; it is not evidence of an absent source owner or a degraded construction algorithm. The generic `canonical_lineage_stitch_identity` (`PureQuadCompletion.cpp:2831–2852`) uses representation handles in its fallback, so simply calling it is not a definition of source-invariant typed identity.

Source-grid recovery instead receives mesh, field and optional source authority; it does not receive the immutable global conformity plan, one owning region or the strict producer's typed failure, and computes subdivision counts itself (`RemeshPipeline.cpp:11636–11741`). DESIGN §5.3 requires exactly one degraded A4 producer consuming unchanged global rails and fixed breakpoints, plus boundedness and a degradation certificate. Neither an ingress check nor populating hashes supplies these missing contracts. Keep source-grid containment/eligibility separate from verified PhaseFront publication and from M7 degraded construction. No D2 or Certified claim is authorized.

### BD-3 — torus refusal does not establish a universal HF-2 dependency

The ISO-1 definition's statement that the chain must first accept a non-disc or creased input before sheet authority is reachable is unsupported. Sheet classification and topology-region merging use different predicates (`SurfaceCellTracing.cpp:9165–9450,11335–11343,11482–11486`). The torus has Cut arcs and fails on arc kind (`RegionCornerSides.cpp:109–115`); that does not exclude a closed genus-zero, hard-feature-free multi-sheet input. The definition itself lists that possibility as unknown.

The owning frozen definition is corrected in place: only the selected torus's early refusal is established. HF-2 is chosen scheduling order, not a proved necessary or sufficient prerequisite for ISO-2. ISO-2 requires an authentic producer-built multi-sheet input that reaches the relevant stage; if none is established, record that missing witness without a global impossibility claim.

### BD-4 — per-vertex sheet consistency cannot prove exact-once isolation-seam consumption

`AssembledQuadMeshGeometry.cpp:500–546` compares the sheets/regions of the source rows supporting each individual vertex. A face-interior point has one row; passing that comparison does not inventory seam crossings over a quad or region. `SeamReciprocityCertificate.cpp:90–118` derives expected seams from plan boundary-arc occurrences. A0 internal isolation seams are not in that inventory. Thus passing both checks cannot establish DESIGN §2.1(5)'s consumption of every owned isolation-seam certificate.

This is an existing, explicitly unproved architectural obligation, not an observed accepted invalid mesh. Preserve the conservative `AmbiguousSourceSheet` refusal. ISO-2 must separately define the isolation-seam inventory producer, occurrence/quotient consumption, and independent inventory verifier; omission, duplicate consumption, wrong owner and cross-sheet mutations must fail. Merely relaxing or reaching the Mesh guard cannot discharge G4-B004 M6 or R5.

### BD-5 — row82 records today's refusal but does not enforce its exact future tuple

`FieldAlignedCurveNetworkTests.cpp:8385–8460` establishes real pipeline inputs and nonzero sheet/seam/Cut premises. It compares the chain with the same schedule/corner producers, allowing either early stage to fail for any reported reason. It prints rather than asserts the observed NotApplicable tuple, and does not identify the rejecting arc or connect its region to the multi-sheet premise. A different shared early refusal can therefore remain green. This does not invalidate the frozen observational test or today's raw evidence. If exact refusal stability becomes a contract, freeze a separate test-only tuple/arc-attribution slice; do not relabel it as sheet discrimination. The new 86-row runtime plan preserves row82's observed log, but the C++ limitation remains explicitly carried.

## Scope, obligations and trajectory

BC-1/ISO-1 remains accepted on refusal scope; BC-2/ISO-2, G4-B004 M6 and R5 remain open under BD-3/4. BC-3 accounting and all its explicitly named prior obligations are retained without discharge. BB-1 correction remains; BB-2 ordering is qualified above; BB-3/4 and BA-1/2 retain their scope; BB-5 and AZ-5 carry all prior obligations; BB-6/AZ-6 landing-page debt is unchanged. AX-2 is split, not closed: BD-1 handles supplied-source binding only; PhaseFront vertex identity, quad-cycle publication and source-grid eligibility remain separate. AU-4/65D, AU-5, AW-1, CA-4b/5a/6a/6b, H, V, R5d, D7, general-input D11, HH1/HH2, resource/precision obligations and production insertion remain open. AN-4 preserves TB221 row1134 diagnostics, TB213 RED and production RED. Route B/QR5 and the four residual production quality failures remain open.

Membership stays 1215; projected API 1297 and later extra tests remain unregistered. CP2 remains 491/491 accepted; TB220 1127/1127 is the strict accepted gate; TB221 remains prospective. Stable accounting stays 67 events/17 categories/50 recurrences, debt 1/deferred 81. No checkpoint, CP3/497, D0, H4, V5 or production promotion; accepted=false.

The correct trajectory is single-owner source binding, typed publication from existing authority, independent seam consumption and eventual integrated production proof. Adding cache hashes to a legacy construction cannot substitute for those contracts.

## Turn sequence

| Order | Separate turn / bounded deliverable | Evidence required before advancing |
|---|---|---|
| 1 | **CB-289: supplied source-grid authority binding only** | Exact three-file patch; three GMP/GMPXX targets packaged; no runtime. |
| 2 | **TB-EXEC-248: immutable 86-row slice only** | All 82 inherited logs retained; real matched-source control, foreign same-count authority refusal, no partial products, invalid-input precedence, eight-fixture compatibility. |
| 3 | **TB-REV-248: binding adjudication only** | Re-derive the first two turns; discharge BD-1 only if proved; no AX-2 or D2 promotion. |
| 4 | DEFN-P13-PHASE-FRONT-VERTEX-IDENTITY-PUBLICATION, then its own CB/TB/REV | Map retained occurrence/quotient/source authority to typed vertex identity; reject missing/wrong authority; emission/source-row permutation falsifiers. No quad-cycle change. |
| 5 | DEFN-P13-PHASE-FRONT-QUAD-CYCLE-PUBLICATION, then its own CB/TB/REV | Consume the accepted vertex identity; rotated cycles equivalent, reversal distinct, invalid/missing corners refused. No source-grid changes. |
| 6 | DEFN-P13-SOURCE-GRID-PRODUCER-ELIGIBILITY (design only) | Decide explicit decline/legacy containment versus an A4 contract consuming immutable A3 rails; record region/strict-failure/degradation ownership. A hash is not conformance. M7 owns actual degraded construction/disposition. |
| 7 | HF-2/CA-6b, separately frozen CB/TB/REV slices | Real interior-rail owner, wrong-owner and two-owner controls; no implied sheet proof. |
| 8 | DEFN-P13-ISOLATION-SHEET-REACHABLE-INPUT, then one witness CB/TB/REV if supported | Real producer-built multi-sheet input reaches the relevant stage; examine genus-zero/no-hard-feature candidates independently of HF-2. No relabelled sphere. |
| 9 | ISO-2, split into seam-inventory producer, occurrence/quotient consumption, and independent verifier slices, each DEFN/CB/TB/REV | An independently enumerated A0 isolation-seam inventory is consumed exactly once; omission, duplication, wrong owner and cross-sheet mutations reject. Vertex sheet labels and plan-arc reciprocity alone do not discharge this. |

Only the first turn is currently implementation-authorized. Later rows are conditional scopes, not a batch assignment. HF-2 before the ISO census is scheduling order, not a proved semantic prerequisite; a newly found reachable real input can justify reordering at Review. After these gates, retain the existing separately owned sequence: Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch. Route B/QR5, D11 and all integration/quality obligations remain open.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-CB-289-P13-SOURCE-GRID-AUTHORITY-BINDING
Owner: Implementation agent; Code + Build only.
Authority: TB-REV-247-R1 BD-1; Architecture_M6_CP3_DEFN_P13_Source_Grid_Authority_Binding_20261208.md; gates/Architecture_M6_CP3_CB289_TB248_Source_Grid_Authority_Binding_Exact_Manifest.md.
Do: apply only Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Exact.diff (SHA-256 556915db98f548e211b6b9ba85b90d7cfb683f958354b9807ab0473faeff2aef); verify the three pre/post blobs; compile/package directional_compiled_api_tests, directional_surface_cell_completion_tests, directional_surface_cell_producer_tests with GMP/GMPXX. The patch validates non-null supplied source authority once before recovery candidates and adds one real-plane positive/foreign-row refusal witness.
Preserve: null legacy behavior, InvalidSourceGridInput precedence, all product algorithms, immutable 82-row prefix, strict gates, and every carried obligation.
STOP: pre/post-blob mismatch, patch drift, compile failure, synthetic authority, any extra semantic repair, runtime execution, registration, activation or promotion.
Then: M6-CP3-TB-EXEC-248 (immutable 86-row slice, SHA-256 2da2de6a8d6c7c408b5662a4781af2e4413b63c5aaaabe98881fd31c7fadb521) -> M6-CP3-TB-REV-248. Do not start either in this CB. AX-2 identity/hash and degraded-region architecture remain open.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact slice/CP2/TB220/TB221 hashes and comparisons above; no accepted selector changed. |
| Decisive claims independently re-derived | 1684 source blobs; two result archives and 498 internal hashes; 82 raw single-test results; 81 two-way log comparisons; refusal path and source-binding/identity/seam dataflow. |
| Non-vacuity checked | Existing real torus premise and scope; proposed real plane positive/foreign authority contrast; static guard-deletion/count-only falsifiers, no mutation-runtime claim. |
| Prior obligations discharged/carried | Explicit disposition above; only the unsupported universal reachability claim corrected; no unearned product obligation discharge. |
| Stable accounting |67/17/50; debt 1/deferred 81; membership 1215; CP2 491/491; TB220 1127/1127 strict; TB221 prospective. |
| New candidates/obligations recorded |BD-1–5 in tracker; BD-1 static/non-stable; owners and falsifiers explicit. |
| ORIENTATION currency line |TB-REV-247-R1,2026-12-08. |
| ORIENTATION §3 / §4 / §7 / §8 |§3 and§7 realigned;§4 witness scope unchanged;§8 existing exact-owner/proxy pattern, no new pattern invented. |
| CHANGELOG |One R1 review entry; prior review and execution history retained. |
| ROADMAP |Reviewed and clarified M6 containment/publication versus M7 degraded construction; no checkpoint move. |
| Selector manifest |n/a: focused prospective TSV only; no required-green selector registration or acceptance. |
| LESSONS |Contracts/planning: **A Review freezes the test; a CB never designs one** and **Split a patch at the stage boundary, and re-review your own freeze**; Witnesses: **A negative must reach the intended guard on a valid baseline**; Evidence/scope: **Gate membership is the proof boundary**. No new lesson. |
| Consolidation under CLEAN_UP_POLICY |Prior TB247/definition remain direct objects of this re-review and active evidence; no superseded build continuation requiring fold. Historical sequence lines marked superseded, preserved in place. |
| Successor frozen |CB-289 exact three-file diff, pre/post blobs and 86-row prospective slice; no additional investigation delegated to CB. |
| Turn boundary held |Runtime-free; only review/definition/planning documents and an unapplied .diff/TSV; no product/test/fixture/accepted-selector/build mutation. |
| review_check.py boundary |See final static verification below; historical ancestry checks remain unavailable in snapshot-only local Git, never treated as PASS. |
| STATUS lifecycle maintained |R1 IN_PROGRESS entry; final connector beacon after durable publication and cleanup. |
| Pushed to origin, branch in sync |Connector apply receipt and final remote blob comparison are required; local synthetic Git is not remote tracking. |

## Static verification and publication

`git diff --cached --check` passes. The prospective CB-289 patch applies to isolated exact preimages and produces all three declared postimage blobs; no product file in the review tree was changed. The 86-row TSV preserves all 18788 bytes of TB247. Local `review_check.py boundary` passes product/test/build exclusion and every existing selector hash; it exits1 only because its historical rewrite commit is absent from snapshot-only local Git. GitHub independently verifies rewrite commit `8b7299b43764a6ba3444e5bc774a2f1b65e99731` is the merge base/ancestor of the inspected origin (11124 commits ahead,0 behind), and all five durable headings from its three required documents remain present. `review_check.py ledgers --base HEAD` has the same missing-history limitation; direct baseline-to-final comparison retains every old CHANGELOG, LESSONS and tracker line, with only the new entries added. An entire historical ledger scan is not claimed.

Documentation drift audit:0 errors,6 warnings. Three size warnings predate this turn (handoff, orientation, roadmap); three protected-change warnings are the user-requested review/realignment of those current-state documents. No protected policy, selector or closure record is changed. Frozen ISO-1 semantic correction is confined to the unsupported reachability inference, retaining the original statement struck out, the measured refusal and all open guarantees. Current records remain load-bearing and are retained rather than summarized away.

The named external skills were unavailable after catalog/workspace/saved-file searches; repository-native review and workflow policies supplied the applicable instructions. Bootstrap used initial direct reads before the snapshot policy was loaded; subsequent analysis used the verified archive. This is an execution limitation, not a product defect or acceptance relaxation. Tool accounting is partial across delegated/bootstrap calls; no exact total is invented.
