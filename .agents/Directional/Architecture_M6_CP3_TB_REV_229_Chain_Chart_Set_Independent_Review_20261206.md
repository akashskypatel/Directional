# TB-REV-229 — Independent chain chart-set review

## Situation

Accept the two frozen tests on the prescribed sphere only. DC-1 (reason for refusal) and DC-2 (template silence) are discharged on that scope. The production caller remains off; the review does not accept production integration, a new selector, or a tier. TB213 RED remains visible.

## Background — immutable authority

- Execution report `Architecture_M6_CP3_TB229_Chain_Chart_Set_Slice_Execution_Report_20261206.md`; source `639066eb89080df48fa09adb792a9f90b9ba6d51`; candidate `15962359905`; candidate ZIP SHA-256 `5c428baf1a88d6fd8429e8f6f65d04a0752cf07547d3828fdd937d27d1fd0f58`; 23/23 checks, source archive `dfc04e0195fce02d69a471ed47f1ca2fb8b2b19e3177f5ad2cfe5cc524b77b82`, five empty status files, GMP/GMPXX compile-only package. All 443 relevant source/test/fixture/build paths equal in candidate and both source snapshots.
- Frozen definition SHA-256 `5d261809c88468c973270e058a572e2f8ada505c539b32be88fc1fc404d74912`; exact diff `be531a9e20d2223297affbe33dbd7727f51e49ddeecce7a25037e5bbb265682d`; manifest `48f642e0215f242ec0f28c1c6acf8789e962f2b77d00351027de934efe4dc65e`; TSV `598eed255157e21082b225c0e3c9b04dcd83d7da29f516b64cf3643356bd83dd`. Test postblob `9e905b5ee5f4db834a1fa56126871719aca83c42`; post SHA-256 `fb035c5885defff7e5af9744251ff1493dd2f5eb797bb6ba6e7f257fae168c6e`; only two new test cases and helper (+160/-0).
- Current snapshot `d7dd50d43231b47721ea2e1ab43e186bcf2c8bd7`, run `47599337767`, job `145923776805`, artifact `15966303632`, ZIP `dc2816905f4f629095790a3a9df3bd38efaeb1e0ed8fc1974f650a468f076116`, archive `0a42062a7fbb71fc52a17eea6e769e9e605da5a994019fd7dd256ea12651bb9a`, 6239/6239 checks. Prior snapshot `aa0590971cdc28e302fdeca1d3206775114cd873`, artifact `15963278624`, ZIP `fb8af4da24785441f6a8114e479fe461c440ba1ea63159382e4ee84fe9a83b5c`, 6237/6237 checks. PR #8 open, draft, unmerged.
- TB229 result `15963562544`, ZIP `fd29345ead1ec41bd0bd9f1bf85fa5093398568450b484b96a075ab1b19c9789`, 9/9 internal checks; harness log `15962939889`, ZIP `91c7a4cdb290daf0facff81e34a4a5e57398a69b88741a4b960edc7bef90d1f2`; wrapper `15964270202`, ZIP `ae22f0c3616f4a3f1b3e1cd1163009cd66b4871158375f5f4223362e7b9952a3`. Exact archives retained in Library `/Directional`. Run 47593860441, job 145906338417; wrapper harness_exit=0, execution 01:36:09Z–01:36:47Z. Two planned, executed and passed; none unexecuted; pre/postflight true; no compile, configure, relink, repair or benchmark. Review did not execute project binaries.

## Assessment — independent checks

| Frozen row | Result | Raw SHA-256 | Normalized SHA-256 | Time / peak RSS |
|---|---|---|---|---|
| `RegionQuadMeshChain.SphereChainVertexChartSetsPassTheOwnerCheck` | PASS | `f64106205110962a9d28f9e62668d3f9f928f8786a01442cb9abbb102eca9829` | `4ca8b5312f8a7a477f18034d330026e34746be0415f4512caeae8151618fcc8e` | 14.31 s / 33872 KiB |
| `RegionQuadMeshChain.SphereChainVertexChartSetWithANonIncidentChartIsRefused` | PASS | `13c178389b7ee091b32e38d51d787a4bbd8de8ff6de2807a7b5343cd6d628acf` | `774895c2b0e292de1a3dfd631f032119df844c809d5bad8e613d8b521c9af6c1` | 11.99 s / 33848 KiB |

Both identities match the frozen order. Each log has 346 lines, exactly one RUN and one OK; exit 0. Both are below 600 s. The two raw and normalized digests were recomputed, not copied from the ledger.

**DC-1 — non-vacuity and unique failing condition.** In `tests/SurfaceCellTracingDisplayTests.cpp:10545–10701` the helper obtains the canonical source chart for every incident face by exact support variant (vertex, edge or face), adds its region and sheet from the same authority, and normalizes. The positive test asserts a lineage exists per vertex, requires 5976 accepted and compares the total. The negative test uses vertex 0, first requires its unchanged lineage to pass `valid()`, then asserts that a face outside its exact incidence exists and that adding its canonical chart succeeds. `source_face_contains_support` tests all required vertex IDs. No source topology, stitch, exact support, or authority input changes in the control.

