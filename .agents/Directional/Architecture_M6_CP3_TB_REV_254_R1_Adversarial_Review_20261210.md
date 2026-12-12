# M6-CP3-TB-REV-254-R1 — Adversarial review of actual A4 corner-support binding

2026-12-10 UTC. **Retain BF-2b-1 acceptance on exact CB295/TB254 scope.** No defect found in the 27-line predicate or its five executed tests requires withdrawing that scoped verdict. Complete actual A4 side-anchor verification as the successor definition; retain full directed-side payload and geometric point binding as separately owned obligations. This review runs no Directional executable and applies no product/test patch.

## 1. Authority and independently rederived evidence

Origin was fetched first. The latest completed review at fetched head `722b6c102` was TB-REV-254; TB255 did not yet exist. This continuation reviews that result rather than inventing a later runtime verdict. `ORIENTATION.md`, DESIGN's Pipeline B ownership boundaries, the frozen M6 definitions, current handoff and original reports were read. Static review of HEAD is valid for the package: `review_check.py authority 86bf042a463bf03cdcb504885002d5a6a19eaf98` confirms ancestry and no semantic drift.

The [original review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-254-r1-folded-tb-rev-254-2026-12-10-utc) is retained verbatim. The [new independent evidence](evidence/Architecture_M6_CP3_TB_REV_254_R1_Recomputed_Evidence_20261210.json) was rederived from original artifacts, including the actual TB253 logs, and rerun by the coordinating reviewer. Reports and precomputed comparison flags were corroboration, not the oracle.

| Independently checked claim | Result |
|---|---|
| Implementation / prior semantic source | `86bf042a463bf03cdcb504885002d5a6a19eaf98` / `7a646b59a8535d291a41be10082ccbb7683916bd` |
| CB295 compile / package | Run `48609143085`; package `16434282969` |
| TB254 runtime / result / harness log | Run `48622658290`; result `16445198323`; log `16444832415` |
| Exact case outcomes | **132/132 PASS**, ordered unique identities/filters/binaries, exactly one RUN/OK/PASSED record per process; no missing, skipped or failed row |
| Actual original TB253 comparison | **127/127 normalized bytes equal**, **63/127 raw bytes equal**; original result `16371350957`, run `48480620560` |
| Complete nonself checksum coverage | **399 current + 384 predecessor + 25 package = 808**; unique coverage and all ZIP CRCs verified |
| Source/inventory binding | All **1,746** regular source files match archive inventory and exact Git modes/blob IDs; three gitlinks retained; **530** semantic files compared |
| Immutable execution | Exact current and prior pre/post inventory equality; all **26** package, **385** prior-result and **33** execution-view entries checked, including executor roots and authority files |
| Actual semantic delta | Only `RemeshPipeline.cpp` **+27/-0** and `SurfaceCellTransitionQuotientTests.cpp` **+346/-0** |
| Frozen patch and inherited test source | Exact forward/reverse replay; original **688,225-byte** test-file prefix preserved |
| Static selected test bodies | One body per identity: **66 API / 10 completion / 56 producer**; no binary execution |
| Harness | All 132 emitted JSON rows equal the result ledger; FINAL equals execution-boundary JSON |

