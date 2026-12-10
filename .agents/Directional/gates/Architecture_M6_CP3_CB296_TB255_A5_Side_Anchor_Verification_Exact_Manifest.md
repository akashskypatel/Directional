# CB296 / TB255 exact manifest — BF-2b-2 actual A4 side anchors

2026-12-10 UTC. **Prospective; product/test patch unapplied, uncompiled and unexecuted.** Owning [definition](../Architecture_M6_CP3_DEFN_P13_A5_Side_Anchor_Verification_20261210.md) and [TB-REV-254-R1](../Architecture_M6_CP3_TB_REV_254_R1_Adversarial_Review_20261210.md). Only `M6-CP3-CB-296-P13-A5-SIDE-ANCHOR-VERIFICATION` is immediately authorized. No full gate or production claim.

## 1. Exact source and semantic delta

| Authority | Exact identity |
|---|---|
| Preimage semantic source | CB295 `86bf042a463bf03cdcb504885002d5a6a19eaf98` |
| Predecessor compile | Run `48609143085`, package `16434282969` |
| Package bytes / ZIP SHA256 | 42,654,976 / `4cb4e5c1be86533cbc0bdcfc77dbf3e0d87f390882a5ac336a97f2d4b2e8b005` |
| Package non-self SHA256SUMS | 25 unique complete entries; manifest SHA256 `36a516d86df6a3e9dfce524fc67220cec46399f55be10b8bd865187074f3bb51` |
| Original source tar | SHA256 `9a030a5f54d37e9b6ec837dc8d3dca5157d29d138ec2a61eba27bbfffdc4cee4`; PAX source comment equals the exact source; 1,746 original regular source records plus three gitlinks |
| Dependency receipt | SHA256 `89562a1955c06b30388f30b4e518cfb55f426c512a5a8d14b9a67e09546ef613`; preserve all nine exact revisions and three gitlinks |
| [Exact unapplied patch](../Architecture_M6_CP3_CB296_P13_A5_Side_Anchor_Verification_Exact.diff) | 26,514 bytes; SHA256 `699cc638f5b691918ee33b2017ca98f5f78911b656696cb007e611b9829b68e0`; Git blob `ad1f4d6f431745453aedd9db767f8ab568efc425`; **+510/−0 in exactly two paths** |

| Semantic path | Preimage Git blob / SHA256 / bytes | Postimage Git blob / SHA256 / bytes | Delta |
|---|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `713d88cd7ebd7dc591307844648500a20e574a32` / `28ccf54323212bf05a534f92dacd48231d778bd16e5e55839c7c8d3096bdf3ea` / 943540 | `c2a300eb570b588fb65b589e7c23f3d517bcc29c` / `aaaa4c40b1802211450d9b9227902346ace33b2494cf3b67edfe129c134364ff` / 951406 | +145/−0 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `2d172c2416dffe3bf7bc6e917c637e8535cf442e` / `c540b4b2964f105a27ca2fb799c28b45503968e3db705407733eda4d484c4649` / 705176 | `af5c24f41e74d81994dfa9fe989d0b7f2f8584d5` / `bf1b0a119cd843042013232d5fee7e771d10672a607a35753cba2661f768d9d9` / 722697 | +365/−0 |

The complete 705,176-byte old test file remains the exact prefix. Original source/test preimages were matched against current source; isolated scratch forward/reverse patch replay reproduced both postimages and restored both preimages exactly. `git apply --check --whitespace=error` passed. These are static byte checks, not compile/runtime claims. No semantic change outside these two files is allowed; the permitted generation-specific harness is separately classified control/evidence work.

The complete new partition follows BF-2b-1 actual-corner support and precedes A6. It authenticates actual A4 orientation and the first/last retained actual side segments, using literal binary64 reconstructed-position `.squaredNorm() == 0.0` classification and elementary A0 winding/incidence/region/sheet/chart facts. It checks both submitted wedge endpoints and published side-span endpoint bindings. Complete earlier refusal partitions and report finalization remain unchanged.

