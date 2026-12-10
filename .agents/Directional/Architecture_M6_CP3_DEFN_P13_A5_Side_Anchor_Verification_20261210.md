# M6-CP3-DEFN-P13-A5-SIDE-ANCHOR-VERIFICATION

2026-12-10 UTC. **COMPLETE as a runtime-free definition of BF-2b-2.** The sole immediate implementation turn is `M6-CP3-CB-296-P13-A5-SIDE-ANCHOR-VERIFICATION`. The exact product/test patch is unapplied. No compilation, Directional executable, discovery or CI execution occurred in this definition.

## 1. Decision, ownership and deliberately bounded exit

[TB-REV-254-R1](Architecture_M6_CP3_TB_REV_254_R1_Adversarial_Review_20261210.md) retains BF-2b-1, actual A4 canonical-corner typed entity support, on original CB295/TB254 evidence. That support does not prove the side anchors. Current A8 never reads actual A4 `boundaryPaths` or `orientationValidated`, or the A5 published side-span endpoint bindings. Deleting/reversing a genuine A4 path therefore changes none of the verifier's old consumed fields while A5/A6/A7 remain fixed. This is a concrete independently falsifiable boundary before ordered-fan verification.

Freeze only: for each actual A4 side, the first retained positive segment authenticates the outgoing corner's first wedge binding and the side's first published span binding; the last retained positive segment authenticates the incoming corner's last wedge binding and the side's last published span binding. Compare complete `(face topology, sheet, chart)` triples. A4 owns canonical side roles/orientation; A0 owns typed incidence, source winding, region, sheet and hard barriers. A8 checks submitted facts and emits findings. It calls no occurrence/quotient/geometry producer, generates no replacement span or fan, and repairs nothing.

Owners: [DESIGN §§5, 8–9](DESIGN.md), [frozen M6 R2 §§3.2–3.4, §6.2 and RA-1/RA-8/RA-9](Architecture_M6_Frozen_Definitions.md). The §6.2 elementary-check allowance extends only to the bounded predicate below; it does not authorize repeating the A5 fan/transition decision procedure.

Rejected alternatives: taking A5 side spans as expected authority; comparing only wedge-to-side self-consistency; checking only the outgoing anchor; comparing raw face rows; selecting a representative incident face; silently replacing the existing positive-length arithmetic; using the full A5 producer as the verifier; combining complete fan, seam and side-span validation with this patch; and requiring an implementation agent to invent tests. Each loses a specific owning boundary or independent falsifier.

This slice does **not** prove actual-corner point coincidence, path/corner endpoint coincidence, path continuity, full side-span coverage/maximality/support/collinear carrier/evidence, ordered fan adjacency/completeness, directed seam inventory or actual source-coordinate authenticity. Those remain separately assigned BG-1a source V, BG-1b canonical-corner point, BG-1c path geometry, BH-1a span/carrier, BH-1b side transitions and later BF-2b owners. A source entity is not a point. A verified endpoint binding is not verified full side authority.

## 2. Exact elementary predicate and arithmetic compatibility

### 2.1 Complete inherited priority

Insert the complete new pass immediately after the complete `a5:a4-corner-support` partition and before `// A6 identity/indexing and exact-ledger partition.` Earlier A0, identity/cycle, complete source-incidence, chart-component, selected-step/value, diagnostic-A4 authority, actual cell-domain/region, BF-2a uniqueness and BF-2b-1 support partitions remain byte-identical. An earlier-owned fault anywhere preserves its complete earlier vector, even when a path fault appears first in storage.

### 2.2 Actual side endpoints

For each immutable actual cell:

1. Require `orientationValidated`; otherwise record exactly one cell-orientation finding and skip its anchor checks.
2. For each canonical side `s`, inspect **actual** `boundaryPaths[s]` in its original directed order. For each segment validate face range, finite barycentrics, `abs(sum−1) <= 1e-8`, `min >= −1e-8`, and local F-index range before any V read. Reconstruct each endpoint with the same three-term Eigen expression used by A5; require finite reconstructed positions.
3. Skip a segment **iff** `(end.position - start.position).squaredNorm() == 0.0`. Remember only the first and last retained segment. An empty/zero-only path or an invalid segment cannot establish either anchor. No point, route, support span or fan is synthesized.
4. Resolve only these two retained endpoint segments through the already constructed support resolver and chart graph. No extra chart graph or per-occurrence component reconstruction.

