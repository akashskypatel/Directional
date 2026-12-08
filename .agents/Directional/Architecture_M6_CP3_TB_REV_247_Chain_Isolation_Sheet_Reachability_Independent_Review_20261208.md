# M6-CP3 TB-REV-247 — independent isolation-sheet reachability review (2026-12-08 UTC)

## Situation

**Verdict: accept ISO-1 on the frozen torus refusal scope only.** 82/82 selected tests passed; 81/81 carried logs match independently. Row 82 records an unpredicted refusal before sheet access. No full-gate, production, integrated caller or seam-certificate acceptance. No compile or product runtime in this review.

## Background — exact evidence

- CB-288 compile run `48153572664`, package `16212067695`, source `fa450ff09188ea0cfce09688e5450c07d88f1421`, ZIP SHA-256 `2885b887d380b85c980f76e5cae8d9c4d6d9d84d3ac052647ee47a0d2aeb558f`, source archive `0e8e928359833e3bfc41e471846099f8a580cb6394e4b636f065b08c4043ede5`. 25/25 internal hashes, three GMP (GNU Multiple Precision) targets, empty source-status files and successful compile/preflight. No rebuild.
- Runtime run `48159367183`, workload `147807679480`, event `fbec3381c1d2cd41e9eae507fa91a4d5bf661ac1`, executor `9d7c9b24480e3b975b30aa4f246023e4c3ee3ca2`, harness SHA-256 `b8ba5dce4f0cdc3c01fb4d6e5d634f88cbec5dc031d5772f8275254067c6fd12`. Exact mailbox confirms successful workload, source and result. Result `16214789945`, ZIP SHA-256 `31dcb49469d846241e114db1eff58b0cf5e4d7f537eeba5ae99a98b98463cb1f`; 250/250 internal hashes. Harness log `16213478880` digest `185d8f6eb4195637454d2d85f4514f0c51b0e739ef007fb1e94a1f7f11dbf584`; wrapper `16213573900` digest `7a15f473e6c47287b3b104c9971e608df55f350a7b6d8c147a40ddddf606e1a8`. Prior result `16200776788`, ZIP `8164dd15a24d373007dffe71b7e23a337c5cbe58c8f74bbaaf930690d4291bbe`, 248/248 hashes verified.
- Review snapshot `f850e0eefbc53f56c9414af243c7a5e2f9a8d622`, run `48167354424`, artifact `16220378626`, ZIP `dc2385d4868eb13b8f43e7aa92b12c40e002157b691bfa6ac298a3c3bc2d25df`; 6367/6367 internal hashes. Exact inventory and bytes of 443 files across src/include/tests/benchmarks/cmake/CMakeLists.txt agree with compile source, no extra files. Archive-only evidence does not establish Git ancestry.
- [Frozen definition](Architecture_M6_CP3_DEFN_P13_Chain_Isolation_Sheet_Reachability_20261208.md), [execution](Architecture_M6_CP3_TB247_Chain_Isolation_Sheet_Reachability_Execution_Report_20261208.md), [prior review](Architecture_M6_CP3_TB_REV_246_Chain_Hard_Feature_Decline_Independent_Review_20261208.md). Re-hashed exact diff `ccc4db3bdfd36c429aea724b08373b0fbf063ddc96a58420ab33ba133f2bd1c1`, manifest `7f62862af3d2b54149a7d8b23a2067916fd8774f8bc20ce630a70496abaae9cd`; 82-row slice `c7268330e5cc112137a9fa09e149ec8d4d5a791b163302530051a403b72356e0`. First 81 rows plus header byte-identical to TB246 `fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984`. Isolated reverse/forward patch applied and reproduced `FieldAlignedCurveNetworkTests.cpp` pre/post blobs `e64c38b7032a6efd08edc10049fc0b55fa69f6a5` / `b3e77c9efbf9b4f952708da78fda3dbf8d500f37`, +84/-0.

## Assessment

