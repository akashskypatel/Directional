# M6-CP3-DEFN-P13-A5-A4-CELL-OWNER-BINDING-REV — adversarial definition review

2026-12-10 UTC. **Approve the frozen BF-1 definition and unchanged three-file patch for CB-293. No blocking defect was found in the proposed product/API change or five falsifiers. Correct the frozen M6 input contract to explicitly include actual A4. BF-1 remains unimplemented and not yet accepted at runtime.**

Reviewed definition: [M6-CP3-DEFN-P13-A5-A4-CELL-OWNER-BINDING](Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_20261210.md). Exact prospective implementation and case authority: [CB293/TB252 manifest](gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Exact_Manifest.md) and [unapplied patch](Architecture_M6_CP3_CB293_P13_A5_A4_Cell_Owner_Binding_Exact.diff). [Independent byte/log recomputation](evidence/Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Review_Evidence_20261210.json).

## 1. Decision and architecture

Pipeline B remains the appropriate architecture: immutable upstream products own semantic facts; A8 checks those products without repairing them. BF-1 addresses one missing dependency in that architecture. A5/A6/A7 agreeing with one another does not establish that they cover the actual A4 cells or use each cell's actual region. The new independent comparison obtains its expected domain and owners from A4 itself.

| Decision | Scope |
|---|---|
| Definition approved | Actual A4 input, same source authority, exact unique cell-domain equality, per-occurrence actual-cell region, and preserved earlier refusal partitions. |
| Frozen patch unchanged | Header/API migration, verifier/wrapper/adapter changes and five tests; three exact pre/postimages and +575/-27 verified. |
| BF1-N1, resolved architecture clarification | Frozen M6 §§6.1–6.2 omitted A4 from the verifier dependency/recomputation list. Corrected in place in this review, with the prior wording and reason retained. No new product mechanism or test change. |
| Execution | CB-293 has not run. Rows 118–122 remain prospective. Their asserted producer premises are required, not assumed measured. |
| Broader acceptance | No full gate, registration, production claim or checkpoint promotion. BF-2, BG-1 and BE-3/4/5 remain distinct. |

Origin was fetched first; the clean working branch was fast-forwarded to reviewed entry `ba82d39f5`. The review entry beacon is `5ec8823bf`. The semantic pin is `07ceb5695e6e805e33e50ee5700c614da8065b49`; the read-only authority check proves ancestry and no product/test/build/fixture drift to the reviewed tree. Review analysis used three independent delegated source/evidence inspections in addition to the primary source review. No Directional compiler, executable, test, mutant or benchmark ran.

## 2. Independently rederived evidence

The original CB292/TB251 ZIPs, raw logs and source archive were reopened. Prior reports were used as locators, not as proof of their numbers. Static replay was performed outside the working tree and reversed byte-exactly.