The local V bounds/finite checks make the new reads safe; they do not authenticate V against the A4/A7 producer source. No BG-1a, BG-1b or BG-1c completion is claimed. Start/end finite-position checking is exactly the producer's prerequisite. Midpoint support uses face and barycentrics only; no extra midpoint world-position finiteness predicate is introduced.

### 2.3 Bindings from elementary A0 facts

For each retained anchor segment, validate a submitted wedge endpoint binding by the following rejection-only predicate:

- The segment row and claimed typed face resolve in actual A0, and both lie in the actual cell's topology region.
- Claimed sheet and chart exactly equal actual A0 sheet and the existing chart graph's chart at that claimed face; the segment row also has a chart.
- Resolve start, end and open-interior midpoint using the existing resolver and RA-9 kernel. The midpoint weights are `0.5 * (startBarycentric + endBarycentric)` with the producer's finite/sum/min preconditions. A collinear edge exists exactly when midpoint support is an edge and both endpoint supports lie in its closure.
- Without such an edge, the claimed face must equal the segment row's typed face topology.
- With such an edge, A0 must supply one or two incident faces and the claimed face must be among them. The edge-second vertex's **unsnapped** barycentric parameter must differ at the two endpoints; its sign determines directed edge orientation. Exactly one incident source face must contain that directed edge in its winding, and it must be the claimed face. The region check above applies at genuine boundaries and hard rails as well as ordinary interior edges. The claimed face is the unique winding-selected incident face in the actual cell’s region, with its own authenticated sheet/chart. No segment-row/interior-face chart-equality rule or fan-crossing proof is introduced.

Finally require the first published side span's complete `interiorBinding` to equal the now independently authenticated outgoing wedge binding, and the last span's binding to equal the authenticated incoming wedge binding. Empty submitted spans fail both endpoints. Checking both A5 readers matters: A6 and A7 consume directed-side data separately from corner wedge endpoints. Other span support/carrier fields remain BH-1a, and side-transition inventory remains BH-1b.

For side `s`, outgoing is canonical corner `s`; incoming is canonical corner `(s+1)%4`. Equivalently, a corner receives the last segment of side `(k+3)%4` and the first segment of side `k`. Wedge storage is outgoing→incoming, while RA-8 directed seam evidence is incoming→outgoing; this patch checks no seam transitions.

### 2.4 Numerical decision

Preserve the existing **binary64 reconstructed-position zero test**, rather than introducing an exact barycentric-length rule or a `finite && > 0` norm test. Distinct finite endpoint coordinates may square to zero by underflow; finite endpoints may produce an infinite squared norm. A5 skips exactly the former and retains the latter. Translation/rounding can change this retained-segment classification. This is a compatibility decision, not a claim that the arithmetic proves geometric point authenticity or is scale invariant.

The new underflow test uses unchanged genuine square V/F and prepends/appends diagnostic segments with endpoint weights `(1,0,0)` and `(1,1e-200,0)`. It asserts a nonzero reconstructed delta whose squared norm is exactly zero and an existing genuine anchor on the other source face. Such segments must be skipped; treating barycentric inequality as positive selects the wrong face and fails. No test freezes the known BG-1a defect by asserting acceptance of a huge or translated foreign source matrix. Overflow compatibility follows the literal preserved expression; a separately regenerated extreme-scale production witness is not claimed.

Work is linear in inspected actual path segments, plus up to two endpoint-anchor checks per side and existing map lookups. Each endpoint-anchor check makes up to three support-resolver calls (start, end and midpoint), so a side uses at most six such calls. Support resolution costs include copied incident-face vectors; no constant-valence claim. Findings are proportional to affected cells/endpoints. The scan retains constant-size endpoint pointers and primitive point values. Transient support-resolution results copy incident-face vectors, so their storage scales with the queried incidence rather than being constant independent of valence. Report storage scales with affected endpoints/cells; finalizer behavior is unchanged.

## 3. Exact findings

All new findings use `VerificationStage::A5` and `VerificationFailureCode::SourceIncidenceMismatch`; no enum/API change.

| Condition | Site | Cell / occurrence | Multiplicity |
|---|---|---|---|
| Actual cell orientation premise absent | `a5:a4-cell-orientation` | Actual CellId; occurrence absent | One per affected cell; no anchor findings for that cell |
| Missing/invalid first positive segment, wrong outgoing wedge triple, empty side spans or wrong first-span triple | `a5:a4-outgoing-anchor` | Actual CellId and canonical occurrence at `s` | One per affected outgoing endpoint |
| Missing/invalid last positive segment, wrong incoming wedge triple, empty side spans or wrong last-span triple | `a5:a4-incoming-anchor` | Actual CellId and canonical occurrence at `(s+1)%4` | One per affected incoming endpoint |

