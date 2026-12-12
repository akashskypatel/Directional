# M6-CP3-DEFN-P13-A5-WEDGE-UNIQUENESS — BF-2a frozen definition

Date: 2026-12-10 UTC. **COMPLETE as a runtime-free definition; unimplemented and unexecuted.** Immediate implementation successor: `M6-CP3-CB-294-P13-A5-WEDGE-UNIQUENESS`. This is the separately authorized successor to [TB-REV-252-R1](Architecture_M6_CP3_TB_REV_252_R1_Adversarial_Review_20261210.md), which retains BF-1 on its exact accepted scope. No Directional compile, test execution, discovery, benchmark or CI dispatch occurred in this definition.

## 1. Authority and exact deliverables

The [frozen M6 definitions](Architecture_M6_Frozen_Definitions.md), R2 §§3.2–3.4 and §6, require independently verified occurrence/wedge authority. RA-11 is authoritative for the three-field `CornerWedgeFaceBinding`: face, sheet and `SourceProjectionChart`. Branch rotation belongs to selected-face-labelled placement provenance. R1 reconciles the stale R2 wording; this definition does not add a binding field or alter identity.

The immutable implementation preimage is CB293 source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`, run `48444187187`, package `16354590799`. Package ZIP SHA256: `11f325a7fe701591ce7d8b8cf57d895199a53405509a99b3f5de579c45b5a8a8`; source archive SHA256: `8178350c8c9a602b0d9ea5a9a2254138039ab24c6f28a6cd8c2222a73ba720e8`. The actual runtime predecessor is TB252 run `48448343840`, result `16354933901`, ZIP SHA256 `fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379`. R1 independently reopens these originals and TB251; its [recomputed evidence](evidence/Architecture_M6_CP3_TB_REV_252_R1_Recomputed_Evidence_20261210.json) records exact selections, logs, 749 checksums and source/inventory agreement. Documentation commits since the source pin change no product/test preimage.

| Deliverable | Role |
|---|---|
| [Exact unapplied patch](Architecture_M6_CP3_CB294_P13_A5_Wedge_Uniqueness_Exact.diff) | Only two semantic paths: 18 added verifier lines and 447 appended test lines; SHA256 `b70ecf72d981af65e45893c1ff0638b5f2dabe6b50e6d9ca002765b42f949b29`, 25,241 bytes. |
| [Exact manifest](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Exact_Manifest.md) | Patch/selector identities, exact pre/post Git blobs and SHA256 values, source and execution contracts. |
| [Prospective 127-case manifest](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Slice_Case_Manifest.tsv) | Exact original 122-row byte prefix plus five new GUARD/PASS rows. No registration or accepted-selector replacement. |
| [All-122 inherited log hashes](gates/Architecture_M6_CP3_CB294_TB253_A5_Wedge_Uniqueness_Inherited_Log_Hashes.json) | Actual TB252 raw and normalized hashes for every inherited row, including its five formerly unpredicted rows. No synthetic expected output. |

The exact source/test postimages are respectively `4556b2e95fd052af2a21638f4a1f64cf3b0e9f9d` and `fbe3ba85136484615ba87e386130f546d96530d6`. Preimages are `2838a37efe31430550e30abda348b6594f8303f9` and `cba653d25145928b672dcf7bb76de399209fff4b`. The manifest owns the complete values. Static apply checking and independent scratch replay reproduce both postimages; all pre-existing test bytes remain the exact complete prefix. The patch remains unapplied to product/test source in this turn.

## 2. The defect and the smallest valid correction

**BF-2a / P1:** A8 authenticates each A5 wedge binding, but does not reject repeated source faces within one occurrence. At the pinned source, `RemeshPipeline.cpp:8331–8368` checks support/sheet/region membership and deduplicates the sheet projection; `8404–8443` authenticates chart/component identity. Copying an already authentic face binding preserves every one of those predicates. Actual A4 authority/domain/owner checks at `8471–8543` do not read this sequence. A source-reference census finds no later old-verifier reads of `cornerWedgeBindings` after the component partition. The copied binding therefore reaches the old success path with every other record unchanged.

That is a **static counterfactual**, not a newly executed RED or mutant. The existing vertex-fan producer already rejects repeated faces at `RemeshPipeline.cpp:4607`; edge support adds a second face only when it differs, and face-interior support emits one. The verifier must check that elementary producer invariant independently, using the published typed face values, without calling the producer's fan walk or repairing its result.

For each occurrence `o`, let `B(o)` be its submitted ordered `cornerWedgeBindings`. The new predicate is:

```text
for all i != j in B(o): B(o)[i].face != B(o)[j].face
```

Equality is complete typed `SourceFaceTopologyKey` equality. The domain is **one occurrence**. Different occurrences may reference the same source face; an occurrence may legitimately contain several distinct faces. Different faces may share a sheet and inner `FieldChartId`. No source row, component label, representative face, sheet-only value or chart ordinal substitutes for the face key.

The patch scans each occurrence's actual submitted vector with a fresh local `std::set<authority::SourceFaceTopologyKey>`. It emits one finding on the first repeat in that occurrence and continues to inspect every other occurrence. It does not sort, deduplicate, mutate or publish a repaired binding vector. Complexity is `O(sum_o b_o log b_o)` time and `O(max_o b_o)` temporary key storage, where `b_o` is that occurrence's binding count. There is no chart graph construction, new API/header, producer algorithm, ownership/lifetime change or new persistent cache.

**Scope limit:** pairwise uniqueness is one necessary conjunct of the ordered cell-interior fan contract. It does not prove side anchors, completeness, orientation, order, contiguity or exact seam inventory. BF-2b remains separately owned even if every BF-2a case passes. Frozen §6.2 explicitly permits this elementary reject-only check; it does not authorize a larger verifier reconstruction or producer decision procedure.

## 3. Complete refusal partition and deterministic finding

The new pass is a separate whole-collection partition immediately before A6 identity/indexing, at original `RemeshPipeline.cpp:8545`. It follows all complete existing partitions: A0 source checks; A5 identity/cell cycles; support, sheet, region, isolation and chart binding; full chart-component identity; selected-step/value binding; actual A4 source/hard-feature authority; actual cell validity; exact bidirectional A4/A5 cell-domain equality; and actual-cell region ownership.

Each earlier partition must still finish collecting all its findings and return before the new pass. An earlier-owned fault on a different, later occurrence still outranks a duplicate on the lowest occurrence ID. Interleaving uniqueness with the existing per-occurrence binding or owner checks is outside the frozen patch because it can truncate or contaminate the earlier complete refusal vector.

| Field | Exact value |
|---|---|
| Stage | `VerificationStage::A5` |
| Code | `VerificationFailureCode::SourceIncidenceMismatch` |
| Site | `a5:wedge-face-uniqueness` |
| Cell | Affected `OccurrenceId.cell()` |
| Occurrence | Affected complete `OccurrenceId` |
| Relation / quotient class | Absent |
| Multiplicity | Exactly one finding per affected occurrence, regardless of number of repeats or distinct repeated faces |
| Collection and order | All affected occurrences; existing `finalize_verification_report` supplies deterministic semantic sorting/de-duplication, then immediate refusal before A6 |

No failure enum or report ordering changes. Top-level cell, occurrence and relation storage reversal must preserve the full vector. Exact finding equality includes all optional loci and the site, not merely an enum, substring or nonempty result.

## 4. Five frozen prospective tests and their discriminating premises

All five are `M6CP3` producer tests, appended after every existing assertion. They use genuine existing producers and the accepted BF-1 full-vector/reversal helper. Failure to establish a premise is an assertion failure; no conditional skip, fabricated product, reduced baseline or weakened expected finding is authorized.

| Row / exact test | Required witness and result |
|---|---|
| 123 — `M6CP3.VerifierRejectsRepeatedGenuineWedgeFace` | First verify real seam-free square products. Independently assert nonempty bindings, authentic source faces/regions/sheets/chart-face labels and original pairwise distinct faces. Copy one authentic binding while leaving all other records unchanged. Require the exact singleton finding; several additional copies still produce one finding for that occurrence. |
| 124 — `M6CP3.VerifierReportsAllRepeatedWedgeFaces` | Require a genuine multi-face wedge with distinct original keys. Appending its first binding creates a nonadjacent repeat; the final adjacent pair is explicitly distinct. Corrupt a second occurrence and repeat its binding more than once. Require exactly both occurrence findings, with no truncation or extra multiplicity. |
| 125 — `M6CP3.VerifierPreservesDistinctWedgeFacesUnderSourceFacePermutation` | Genuinely rebuild ordinary square, explicitly reversed source-face-row square and split-isolation square. All must verify and contain actual multi-face wedges; ordinary/permuted positives must contain distinct faces sharing an inner `FieldChartId` and sheet, and the split positive must contain multiple sheets. Face reuse across different occurrences must remain legal. Compare typed face domains by `OccurrenceId` under row permutation, then require identical duplicate findings in both square representations. |
| 126 — `M6CP3.VerifierPreservesPriorPartitionsBeforeWedgeUniqueness` | Put the duplicate on the lowest occurrence ID and the earlier-owned support, sheet, region, chart or component fault on a distinct later occurrence. Include an exact two-finding source partition and identity control. Also retain malformed supplied F, real isolation transition and selected-step/value precedence controls. Every earlier complete vector must remain exact. |
| 127 — `M6CP3.VerifierPreservesA4PartitionsBeforeWedgeUniqueness` | Combine a duplicate with genuine ordinary/split source-authority mismatch, separately different actual hard-feature authority, coherent foreign-cell substitution requiring both foreign and omitted domain findings, and an authentic same-support donor-region tuple. Each must retain its complete earlier BF-1 vector. |

The existing `bf1_expect_findings` helper takes records by value, compares the complete expected vector, reverses A5 cell/occurrence/relation storage, and compares again. Nested binding growth does not invalidate outer-vector iterators. New tests do not reuse outer references after identity/domain cases grow their outer vectors; immutable producer fixtures outlive the records that reference them. Existing types, headers and helper operators suffice; there are no newly invented compile dependencies.

Accepted predecessor source establishes the nonempty genuine premises: ordinary/permuted multi-face wedges at tests `13019–13058`; split-isolation multi-binding/multi-sheet wedges at `12953–12985` and `13333–13396`; source-row-invariant occurrence IDs at `4676–4712`; selected-step/value arithmetic at `11901–11918`; actual donor-region splice and split authority at `13513–13573` and `13852–13914`. These source observations support the definition, but do not replace execution of the new assertions in TB253.

Two limits matter to the oracle. `SourceProjectionChart` contains both its inner `FieldChartId` and its source face; different faces can share `binding.chart.chart`, but cannot share their complete face-bearing `binding.chart`. The positive compares the former. Its row-permutation face-domain comparison sorts **copies** only; it neither changes submitted vectors nor claims full fan-order invariance.

After earlier authentication, a repeated face necessarily has its authentic sheet and complete chart. A complete-binding-tuple uniqueness implementation would therefore be extensionally equivalent on reachable authenticated inputs. The exact source pins the required face-key implementation; this definition does not invent a runtime witness distinguishing those equivalent implementations. The five cases do distinguish global uniqueness, singleton wedges, sheet-only or chart-ordinal-only uniqueness, adjacent-only checks, first-occurrence-only refusal and loss of earlier whole partitions. Removing the new guard leaves the old accepted path for the isolated authentic duplicate by static source reasoning; no mutation execution is claimed.

## 5. Exact inheritance and immutable execution contract

The original TB252 selector is 26,656 bytes, SHA256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`, Git blob `dad0c74218d2f1d9235b4d21d0098f8979bcc18a`. Its header and all 122 rows remain the exact byte prefix of the prospective 127-row manifest. Actual TAB-separated fields and LF-separated lines are preserved. The new selector is 27,614 bytes, SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`, Git blob `bf17808fc596c0299ce6fb7659a3819b89842fdf`. Distribution becomes 66 API, 10 completion and 51 producer selections; every row remains GUARD/PASS, with no added registered membership.

All 122 inherited expected normalized outputs come from actual TB252 raw logs. The frozen inheritance JSON is 58,372 bytes, SHA256 `9e93615190dcdd58862538953ef4b6a635072fb7d672b2d310ced57e1ad67085`. Its ordered `row<TAB>normalized_sha256<LF>` digest is `8874b7456e2deb88570021dda8084c0adc842548f50830890596119a1c375059`. Independently reopen the original result, verify complete unique non-self checksum coverage and each recorded raw hash, and reproduce these normalized hashes with the unchanged predecessor normalizer. Preserve the actual row82 isolation receipt and all other semantic bytes. The five new rows have no fabricated raw-log predictions: their exact in-body premises/findings and PASS are mandatory.

### CB294 — exact implementation, compile and package only

Apply only the frozen two-path patch against both exact preimages. Verify both postimages, the complete unchanged inherited test prefix and the full semantic delta against source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`. Only `src/pipeline/RemeshPipeline.cpp` and `tests/SurfaceCellTransitionQuotientTests.cpp` may change semantically; documentation/control bookkeeping remains separately identified. Compile `directional_compiled_api_tests`, `directional_surface_cell_completion_tests` and `directional_surface_cell_producer_tests` with the established GMP-backed configuration, GMP ON, both GMP/GMPXX linkage verified, and PRE_TEST discovery mode. Do not execute a test, discovery binary, Directional program or benchmark in CB.

