# M6-CP3-DEFN-P13-A5-CELL-INTERIOR-FAN-VERIFICATION

Date: 2026-12-10 UTC. **COMPLETE as a runtime-free definition of the BF-2b decomposition and its first exact implementation, BF-2b-1.** Only `M6-CP3-CB-295-P13-A5-A4-CORNER-SUPPORT-BINDING` is immediately authorized. Side-anchor, ordered-fan and directed-seam proof remains open in the separate dependent slices below. No product patch is applied; no compilation, Directional runtime, discovery or CI dispatch occurs in this definition.

## 1. Authority, decision and bounded exit

[TB-REV-253-R1](Architecture_M6_CP3_TB_REV_253_R1_Adversarial_Review_20261210.md) retains BF-2a on the original CB294/TB253 evidence: 127 exact PASS, 122 actual original TB252 normalized matches and 778 checksums. The pending successor required full actual-cell-interior fan verification and explicitly required splitting independently owned boundaries. Source inspection identifies a missing prerequisite: BF-1 authenticates actual cell domain/region, but no verifier reader binds an occurrence's source entity to that actual cell's canonical corner role.

This definition completely freezes that first independently useful correction, including its exact patch and tests. CB does not invent a witness or algorithm. Remaining dependent boundaries have named semantics, admissible witnesses and stop rules, without implementation authorization. This follows existing LESSONS **Freeze what is decided; name the rest as its own turn**, **Split a patch at the stage boundary**, **Independence is derivation over the same semantic object**, and **A witness must be capable of falsifying its assertion**.

Normative owners: [DESIGN §§5, 8–9](DESIGN.md); [frozen M6 R2 §§3.2–3.4, §§6.1–6.3 and RA-1/RA-8/RA-9](Architecture_M6_Frozen_Definitions.md). A4 owns the actual canonical corner, A5 publishes its occurrence, and A8 checks correspondence and emits a report only. The bounded §6.2 amendment explicitly permits this elementary check without authorizing a producer decision procedure or repair.

Rejected alternatives are: trusting A5's own point/support/side spans as expected authority; comparing raw source-face rows or world positions; accepting a cell-level support set; combining independent support, side-anchor, fan and seam repairs in one CB; and delegating test design through a prose-only implementation assignment. Each misses the owning boundary or obscures independent falsification.

## 2. Exact BF-2b-1 predicate and scope

For every actual immutable A4 cell `c` and canonical corner role `k ∈ {0,1,2,3}`, the earlier identity and BF-1 domain partitions already establish that the published `cornerOccurrences[k]` is exactly `OccurrenceId(c.id,k)` and exists once. Resolve only `c.corners[k].face` and `.barycentric` through the already constructed `SurfacePointSourceSupportResolver(sourceFaces)`:

```text
expected = source_support(actual_A4_cell.corner[k])
require expected.valid()
require expected.identity == submitted_A5_occurrence[OccurrenceId(c.id,k)].support
```

Compare the complete typed `SourceSupport` variant/payload. Expected support comes exclusively from actual A4, never from A5, a representative, a caller-supplied owner map or an aggregate cell set. The local `SurfacePoint` is an ephemeral primitive value, not a new semantic authority.

The 27-line insertion iterates actual cells and four roles, using existing A5 maps only for lookup after their complete validation partitions. It creates no graph, extra resolver, persistent cache, API/header, route or product. Invalid resolution short-circuits before reading an absent identity. It processes every affected corner before finalizing and returning.

Work is four existing-resolver calls per actual cell plus existing map lookups. The resolver copies incident-face vectors for edge/vertex support, so work depends on queried incidence, not constant time independent of valence. Report storage is proportional to affected corners; finalizer behavior is unchanged.

**Entity and role binding only:** `SourceSupport` contains no edge parameter or face-interior point coordinate. Equal edge/face support does not prove equal points. This slice does not establish point coincidence, source-coordinate binding, side anchors, fan coverage/order/contiguity or seam inventory. Existing kernel/tolerance remains unchanged; RA-9 specifies `1e-8` for span support. Exactness means typed-entity equality under that kernel, not a new exact barycentric classifier. BG-1 remains separately owned.

## 3. Complete refusal partition