| Object | Independent result |
|---|---|
| Frozen CB293 patch | 39,160 bytes; SHA-256 `bcf91bf1a0ea1e4ee92af1c0defedb294ee8ec1dfef0c4a744a7f440e7822463`; Git blob `a9ec21a305c12dfdbf9754c66e0ada66071fcd02`. |
| Header | `ae207321e45ffb32ed346c0fac3a29bc690285fb` → `ef5bf099ae77d15cd9237454ce63e926910ec8c0`; +14/-4. |
| Verifier/adapter source | `141e748c32155c808df033a9a620c1e5d5765fdb` → `2838a37efe31430550e30abda348b6594f8303f9`; +93/-8. |
| Tests | `2923c2774c1568c88140df6941c0d9094e2f5911` → `cba653d25145928b672dcf7bb76de399209fff4b`; +468/-15. Includes 447 appended lines and mechanical API migration; all 2,080 inherited ASSERT/EXPECT expression spans remain byte-identical. |
| Prospective selector | 26,656 bytes; SHA-256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`; 122 unique filters, 66 API / 10 completion / 46 producer. |
| Inherited selector prefix | Header plus all 117 TB251 rows, 25,827 bytes, exactly equal; SHA-256 `3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c`. |
| CB292 package 16334468548 | 42,329,388 bytes; SHA-256 `c96987227856ffed4ce99ad62184b71470a21152b4583ff15577f47a05df89d1`; 25/25 exact internal checksums and complete coverage. |
| TB251 result 16343474438 | Run `48421613650`; 823,970 bytes; SHA-256 `d810d2ef54f2df6d19931ee1a90208a2e87e77d63a0a1b71971012405ca91c2f`; 355/355 exact internal checksums and complete coverage. |
| TB251 actual outputs | All 117 exact filter identities, one selected passing test each, zero process/resource exits, raw and normalized hashes rederived. Existing 113 prediction files equal actual normalized logs; rows 114–117 were unpredicted and supply actual inherited predictions for TB252. |
| TB251 immutable inventories | Pre/post bytes equal. Source inventory has 1,716 regular files; each source archive Git blob and executable bit agrees with the pinned Git tree. Archive SHA-256 `d0b56b40ef145af36b421ed782a997de7b3eee793a17533287aa1dee79f531b1`. |

The TB251 non-self checksum manifest hash is `4bbc32b395d4c24176c14c8e03781f844f993c807b815022c2d58fbb3ac3dba1`. Row82's original raw/normalized hashes and literal early-refusal receipt agree with the frozen manifest. Its outcome still proves only the scoped CornerSides `unsupported-arc-kind` refusal, not mesh-stage sheet discrimination. Reopening these artifacts does not execute or accept the five new cases.

## 3. Product/API review

### 3.1 Actual upstream authority is mandatory

The patch replaces standalone source-authority/feature inputs with `const SurfacePhaseFrontProduct&` in `verify`, canonical `verify_records`, and `produce_verified_surface_products`. Canonical calls obtain `sourceTopologyRegions()` and `hardFeatureEdges()` from that product. The production adapter passes the same `phaseFront` used to produce A5. A repository-wide symbol census across source, headers, tests, benchmarks, Python and tutorial code found no omitted caller.

The explicit malformed-record seam returns `VerificationReport` only. `VerifiedSurfaceProducts` still has a private constructor; its sole product publication path calls canonical verification first. A mismatched diagnostic authority must either receive an unchanged earlier refusal or the new authority finding. It cannot produce successful verification or publish a wrapper through a legacy bypass. References are synchronous and non-retained; the wrapper continues to own A5/A6/A7 copies. This does not solve the later requirement to retain checked owners for typed identity publication.

Evidence: [header](../../include/directional/pipeline/RemeshPipeline.h) near 1588–1651; [source](../../src/pipeline/RemeshPipeline.cpp) near 9170–9195 and 9479; frozen patch lines 5–66 and 150–189.

### 3.2 Equality covers the complete stored source authority

The new equality checks face count, the full region vector, every row's topology and region, and the exact hard-feature set. `SurfaceTopologyRegion`'s default comparison includes region ID, source component, Euler characteristic, boundary-loop count, complete face/sheet membership, boundary edges and isolation seams. The row check additionally binds the representation map. The existing `matches_source_faces` preflight binds supplied F to the diagnostic authority; the new equality then binds it to actual A4. There is no hash, pointer, representative-face or component-ordinal substitute.

Evidence: [SourceTopologyRegions.h](../../include/directional/geometry/SourceTopologyRegions.h) near 28–32, 101–124, 160–232; patch lines 71–98. Source coordinates remain outside this comparison; BG-1 is not discharged.

### 3.3 Domain equality and owner lookup are complete and safe

The actual owner map is built only from `phaseFront.cells()`. It validates unique actual IDs and membership of each actual cell's region in that source authority. It then computes both differences, reporting every submitted foreign cell and every omitted actual cell before checking occurrence-region equality. This rejects empty and nonempty proper subsets while preserving surviving IDs.

The `actualCellRegions.at(id.cell())` access is justified: the unchanged preceding A5 identity partition requires each canonical cell corner to exist, to equal `OccurrenceId::from_cell_corner(cell.id, corner)`, and to have exactly one owner. Every occurrence reaching the new block therefore belongs to `cellById`; exact domain equality then proves membership in the actual map. No missing-key exception was identified for records passing those prerequisites.

Actual immutable A4 construction already excludes empty cells, duplicate cell IDs and invalid region owners at [SurfaceCellTracing.cpp](../../src/geometry/SurfaceCellTracing.cpp) near 10775–10800. The new defensive A4 findings are not falsely advertised as constructible malformed immutable-product witnesses.

### 3.4 Refusal precedence and cost remain bounded

The entire added block follows the original A0, A5 identity, source-incidence/chart-owner, chart-component and selected-step/value partitions and their finalizing returns. It precedes A6/A7/CrossStage validation. This preserves whole earlier finding sets, including faults on different occurrences and row113's omitted-hard-feature `a5:wedge-chart-owner` findings. The deterministic finalizer is unchanged.

The new work is source-inventory/feature equality plus ordered-map domain and owner lookups. It adds no chart graph build, producer traversal, retained reference or global solve. The stated cost is an incremental bound, not a benchmark or a claim about total verifier complexity. General-input scale/resource evidence remains separately owned.

## 4. Five falsifiers and non-vacuity

| Row | Why the proposed test reaches and distinguishes BF-1 | Exact expected new result |
|---|---|---|
| 118: authentic donor tuple | Reuses the real hard-rail same-support/different-region pair in one quotient class from carried row105. Baseline actual owner equality and distinct CellIds are asserted. The victim keeps ID, point/support, placement, cycle and downstream records; only the donor's complete authentic region/component/wedge/sheet/isolation tuple is copied. Equal support preserves earlier incidence predicates. A second, distinct occurrence's component fault checks whole-partition priority. | One A5 / OccurrenceOwnershipMismatch / `a5:a4-cell-region`, with victim cell and occurrence only. |
| 119: submitted foreign cell | Checks typed ID99 is absent, clones a complete cell and creates four coherent canonical corner IDs and directed sides, updating A5 counts. Iterators are reacquired before each vector growth; no invalidated iterator use found. Earlier schema/incidence remains valid; A6 is deliberately later. | One A5 / OccurrenceOwnershipMismatch / `a5:a4-foreign-cell`, foreign cell only. |
| 120: nonempty omitted component | Actual overlap fixture uses disjoint vertex domains 0–3 and 4–7. Baseline, both owner subsets, two components/loops and Euler2 are asserted. The test checks closure of all relevant A5/A6/A7 domains, paths, supports and whole loops before deleting one component; retained IDs/payloads are unchanged and only copied aggregate counts/census are recomputed. One component/loop and Euler1 survive. | Complete sorted A5 / OccurrenceOwnershipMismatch / `a5:a4-omitted-cell` set, each missing actual cell only. |
| 121: empty submitted domain | Nonempty actual A4 remains; all copied A5/A6/A7 record vectors are emptied, closed-complex view is asserted absent, counts/census become zero, and required flags are preserved. Complements row120 rather than replacing it. | Every actual cell reported as `a5:a4-omitted-cell`. |
| 122: split source authority | Genuine ordinary/split-isolation square products assert equal V/F and typed cell-region maps but different sheet/seam authority. Split records keep their matching diagnostic A0 while actual A4 is ordinary. A real boundary hard edge `(0,1)` separately isolates hard-feature equality because one-face edges are skipped before chart transitions. Earlier component refusal is retained as a priority control. | One A0 / SourceIncidenceMismatch / `a0:a4-source-authority`; separately one `a0:a4-hard-feature-authority`; all optional loci absent. |

The shared finding helper reverses A5 cells, occurrences and relations and compares full vectors. Row122 also reverses occurrence storage. The omission recount covers the actual verifier certificate fields, including relation joins/cycles, class-member counts, embedded vertices, complete boundary loops, connected components and Euler characteristic; it does not change semantic survivors or regenerate a smaller A4.

Static producer support for row122 is specific: source-region connectivity depends on components and hard-feature barriers, not sheet equality (`SurfaceCellTracing.cpp` near 11260–11595); the uniform grid uses geometry/target size and final IDs use sorted region/local-cell owners (near 15212–15217 and 20585–20660). The graph skips non-two-face edges before transition classification ([SourceChartTransitions.h](../../include/directional/geometry/SourceChartTransitions.h) near 753–756). This supports the frozen premises without inventing a runtime PASS.

The guards are discriminating: a contains-only lookup or nonempty guard cannot satisfy row120; an empty-domain special case cannot satisfy both omission rows; a label-only or F-shape-only comparison cannot satisfy row122; moving authority equality before earlier A5 refusals changes the priority controls. If any new producer premise fails in TB252, retain the failure and return to review. Do not weaken, substitute or repair the test inside TB.

## 5. Architecture correction made in this review

**BF1-N1 — resolved, nonblocking design-contract omission.** Frozen M6 §6.1 listed A0/A5/A6/A7, while §6.2 named ownership counts from A5. That list was insufficient for the every-accepted-A4-cell requirement in §§3.2–3.4: a coherent whole-component omission is invisible to downstream-only counts, and an authentic foreign region tuple is not the victim's actual owner.

The [frozen definition](Architecture_M6_Frozen_Definitions.md) now explicitly includes actual immutable A4, its source authority, the two-way cell-domain comparison and each occurrence's actual-cell region. The amendment preserves the former wording as superseded history, explains its counterexample, and states that it is a prospective CB-293 contract. The diagnostic seam's publication restriction and BF-2/BG-1/downstream exclusions are explicit. The change aligns the normative dependency with the already-frozen patch; it changes no code, witness, selector, acceptance threshold or prior scoped verdict.

## 6. Obligation disposition and trajectory

| Obligation | Disposition / next owner |
|---|---|
| BE-1 / BE-2a / BE-2b / BD-1 | Retain exact scoped acceptance. Mixed-component later-binding runtime witness remains explicitly unproved. |
| BF-1 | Definition independently approved; implementation and runtime remain open. Only CB-293 next, then immutable TB-EXEC-252, then independent TB-REV-252. |
| BF1-N1 | Resolved here by bounded frozen-contract amendment; no new stable regression or runtime candidate. |
| BF-2a / BF-2b | Wedge uniqueness, then complete ordered fan/side/seam verification, each with its own definition and CB/TB/REV. |
| BG-1 | Separate actual source-geometry definition and CB/TB/REV. Full source-attachment claims remain blocked on it. |
| BE-3a / BE-3b | A7 lineage-set projection; independently checked A6 equivalence authority; then A7 equivalence projection. Separate boundaries. |
| BE-4 / BD-2 / AX-2 | Checked typed vertex publication, then quad-cycle publication. Output rows and hashes are not semantic authority. |
| BE-5 / BD-4 | Source-grid eligibility and typed seam/occurrence/A3 consumption; M7 owns degradation. |
| BC-1 / ISO-1 / BD-3 / BD-5 / HF-2 / ISO-2 | Preserve early refusal only; interior rails, real multi-sheet reachability and independently consumed seam inventory remain open. HF-2 is not a proved universal reachability prerequisite. |
| Other carried owners | BC-2/3, BB/BA/AZ, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a/6b, H/V, R5d, D7, general-input D11, HH1/HH2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality REDs, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50 and O41/switch retain their existing evidence and owners. M7 remains separate. |

The next product slice is appropriately bounded: actual domain and cell-region checks share one upstream authority and must hold together. Splitting them into a contains-only intermediate contract would leave the precise omission counterexample unresolved. Combining them with fan reconstruction, source geometry or identity publication would mix independent proof obligations. The existing sequence in handoff and TODO therefore remains, with definition/review complete and CB-293 alone immediate.

Membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67 events/17 categories/50 recurrences; debt 1/deferred 81; TB213 RED; route B open; production accepted=false. No stable event, new witness debt, registration, promotion or performance attribution.

## 7. Bounded successor

```text
NEXT_TURN: M6-CP3-CB-293-P13-A5-A4-CELL-OWNER-BINDING
Owner: Implementation Agent; Code + Build only.
Authority: Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_20261210.md; Architecture_M6_CP3_DEFN_P13_A5_A4_Cell_Owner_Binding_Adversarial_Review_20261210.md; frozen M6 §§6.1–6.2; gates/Architecture_M6_CP3_CB293_TB252_A5_A4_Cell_Owner_Binding_Exact_Manifest.md.
Pin: source 07ceb5695e6e805e33e50ee5700c614da8065b49; CB292 package 16334468548; TB251 run 48421613650/result 16343474438.
Apply only the 39160-byte Architecture_M6_CP3_CB293_P13_A5_A4_Cell_Owner_Binding_Exact.diff, SHA256 bcf91bf1a0ea1e4ee92af1c0defedb294ee8ec1dfef0c4a744a7f440e7822463; verify all three exact pre/postimages.
Compile/package directional_compiled_api_tests, directional_surface_cell_completion_tests and directional_surface_cell_producer_tests with GMP ON, verified GMP/GMPXX and PRE_TEST. No Directional runtime or discovery execution.
Adapt the existing artifact harness mechanically; preserve normalizer, resources, inventory/dependency checks and all 117 actual inherited log predictions. Freeze exact immutable source/package evidence.
Stop on source/API/hash/compile/semantic drift. Do not redesign or weaken assertions. New producer-premise or inherited-finding failure is retained for review.
After CB closeout: separate TB-EXEC-252 runs the 122-row immutable slice; separate TB-REV-252 assesses it. These are conditional later turns, not part of CB-293.
BF-1 remains unaccepted until runtime/review. BF-2, BG-1, BE-3/4/5, HF-2/ISO-2 and M7 remain separate. No full gate, registration, activation or promotion; production accepted=false.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 25,827-byte header+117 rows SHA256 3cf7975ba80799b409aa4bf2e79fcf821871f0b2516c648a541bea126ab5b24c; 122-row full SHA256 e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e. Frozen, unregistered. |
| Decisive claims independently re-derived | Original 25/355 checksums, all 117 actual log identities/raw/normalized hashes, inventories and 1,716 source records; exact patch and pre/postimages; caller/partition/producer traces. |
| Non-vacuity checked | Section4; five independent prospective failures, complete findings and prior-priority controls; no new runtime claims. |
| Prior obligations discharged/carried | Section6; only BF-1 definition approval and BF1-N1 text correction, no product-obligation closure. |
| Stable accounting | 67/17/50, debt 1/deferred 81, membership1215; CP2 491/491, TB220 strict 1127/1127, TB221 prospective; TB213 RED. |
| New candidates/obligations recorded | BF1-N1 resolved normative input correction; tracker records approval and preserves BF-1 runtime-open status. No new product defect found. |
| ORIENTATION currency line | This definition review, 2026-12-10 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 definition approval and CB-293 priority; §4 unchanged because no executed witness changed; §8 unchanged because no new defect pattern. |
| CHANGELOG | Review entry added with unchanged patch/selector and evidence. |
| ROADMAP | Checked; no checkpoint or roadmap-direction change, so unchanged. |
| Selector manifest | Prospective entry clarified with separate full/prefix hashes and definition-review scope; no selector byte or registration change. |
| LESSONS | Existing titles: Each semantic fact has one producing authority; Independence is derivation over the same semantic object; A negative must reach the intended guard on a valid baseline; Compile, runtime, and acceptance are independent evidence. No duplicate lesson. |
| Consolidation under CLEAN_UP_POLICY | Consumed BF-1 assignment preserved verbatim in D3 and indexed with original bytes/lines/hash/blob; links repaired. Current definition, patch/selector, CB292/TB251, actual predecessor comparator and their accepted reviews retained. Cleanup run 48443087466 succeeded with zero temporary paths; mailbox preserved; no PR comments existed or were removed. |
| Successor frozen | Exactly CB-293; identical NEXT_TURN in handoff/TODO and same bounded 16-row sequence, with row2 immediate. |
| Turn boundary held | Runtime-free; no product/test/fixture/benchmark/build/selector byte mutation. Static postimages outside repository only. |
| review_check.py boundary | PASS: product/test/fixture/build/selector bytes unchanged; every frozen selector hash and rewrite-baseline durable heading preserved. Authority ancestry/source-to-head check also PASS. |
| Documentation drift audit | Zero errors. Five classified warnings: two pre-existing handoff/ROADMAP navigation budgets; three protected-change notices for the user-authorized handoff/orientation updates and bounded normative A4 correction. No policy edits, weakened acceptance or lost durable headings. NEXT_TURN is byte-identical in review/handoff/TODO, and the 16-row sequence agrees in handoff/TODO. |
| STATUS lifecycle maintained | Entry direct connector IN_PROGRESS at 2026-12-10T00:45:39Z. Closeout action: publish direct COMPLETE with the same start, empty resume and exact CB-293 successor after durable publication and successful cleanup; final beacon is the last repository write. |
| Pushed to origin, branch in sync | Confirmation action: push the reviewed tree to origin on the configured working branch, fetch and verify clean git status -sb with zero ahead/behind; repeat the read-only fetch/status confirmation after the final direct COMPLETE beacon. No self-referential commit hash is embedded. |