`SourceTopologyRegions::make` (`src/geometry/SurfaceCellTracing.cpp:9498–9573`) enforces unique face keys, complete per-row membership and consistent region, component and sheet. `SurfaceTopologyRegion::make` (:9464–9496) sorts and checks unique members. The row lookup and `matches_source_faces` (`SourceTopologyRegions.h:160–199`) bind each distinct face to its exact topology. `SourceChartTransitionGraph::build` (`SourceChartTransitions.h:614ff`, :735–770) validates these bindings and assigns deterministic canonical charts; chart, region and sheet lookups (:238–264) refer to the same row. The helper and owner build from the same source/authority and empty hard-edge sets. The outside face has a distinct face key and a valid chart, region and sheet.

`PureQuadCompletion.cpp:2618–2639` normalizes the sets; no nonempty set becomes empty. At :2641–2684 exact support incidence fails for the added face only. At :2686–2752 the owner resolves each canonical chart before checking incidence. The baseline charts still pass; the added chart resolves to the canonical row but fails the incidence predicate. The later region and sheet equalities would pass if incidence were bypassed, because the helper adds exactly the region and sheet derived from that row and normalizes duplicates. `canonical_typed_authority_identity` (:2793–2817) and the public owner wrapper (:3265–3280) add no changed input or other refusal condition for this exact support; unchanged stitch validity is checked by `SurfaceCellOwnership.h:414–421`. Thus the negative control discriminates the incidence condition by static derivation. It does not assert a typed rejection site at runtime; the later equalities are counterfactual, not observed execution. This is evidence for B3 on the pinned sphere with no hard edges, not a proof for arbitrary inputs or B3 production wiring/B7 independent validation.

**DC-2 — template silence.** TB228 comparator artifact `15951402369`, ZIP `234c22e64ffff308440798ddac74c9f3e8711292bd497af944c28cc412e1d20d`, 108/108 checks. Reconstructed from comparator raw/33.log by line-ending and elapsed-time normalization, then substitution of only the full test identity and two suite lines. Recomputed control hashes row 33 `b8ecebef02e0edda0b759c3d67b45f030ac851496867068ac6c51165db0c3e62`, row 34 `a7f6e075904c1952c73f8b02b352af3c619dbf2226ba1eda96c9f52b59ab5561`, row 35 `d977683da1327f4db8b53479f8614dfd47b9c1752aad4de485bb67e6e0f8692a`. Both independently predicted normalized logs equal the actual logs and supplied predictions byte for byte. Comparing the old full-chain row 6 to row 33 after identity substitution leaves exactly eight explicit separation-candidate receipt lines, no other change. Silence is supported only for the two frozen filters; it is not a universal assertion about the producer.

**Selector continuity.** Recomputed TB220 strict 1127-row TSV SHA-256 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; exact byte prefix of TB221 prospective 1134-row TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. The first 491 data rows plus header hash `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`. Compare by exact binary test filter, not slice-local identity labels: TB228 has 24 new filters outside TB221, TB229 adds two, total 26. Slice-local identity labels instead give 30 and are not the registration key for this projection. Membership 1215 (1134+81 deferred) unchanged; projected 1241 only. TB221 row 1134 frozen silence remains falsified. TB220 remains last strict accepted gate. No full gate execution or selector change.

**Carried obligations.** Prior pinned slice acceptances unchanged. AV3, AR1 row 1134 diagnostics, AT4, D5b production sizes, D2 limb inequality, HH2 aggregate admission and overflow-path runtime witness remain. Owner route B/QR5 and bounded precision remain open. B1 held, B3 production wiring and B4–B10 open. Hard-feature scope, seam isolation, degraded producers, Certified-vs-D1 and 65D remain on the critical path. CP2 491/491; stable 67/17/50, debt1/deferred81; production `accepted=false`; no CP3/497/D0/H4/V5 promotion.

## Recommendation

Freeze only `M6-CP3-DEFN-P13-CHART-AUTHORITY-COST-CENSUS` as successor, definition-only S1. CA-1: uncontrolled TB217 and TB220 wall times cannot prove attribution. CA-2: `resolve_compatible_chart` runs even with the authority pointer null; count only authority-dependent work inside it and its callees. Derive exact count predictions from source and retained evidence; freeze the test-only diff and separate TB manifest/TSV. Falsifier: observed count differs from the frozen structural prediction. STOP on invented counts, non-discriminating controls, wall-time attribution, missing authority, production wiring, validator relaxation, hidden TB213 RED, or budget/tier decision. CA-3 S3 precedes S1 and is now accepted for its pinned test scope. Do not start S1 in this review.