Insert immediately after BF-2a's complete uniqueness partition and before `// A6 identity/indexing and exact-ledger partition.` Preserve every complete earlier partition: A0 source; A5 identity/cycles; support/sheet/region/isolation/chart; complete chart component; selected-step/value; actual A4 source/hard-feature authority; actual cell validity; both directions of the actual/submitted cell-domain bijection; actual-cell region; BF-2a uniqueness. An earlier-owned fault on a different later occurrence still retains the whole earlier vector.

| Field | Exact value |
|---|---|
| Stage | `VerificationStage::A5` |
| Code | `VerificationFailureCode::SourceSupportIncidenceMismatch` |
| Site | `a5:a4-corner-support` |
| Cell / occurrence | Actual A4 CellId and its canonical OccurrenceId(cell,role) |
| Relation / quotient class | Absent |
| Multiplicity | One per affected canonical corner, including invalid actual A4 support |
| Collection/order | All cells/roles, existing semantic finalizer, complete refusal before A6 |

No enum, existing predicate, diagnostic locus or report-order changes. Actual A4 and A5 storage order may differ. Reversal of actual A4 cells and A5 cells/occurrences/relations must preserve the full finding vector.

## 4. Five exact prospective tests

All five tests append after the complete existing `SurfaceCellTransitionQuotientTests.cpp`. Genuine baselines produce A4/A5/A6/A7 through existing builders. Changed A4 drafts are diagnostic adversarial inputs republished through the existing checked factory, whose success is asserted before verification. They are **not valid regenerated producer outputs**. A missing prerequisite fails; no skip, invented positive or replacement fixture is allowed.

| Row / exact identity | Required premises and result |
|---|---|
| 128 — `M6CP3.VerifierRejectsA4CornerRoleSupportPermutation` | Verify genuine square; bind four actual traces to produced A5 point representations. Rotate actual A4 corner records while preserving their support multiset. Require at least two changed roles and precisely all affected role findings. |
| 129 — `M6CP3.VerifierRejectsInvalidActualA4CornerSupport` | Independently mutate actual corner to negative face, out-of-range face, NaN barycentric, zero barycentric sum and out-of-range barycentric. Each checked factory must succeed, then produce exactly the specified singleton finding. |
| 130 — `M6CP3.VerifierReportsAllActualA4CornerSupportMismatches` | Copy genuine different-support/same-region donor traces into two distinct actual cells, leaving A5/A6/A7 untouched. Require both findings under ordinary and reversed-source-row fixtures and actual-A4/A5 storage reversal. |
| 131 — `M6CP3.VerifierPreservesGenuineAndReexpressedA4CornerSupports` | Genuine ordinary, reversed-row, split, reversed split and hard-rail products pass. Genuine union must contain vertex/edge/face-interior support; typed support by OccurrenceId is source-row invariant. Separately re-express the same vertex/edge point by exact source-vertex weight transfer into another incident triangle, including split sheets; this scoped diagnostic control passes and defeats raw face-row equality. It is not regenerated producer or general point-equivalence evidence. |
| 132 — `M6CP3.VerifierPreservesEarlierPartitionsBeforeA4CornerSupport` | Combine support mismatch with earlier identity, two-finding source incidence, component, omitted actual-cell domain, single/multiple BF-2a duplicate faults. Require exact earlier vectors. Also preserve malformed-F A0, actual-A4 diagnostic authority and hard-rail selected-step/value precedence. |

The helper compares full reports, reverses actual A4 cells and A5 cells/occurrences/relations, then compares again. All optional loci participate in equality. Role rotation defeats set/representative checks; multi-cell faults defeat first-hit checks; alternate representation defeats raw face equality. Existing headers, constructors, fixture lifetimes and iterator invalidation were independently reviewed twice. There is no compile claim.

Non-vacuity is grounded in source: A5 resolves actual `cell.corners[role]` at `RemeshPipeline.cpp:4465–4471` and stores that support at `4674–4678`. The checked A4 factory (`SurfaceCellTracing.cpp:9982–11185`) never reads cell corner payloads; its cell loop checks IDs/regions. An isolated actual-corner mutation therefore changes a previously unread A8 input while every old consumed value remains equal. Removing the new guard restores the old decision by static reasoning, not an executed mutant.

The existing `M6CP1.A7ExactSourceSupportAcceptsVertexEdgeAndFaceInteriorClasses` uses square plus hard rail and asserts all three kinds. Actual square/split-square diagonal-center edge and seam-endpoint vertices supply alternate-triangle premises. These justify the frozen tests but do not replace TB254 execution.