Current selector: 28,591 bytes, SHA256 `bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`. Its exact header plus 127-row prefix is the original 27,614-byte TB253 selector, SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`. Original inherited ordered `row<TAB>normalized_sha256<LF>` digest: `26e00d8f4ba712e1d4986153a5c599498ed324aebbfa3c0b6a38ab87b4f430e4`. The normalizer changes only CRLF and the frozen GTest timing fields; semantic diagnostics remain literal.

ZIP SHA256: CB295 `4cb4e5c1be86533cbc0bdcfc77dbf3e0d87f390882a5ac336a97f2d4b2e8b005`; TB254 `2cc5b3d600cfbc07104a9396130d9c72b2d0410f61ecb62dacafb3228687ead8`; TB253 `bc01bc053c08830e8024dc523950c094120405bf7f9098e5d7b50140615472a4`; harness log `6fa433853eb2d54e12433d22007b7279f3d8166100524cb69ec213b8119ab71b`. Source tar: `9a030a5f54d37e9b6ec837dc8d3dca5157d29d138ec2a61eba27bbfffdc4cee4`. Current inventory: `08abd9b9ff1b47a811ca3e7ec4ac647ef6ad78d812f5377ec61bc7c6e42ef2de`. Frozen patch: `a5c3148f6811efd2b8747c23445deaf78f0bb5e588c92415e06a07d321375753`.

All **132** actual TB254 raw logs were also normalized for the successor, including the five formerly unpredicted rows. Their ordered digest is `6b104393fa1f05fbdac59a0872f24184686607a7b85ea09129951261f1cbe9a5`. This creates predecessor predictions for a future run; it does not invent prospective output.

Evidence limits remain explicit. Static ELF inspection observes GMP in all three binaries and GMPXX in API/producer; completion has no GMPXX DT_NEEDED entry. The retained generated preflight link command contains both libraries, but there is no separately retained completion-specific command. No stronger per-target link claim is made. Aggregate 704.42 seconds and peak 107,064 KiB are observations, not performance certification.

## 2. Code, architecture and test verdict

At the pinned source, `RemeshPipeline.cpp:8563–8588` visits every actual A4 cell and every canonical corner role after the complete identity, source-incidence, component, selected-step, A4 authority/domain/region and BF-2a partitions. Earlier checks authenticate the A5 lookup IDs used by `cellById.at` and `occurrenceById.at`; A4 supplies the expected corner payload. The existing shared resolver returns a valid typed identity or the guard rejects without dereferencing an absent identity. Full typed equality compares the expected source entity with the occurrence's submitted support. Every affected role is collected before deterministic finalization and the return preceding A6.

This preserves single-writer authority: A4 owns the corner; A5 publishes its occurrence; A8 independently checks consistency. There is no producer rerun, world-position identity, arbitrary representative, new cache, sorting of submitted fan bindings or repair. The adopted support classifier is unchanged. Typed-entity equality is exact under that classifier; it is not a newly exact barycentric classifier or a point-coincidence theorem.

| Executed witness | What makes it discriminating |
|---|---|
| Row128: actual corner-role permutation | Preserves the cell's support multiset while changing canonical roles; at least two mismatches and the complete finding vector required |
| Row129: invalid actual corner payload | Negative/out-of-range face, NaN, zero-sum and invalid barycentric cases must first construct through the actual checked A4 draft factory; exact singleton failure required |
| Row130: complete multi-cell findings | Independent genuine donor support, two affected cells, exact full findings under source-row and A4/A5 storage permutations |
| Row131: genuine and reexpressed support | Genuine square, reversed rows, split isolation and hard rail cover all three support kinds; alternate incident-face representation must actually change face while preserving the typed entity |
| Row132: earlier refusal priority | Actual later corner mismatch remains present while complete earlier identity/source/component/domain/duplicate/authority/selected-step findings are compared exactly |

`SurfacePhaseFrontProduct::make` checks cell IDs/regions but does not inspect actual cell corner payloads. Previous A8 did not read those payloads either. Thus these changed-A4/fixed-downstream falsifiers preserve the old reader's inputs while changing the newly checked fact. This is a static deletion argument, not an executed mutant. Diagnostic changed-A4 and alternate-representation controls are not claimed as regenerated producer-positive witnesses.

**Decision:** the implementation and the evidence support BF-2b-1 as written. Keep its narrow acceptance, the prior BF-2a/BF-1 scopes, and every previously accepted refusal partition. Do not convert 132 focused cases into full-gate, CP3 or production acceptance.

## 3. Substantive remaining findings and ownership correction

### BF-2b-2 / P1 — Actual side anchors still have no independent verifier

Current A8 never reads actual A4 `boundaryPaths` or `orientationValidated`, or A5 `directedSideAuthority`. Clearing an actual side path while holding genuine A5/A6/A7 fixed leaves the current consumed inputs unchanged. An independently authenticated outgoing or incoming wedge endpoint is therefore missing.

The immediate successor must derive first/last nonzero-segment anchors from actual A4 and A0 source winding, region, sheet, chart and barrier authority. It must check both the corresponding wedge endpoint and the published side-span endpoint. Comparing those two submitted records only with each other would preserve circular authority. A4's orientation assertion is a prerequisite, not a new proof of geometric orientation.

The producer skips a segment precisely when the reconstructed binary64 position difference has `squaredNorm()==0.0` (`RemeshPipeline.cpp:4289`). Barycentric inequality, exact rational nonzero length, or an added finite-norm requirement is not equivalent. The successor must explicitly adopt compatibility or separately change the owning producer and arithmetic contract. It cannot silently alter that decision inside a verifier patch. Local source-index safety needed by a new read does not establish BG-1 source extent/value authenticity.

### BH-1 / P1 — Endpoint checks leave complete directed-side payload unauthenticated

This is an additional explicit owner needed by the sequence, not a reason to withdraw the corner-support verdict. `SurfaceOccurrenceSideSpan` contains `support`, `interiorBinding`, `collinearEdge` and directed `isolationTransitions`; each side also has aggregate `isolationEvidence` (header fields at `RemeshPipeline.h:799–814`). Full side data is semantically consumed: A6's `quotient_side_is_hard_feature_protected` at `RemeshPipeline.cpp:6705–6721` uses each span's carrier, and A7's genuine-source-boundary check at `7871–7895` requires every span's collinear edge to have one incident source face. A8 has no reader for these payloads.

Concrete static falsifier: start with the genuine square records; locate an actual source-boundary span with a nonempty `collinearEdge` and one incident source face; clear that optional field only. Retain its support/interiorBinding, all wedge endpoints and all actual A4/A6/A7 values. Current A8 sees no changed input. An endpoint-only successor also sees unchanged endpoint bindings. Yet the A7 boundary justification encoded in that span is false. The mutable diagnostic records permit this tamper; no hypothetical checked constructor is required. No new runtime failure or default-adapter corruption is claimed.

Assign **BH-1a** to `M6-CP3-DEFN-P13-A5-SIDE-SPAN-CARRIER-VERIFICATION`: actual A4 positive-segment/span decomposition, source support/carriers and complete coverage, with independent missing/extra/foreign-carrier controls and authentic hard/source-boundary witnesses. Assign **BH-1b** separately to `M6-CP3-DEFN-P13-A5-SIDE-TRANSITION-INVENTORY`: per-span and aggregate directed evidence against actual A0/A4 certificates, with complete omission/duplication/reversal/foreign tests. Each needs its own exact DEFN → CB → TB → REV. Neither is folded into the anchor patch, and neither is discharged by the corner-wedge seam inventory. Both precede publication/eligibility claims that rely on these facts.

### BG-1 refinement / P1 — Source values, actual corner points and side geometry are different conjuncts

The existing BG-1 source-V extent/value/arithmetic obligation remains. It does not by itself bind an A5 point to the actual A4 corner chosen for that occurrence. A separate static falsifier changes an actual A4 diagonal-edge corner from weights `(0.5,0,0.5)` to `(0.25,0,0.75)` on face `(0,1,2)`, or the exact corresponding genuine representation. The typed edge support stays equal; paths and A5/A6/A7 stay fixed. CB295's entity guard still accepts, and an endpoint-only anchor check reads unchanged paths. This is precisely the point-equality exclusion already stated by the original review, now assigned an explicit owner so it cannot disappear between definitions.

Retain **BG-1a** for actual supplied-source extent/values and adopted arithmetic under the existing `M6-CP3-DEFN-P13-A7-SOURCE-GEOMETRY-BINDING`. Assign **BG-1b** to a separate `M6-CP3-DEFN-P13-A5-A4-CORNER-POINT-BINDING` for actual canonical A4 point → A5 occurrence consistency, preserving equivalent incident-face representations. Assign **BG-1c** to `M6-CP3-DEFN-P13-A4-SIDE-PATH-GEOMETRY` for actual path endpoint/corner coincidence and segment continuity. No nearest-point repair, geometry-as-identity or unproved floating/exact equivalence is authorized. Arithmetic compatibility and genuine witnesses must be frozen by each owner before its CB. These clarify existing source-attachment obligations; no stable regression is added.

### BF-2b-3 and directed wedge seams remain separate

Unique faces plus checked endpoints cannot prove a complete ordered interior fan. Omission, reversal, disconnected and interior-gap cases remain independently owned; two-face square controls cannot prove a larger disconnected fan. Bindings run outgoing → incoming, while RA-8 corner-isolation evidence runs incoming → outgoing. The full fan and the exact corner-wedge seam inventory need distinct definitions and real falsifiers. No producer search, route repair, representative face or single-region/component-per-quotient restriction is permitted.

## 4. Successor and preserved trajectory

The authorized successor is `M6-CP3-DEFN-P13-A5-SIDE-ANCHOR-VERIFICATION`, to be completed in this requested work session. It must freeze exactly one implementable endpoint-verification slice with an unapplied patch, complete findings, genuine controls, actual predecessor predictions and bounded stop rules. The user's request explicitly includes this successor; no additional permission is needed. All code/build/runtime work remains with its subsequent CB/TB/REV turns.

The [handoff](Future_Chat_Session_Handoff.md) and [TODO](../../TODO.md) carry the same ordered sequence. After endpoint verification: ordered fan → corner-wedge seam inventory → BH-1a side spans/carriers → BH-1b side transitions → BG-1a source geometry → BG-1b corner point → BG-1c side-path geometry → BE-3a lineage unions → BE-3b actual A6 equivalence then A7 projection → BE-4 vertex identity then quad-cycle publication → BE-5 source-grid eligibility. These are separate cycles, not one implementation assignment. Ordering independent BG-1 work after fan work is scheduling, not a proved prerequisite. HF-2/CA-6b, reachable ISO-2 and M7 remain independently owned.

Carry unchanged with existing tracker/task-index owners: BD-3/5, BC-1/2/3, BB/BA/AZ, AX-2, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a, H/V, R5d, D7/D11, HH1/HH2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality failures, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50 and O41/switch. BE-1/BE-2a/BE-2b/BD-1 and ISO-1 retain exact scopes. Mixed-component later-binding runtime witness remains unproved. Row82 still establishes only CornerSides/unsupported-arc-kind/region0 refusal, not mesh-stage isolation. The wrapper retains A5/A6/A7, not A0/A3; output rows are not identity.

Membership **1215**; accepted CP2 **491/491**; last strict TB220 **1127/1127**; TB221 prospective; stable **67 events / 17 categories / 50 recurrences**, debt **1**, deferred **81**; historical TB213 RED; route B open; production **accepted=false**. New BH-1 and refined BG-1 entries are static completeness obligations, not observed accepted-green losses. No registration, full gate or checkpoint promotion.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Section1: exact 132-row selector and original127 prefix; all127 actual normalized hashes verified. |
| Decisive claims independently re-derived | Original artifacts; 808 checksums,132 exact rows,127 comparisons,1746 source records, immutable inventories, exact patch replay and132 static bodies; root rerun PASS. |
| Non-vacuity checked | All five executed test bodies and checked factories; static read-set falsifiers for future anchors, complete sides and point binding; no mutant runtime claim. |
| Prior obligations discharged/carried | BF-2b-1 retained only; all named obligations above carried with explicit owners. |
| Stable accounting | 67/17/50, debt1/deferred81, membership1215; CP2 491/491, TB220 strict1127/1127; no promotion. |
| New candidates/obligations recorded | BH-1a/b static complete-side verification; BG-1a/b/c separated; tracker updated; no executed RED/stable event. |
| ORIENTATION currency line | TB-REV-254-R1,2026-12-10 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Scoped verdict/next priority updated; witness reference distinguishes executed controls from static counterexamples; incomplete-payload pattern recorded. |
| CHANGELOG | Review entry added; immutable source/runtime identities retained. |
| ROADMAP | M6 verification completeness clarified; no milestone/checkpoint movement. |
| Selector manifest | Registered selector bytes unchanged; current focused slice retained. |
| LESSONS | Existing Gate membership is the proof boundary; A typed product must carry every condition it claims; Freeze what is decided; name the rest as its own turn. No duplicate lesson. |
| Consolidation under CLEAN_UP_POLICY | Original REV254 preserved verbatim in D3 with byte hash/blob/recovery and folded index; current build/runtime/frozen authorities retained. |
| Successor frozen | Side-anchor DEFN; complete it under the user's explicit request, then issue its one exact implementation successor. |
| Turn boundary held | No product/test/fixture/build/registered-selector mutation or Directional compile/runtime. |
| review_check.py boundary | PASS; no semantic mutation, registered selectors and durable headings preserved. |
| Documentation drift audit | Zero errors; two existing handoff/ROADMAP navigation-size warnings and three protected-change notices covered by the user's explicit alignment/review/definition authorization. Policies unchanged. |
| STATUS lifecycle maintained | Direct connector entry and completion; review successor is the side-anchor DEFN. |
| Pushed to origin, branch in sync | Documentation published to configured working ref, then direct COMPLETE beacon and fetched equality verified. Local isolated worktree preserves an older checked-out configured branch; no remote side branch created. |