Relation and quotient-class loci are absent. Collect all new findings before finalization/return. No dependence on actual-cell or submitted-cell/occurrence/relation storage order. A cleared single side produces two distinct endpoint findings; two cleared sides in different cells produce all four, sorted by the existing semantic finalizer.

## 4. Eight frozen prospective tests

All append to `SurfaceCellTransitionQuotientTests.cpp`; no previous byte changes. Baselines use genuine existing A4→A5→A6→A7 producers. Adversarial actual A4 drafts republish through the existing checked factory and assert construction succeeds. They are diagnostic malformed inputs, not regenerated valid producer outputs. A missing fixture premise fails the test and returns to Review; no skip or alternate fixture search is authorized.

| Row / exact `M6CP3.` test suffix | Frozen discrimination |
|---|---|
| 133 `VerifierRejectsMissingAndZeroOnlyA4SidePaths` | Empty path and all-zero segment path with genuine fixed downstream; exact two findings. Two-cell cleared paths require all four. Ordinary/reversed-row fixtures and storage reversal. |
| 134 `VerifierRejectsInvalidA4SideAnchorInputs` | Negative/out-of-range segment face, NaN weights, zero weight sum, negative barycentrics; two findings. Independently `orientationValidated=false` gives the exact singleton cell finding. |
| 135 `VerifierBindsIncomingAndOutgoingWedgeAnchors` | Genuine same-sheet two-face occurrence. Remove first, remove last, or reverse two distinct bindings. Earlier source/component/uniqueness predicates still pass; expect outgoing only, incoming only, or both. |
| 136 `VerifierBindsPublishedSideEndpointAnchors` | Change only first/last published span sheet or chart, or clear spans, leaving actual A4 and genuine wedge endpoints fixed. Exact affected endpoint vector, including both when one span owns both ends. |
| 137 `VerifierUsesActualA4SidePathAndSourceWinding` | Genuine boundary and hard-rail paths, ordinary/reversed source rows. Independently assert positive segments' RA-9 midpoint edge support; zero segments are ignored using adopted arithmetic. Reverse only actual A4 path/direction. Source-boundary winding is missing or hard-rail winding names the other region; both anchors fail while all submitted A5 authority stays genuine. |
| 138 `VerifierPreservesGenuineSideAnchorsAndZeroSegments` | Genuine square, reversed square, split square, reversed split and hard rail pass. Adding valid exact-zero segments before/after every actual path leaves complete reports empty under storage reversal. |
| 139 `VerifierPreservesSideAnchorBinary64ZeroPredicate` | Distinct-barycentric underflow segments on unchanged source are skipped; nonzero delta/zero squared norm and wrong-face discrimination premises are explicitly asserted. |
| 140 `VerifierPreservesEarlierPartitionsBeforeSideAnchors` | Path fault plus identity, complete two-occurrence source incidence, chart component, omitted actual-domain, complete two-occurrence uniqueness, complete two-occurrence corner support, region, malformed-F A0, diagnostic actual-A4 authority and hard-rail selected-step/value faults. Exact earlier findings remain authoritative; full storage reversal. |

The common helper checks complete `VerificationFailure` vectors, including all optional loci, before and after actual A4 cell and A5 cell/occurrence/relation reversal. The source-winding test's expected result is not a producer replay: direction alone changes a genuine actual path while earlier consumed inputs and submitted anchors remain fixed. The wrong wedge and wrong published span cases independently prevent either reader being used as authority for the other. Zero controls falsify taking raw first/last stored segments. Clearing two actual paths falsifies first-hit-only reporting.

All132 inherited outputs remain strict unchanged predictions. Earlier A5 failures return before this pass; downstream A6/A7-only tampering leaves genuine side anchors unchanged. TB254 row131's alternate-face actual-corner representations change only `corners[k]`, not `boundaryPaths`, so the new check does not introduce row equality or defeat accepted typed-support representation independence. New source arithmetic does not run on any earlier refusal. Every selected genuine fixture was built using the unchanged A5 rule that this elementary predicate validates. No runtime result for these eight tests is claimed before TB255.

## 5. Exact byte authority