Record actual source commit, complete source archive/inventory, build and executor identities, compile exits, link evidence, package checksums and immutable files. Verify 127 exact test bodies statically, all 122 prior actual predictions and byte-exact selector prefix. Future source/package IDs are intentionally bound to actual CB output, not guessed in DEFN. If a long CI build is launched, end the turn with its durable resume state instead of waiting in chat.

Adapt [the accepted predecessor artifact harness](tools/a5_a4_cell_owner_artifact_harness.sh) mechanically into `tools/a5_wedge_uniqueness_artifact_harness.sh`. Permitted adaptations bind this definition's actual CB source/package/archive/postimage values, predecessor TB252 result/selector/log values, the two-file semantic allowlist, exact generation-specific counts below and 66/10/51 distribution, and the new manifest/report/log path names. Preserve exact normalization, symbol/test-body verification, resource capture, package/source/dependency authority, immutable pre/post inventory and result-checksum mechanisms. A newly bound source commit must account for its own archive inventory; no guessed source-file count or predecessor tar hash becomes a future package claim. Any comparator, normalizer, assertion, dependency policy or acceptance change beyond the explicit authority binding below needs a separate definition/review; no opportunistic harness repair is authorized.

#### Mechanical harness adaptation ledger

Line references here identify the accepted predecessor, not future line locations. The three generations of counts are intentionally distinct; a global number replacement is incorrect.