| Scope | Finding |
|---|---|
| Manifest and raw logs | 82 unique rows, 66 compiled API, 10 completion, six producer. Exact row/identity/test/binary match; one requested test ran and passed per row; 82 zero exits. |
| Carried logs | 81/81 independently normalized using timing-only substitution and compared byte-for-byte to both prediction and prior raw normalization. |
| Row 82 | No prediction. Raw SHA-256 `a8eb6a0651c172c838f7adff23e3a1227e0e70cdb4137a24d43736021c7db792`, normalized `bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5`. |
| Boundary | Preflight/postflight PASS; no compile/configure/relink/repair/benchmark; wrapper and workload exit 0; no environment injection. |
| Resource observation | Sum 520.52 s, maximum 37.03 s (under 600 s), peak 106756 KiB. Carried sum 520.43 vs 828.82 s (-37.21%); prior peak 106792 KiB. Uncontrolled runner variation; no causal attribution. |

### BC-1 — exact refusal and scope

`tests/FieldAlignedCurveNetworkTests.cpp:8101–8150,8373–8376,8385–8460` uses actual committed torus mesh and field, pipeline-produced authority, network, cut graph, plan and baseline. The test requires at least two sheets, a multi-sheet region with an internal isolation seam, and at least one Cut arc on a region walk. It compares the chain refusal to the direct schedule/corner-side stage (same stage, reason, region and completed vector); no admission and no products are required. A missing premise, two successful direct stages or unexpected chain products fails the test. No mutation test was run.

Observed row 82: `sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. `RegionQuadMeshChain.cpp:111–126` executes schedules and corner sides before fragments, mesh or admission. `RegionCornerSides.cpp:85–115` refuses a non-Trace arc or absent trace ID. `RegionQuadMeshChain.cpp:70–99` maps this reason at CornerSides to NotApplicable without admission. The receipt pins the observed stage/reason/region, not a predeclared prediction. It does not identify the exact offending arc, prove that the failed region is the multi-sheet region, or discriminate sheet labels. The direct stage comparison uses the same product implementation; a different earlier valid refusal could satisfy the relational oracle. The source establishes no sheet access at these stages. Row 81 remains a positive sphere control, but does not record the sphere sheet count.

### BC-2 — residual scope and decision

Accept only the stated ISO-1 reachability question. Reject treating the Cut-arc count as proof that the specific rejecting arc is Cut, or that the refusal depends on sheets. No real accepted multi-sheet input reaches the Mesh-stage `AmbiguousSourceSheet` guard (`AssembledQuadMeshGeometry.cpp:539–546`). The non-A5 fallback in `PureQuadCompletion.cpp:1036–1048` selects one sheet per vertex; it does not prove exact-once isolation seam authority. BB-1 correction retained; BB-2 ISO-1 discharged on refusal scope; ISO-2 after HF-2; BB-3 G4-B004 M6 half and R5 OrdinaryFront identity open; BB-4 reachability-first decision satisfied; BB-5 all carry; BB-6 landing-page size debt remains. No synthetic relabelled sphere, altered validator or new stable event.

### BC-3 — accounting and prior obligations

CP2 header + 491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 prospective `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. Recomputed from exact bytes; TB220 prefixes TB221; CP2 prefix unchanged. Membership 1215, projected API1297 unregistered, two HF tests plus the one new producer test unregistered. No accepted-green loss.

AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry except scoped discharges. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad pinned, integration open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and PatchDescriptor.cpp:2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants; P1 partial discharge per AW-1, cross-old case open. AP-2 valid=true is not completeness; AT-4 certified stored consistency accepted; AP-3 direct writer witnesses scoped; AO-3 shared predicate limitation; AO-4/AP-4 sequence. Exact S1 tag/framing oracle remains required before promotion or encoding change. AS-1a/AU-3 discharged as AY-1; AS-2 and AT-2/3 pinned only; AS-3/4, AQ-3, AR-2/3 and row permutation/isolation-seam coverage open; AV-1/2/4/5 scoped discharge; AV-3/6 retained. AU-4 at 65D, AU-5 orientation. AW-2 certified scope only; AX-2 degraded producers open. All standing prior obligations remain as recorded in TB-REV-244. No full gate, registration or acceptance of integrated output.
AZ-1 corrected by frozen definition and BA-1; AZ-2 HF-1 discharged, HF-2 and CA-6b carried; AZ-3 sequence retained; AZ-4 no new guard; AZ-5 all obligations carried; AZ-6 landing-page size debt retained. BA-1/BA-2 recorded in tracker. No new stable event.

