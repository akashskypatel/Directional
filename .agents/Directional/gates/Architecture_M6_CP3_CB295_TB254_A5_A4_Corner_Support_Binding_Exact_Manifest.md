# CB295 / TB254 exact manifest — BF-2b-1 actual A4 corner-support binding

Date:2026-12-10 UTC. Prospective, unimplemented and unexecuted. Owning [definition](../Architecture_M6_CP3_DEFN_P13_A5_Cell_Interior_Fan_Verification_20261210.md) and [R1 review](../Architecture_M6_CP3_TB_REV_253_R1_Adversarial_Review_20261210.md). Only CB295 is immediately authorized.

## Source and patch

Preimage source `7a646b59a8535d291a41be10082ccbb7683916bd`, CB294 run48472100917/package16366288835, source tar SHA256 `aa89be189af144af12dd0df2d9fdd1b40830312fde362223584e27536d27d6f0`. [Exact unapplied patch](../Architecture_M6_CP3_CB295_P13_A5_A4_Corner_Support_Binding_Exact.diff): 19326 bytes, SHA256 `a5c3148f6811efd2b8747c23445deaf78f0bb5e588c92415e06a07d321375753`, Git blob `a227bcdaa05adfe911b7d3b5d8a5e5e129cebbc6`. Two semantic paths only, +373/-0; original688225-byte test file remains the unchanged complete prefix.

| Path | Preimage Git blob / SHA256 / bytes | Postimage Git blob / SHA256 / bytes | Delta |
|---|---|---|---|
| `src/pipeline/RemeshPipeline.cpp` | `4556b2e95fd052af2a21638f4a1f64cf3b0e9f9d` / `d910b93a0c7c7bc019517d6418e6511da904d593e5c8c25d1b74b74b7a7c1e03` / 942319 | `713d88cd7ebd7dc591307844648500a20e574a32` / `28ccf54323212bf05a534f92dacd48231d778bd16e5e55839c7c8d3096bdf3ea` / 943540 | +27/-0 |
| `tests/SurfaceCellTransitionQuotientTests.cpp` | `fbe3ba85136484615ba87e386130f546d96530d6` / `d11b8eb9c490c44a3576cd1a22dfc8e14d0323bc42c7d942c3061e9477b77813` / 688225 | `2d172c2416dffe3bf7bc6e917c637e8535cf442e` / `c540b4b2964f105a27ca2fb799c28b45503968e3db705407733eda4d484c4649` / 705176 | +346/-0 |

The new whole partition follows BF-2a and precedes A6. It independently resolves actual A4 canonical-corner SourceSupport, compares the complete typed entity to its already indexed A5 occurrence, and collects every mismatch. Exact finding: A5 / SourceSupportIncidenceMismatch / `a5:a4-corner-support`, actual CellId+OccurrenceId, absent relation/class, one per affected corner, existing finalizer. No source coordinates, new graph/cache/API or earlier predicate changes. Entity equality does not bind coordinates, side anchors, fan order/coverage or seams; BG-1 remains open.

## Selector and all actual inherited predictions

[Prospective selector](Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Slice_Case_Manifest.tsv):132 rows,66 API/10 completion/56 producer; 28591 bytes, SHA256 `bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370`, Git blob `e0f757823c14069d0e00e97ea40cd3659da4b6ce`. First27614 bytes equal the entire original TB253 header+127 rows, SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`, blob `bf17808fc596c0299ce6fb7659a3819b89842fdf`. Exact fields: row,kind,identity,test,binary,expect,asserted_site; TAB separators/LF lines; unique identities/filters and contiguous rows. All GUARD/PASS; new asserted_site is `-`, producer binary, identity prefix `defn-a5-a4-corner-support:m6cp3.`. No registered membership change.

[All127 inheritance](Architecture_M6_CP3_CB295_TB254_A5_A4_Corner_Support_Binding_Inherited_Log_Hashes.json):60558 bytes, SHA256 `3adc8148ae89d34ce5c70184c37ec33e31f49917911903278bd47cd0be862332`, Git blob `a167746c7054929f895e87338fd364afac209f7a`. Actual TB253 run48480620560/result16371350957, ZIP844695 bytes/SHA256 `bc01bc053c08830e8024dc523950c094120405bf7f9098e5d7b50140615472a4`,384 non-self checksums; manifest SHA256 `e262b84ee2e1bd7a726c51763a03670cb53d6c6e27608de2c6d25213b0c08060`. Every original row binds identity/filter/binary/raw hash/normalized hash. Ordered `row<TAB>normalized_sha256<LF>` digest `26e00d8f4ba712e1d4986153a5c599498ed324aebbfa3c0b6a38ab87b4f430e4`.

Derive prediction bytes from authenticated original raw logs using the unchanged predecessor CRLF/GTest-timing normalizer; the JSON verifies, never synthesizes. Original TB253 rows1–122 were predicted,123–127 unpredicted; all127 now become actual inherited predictions. New128–132 remain unpredicted except exact PASS and their complete in-body assertions.

| Row | New exact identity |
|---|---|
| 128 | `M6CP3.VerifierRejectsA4CornerRoleSupportPermutation` |
| 129 | `M6CP3.VerifierRejectsInvalidActualA4CornerSupport` |
| 130 | `M6CP3.VerifierReportsAllActualA4CornerSupportMismatches` |
| 131 | `M6CP3.VerifierPreservesGenuineAndReexpressedA4CornerSupports` |
| 132 | `M6CP3.VerifierPreservesEarlierPartitionsBeforeA4CornerSupport` |

Definition §4 freezes full preconditions. Genuine produced baselines are distinguished from diagnostic changed-A4 inputs. The cases reject corner-role rotation with unchanged support multiset, five invalid corner payloads, two distinct-cell foreign-support mutations, and preserve genuine/alternate-representation support positives plus complete earlier refusal priority. Full findings are tested under actual-A4/A5 storage and genuine source-row permutation. Alternate triangle representation is a support-boundary control, not regenerated producer or point-equivalence acceptance.

## Execution and stop boundaries

1. **CB295:** exact patch/images, inherited test prefix and complete two-path semantic delta; compile/package three selected targets with GMP/GMPXX/PRE_TEST,132 static bodies, actual source/package/executor identities. No runtime/discovery. Mechanical harness adaptation is limited to definition §6.1, including three distinct count generations, actual row82 hashes and unchanged normalization/classifier/immutability.
2. **TB-EXEC-254:** one immutable132-row focused slice, one fresh process per exact filter;127 actual predecessor normalized byte matches, five new exact assertion bodies PASS, complete checksums and equal immutable inventories. No rebuild/repair/registration/promotion. Expected399 non-self output files only if existing categories persist; complete unique coverage is authoritative.
3. **TB-REV-254:** independently adjudicate actual-A4 canonical-corner typed support only; next side-anchor definition is separately owned. Full fan/seam, BG-1 and publication stay open.

Stop on any pre/postimage, patch, genuine prerequisite, source/package, selector, inherited output, dependency or inventory mismatch; required semantic deviation/compile failure; unexpected earlier masking; or semantic RED. Preserve evidence and return to Review; no silent repair, weakened assertion, fabricated positive, additional normalization or focused-to-production promotion.

Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective;stable67/17/50;debt1/deferred81; TB213 RED; route B open; production accepted=false.