| Predecessor location | Exact successor obligation |
|---|---|
| Constants, lines 21–65 | Turn TB-EXEC-253; `SOURCE` is the actual completed CB294 source and `PRIOR_SOURCE` is `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`. Bind actual CB294 package/run/ZIP/manifest and source-tar identities. `POST_BLOBS` contains exactly the two frozen postimages; remove the prior header entry, requiring that header to remain unchanged. Preserve dependency/gitlink pins. |
| `PRIOR`, lines 37–44 | TB252 result `16354933901`, run `48448343840`, ZIP 834131 bytes and SHA256 `fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379`; non-self manifest SHA256 `b7310cabe27910af46ff7462952ed0c69e8b15c861bffac3a40db0e54e4ad89e`, 369 entries. |
| Frozen authorities, lines 46–55, 278–297 | Pin this exact definition/manifest, patch, new selector, actual prior selector and inheritance JSON in both executor and source archive. Prefix is header+122 rows (`[:123]`); current count/domain/uniqueness 127 / `1..127`; distribution 66/10/51; appended `selected[122:]` equals the five frozen test names. |
| Prior boundary, lines 396–410 | Prior artifact is **CB293 package `16354590799`**, prior source ed0cb58; prior planned/attempted/executed/passed=122, normalized_equal=117, turn TB-EXEC-252; ledger exactly rows1..122. Keep all prior valid/preflight/postflight/complete-slice/zero-error checks. The prior package field is not the TB252 result ID. |
| Inheritance, lines 411–437, 514 | Derive predictions from all `cases[:122]` original TB252 raw logs; require 122 predictions. The old prediction partition remains rows1..117 predicted, rows118..122 `predicted_log_equal is None` and prediction `none`. New source label is `TB252-raw-log`. |
| Row82, line 74 and receipt checks | Actual TB252 raw SHA256 `d6cbf79422d2fc2450630d5fefb80920c9c476e2b6c9d584cb960f8d5148381c`; unchanged normalized SHA256 `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. Preserve test identity, index81 and literal isolation receipt/early-refusal meaning. |
| Current boundary/completion, lines 99–105, 570, 604–613 | Planned/complete/executed/PASS=127; inherited normalized_equal=122; rows123–127 unpredicted. Update only corresponding labels/counts and prior252 directory names. |

The bounded additional authority check is explicit: load the frozen inheritance JSON after authenticating its bytes; require exactly 122 cases and, for every derived original TB252 row, equal `(row, identity, test, binary, raw_sha256, normalized_sha256)` values. Recompute and compare the ordered digest specified in §5. Continue to derive prediction **bytes from the authenticated original raw logs**; the JSON must never synthesize expected output. This adds a fixed independent authority comparison without changing the normalizer or runtime result classifier.

Preserve byte behavior of normalization (175–183), single-test classification (186–194), safe package extraction/digests/manifests (227–262), semantic source comparison and inventories (328–370), symbol/static-body checks (372–394), resource/exit capture and the full execution loop. The semantic comparison includes `.github`, `cmake`, public headers, fixtures and dependencies; only `.agents/`, CHANGELOG, STATUS and TODO are non-semantic bookkeeping exceptions. No dispatcher/workflow infrastructure change is part of CB294. Preserve archive modes, fresh per-filter processes, complete RED collection and immutable postflight.

Source package and executor must contain identical frozen definition authorities. Later changes to a frozen manifest/index after packaging must fail preflight, not be exempted. Freeze the finalized harness blob/hash in the actual executor request, without environment overrides. If output categories stay identical, TB253 has 384 non-self checksum entries (`127 raw + 127 resource + 122 predictions + 8 other`); complete unique inventory coverage is authoritative and must not be relaxed to reach a count.

### TB-EXEC-253 — one immutable 127-case slice

After CB294's actual package is verified, use only those prebuilt binaries. Extract with recorded modes preserved, verify complete package/source/dependency identities, exact selector and all original TB252 predictions before launching product runtime. Run each of the exact 127 filters once in a fresh process with the established resource/log capture; no blanket timeout, rebuild, configure, relink, discovery, repair, retry-to-green or opportunistic benchmark. Collect all selected outputs according to the predecessor immutable harness contract, preserving any RED and its exact raw output.

Require 127/127 exact PASS, 122/122 actual inherited normalized matches, the five new complete finding/positive assertions, complete unique non-self checksums and equal immutable pre/post inventories. No result is accepted solely from a receipt, a count or the presence of the new site string. A missing genuine premise, any changed inherited semantic output/finding, failed case or immutable drift returns to Review with the original evidence. Do not repair tests or product source in TB. End rather than wait if the CI execution is long-running.

### TB-REV-253 — independent BF-2a acceptance decision

Reopen original CB294/TB253/TB252 evidence, rederive the exact two-file delta and pre/post authority, all 127 outcomes, all 122 inherited predictions, complete inventories/checksums and the five new non-vacuity/precedence assertions. Decide acceptance only for per-occurrence typed face uniqueness. No full-gate result, source geometry binding, complete fan proof, new registered membership, checkpoint activation or production acceptance follows from this slice.

## 6. Stop conditions, retained obligations and bounded sequence

Stop for a new definition/review on any preimage mismatch, missing genuine producer premise, compile error requiring a different patch, requested semantic edit outside the two paths, need to weaken an inherited or new assertion, changed inherited normalized output, unexpected earlier masking of the intended new refusal, incomplete evidence or immutable drift. Do not substitute fabricated records, a smaller product, a representative face, silent deduplication or a new normalization exception.

| Order | Separate turn | Completion boundary |
|---|---|---|
| 1 | **COMPLETE: TB-REV-252-R1** | BF-1 acceptance retained; BG-1 extent negative recorded and RA-11 reconciled. |
| 2 | **COMPLETE: this BF-2a DEFN** | Exact patch, findings, tests, inheritance and separate successor contracts frozen; runtime-free. |
| 3 | **NEXT: M6-CP3-CB-294-P13-A5-WEDGE-UNIQUENESS** | Apply two exact paths, compile/package three GMP targets, bind static immutable harness; no runtime. |
| 4 | **M6-CP3-TB-EXEC-253** | Exact immutable 127-case execution and 122 actual predecessor comparisons. |
| 5 | **M6-CP3-TB-REV-253** | Independent acceptance or refusal of BF-2a only. |
| 6 | **M6-CP3-DEFN-P13-A5-CELL-INTERIOR-FAN-VERIFICATION** | Separately freeze checked side anchors, full oriented fan and seam inventory, with real omission/reversal/disconnected-fan negatives and its own bounded CB/TB/REV. |
| 7 onward | Separate BG-1, BE-3a, BE-3b upstream/downstream, BE-4 vertex/quad, BE-5, HF-2 and ISO-2 cycles | The synchronized handoff/TODO sequence retains every owner and dependency; no aggregate implementation turn. |

BG-1 separately includes unchanged genuine seam-free products with supplied `V(0,3)`, translated supplied V, coherent copied positions and regenerated positive products. The source helper's legitimate zero-as-inferred-extent contract must not be globally removed. BF-1/BE-1/BE-2a/BE-2b/BD-1 keep their exact scoped discharge; the mixed-component later-binding runtime witness remains unproved. BF-2b full fan, BG-1, BE-3/4/5, BD-3/5, BC-1/2/3, BB/BA/AZ, AX-2, HF-2/CA-6b, ISO-2, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a, H/V, R5d, D7/D11, HH1/HH2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50, O41/switch and M7 retain their existing owners. BG-1 after fan work and HF-2 before ISO reachability are scheduling choices, not proved prerequisites.

Accounting remains membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; production accepted=false; route B open. The new 127 rows are a prospective unregistered slice; no full gate, activation or promotion.

## Review Agent definition closeout

| Duty | Result |
|---|---|
| Exact predicate and oracle | §§2–4; face-key equality, complete earlier partitions, deterministic complete finding vector, five exact tests and explicit oracle limits. |
| Exact bytes and independent check | Unapplied two-file patch and pre/post hashes frozen; independent static replay and source/test audit find no blocking issue. No runtime success claimed. |
| Inherited evidence | §5; all 122 original selector rows byte-identical, all actual raw/normalized hashes frozen, five new rows explicitly unpredicted. |
| Accepted obligations/accounting | §6; BF-1 retained only on frozen scope, every separate owner carried, no stable event or accepted-selector change. |
| Normative alignment | R2 follows RA-11; §6.2 lists elementary per-occurrence face uniqueness and explicitly preserves BF-2b completeness/order obligations. No policy or acceptance weakening. |
| Navigation and sequence | ORIENTATION currency/§7 and reference §4 updated; §3 open-scope status and reference §8 lesson remain correct. Handoff, TODO, tracker, selector index and CHANGELOG updated; identical explicit CB294 NEXT_TURN and turn sequence in handoff/TODO. |
| ROADMAP and LESSONS | Checked; no checkpoint transition or new general lesson. Existing “A negative must reach the intended guard”, “Classify identities by their domain”, “Freeze what is decided” and “Do not mistake authoring for execution” apply. |
| Consolidation | Consumed BF-2a definition assignment preserved verbatim/indexed in D3; current definitions, build/runtime evidence and selectors retained. R1 already preserved the full original REV252. |
| Static validation | Exact patch replay, all five test-body identities, 127-row/122-prediction agreement, unchanged inherited test prefix, source authority and review boundary checks PASS. Document-drift audit: 0 errors, 2 heuristic size warnings (handoff and ROADMAP); no build/runtime or CI dispatch. |
| Repository lifecycle | Direct STATUS entry; publish definition/navigation on the configured working branch, then final direct COMPLETE beacon and read-only remote synchronization checks. |

The implementation turn receives an exact reviewable patch and falsifiers. It is not assigned an exploratory fan reconstruction or the separate source-geometry/lineage/publication work.

Final static closeout: patch apply-check, independent forward/reverse replay, exact artifact hashes, actual TAB/LF selector format, 122-row byte prefix, 122 row/identity/filter/binary/hash mappings and their ordered digest all PASS. Product and test files remain at the immutable preimage blobs. `review_check.py authority ed0cb58fdb243e94a8f07f4f5c6391763d9edce4` and `review_check.py boundary` PASS with real Git ancestry and all durable headings preserved. Documentation whitespace checking excludes saved `.diff` payloads: the exact artifact's line36 is a required single-space blank-context marker, not added source whitespace; `git apply --whitespace=error --check` passes without changing its frozen bytes. Handoff/TODO NEXT_TURN and entire active sequence are byte-identical; handoff is 31,567 bytes and ORIENTATION 23,611 bytes. The two heuristic document-size warnings preserve required authority/context and unchanged ROADMAP history; they are not product findings. No policy was changed and no compile/runtime result was invented.