Preimage semantic source is CB295 `86bf042a463bf03cdcb504885002d5a6a19eaf98`, compile run48609143085/package16434282969. Package ZIP42,654,976 bytes, SHA256`4cb4e5c1be86533cbc0bdcfc77dbf3e0d87f390882a5ac336a97f2d4b2e8b005`; source tar SHA256`9a030a5f54d37e9b6ec837dc8d3dca5157d29d138ec2a61eba27bbfffdc4cee4`. Documentation after this source changes no semantic preimage.

Original runtime predecessor is TB254 run48622658290/result16445198323: ZIP855,381 bytes, SHA256`2cc5b3d600cfbc07104a9396130d9c72b2d0410f61ecb62dacafb3228687ead8`; non-self manifest SHA256`3c485be4d9ba09cb99736f0431022d9e3744bd812c283c6a37fde2d86874b1c2`,399 entries. Original raw logs, not report prose or synthesized output, own all132 inherited predictions.

[Exact patch](Architecture_M6_CP3_CB296_P13_A5_Side_Anchor_Verification_Exact.diff):26,514 bytes, SHA256`699cc638f5b691918ee33b2017ca98f5f78911b656696cb007e611b9829b68e0`; +145 verifier/+365 appended test lines, two paths. [Exact manifest](gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Exact_Manifest.md) owns independently rederived selector/hash/source records and all132 original raw/normalized inheritance tuples. The [prospective selector](gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Slice_Case_Manifest.tsv) has140 rows: exact original header+132-row prefix plus the eight rows above. Distribution66 API/10 completion/64 producer; no registration. The selector is30,043 bytes, SHA256`ca965ed83123e5b28c6f279ef60751342d6e598c380d8dc85a6c38cc8c6f1771`, Git blob`e812680af1d7be6a073bdcfd16b924fa9844eed5`. The complete132 inheritance JSON is62,713 bytes, SHA256`287f4893cf1a3a990b3e7fbc5a52f96aa24a994fa617607ff890d30648f249d5`, Git blob`ffd4068174e4c4701a49e5cd142451d7b014ff95`; ordered normalized digest`6b104393fa1f05fbdac59a0872f24184686607a7b85ea09129951261f1cbe9a5`.

| Path | Preimage blob / SHA256 / bytes | Postimage blob / SHA256 / bytes |
|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `713d88cd7ebd7dc591307844648500a20e574a32` / `28ccf54323212bf05a534f92dacd48231d778bd16e5e55839c7c8d3096bdf3ea` /943540 | `c2a300eb570b588fb65b589e7c23f3d517bcc29c` / `aaaa4c40b1802211450d9b9227902346ace33b2494cf3b67edfe129c134364ff` /951406 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `2d172c2416dffe3bf7bc6e917c637e8535cf442e` / `c540b4b2964f105a27ca2fb799c28b45503968e3db705407733eda4d484c4649` /705176 | `af5c24f41e74d81994dfa9fe989d0b7f2f8584d5` / `bf1b0a119cd843042013232d5fee7e771d10672a607a35753cba2661f768d9d9` /722697 |

Original132 selector28,591 bytes, SHA256`bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`. Preserve its entire byte prefix. New rows have no fabricated log predictions. Static `git apply --check --whitespace=error` succeeds; isolated scratch replay and the complete old test prefix remain mandatory before release. Live product/test source stays unchanged in Review/DEFN.

## 6. Separate CB296, TB255 and REV255

### CB296 — exact implementation and compile/package only

Apply only the exact two-path patch after checking both preimages; verify both postimages and entire705176-byte old test prefix. No product/header/API/fixture/CMake/workflow/registered-selector changes beyond the frozen delta. Documentation and the explicitly permitted generation-specific harness are separately identified control/evidence work.

Compile/package only `directional_compiled_api_tests`, `directional_surface_cell_completion_tests`, and `directional_surface_cell_producer_tests`, with GMP/GMPXX and PRE_TEST. Bind actual source SHA, source archive/inventory, dependencies, configure/build exits, link evidence, package IDs/checksums and `runtimeExecution=false`. Exactly one static body per selected filter,140/140. No generated Directional runtime/discovery/list/version/benchmark.