All 127 inherited outputs remain strict predictions. Selected support-only A5 tampering already returns at `a5:support-resolver`; donor-region tests retain equal support and earlier owner refusals; A7 mutations leave actual A4/A5 support untouched. Genuine A5 uses the same actual corner and adopted kernel. No selected verifier test coherently changes both point/support to another actual corner or mutates actual A4 corner payloads. No extra graph changes chart-tally scope.

## 5. Frozen byte authority

Preimage: CB294 source `7a646b59a8535d291a41be10082ccbb7683916bd`, compile run `48472100917`, package `16366288835`. Package ZIP 42542955 bytes, SHA256 `49aed08b7d2a649b4a87c0083f06f9b320589b6a13c51e2f94d0601646fd4bb9`; source tar `aa89be189af144af12dd0df2d9fdd1b40830312fde362223584e27536d27d6f0`. Documentation since the pin changes no semantic preimage.

Actual runtime predecessor: TB253 run `48480620560`, result `16371350957`, ZIP 844695 bytes, SHA256 `bc01bc053c08830e8024dc523950c094120405bf7f9098e5d7b50140615472a4`; non-self SHA256SUMS hash `e262b84ee2e1bd7a726c51763a03670cb53d6c6e27608de2c6d25213b0c08060`, 384 entries. Original raw logs and selector remain independent authority.

| Deliverable | Frozen role |
|---|---|
| [Exact unapplied patch](Architecture_M6_CP3_CB295_P13_A5_A4_Corner_Support_Binding_Exact.diff) | 19326 bytes, SHA256 `a5c3148f6811efd2b8747c23445deaf78f0bb5e588c92415e06a07d321375753`; +27 verifier/+346 appended test lines, two semantic paths. |
| [Exact manifest](gates/Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Exact_Manifest.md) | Complete images, selector/inheritance and boundaries. |
| [Prospective case manifest](gates/Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Slice_Case_Manifest.tsv) | 132 rows, 28591 bytes, SHA256 `bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`; exact original127 prefix plus five GUARD/PASS rows. |
| [Actual inherited hashes](gates/Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Inherited_Log_Hashes.json) | All127 original TB253 raw/normalized hashes; 60558 bytes, SHA256 `3adc8148ae89d34ce5c70184c37ec33e31f49917911903278bd47cd0be862332`; no synthetic output. |

| Path | Preimage Git blob / SHA256 / bytes | Postimage Git blob / SHA256 / bytes | Delta |
|---|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `4556b2e95fd052af2a21638f4a1f64cf3b0e9f9d` / `d910b93a0c7c7bc019517d6418e6511da904d593e5c8c25d1b74b74b7a7c1e03` / 942319 | `713d88cd7ebd7dc591307844648500a20e574a32` / `28ccf54323212bf05a534f92dacd48231d778bd16e5e55839c7c8d3096bdf3ea` / 943540 | +27/-0 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `fbe3ba85136484615ba87e386130f546d96530d6` / `d11b8eb9c490c44a3576cd1a22dfc8e14d0323bc42c7d942c3061e9477b77813` / 688225 | `2d172c2416dffe3bf7bc6e917c637e8535cf442e` / `c540b4b2964f105a27ca2fb799c28b45503968e3db705407733eda4d484c4649` / 705176 | +346/-0 |

