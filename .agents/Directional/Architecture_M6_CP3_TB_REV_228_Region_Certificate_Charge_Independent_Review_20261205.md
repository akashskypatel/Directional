# TB-REV-228 — Independent region certificate charge review (2026-12-05 UTC)

## Situation

Accept D1–D8 for the frozen 35-row slice 2c only. No full gate, selector registration, production promotion or new stable regression. Review is runtime-free. Prior STATUS TB-EXEC-228 COMPLETE names this turn; entry 20:53:42Z, no resume timestamp.

## Background

- Working branch `agent/surface_cell_quad/p5-recover-bridge-healing`; PR #8 open, draft, unmerged. Entry `dc17433d3e33bc1a1a63733565b33af6da2030be`. Snapshot `b61412184ea0208fcee5cbceec1aee9c1f0f203b`, run `47568118016`, job `145824496351`, artifact `15952926988`, ZIP `dbde3cec2f7b209964455ca49e35706313c6acfd2eec74ec53acdc0cf183862a`, source tar `c17e401143e983090cc47699246030ea8ab0a1e86cb4170a56fdba6a20b61f7f`, all 6228 files verified.
- [CB-269 compile](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-229-folded-cb269-2026-12-06-utc), source `09c7fd2b6c2ce622df82e45f076ec332640edd24`, compile run `47561663365`, job `145804209321`, candidate `15950371183`, ZIP `60870ea283022df8f4accc9bce8941f7b083e93bfd0bf7ed815f1fcdd7f8a37b`, archive `8936d4e4eb3d3c90c83ee6dc70a5de159eac596cd3189ecd8e01231adbd93749`; all 28 manifest entries and complete manifest closure verified. Six executable modes, two libraries, eight targets, GMP/GMPXX evidence, five empty source-status records, compile/preflight exit 0, `runtimeExecution=false`. 443 candidate source/test/build files byte-equal to snapshot.
- [Definition](Architecture_M6_CP3_DEFN_P13_Region_Certificate_Charge_20261205.md) `e1072eb06504e66dbbf56be0ede451c8b466174a5977cf444da5e16546434d75`; [exact manifest](gates/Architecture_M6_CP3_CB269_TB228_Region_Certificate_Charge_Exact_Manifest.md) `caad9912311e8ad5c9ede01634fcfd91bd7f13f5a6cd751e85e935182dacf9d9`; exact five-path diff `5f4320983a872bc339b8e4b5355d6bfcd042d3de79b4bf3d34128e514ffc03d4` (+319/-46); all five postimage blob and SHA-256 pairs verified; reverse application to candidate copies independently recovers all five exact preimages. No product or test edits in Review.
- [TB228 execution](Architecture_M6_CP3_TB228_Region_Certificate_Charge_Slice_Continuation_20261205.md): event `4d7c602d7efe91c6627fa927cc224806bbabc2a3`, executor `543abb2adacd73b62c71cbd9101ba4160cc759a6`, run `47563933905`, runtime job `145811450537`, result `15951402369` ZIP `234c22e64ffff308440798ddac74c9f3e8711292bd497af944c28cc412e1d20d`, harness log `15950753915` ZIP `c7ef468f3a81a4bfe6eabaaf12666f743c963b15ffb6f0a76c7db25ad1b2f855`, wrapper log `15950328918` ZIP `cad5b56f2bb54e8b56d90929f60cb68a41cfa9923955cf2d1f9f5c753ec37958`. All outer hashes, 108/108 complete result manifest entries, mailbox and job conclusions verified; validation/parse/runtime/mailbox PASS, compile/apply/noop skipped. Pre/postflight true, compile/configure/relink/repair/benchmark false. TB227 comparator `15946492790` ZIP `322805036cf76a0762b14a01798a6be83b8636eb179e47b6f5da82195a10cbcf`, 99/99 complete manifest entries verified.

## Assessment