Mechanically adapt accepted `tools/a5_a4_corner_support_artifact_harness.sh` into `tools/a5_side_anchor_artifact_harness.sh`. Frozen predecessor executor21d78683304c724f4c0c8685ddb41b2073b32857, harness blobffe363b3e9e218738f4a4cc587dcd573a0911177,33950 bytes, SHA256`41bf333e5d6474bee6708ffd4d0cc7f21a93a36fac7be31b58d108a85be39a51`. Preserve normalizer/classifier/extraction/dependency checks, full semantic inventory coverage, per-filter process execution, resource capture, complete RED collection, evidence checkpoints and immutable pre/post comparisons.

| Binding | Exact adaptation |
|---|---|
| Current | TB-EXEC-255; actual completed CB296 source/package/run/archive, no guessed IDs; prior source86bf042a463bf03cdcb504885002d5a6a19eaf98. |
| Prior result | Original TB254 run48622658290/result16445198323,855381 bytes, hashes above,399 entries. |
| Prior compile boundary | CB295 package16434282969, not the TB254 result; exact source. Prior planned/attempted/executed/passed132 and normalized_equal127. |
| Prior prediction boundary | Historical rows1–127 predicted;128–132 unpredicted. Derive all132 new prediction files from original TB254 raw logs; never rewrite history or fabricate eight new outputs. |
| Frozen authority | This definition, exact manifest, patch, prospective140 selector, original132 selector, complete132 inheritance JSON; identical authenticated source-archive/executor bytes and exact unchanged dependencies/gitlinks. |
| Current selector | Header+132-row prefix (`splitlines(keepends=True)[:133]`);140 unique identity/filter rows,66/10/64; exactly the eight appended filters above. |
| Current completion | Planned/complete/executed/PASS140, normalized_equal132, rows133–140 unpredicted, prediction label `TB254-raw-log`. Expected result420 non-self files (`140 raw +140 resources +132 predictions +8 other`); unique complete inventory coverage is authority, not count alone. |
| Row82 | Preserve actual raw`eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b`, normalized`bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`; sheets3/multiSheetRegions1/isolationSeams12/cutWalkArcs56, CornerSides/unsupported-arc-kind/region0, NotApplicable. No mesh-stage claim. |

Prior predicted count127, prior total132 and current total140 differ: no global numeric replacement. No new normalization, acceptance exception, source exclusion or infrastructure redesign. Freeze actual executor blob/hash after construction and verify source/executor authority equality. A failed preimage, compile failure requiring patch change, missing witness premise or changed earlier output returns to Review; no silent repair or weaker assertion.

### TB-EXEC-255 — one immutable140-case slice

Verify exact package/source/selector/dependencies,140 static bodies, all original TB254 checksums and132 actual prediction bytes before execution. Extract preserving archived mode bits with the accepted harness; no Python `zipfile.extractall` permission repair. Execute every exact filter once in a fresh process. No rebuild/relink/configure/discovery, source/test/fixture/selector repair, retry-to-green or opportunistic benchmark.

Require140 exact PASS,132 actual inherited normalized byte matches, all eight complete new assertion bodies, unique complete checksums and equal immutable inventories. Preserve all PASS/RED/invalid evidence. Any failed premise, unexpected finding, inherited difference or drift goes to Review with original evidence. No registration, full gate, checkpoint or production promotion.

### TB-REV-255 — independent endpoint-anchor decision

Reopen original CB296/TB255/TB254. Rederive exact patch/source/prefix, all140 outcomes,132 actual inherited comparisons and inventories. Check incoming/outgoing independence, actual A4 path authority, canonical source winding and barriers, complete typed triples, exact-zero/underflow controls, true earlier partition priority and full finding-vector invariance. Accept/refuse only BF-2b-2 endpoint anchors. Then complete the separate ordered-fan definition; full fan, directed seams, BH-1a/BH-1b and BG-1a/BG-1b/BG-1c remain unproved until their own evidence.

## 7. Sequence, preserved state and NEXT_TURN

Completed: TB-REV-254-R1 and this BF-2b-2 definition. Immediate sequence: **CB296 → TB-EXEC-255 → TB-REV-255**. Later separate cycles: ordered-fan DEFN→CB→TB→REV; wedge seam inventory; BH-1a full span/carrier authority and BH-1b exact side transitions; BG-1a source V, BG-1b canonical-corner point and BG-1c path geometry; BE-3a lineage union; A6 then A7 equivalence authority; BE-4 vertex identity then quad-cycle publication; BE-5 source-grid eligibility. HF-2 and ISO-2 remain separately owned. Handoff/TODO hold the full ordered dependency sequence.

All prior scoped acceptances retained. BF-2b-2 is defined only, unapplied and unexecuted. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false. No full-fan, source-geometry or production acceptance.