Exact new findings are `A5 / SourceIncidenceMismatch` with absent relation/quotient class: `a5:a4-cell-orientation` once per invalid actual cell (occurrence absent); `a5:a4-outgoing-anchor` at canonical corner `s`; `a5:a4-incoming-anchor` at canonical corner `(s+1)%4`. Collect all affected cells/endpoints, then finalize/return. Invalid orientation suppresses anchor findings for that cell. Cleared/zero-only side paths produce both endpoint findings.

## 2. Prospective selector and preserved prefix

[140-row selector](Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Slice_Case_Manifest.tsv): **30,043 bytes**, SHA256 `ca965ed83123e5b28c6f279ef60751342d6e598c380d8dc85a6c38cc8c6f1771`, Git blob `e812680af1d7be6a073bdcfd16b924fa9844eed5`.

The first **28,591 bytes** are the complete original TB254 header+132 rows, SHA256 `bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`, Git blob `e0f757823c14069d0e00e97ea40cd3659da4b6ce`. Verify exact bytes (`splitlines(keepends=True)[:133]`), not merely identity containment. Fields are exactly `row`, `kind`, `identity`, `test`, `binary`, `expect`, `asserted_site`, with TAB separators/LF terminators and no quoted surrogate tabs. Rows are contiguous 1–140; identities and exact filters are unique. Every row is GUARD/PASS with asserted_site `-`. Distribution: **66 API / 10 completion / 64 producer**. No registered membership change.

New identity prefix is `defn-a5-side-anchor:m6cp3.` followed by the lowercase test suffix. All eight use `directional_surface_cell_producer_tests`.

| Row | Exact new filter | Independently falsifiable boundary |
|---:|---|---|
| 133 | `M6CP3.VerifierRejectsMissingAndZeroOnlyA4SidePaths` | Cleared/zero-only actual paths; complete two-cell vector; row/storage invariance |
| 134 | `M6CP3.VerifierRejectsInvalidA4SideAnchorInputs` | Invalid segment face/barycentrics and absent actual orientation |
| 135 | `M6CP3.VerifierBindsIncomingAndOutgoingWedgeAnchors` | First-only, last-only and reversed distinct genuine wedge bindings |
| 136 | `M6CP3.VerifierBindsPublishedSideEndpointAnchors` | Published span endpoint sheet/chart mutations and empty spans |
| 137 | `M6CP3.VerifierUsesActualA4SidePathAndSourceWinding` | Reverse actual genuine source-boundary/hard-rail paths while submitted anchors stay genuine |
| 138 | `M6CP3.VerifierPreservesGenuineSideAnchorsAndZeroSegments` | Genuine square/split/hard-rail/row-permuted positives and harmless zero segments |
| 139 | `M6CP3.VerifierPreservesSideAnchorBinary64ZeroPredicate` | Distinct-barycentric underflow segment on unchanged source; asserted nonzero delta, zero norm and different real anchor face |
| 140 | `M6CP3.VerifierPreservesEarlierPartitionsBeforeSideAnchors` | Complete earlier A0/A5 partitions win over actual-path faults |

Definition §4 and exact test bodies own all fixture premises and exact finding vectors. Genuine produced baselines differ from diagnostic A4 drafts; each diagnostic draft must pass the checked factory before reaching the verifier. Missing prerequisites fail, never skip. Each selected body must appear exactly once in static compiled test symbols, 140/140, with no runtime discovery. TB254 row131's alternate-face actual corner representation is preserved because expected anchors derive exclusively from `boundaryPaths`, not `corners[k].face`.

## 3. All 132 actual inherited predictions

[Complete inheritance JSON](Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Inherited_Log_Hashes.json): **62,713 bytes**, SHA256 `287f4893cf1a3a990b3e7fbc5a52f96aa24a994fa617607ff890d30648f249d5`, Git blob `ffd4068174e4c4701a49e5cd142451d7b014ff95`.