The original selector is 27614 bytes, SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`, blob `bf17808fc596c0299ce6fb7659a3819b89842fdf`. Its entire header+127 rows is the exact new prefix. Prospective blob `e0f757823c14069d0e00e97ea40cd3659da4b6ce` contains 66 API / 10 completion / 56 producer selections, unique identities/filters and contiguous rows1..132, actual TAB fields and LF lines. Registered membership is unchanged.

All127 actual inherited normalized outputs have ordered `row<TAB>normalized_sha256<LF>` digest `26e00d8f4ba712e1d4986153a5c599498ed324aebbfa3c0b6a38ab87b4f430e4`. Derive prediction bytes from authenticated original raw logs; compare all `(row,identity,test,binary,raw_sha256,normalized_sha256)` values against the frozen JSON. The JSON cannot manufacture predictions. Normalize only CRLF and the predecessor's exact GTest timing expressions. Preserve row82's actual early-refusal receipt and all other semantic diagnostics. New rows128–132 have no fabricated raw predictions: exact PASS and their in-body assertions are mandatory.

Static `git apply --check --whitespace=error` plus isolated scratch forward/reverse replay reproduce both images; the old 688225-byte test file is the unchanged prefix. No semantic patch is applied in the working tree.

## 6. Separate CB295, TB254 and REV254

### 6.1 CB295 — implementation, compile and immutable harness only

Apply only the exact two-path patch to the frozen preimages. Verify postimages, old test prefix and complete semantic delta against CB294. No additional product/test/fixture/header/CMake/workflow or registered-selector changes. Documentation and the expressly permitted generation-specific artifact harness are separately identified control/evidence work.

Compile/package only `directional_compiled_api_tests`, `directional_surface_cell_completion_tests`, and `directional_surface_cell_producer_tests`, with established GMP enabled, GMP/GMPXX linkage and PRE_TEST configuration. Record actual source SHA/tar/inventory, dependencies, configure/build exits, link evidence, package IDs/checksums and `runtimeExecution=false`; verify one static body per selected test, 132/132. No Directional test/discovery/list/version/benchmark execution in CB.

Create `tools/a5_a4_corner_support_artifact_harness.sh` by mechanically adapting accepted `tools/a5_wedge_uniqueness_artifact_harness.sh`: executor `5de70431fce94476d575f9acb6fab39b69241d74`, script blob `0c5ef7e9a647e7f390caf63237c1897c187b7d5d`, SHA256 `e7ab78edf16b3eb809552d328cfe2ec70b0082e63d267697c5b5ae6f9b0cef04`. Preserve its normalizer/classifier, extraction/dependency checks, source comparison, per-filter processes, resource capture, complete RED collection, evidence checkpoints and immutable pre/post inventories.

| Binding | Exact adaptation |
|---|---|
| Current turn/source/package | TB-EXEC-254; actual completed CB295 source/package/run/ZIP/source-tar values; `PRIOR_SOURCE=7a646b59a8535d291a41be10082ccbb7683916bd`. Never guess future package IDs or archive counts. |
| Prior result | TB253 result16371350957/run48480620560, 844695 bytes, ZIP/manifest hashes above, 384 entries. |
| Frozen source/executor files | This definition, manifest, patch, prospective selector, original127 selector and all127 inheritance JSON; identical authenticated bytes in source archive and executor; exact existing dependencies/gitlinks; exactly the two postimages above. |
| Current selector | Prefix `splitlines(keepends=True)[:128]`; 132 unique identities/filters, rows1..132; distribution66/10/56; `selected[127:]` is exactly §4's five names. |
| Prior execution boundary | Artifact is **CB294 package16366288835**, not result16371350957; exact prior source. Prior planned/attempted/executed/passed127, normalized_equal122, turn TB-EXEC-253. Preserve every valid/preflight/postflight/complete/zero-error and forbidden-operation false check. |
| Prior prediction partition | Original rows1–122 have equal prediction files; rows123–127 were unpredicted (`predicted_log_equal is None`, prediction `none`). Derive all127 new predictions from original raw logs without rewriting that historical fact. |
| Inheritance | Exactly127 cases and complete identity/raw/normalized equality; ordered digest above; label `TB253-raw-log`. |
| Row82 | Actual TB253 raw SHA256 `eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b`; normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. Preserve literal receipt: sheets3, multiSheetRegions1, isolationSeams12, cutWalkArcs56, CornerSides/unsupported-arc-kind/region0, completed NotApplicable. No mesh-stage claim. |
| Current completion | Planned/complete/executed/PASS132, normalized_equal127, rows128–132 unpredicted; matching labels/paths and prior253 directory names only. |

Prior row count, prior predicted count and current row count differ: no global numeric replacement. Preserve semantic-comparison coverage of workflows, cmake, headers, fixtures and dependencies; only existing document/control bookkeeping exclusions apply. No new normalization, classifier, acceptance allowance or infrastructure redesign. Source/package and executor frozen authorities must match, including later index edits. With unchanged output categories, result checksums cover399 non-self files (`132 raw +132 resource +127 predictions +8 other`); unique complete inventory coverage is authoritative, not the count alone. Bind actual executor blob/hash after construction.

Stop for Review if any exact patch/preimage/postimage fails, a premise is missing, a compile failure requires changing the frozen patch, or another semantic deviation is needed. Do not silently repair the definition. Long remote work uses a durable resume handoff; compile success is not runtime acceptance.

### 6.2 TB-EXEC-254 — one immutable 132-case slice

Verify exact package/source/selector/dependencies, static bodies, original TB253 checksums and all127 prediction bytes before execution. Run each exact filter once in a fresh process using the frozen harness and preserved execution-view/mode policy. No rebuild/configure/relink/discovery, source/test/fixture/selector repair, retry-to-green or opportunistic benchmark.

Require132/132 exact PASS,127/127 actual inherited normalized byte matches, all five new full assertions, unique complete checksums and equal immutable inventories. Capture all selected PASS and RED evidence using the predecessor collection contract. Any failed premise, changed prior output/finding, missing selection or drift returns to Review with original evidence. No registration, full-gate, checkpoint or production claim.

### 6.3 TB-REV-254 — independent BF-2b-1 decision

Reopen original CB295/TB254/TB253; rederive exact source/patch/prefix, all132 outcomes,127 actual inherited matches, inventories and genuine/diagnostic witness distinction. Check discrimination against role-set, representative-row and first-hit substitutes and complete earlier priority. Accept/reject only actual canonical-corner source-entity binding. Point/geometry, anchors, fan and seams remain open. Only then freeze side-anchor verification against established evidence.

## 7. Dependent slices and production trajectory

The full BF-2b obligation is unchanged. This definition's bounded exit does not declare full fan verification complete.

| Order | Separate turn | Boundary |
|---|---|---|
| 1 | COMPLETE: TB-REV-253-R1 and this DEFN | Retain BF-2a; exact support patch/tests/inheritance frozen; no runtime. |
| 2 | **NEXT: M6-CP3-CB-295-P13-A5-A4-CORNER-SUPPORT-BINDING** | Exact two-path implementation, three GMP targets, immutable package/harness. |
| 3 | M6-CP3-TB-EXEC-254 | Immutable132 cases,127 actual predecessor comparisons. |
| 4 | M6-CP3-TB-REV-254 | BF-2b-1 acceptance/refusal only. |
| 5 | M6-CP3-DEFN-P13-A5-SIDE-ANCHOR-VERIFICATION → own CB/TB/REV | Actual A4 first-positive outgoing/last-positive incoming anchors; RA-1 collinear winding, RA-9 support, actual orientation/domain and source/region/hard-feature boundaries. Authenticate A5 anchor/side facts. Explicitly settle positive-length/source-coordinate compatibility; no silent arithmetic change. |
| 6 | M6-CP3-DEFN-P13-A5-ORDERED-FAN-VERIFICATION → own CB/TB/REV | Accepted support/anchors; consecutive winding-directed A0 adjacency, exact endpoints, support-kind cardinality and region/component/barrier containment. State same-face endpoint convention/A4 interior premise. Real omitted/reversed distinct-face negatives may use the ordinary square; disconnected/interior-gap coverage requires an actually accepted sufficiently large fan, which two-face squares cannot provide. |
| 7 | M6-CP3-DEFN-P13-A5-WEDGE-SEAM-INVENTORY → own CB/TB/REV | Accepted fan; complete directed seam list, reversed from outgoing→incoming fan to incoming→outgoing evidence per RA-8. Missing/extra/duplicate/reversed/foreign negatives and actual multi-sheet positives. No search for a replacement certificate or repair; exact keyed inventory lookup remains permitted. |
| 8 onward | Existing BG-1, BE-3a, A6 then A7 BE-3b, BE-4/BE-5 definitions | Separate handoff/TODO owners. Actual-cell/fan/lineage prerequisites precede typed publication; full source attachment also needs BG-1. HF-2/ISO-2 and M7 remain distinct. |

Later fan verification may check submitted pairwise incidence; it cannot reuse A5's decision procedure. Face support requires its one supported face; edge support uses only actual incident faces; vertex steps must satisfy source-winding predecessor-edge adjacency. No sorting, missing-face fill, rerouting, representative selection, single-component/region-per-quotient restriction or repair. Same-face endpoint equality alone is not a new geometric proof.

Current A5's positive-length decision uses reconstructed position squaredNorm, so an exact barycentric replacement is a compatibility decision for the later anchor definition. Do not silently import it into this support-only slice or claim BG-1 closure. Stop the relevant later definition if actual anchors, adopted arithmetic, same-face interior premise or real discriminating witnesses cannot be established. Resolve the precisely named owning boundary in another small executable slice; never transfer open-ended search/test design to CB. No later code is authorized before its own exact freeze.

## 8. Preserved state and immediate NEXT_TURN

BF-1/BE-1/BE-2a/BE-2b/BD-1 and ISO-1 retain scoped decisions. BF-2a alone is discharged; BF-2b-1 is defined, unimplemented/unexecuted. Other BF-2b, BG-1, BE-3/4/5 and every named R1/handoff obligation remain open. SourceSupport equality is not coordinate equality. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false. No registration/promotion.

```text
NEXT_TURN: M6-CP3-CB-295-P13-A5-A4-CORNER-SUPPORT-BINDING
Owner: Implementation Agent; Code + Build only.
Authority: Architecture_M6_CP3_DEFN_P13_A5_Cell_Interior_Fan_Verification_20261210.md and gates/Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Exact_Manifest.md.
Preimage: CB294 source 7a646b59a8535d291a41be10082ccbb7683916bd; verify both frozen semantic preimages.
Apply only Architecture_M6_CP3_CB295_P13_A5_A4_Corner_Support_Binding_Exact.diff, SHA256 a5c3148f6811efd2b8747c23445deaf78f0bb5e588c92415e06a07d321375753: +27 verifier/+346 appended test lines, actual A4 canonical-corner typed support after BF-2a and before A6.
Compile/package directional_compiled_api_tests, directional_surface_cell_completion_tests and directional_surface_cell_producer_tests with GMP/GMPXX/PRE_TEST; no Directional runtime/discovery. Bind actual source/package/executor and the permitted mechanical artifact harness.
Preserve the exact original 127 TB253 rows and all 127 actual normalized predictions. Prospective TB254: 132 rows, selector SHA256 bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370.
Stop on mismatch, missing premise, changed prior behavior or required deviation; return evidence to Review without weakening/repairing the freeze.
Then M6-CP3-TB-EXEC-254 -> M6-CP3-TB-REV-254. Side anchors, full fan, seams, BG-1 and BE-3/4/5 remain separate; production accepted=false.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Original127 SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`; exact new132 prefix/hash verified. |
| Decisive claims independently re-derived | R1 original evidence; exact candidate pre/post blobs/hashes, scratch patch replay, entire old test prefix, unique selectors and all127 actual normalized hashes. |
| Non-vacuity checked | Five exact prospective cases traced against genuine fixtures, checked-factory admission and old/new consumed inputs; two independent static audits; no runtime claim. |
| Prior obligations discharged/carried | BF-2a retained; BF-2b split; all R1/handoff owners carried. |
| Stable accounting | Membership1215; CP2 491/491; TB220 strict1127/1127;67/17/50;debt1/deferred81; no promotion. |
| New candidates/obligations recorded | Existing P1 BF-2b refined; no new executed RED/stable loss. |
| ORIENTATION currency line | R1 and this definition,2026-12-10 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Current scope/next updated; prospective witnesses and owner-binding pattern in reference; no false fan closure. |
| CHANGELOG | Combined R1/DEFN entry. |
| ROADMAP | Checked; no checkpoint transition. |
| Selector manifest | Registered bytes unchanged; separate prospective slice only. |
| LESSONS | Existing named lessons applied; no duplicate. |
| Consolidation under CLEAN_UP_POLICY | Original REV253 preserved verbatim in D3/index; current build/runtime/frozen authorities retained. |
| Successor frozen | Exactly CB295, §§3–6 exact findings/tests/patch/inheritance/stops. |
| Turn boundary held | No product/test/fixture/build/registered-selector mutation or compile/runtime; patch unapplied. |
| review_check.py boundary | PASS: no product/test/fixture/build/registered-selector mutation; all durable sections preserved. |
| Documentation drift audit | Zero errors. Protected-document edits are authorized by the user's explicit alignment/DEFN/handoff request and changes authorization; pre-existing handoff/ROADMAP size warnings do not change authority. Original review and consumed assignment preserved verbatim; no broken live links. |
| STATUS lifecycle maintained | Canonical DEFN direct connector entry; final COMPLETE names CB295. |
| Pushed to origin, branch in sync | The final direct canonical STATUS COMPLETE beacon follows the configured-ref documentation push and names CB295; final local/remote equality is verified at that head. |