BA-1 HF-1 remains scoped discharged; BA-2 HF-2/CA-6b and its interior-rail, wrong-owner and two-owner controls remain open. The BB-2 ordering supersedes the earlier isolation-before-AX-2 wording. Preserve all other prior obligations with their owners.

## Recommendation — historical, superseded by TB-REV-247-R1

[Adversarial re-review](Architecture_M6_CP3_TB_REV_247_R1_Adversarial_Review_20261208.md) retains the execution/ISO-1 verdict, corrects the universal reachability inference in the owning definition, and freezes CB-289 plus independent later slices. The successor block below is historical.

Use the already named degraded-region-producer definition in TODO (AX-2). Real typed authority or explicit decline, not invented identities. Rejected: premature ISO-2 implementation before general-input reachability, changing test strength, combining unrelated work, and any production promotion. The next definition must freeze its own witness and select the smallest supported slice; it is not started here.

```text
NEXT_TURN: M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER
Owner: runtime-free DEFN; freeze a bounded witness and exact diff/manifest/TSV, or record missing premise.
Authority: TB-REV-247 (BC-1..BC-3); TB-REV-244 AX-2; DESIGN and existing degraded-producer lineage contracts.
Do: census actual phase-front and source-grid producers, their typed vertex/quad identities, provenance and valid cycle hashes; identify the owning authority or explicit decline. Freeze one smallest real producer witness with wrong/missing identity and invalid cycle falsifiers; re-evaluate D11. Preserve the 82-row slice, strict gates and all prior obligations.
STOP: synthetic identities, unsupported ownership, no real reachable producer, weakened checks, or any attempt to activate/register/promote. No build/runtime in DEFN.
Then (each step CB/TB/REV): HF-2 (CA-6b) -> ISO-2 -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Slice, CP2, TB220/TB221 exact hashes and prefix comparisons above. |
| Decisive claims independently re-derived | Package/result/snapshot checksums, source byte comparison, reverse/forward blobs, exact manifest/ledger/log comparisons, resources and static refusal path. |
| Non-vacuity checked | BC-1: real producer premises, no admission/products, relational stage refusal; sheet discrimination is not proved. |
| Prior obligations discharged/carried | BB-1–6, BA-1/2, AZ-1–6 and prior IDs in BC-3. |
| Stable accounting | 67/17/50; debt1/deferred81; membership1215; CP2 491/491; TB220 1127/1127 strict; TB221 prospective. |
| New candidates/obligations recorded | BC-1–3 in tracker; ISO-1 scoped discharge; ISO-2 open; no new stable event. |
| ORIENTATION currency line | TB-REV-247, 2026-12-08. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 updated; §4 witness in orientation reference; §8 no new pattern. |
| CHANGELOG | Review entry added; execution preserved as history. |
| ROADMAP | Current scope updated; no checkpoint move. |
| Selector manifest | n/a: no selector added or accepted. |
| LESSONS | Existing 160, 170, 171; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | n/a: current CB288 frozen diff/definition, execution and prior comparator are active evidence; no separate superseded CB288 continuation found. |
| Successor frozen | M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER; falsifiers and STOP in Recommendation. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/build/benchmark mutation. |
| review_check.py boundary | Product/test/build and selector checks PASS; historical rewrite baseline and three durable baseline blobs absent (exit 1). Archive-only scratch cannot prove history. Current snapshot durable headings and prior ledger lines retained. Drift audit: zero errors, six warnings (three authorized status-doc changes and pre-existing size excesses). |
| STATUS lifecycle maintained | Initial entry 2026-12-08T21:37:01Z, predecessor COMPLETE; no resume timestamp. Handoff/policy reads preceded entry; snapshot mode selected after bootstrap reads (procedure miss). Final beacon only after publication/cleanup verification. |
| Pushed to origin, branch in sync | Connector-mode application: verify exact apply receipt and remote branch head before COMPLETE; local scratch has no remote tracking. |