| Original runtime authority | Exact value |
|---|---|
| Turn / run | TB-EXEC-254 / `48622658290` |
| Original result artifact | `16445198323`, **855,381 bytes** |
| Result ZIP SHA256 | `2cc5b3d600cfbc07104a9396130d9c72b2d0410f61ecb62dacafb3228687ead8` |
| Result manifest | 399 unique complete non-self entries; SHA256 `3c485be4d9ba09cb99736f0431022d9e3744bd812c283c6a37fde2d86874b1c2` |
| Original source / package boundary | Source `86bf042a463bf03cdcb504885002d5a6a19eaf98`; **artifact `16434282969`**, the compiled package, not the result ZIP |
| Original outcomes | planned=attempted=executed=passed=132; normalized_equal=127; valid_execution/preflight/postflight/complete_slice true; outcome PASS; empty errors/unexecuted; row_failure_count=0 |
| Original immutable pre/post | Both SHA256 `08abd9b9ff1b47a811ca3e7ec4ac647ef6ad78d812f5377ec61bc7c6e42ef2de`; no inventory errors |
| Ordered 132-row normalized digest | `6b104393fa1f05fbdac59a0872f24184686607a7b85ea09129951261f1cbe9a5`, encoding `row<TAB>normalized_sha256<LF>` |

For each of the 132 original cases, verify exact `(row, identity, test, binary, raw_sha256, normalized_sha256)` against original raw bytes and the complete ledger. Require exact one-selected-test PASS, zero process/resource exits, no skipped/failed/extra tests and exact GTest terminal coverage. Derive normalized prediction **bytes** from those authenticated raw logs with only the unchanged predecessor CRLF and exact GTest timing substitutions. Compare every derived hash to both the ledger and frozen JSON and recompute the ordered digest above. The JSON cannot synthesize prediction content.

Historical TB254 rows1–127 were predicted and their original prediction files must equal normalized raw bytes; rows128–132 were **unpredicted**, `predicted_log_equal is None` and `prediction == "none"`. Preserve that historical partition. All132 original raw logs become new TB255 predictions. New rows133–140 have no fabricated raw/normalized predictions; exact PASS and complete in-body assertions are required.

Row82 retains raw SHA256 `eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b`, normalized SHA256 `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`, and exactly one literal receipt:

```text
ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable
```

This proves the retained early refusal only. No later sheet consumer or Mesh-stage proof is inferred.

## 4. Immutable harness adaptation — exact bounded allowance

CB296 may add `tools/a5_side_anchor_artifact_harness.sh` by mechanically adapting the actual accepted [TB254 harness](../tools/a5_a4_corner_support_artifact_harness.sh), executor `21d78683304c724f4c0c8685ddb41b2073b32857`, blob `ffe363b3e9e218738f4a4cc587dcd573a0911177`, mode100755, **33,950 bytes**, SHA256 `41bf333e5d6474bee6708ffd4d0cc7f21a93a36fac7be31b58d108a85be39a51`.

Preserve the complete normalizer/classifier, extraction and archive-mode policy, dependency and source checks, static body audit, execution-view creation, one-filter/fresh-process loop, exact resource command capture, complete PASS/RED collection, checkpoints and immutable pre/post inventories. No extra normalization, accepted difference, omitted source root, classifier weakening or infrastructure redesign.