| Contract | Decision and independent evidence |
|---|---|
| D1 | PASS on pinned scope. Evaluator charges edge complement and reduction, each axis/weight reduction, product and sum, and nonexact rounding differences and comparisons. Face normals charge two vector differences, cross and three sums; each turn charges two differences, cross, dot. Per-quad unit removed. Product charge follows replay values and operations; ordering of independent operands may differ without changing total. |
| D2 | PASS. One charged evaluator; `NoCharge` delegates and cannot refuse. Rounding shared with existing provenance caller. No dependency from evaluator to region support. `InputMismatch` and `ChargeRefused` remain distinct. |
| D3 | PASS. Actual retained replay logs 16–23 give the eight receipts below; test constants match. Row 33 tests all eight regions at exact budget and one short, asserts typed `WorkLimitExceeded` and last-quad locus. All eight discs nonempty. No replay edits in exact diff. |
| D4 | Static PASS, overflow runtime witness carried. Limb sum guarded before addition; increment and product checked before spend; spend checks amount against remaining limit before adding. Refusal propagates before subsequent charged semantic arithmetic and maps to WorkLimitExceeded at quad. Model is not a bound on GMP internal allocations, CPU time or the cost of constructing operands; reductions are charged on canonical values. |
| D5 | PASS. Row 34 independently checks all eight at 2^27. Row 35 verifies nonzero point and call counts, bitwise equality and one-call-short refusal at every sphere support point. Because both forms share implementation this is a hook-equivalence witness, not an independent rounding proof. Rows 16–23 retain independent replay bitwise checks. No re-pin. |
| D6 | PASS on pinned scope. Uncharged map, assembly, exact provenance and rounding call sites preserved; no changes outside declared paths. Uniform-weight refusal/quality and chain/map tests match comparator, including unchanged typed assertions. No claim of general input coverage. |
| D7 | PASS. Every ordered identity selects one expected RUN/OK/PASS; no skip/failure; exit 0 from ledger and resource file. Independently recomputed raw and normalized SHA-256 for each; all 35 equal exact pins and predicted bytes. Five raw equal, 27 normalized equal, three independently derived templates equal; both earlier template controls also equal. Total wall 296.95 s, max 17.69 s (31), below 48 s prediction and 600 s cap. No full-gate run or promotion. |
| D8 | PASS. Support location, map, caller, limits, separate budgets, original tests and replay remain unchanged by exact diff. Review did not execute, compile, repair, edit product/test/fixture/selector or start successor. |

### Re-derived receipts and frozen authority

Certificate work, regions 0–7: 37,624,063; 16,762,437; 179,941; 30,002,631; 180,980; 41,990,703; 37,348,699; 16,684,950. Maximum 41,990,703; one eighth limit 134,217,728; margin 92,227,025 work units, ratio 3.1964, full-limit ratio 25.5709. This is model work, not measured time or memory headroom.