```text
NEXT_TURN: M6-CP3-CB-296-P13-A5-SIDE-ANCHOR-VERIFICATION
Owner: Implementation Agent; Code + Build only.
Authority: Architecture_M6_CP3_DEFN_P13_A5_Side_Anchor_Verification_20261210.md; gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Exact_Manifest.md.
Verify CB295 source 86bf042a463bf03cdcb504885002d5a6a19eaf98 semantic preimages. Apply only Architecture_M6_CP3_CB296_P13_A5_Side_Anchor_Verification_Exact.diff, SHA256 699cc638f5b691918ee33b2017ca98f5f78911b656696cb007e611b9829b68e0 (+145 verifier/+365 tests); verify both postimages.
Compile/package directional_compiled_api_tests, directional_surface_cell_completion_tests and directional_surface_cell_producer_tests with GMP/GMPXX/PRE_TEST. Bind actual source/package/executor and the frozen mechanical harness adaptation; no Directional runtime/discovery.
Preserve all 132 original TB254 rows and actual normalized predictions. TB255 selects 140 exact cases: 132 inherited plus 8 new unpredicted tests.
Stop for Review on hash/source/premise mismatch, changed inherited behavior, or required semantic deviation; preserve evidence without weakening the freeze.
Then M6-CP3-TB-EXEC-255 -> M6-CP3-TB-REV-255. Full fan/seams, BH-1a/b, BG-1a/b/c and downstream lineage/publication stay separate; production accepted=false.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Original132 SHA256`bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`; exact140 prefix in manifest. |
| Decisive claims independently re-derived | Exact source readers, constructor admission, numerical predicate, source-winding law, patch images and original runtime inheritance. |
| Non-vacuity checked | Eight exact prospective tests; independent static audits; no runtime claim. |
| Prior obligations discharged/carried | BF-2b-1 retained; BF-2b-2 fully defined; ordered fan/seams/BH-1a/BH-1b/BG-1a/BG-1b/BG-1c/BE-3/4/5 and all R1 handoff owners carried. |
| Stable accounting | Membership1215; CP2 491/491; TB220 strict1127/1127;67/17/50;debt1/deferred81; no promotion. |
| New candidates/obligations recorded | Side anchors remain BF-2b; separate full-span and point-binding gaps named by R1. No new executed RED or stable loss. |
| ORIENTATION currency line | Combined R1/DEFN,2026-12-10 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Currency/§3/§7 updated to defined-only CB296; §4 reference holds eight prospective witnesses; §8 checked and retained. No false fan/point closure. |
| CHANGELOG | R1 and completed DEFN entries record distinct verdict and prospective scope. |
| ROADMAP | Checked; no checkpoint transition. |
| Selector manifest | Registered bytes unchanged; prospective140 slice only. |
| LESSONS | Existing single-authority, falsifiable witness, exact scope and no-known-defect-as-success lessons applied. |
| Consolidation under CLEAN_UP_POLICY | Original REV254 retained verbatim by R1; consumed side-anchor assignment/sequence (5344 bytes, SHA256 `edc60e01347c8d395601406ba08a871b2874b0a6964878cd90139d1fd03e73eb`) preserved verbatim in D3/index. Current source/runtime/freeze authorities retained. |
| Handoff / TODO | Identical 1294-byte CB296 NEXT_TURN; identical 23-row sequence with CB296, TB255 and REV255 separate; all later owners retained. |
| Workflow / temporary state | Ten durable workflows and dispatcher slot retained; no temporary callers/markers/observations/payloads or source-branch mailbox; no dispatch or workflow/control mutation. |
| Boundary and publication | Boundary PASS: no live product/test/build/registered-selector mutation; durable headings preserved. Documentation audit: 0 errors; two existing size warnings and four protected-document notices covered by explicit authorized review/definition work. Exact coherent tree is published to the configured working branch, followed by final COMPLETE beacon. |

Independent static freeze evidence: [audit JSON](evidence/Architecture_M6_CP3_CB296_Side_Anchor_Definition_Static_Audit_20261210.json), SHA256 `d8680b88eca1e5c0198dbced26d6ceed2940601559c657f1b86025633ca1e1c6`. It records exact forward/reverse replay, live source/preimage equality, preserved705176-byte prefix, all eight identities,132 rederived predictions,140-row selector, predecessor harness syntax and19 independently matched manifest SHA256 values. No compile/runtime occurred.