| Harness binding | Exact successor adaptation |
|---|---|
| Constants and artifact references | `TURN=M6-CP3-TB-EXEC-255`; `PRIOR_SOURCE=86bf042a463bf03cdcb504885002d5a6a19eaf98`; `SOURCE`, current PACKAGE/run/size/hash/manifest/source-tar come from actual completed CB296. Do not guess future identifiers/counts. |
| Prior result | `PRIOR`: id16445198323, run48622658290, size855381, ZIP/manifest hashes above, entries399. Rename only prior254 directory/labels that denote this generation. |
| Current frozen files | This definition, this exact manifest, exact patch, prospective140 selector, original132 selector and all132 inheritance JSON. Source archive and executor must carry identical authenticated bytes; freeze their exact file hashes from the committed definition authority. |
| Current postimages | Exactly the two postimage blobs/hashes in §1; preserve complete semantic inventory comparison covering workflow/cmake/header/source/test/fixture/dependency roots. Only predecessor-authorized document/control bookkeeping exclusions remain. |
| Current selection | 140 rows; `range(1,141)`; header+132-row prefix `[:133]`; unique identity/filter count140; binary distribution `(66,10,64)`; `selected[132:]` exactly the eight filters in §2. |
| Prior boundary | Exact package16434282969/source86bf…; prior planned/attempted/executed/passed132, normalized_equal127; TB-EXEC-254; valid/preflight/postflight/complete true, outcome PASS, no errors/unexecuted, row_failure_count0. Keep every forbidden-operation flag false check unchanged. |
| Prior ledger/inheritance | Exactly132 unique rows, `range(1,133)`; compare `cases[:132]` to132 frozen JSON cases and actual raw/normalized identity tuples; ordered digest as §3. |
| Prior prediction partition | `int(row) <= 127`: historical predicted_log_equal true and original prediction bytes equal. Rows128–132: historical predicted_log_equal None and prediction none. Derive132 new prediction bytes, label `TB254-raw-log`. |
| Current completion | planned/attempted/executed/passed140; normalized_equal132; rows133–140 unpredicted. Scope label `frozen-focused-140-only`; exact per-row and FINAL boundaries. No cutoff or early exit after semantic RED. |
| Immutable result coverage | **420 non-self files** with unchanged layout:140 raw logs+140 resource files+132 original-derived prediction files+8 other files. Check unique complete coverage and actual archived contents, not count alone. No self hash. |
| Row82 | Preserve both hashes and the exact one-line receipt in §3; no semantic normalization of it. |
| Dependency gitlinks | Preserve the three exact authenticated Gitlink values below and all nine dependency revisions in the original receipt. |

Exact gitlinks, repeated without abbreviations for mechanical adaptation: `external/eigen=769c72fd8019e389810d1de1e7c243521a43b594`; `external/googletest=3940de91897160fea4815998e08d0fa3c2fb077e`; `external/polyscope=59da72df6517cab8379865899bdffdbc96171301`. Preserve the complete dependency receipt, not only these gitlinks.

The four distinct counts **prior total132 / prior predicted127 / current total140 / current predictions132** cannot be handled with a global numeric replacement. Literal signal encoding `128 + signal` and unrelated constants remain unchanged. Bind the actual resulting harness blob/hash, executor commit and source/package authority after construction. Any later changed frozen authority requires rechecking this binding before runtime.

## 5. Execution, review and stop boundaries

1. **CB296:** verify exact patch/preimages/postimages/old test prefix and complete two-path semantic delta; compile/package precisely the three selected binaries with GMP/GMPXX/PRE_TEST;140 unique static bodies. Record actual source archive/inventory, dependency revisions, clean source states, compiler/link evidence and runtimeExecution=false. No Directional runtime/discovery. Bind the mechanical harness above; its acceptance logic remains unchanged.
2. **TB-EXEC-255:** verify exact immutable package, selector, source, dependencies and all132 original-derived predictions. Extract preserving archived permissions; no `zipfile.extractall` repair. Execute one exact filter per fresh process, once each. Require140 exact PASS,132 normalized predecessor byte matches, all eight new complete assertion bodies,420 unique complete non-self result checksums with the unchanged layout, and equal immutable inventories. Record every RED/invalid result; no retry-to-green, rebuild/relink/configure/discovery/repair/registration/promotion.
3. **TB-REV-255:** independently reopen original CB296/TB255/TB254 and rederive all decisive bytes and non-vacuity. Accept/refuse only actual-A4 endpoint-anchor binding. Only afterward complete the separate ordered-fan definition.

Stop for Review on any patch/preimage/postimage, genuine prerequisite, selected identity, artifact/source/dependency/executor, inherited output or immutable inventory mismatch; a compile failure requiring a changed patch; unexpected earlier masking; any required semantic deviation or semantic RED. Preserve original evidence. Do not weaken assertions, invent positives, add normalizers or reinterpret scoped PASS as production acceptance.

Complete fan/directed wedge seams, BH-1a span/carrier, BH-1b side-transition inventory, BG-1a source V, BG-1b canonical-corner point, BG-1c path geometry, BE-3 lineage/equivalence, BE-4 publication and BE-5 eligibility remain separate cycles. Local source bounds checks do not authenticate coordinates; endpoint triples do not authenticate complete side authority. No geometric path continuity, corner coincidence or extreme-scale production guarantee is claimed.

Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false. No registered membership change or checkpoint promotion.