Procedure limitations: preliminary handoff/policy reads preceded the entry beacon and mode selection; full mandatory policy/lessons checklist and separate turn-based skill not attested. Old snapshot checksum command initially used the wrong working directory; corrected and verified all entries. Local scratch Git ownership required a scoped safe-directory setting. Cleanup inventory prepared after snapshot trigger. Cumulative tool-call ledger incomplete. No product acceptance is inferred from procedural checks.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB220 byte prefix of TB221, CP2 first 491 rows hash above; no registration. |
| Decisive claims independently re-derived | Both result logs and predictions, comparator controls, package/source authority, 26 prospective filters, DC-1 causal source proof. |
| Non-vacuity checked | Positive requires all 5976, negative baseline passes and adds an asserted canonical outside chart; only incidence fails. |
| Prior obligations discharged/carried | DC-1/DC-2 pinned; B3 production wiring and other obligations carried above. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491; TB220 strict 1127/1127; membership 1215. |
| New candidates/obligations recorded | No new stable loss or runtime candidate; tracker records scope. |
| ORIENTATION currency line | TB-REV-229, 2026-12-06 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated; §4 representative witness state unchanged; §8 no new defect pattern. |
| CHANGELOG | Entry added. |
| ROADMAP | Current review/status updated, no checkpoint transition. |
| Selector manifest | n/a: no selector addition or acceptance. |
| LESSONS | n/a: existing review and evidence duties apply. |
| Consolidation under CLEAN_UP_POLICY | CB269 superseded build folded verbatim into D3 and live links repaired; retain TB228 comparator and frozen inputs. |
| Successor frozen | Only M6-CP3-DEFN-P13-CHART-AUTHORITY-COST-CENSUS; falsifier and STOP above and in handoff/TODO. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/build mutation. |
| review_check.py boundary | Product/test/fixture/build and selector checks PASS; selector hashes equal scratch HEAD. Overall historical durable-rewrite ancestry/source checks FAIL because snapshot lacks Git history. Independent document drift audit checks current documents; no false overall PASS. |
| STATUS lifecycle maintained | Entry IN_PROGRESS; final direct beacon only after verified remote documentation and cleanup. First available attempt timestamp 01:50:28Z; resumed 02:37:45Z. |
| Pushed to origin, branch in sync | Remote application and exact changed paths require verification before COMPLETE. Local scratch is not a remote-tracking checkout. |

## Adversarial review (Review Agent)

Verified read-only by a Haiku verifier at HEAD `3d1aa10fb`; line references re-checked by the closing agent at HEAD `57a9228b8` (PureQuadCompletion.cpp, SourceChartTransitions.h).

- **AA-1 (accuracy; conclusion unchanged).** DC-1 is upheld. Incidence (`PureQuadCompletion.cpp:2709`) is the first refusing check for the added chart. The record's ordering sentence is incomplete, though. Canonicality is enforced inside `source_face_row` (`SourceChartTransitions.h:254–264`), which runs at `:2704` before incidence. The explicit chart comparison at `:2713–2716` comes after incidence and repeats that check.
- **AA-2.** The region/sheet counterfactual is derivable but unobserved. The owner is the face's own region (`:2725–2726`). `find_face` assumes `faces_` is sorted and unique without checking it here. Keep it labelled counterfactual. No runtime claim.
- **AA-3 (design; material).** `canonical_authoritative_identity` (`PureQuadCompletion.cpp:3265–3281`) builds a new `SourceChartTransitionGraph` on every call. Construction is eager: `build()` (`SourceChartTransitions.h:614–898`) does a whole-mesh validation, an edge map, union-find, per-face charts, transitions, fans and a sort. B3 production wiring through this wrapper therefore costs one full graph build per chain vertex, about V × O(F log F). The test helper already reuses one graph, but the owner wrapper does not. TB229 rows 1 and 2 share the static chain inputs, and the row 1 − row 2 gap is 2.31 s for 5976 lineages plus owner calls. That timing is uncontrolled and only a signal (CA-1), not attribution.
- **AA-4 (trajectory).** The frozen S1 scope (authority-dependent work inside `resolve_compatible_chart`) misses the dominant structural cost of AA-3. S1 must also count graph constructions, and `build()` work per owner call, on the same pinned run. Its denominator must be chain vertices, so the census can decide whether S2/B3 wiring needs a shared-graph owner entry point. Deciding that seam is a later DEFN, not S1. No production change.
- **Verdict.** TB-REV-229 acceptance stands on pinned scope. Successor amended per AA-4.

## Realigned NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHART-AUTHORITY-COST-CENSUS
Owner: definition only, runtime-free; slice S1 of DISPATCH-COMPONENT-CALLER, amended by TB-REV-229 AA-4.
Authority: Architecture_M6_CP3_TB_REV_229_Chain_Chart_Set_Independent_Review_20261206.md (incl. adversarial AA-1..AA-4); Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md D1–D4, CA-1/CA-2/CA-3.
Do: freeze a count-only census on the pinned sphere chain mesh of (a) authority-dependent work inside resolve_compatible_chart and callees, on/off, and (b) SourceChartTransitionGraph constructions and build() face/edge work per canonical_authoritative_identity call, denominated per chain vertex. Derive exact structural predictions from source and retained evidence; one exact test-only diff; separate TB manifest/TSV.
Falsifier: any observed count differs from the frozen structural prediction.
STOP: invented counts, non-discriminating controls, wall-clock attribution, production wiring or shared-graph seam change, validator relaxation, hidden TB213 RED, budget/tier decision, missing authority.
Then: S1 CB/TB/REV -> S1 shared-graph decision DEFN -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