TB228 35-row TSV `9e99149614dcbac03458a3066a39f416e4971cedc4f6b2a8ec5f498d3e146bcb` has TB227 32-row byte prefix `90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e`. TB220 strict 1127-row TSV `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f` is byte prefix of TB221 prospective 1134-row TSV `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. Independently compared 35 identities against TB221: 24 are not in its full-gate rows, 11 already present. Projection 1215+24=1239; 1236 prior and AW-1 correction hold. Membership remains 1215 (81 deferred). No selector changes.

Independent template reconstruction from actual TB227 row 15: replace full test identity and suite on its two suite lines, normalize CRLF and elapsed-time fields only. Row 33 `b8ecebef02e0edda0b759c3d67b45f030ac851496867068ac6c51165db0c3e62`; 34 `a7f6e075904c1952c73f8b02b352af3c619dbf2226ba1eda96c9f52b59ab5561`; 35 `d977683da1327f4db8b53479f8614dfd47b9c1752aad4de485bb67e6e0f8692a`. Both row 31/32 controls match. No STOP in this slice; full-gate predictions unmeasured, not discharged. Row 1134's false silence prediction remains prospective, not a strict acceptance.

### Standing obligations

AW-1 discharged (24 distinct additions); AW-2 discharged on pinned eight-region equality and independent template control; AW-3 separate budget preserved. AV-1/AV-2 and SL1 remain discharged on their pinned support scope; BG1/AR-C certificate charge accepted on pinned scope only. AV-3 carried: four production quality failures, route B and dispatch caller. D2 limb inequality retained, HH2 aggregate admission and overflow witness open. AT-4 O(Q*T), D5b production free-vertex/region/pair sizes and operand sizes with caller definition; replay tests retained. AR1 carry prospective row 1134 diagnostics; no rerun. Carry D7 chain QuadsIntersect, general input D11, TR5, R5d, A8, OO4/RR3, DR3, AC2/SA3/UU1/HH2, UU3, YY4/YY5, O52/O53/HH1, GG3, Vase, O50, O41/switch, B1/B2/J6; owner route B/QR5, bounded precision, Certified-vs-D1/AF4 and navigation/policy wording. CP2 491/491; stable 67/17/50, debt1/deferred81. Production `accepted=false`, chain switch off; no CP3/497/D0/H4/V5 promotion.

## Recommendation

Freeze only `M6-CP3-DEFN-P13-QUAD-LINEAGE` (R5d), definition only. Inventory downstream per-quad source-face and lineage consumers and remaps; prove exact authority or define one producer-owned mapping with missing/duplicate/wrong-owner and remap controls. STOP on unavailable or invented authority, non-discriminating mapping, production wiring or a gate hiding RED. Preserve TB213 historical RED, accepted selector, budgets and validators. No tier decision or successor execution in this turn. See handoff and TODO.

Procedure: initial policy/orientation reads preceded the verified snapshot; cleanup inventory is made at cleanup trigger rather than at snapshot marker creation. Full start checklist, separate turn-based coding skill and cumulative tool ledger cannot be attested. The snapshot is not a remote-tracking checkout; local Git scratch baseline lacks the historical durable-rewrite commit. Report this gap, not a fabricated origin check. No acceptance relaxation.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB227 32-row exact prefix and TB220 1127-row prefix of TB221, hashes above. No selector change. |
| Decisive claims independently re-derived | 35 logs, 5 templates incl. two controls, eight receipts, 24 prospective identities, exact five pre/postimages, 443 source files and package/result manifests. |
| Non-vacuity checked | Exact/one-short and last-quad assertions, all eight limit/8, nonzero point and charge counts, independent replay; common evaluator limitation explicit. |
| Prior obligations discharged/carried | AW-1/2/3, AV-1/2, SL1, BG1/AR-C pinned; other obligations carried above. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491; TB220 strict 1127/1127; membership 1215. |
| New candidates/obligations recorded | No stable loss or new runtime candidate; overflow and production size gaps carried in tracker. |
| ORIENTATION currency line | TB-REV-228, 2026-12-05 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 slice and count; §7 replaces obsolete priority and unresolved count; §4 representative witness state unchanged; §8 no new defect pattern. |
| CHANGELOG | Entry added. |
| ROADMAP | Current review/status updated, no checkpoint transition. |
| Selector manifest | n/a: no selector addition/acceptance. |
| LESSONS | n/a: no new general pattern; retain independent evidence and review closeout duties. |
| Consolidation under CLEAN_UP_POLICY | CB268 superseded build folded verbatim and indexed in D3; repaired live links; retain TB227 comparator and frozen inputs. |
| Successor frozen | Only M6-CP3-DEFN-P13-QUAD-LINEAGE; falsifiers above and in handoff/TODO. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/build mutation. |
| review_check.py boundary | Product/test/fixture/build and selector checks PASS, selector hashes equal scratch HEAD; overall historical durable-rewrite ancestry/source checks FAIL because snapshot lacks Git history. Independent drift audit verifies headings and content; no false overall PASS. |
| STATUS lifecycle maintained | Entry IN_PROGRESS; final direct connector beacon only after verified remote documentation and cleanup. Started 20:53:42Z; Resumed empty. |
| Pushed to origin, branch in sync | Remote application and exact changed paths require verification before COMPLETE. Local scratch is not a remote-tracking checkout. |

## Adversarial review (2026-12-05)

- **Verdict: acceptance confirmed.** HEAD blobs for the five paths equal the frozen post-blobs `81ab06b7` (`AssembledQuadMeshGeometry.h`), `9c28425a` (`AssembledQuadMeshGeometry.cpp`), `ea69614b` (`RegionQuadSupport.h`), `7a552afe` (`RegionQuadSupport.cpp`) and `c2b79d3b` (`SurfaceCellTracingDisplayTests.cpp`). The product diff since `4c40d0371` is exactly +319/-46 on those paths. The drift audit reports 0 errors.
- **AX-1: precondition for R5d.** Before freezing any mapping, DEFN-P13-QUAD-LINEAGE must grep and name the production consumer of per-quad lineage and source-face data. If the only consumer is the switched-off chain (`RegionQuadMeshChain`) or tests, the DEFN freezes the contract plus discriminating controls only and defers wiring to the 65D flip. No producer field may be added without a named behavioural consumer.
- **AX-2: aggregate work is open (HH2).** `RegionQuadMeshChain.cpp` lines 195–206 call `locate_region_quad_vertices` and `certify_region_quad_lift` per region, each at the default `kRegionQuadSupportWorkLimit` (2^30). A chain run is therefore bounded only by 16·2^30 model units over 8 regions, with no aggregate cap. DISPATCH-COMPONENT-CALLER must define the aggregate admission (an owner decision if budgets are merged). This is not a defect of CB-269.
- **AX-3: row 35 is hook-equivalence only**, as the record states. Independent rounding evidence remains replay rows 16–23. The overflow refusal has no runtime witness (carried forward).
