# M6-CP3 DEFN-P13-DISPATCH-COMPONENT-CALLER (2026-12-05 UTC)

Runtime-free definition. Base `3e33da993`. The work is sliced, and **no slice is frozen in this turn** (see D3).

Authority:
- the [CHAIN-PATCH-IDENTITY DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Patch_Identity_20261205.md): the B2 rule, plus its adversarial review BA-1..BA-3;
- the [CHAIN-VERTEX-LINEAGE DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Vertex_Lineage_20261205.md) (V1–V5);
- the [QUAD-LINEAGE DEFN](Architecture_M6_CP3_DEFN_P13_Quad_Lineage_20261205.md) (L4 and AY);
- the [chain-mesh provenance DEFN](Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md) (R5);
- TB-REV-213;
- [TB-REV-217 TR5](Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md);
- the [map bit-cost DEFN](Architecture_M6_CP3_DEFN_P13_Region_Map_Bit_Cost_Admission_20261204.md) (D5b).

**Correction to CHAIN-VERTEX-LINEAGE V2.** BA-1 is right. V2 claimed that "a wrong claim is refused". That holds only on the multi-component path. On a single-component input the typed claims are never re-proved (`RemeshPipeline.cpp:19245` is the only call of the rebuild). This is now blocker B7.

## D1 Per-item findings

| Item | Current code (file:line) | What is missing | Authority | Owner needed? |
|---|---|---|---|---|
| **TR5**: chart-authority cost | Final validator chart checks `SourceAuthoritativeMeshValidator.cpp:1192–1193` and `:1271–1282`, fed by `vertexChartAuthority` (`RemeshPipeline.cpp:14912`, `:17602`, `:19275`). TB217 rows 1119 and 1120 (`SphereChainMeshFinalSurfaceGate[WithoutChartAuthority]Receipt`) took 327.05 s and 54.71 s, with 64 byte-identical fields (TB-REV-217 TR5). | Where the about 272 s goes. Wall clock cannot attribute it, so a count is needed. | Measured TB217 timings | No, for the census. Whether the chart authority is required belongs to R5(a)/(c). |
| **D5b**: sizes | Sphere, the only fixture that reaches the chain (measured, TB226 receipts and the map DEFN D5b): at most 21 free source vertices per region; quad vertices 66 or 1,052; triangles 84–200; pairs up to 210,400; map operands up to 26 limbs; disc operands 2 limbs. The census refusal boundary is 121–169 free vertices. | **Production** free-vertex, region, pair and operand sizes. No production caller exists, and no second fixture reaches the chain (TB-REV-226 AV-3). Any number would be invented. | none available | Yes. Blocked on owner route B or a second fixture reaching the chain. **B8**. |
| **AX-2**: aggregate admission | `RegionQuadMeshChain.cpp:193–206` calls support and certificate per region, each at the default 2^30. No aggregate cap exists, so the bound is 16·2^30 over 8 regions. | An aggregate rule. Any cap value, or merging the two budgets, is a new limit. | none (it would be a new limit) | Yes. **B9**: the owner picks the cap value and whether the budgets merge. |
| **R5(a)**: independent verifier | The authoritative path verifies with `SurfaceProductVerifier` (`RemeshPipeline.cpp:9097`, `:8171`, A7 at `:8939`). That verifier checks phase-front products, which the chain does not produce. | A justification under DESIGN for replacing it with the final validator alone, plus the chain's own certificates (lift, separation, seam reciprocity). Otherwise this is a STOP, per R5(a). | DESIGN independent-verification clause | Yes, if the final validator alone is proposed. **B10**. |
| **R5(b)**: `requireFeatureRailAuthority` | Hard-coded true in the final options (`RemeshPipeline.cpp:19290`; default true, `SourceAuthoritativeMeshValidator.h:84`). | Within R1 scope (no rails), "true" with zero rails is satisfiable, as the V-DEFN phase-1 check showed. No change is needed in scope. | V-DEFN, TB-REV-213 | No |
| **R5(c)**: sourceCharts | Component chart projection `:17599–17602` (from `outputVertexLineage.sourceCharts`), then global `globalValidationVertexCharts` (`:19275`). | The chain's `sourceCharts` per B3 (canonical charts of the faces incident to the support). It depends on the B6/B7 lineage. | CHAIN-VERTEX-LINEAGE V2, B3 | No, apart from what B3 already carries |
| **R5(e)**: insertion line | Candidates: completion `:13961` (`completionResult`) and aggregate lineage `:14391` (`aggregateLineageMesh`). | A choice. `:14391` keeps the completion stage, and the B2 one-patch product goes into `completedPatchesProduct` (`:14393`). `:13961` would also replace completion's ownership validation. | CHAIN-PATCH-IDENTITY P2 | No. It is a definition, settled in the 65D flip DEFN with B7. |

## D2 Ordered slices

Each slice covers one item and is testable on its own.

| # | Slice | Kind | Falsifier |
|---|---|---|---|
| S1 | TR5 chart-authority work census. A test-only counter receipt of the final validator's chart-authority comparisons on the sphere chain mesh, with authority on and off. | measurement (test-only CB) | The count with authority off is nonzero, or the counts with authority on do not scale with the 272 s gap: either way the attribution is falsified. |
| S2 | R5(e) insertion line. Definition only, at `:14391`, with the B2 product. | DEFN | Some consumer between `:13961` and `:14391` reads a completion product the chain cannot supply exactly. |
| S3 | R5(c) chart set (B3). A rule plus a test-only check that the chain vertices' canonical incident-face charts pass `owner_validated_typed_authority_certificate`. | test-only CB | Any sphere chain vertex's chart set is refused by the owner check. |
| S4 | B7 chain lineage authority validator: on every insertion, recompute `canonical_authoritative_identity`. Includes control C7. | flip CB (after 65D DEFN) | C7, with one corrupted `sourceCharts`, is not refused. |
| S5 | R5(a) verifier justification | DEFN; owner if the final validator alone is used (B10) | DESIGN clause not met |
| S6 | AX-2 aggregate admission | owner (B9), then a CB | — |
| S7 | D5b production sizes | owner/route B (B8), then a census | — |

## D3 Freeze decision: none

S1 is the only candidate that needs no owner input and runs before the flip. It is still not frozen here, because:
- it needs a counter seam inside `SourceAuthoritativeMeshValidator` (`:1192–1282`), or an exact test-side replay of its chart loop;
- that seam has to be designed against the validator's loop structure;
- and the predicted counts are not derivable without the replay.

Freezing it now would mean either an unverified exact diff or invented counts, which is a STOP. The successor is therefore the **S1 slice DEFN**.

## D4 Carried blockers

- **B1**: backend value name (owner).
- **B3**: chart-set rule (S3).
- **B4**: wrong-owner validator plus C1–C7. C3 is rebound per BA-2: on the sphere its single expected failure is `ChainQuadLineageWrongOwner`. C4 runs on the square pair.
- **B5**: scope.
- **B6**: assembly quad-origin list.
- **B7**: chain lineage authority validator on every insertion (BA-1, S4).
- **B8**: production sizes (owner/route B). New in this DEFN.
- **B9**: aggregate admission cap and budget merge (owner). New in this DEFN.
- **B10**: R5(a) verifier justification (DESIGN; owner if the final validator is used alone). New in this DEFN.

## Preserved

- TB213 RED.
- The accepted selector.
- No source, test, budget, validator or tier change.
- No production wiring.

## NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHART-AUTHORITY-COST-CENSUS
Owner: definition only, runtime-free; slice S1 of DISPATCH-COMPONENT-CALLER.
Authority: Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md (D1-D4); TB-REV-217 TR5 (rows 1119/1120, 327.05 s vs 54.71 s); SourceAuthoritativeMeshValidator.cpp:1192-1282.
Do: design a test-only, count-based census of final-validator chart-authority work on the sphere chain mesh (authority on/off), via an exact test-side replay or a minimal counter seam; freeze one exact diff, a separate TB manifest/TSV, predictions recomputed from source logs; falsifier per D2 S1. Carry B1, B3-B10.
STOP: invented counts or authority, a multi-item CB, wall-clock attribution, validator relaxation, production wiring, budget merge, gate hiding TB213 RED, tier decision.
Then: S1 CB/TB/REV -> S2 insertion-line DEFN -> S3 chart-set slice -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B3,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

## Adversarial review (2026-12-05)

Citations re-checked against HEAD `0cbc578d1` (SourceAuthoritativeMeshValidator.cpp, PureQuadCompletion.cpp) and the TB217/TB220 records.

- **Verdict.** The item table and the B8–B10 owner classification are accepted. Freezing nothing was correct. The S1 falsifiers and the slice order are rejected.
- **CA-1.** S1's second falsifier ("counts do not scale with the 272 s gap") is wall-clock attribution, which its own STOP list forbids. The TB217/TB220 timings come from uncontrolled runners (row 1119 took 327.05 s in TB217 against 54.71 s for row 1120, and 230.25 s in TB220; TB-REV-217 and the TB220 D8 record).
- **CA-2.** S1's first falsifier ("count with authority off is nonzero") is wrong by construction. `resolve_compatible_chart` runs for every face whether `vertexChartAuthority` is null or not (`SourceAuthoritativeMeshValidator.cpp:1271-1282`; the call is guarded only by `faceProvenanceValid`, and the authority pointer is passed through). The census must instead count the work that differs when authority is on: the authority-dependent branch inside `resolve_compatible_chart` and its callees, identified by file:line. Its falsifier must be count-only, for example an exact structural prediction (per face × candidate charts) that the observed count must equal.
- **CA-3.** The order is wrong. S3 (chain chart set passes `owner_validated_typed_authority_certificate`) is a flip-feasibility falsifier. S1 is a cost question on a switched-off path. Run S3 first, then S1 (rescoped per CA-1/CA-2), then S2.

## Realigned NEXT_TURN

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-CHART-SET
Owner: definition only, runtime-free; slice S3 of DISPATCH-COMPONENT-CALLER (moved first, CA-3).
Authority: Architecture_M6_CP3_DEFN_P13_Dispatch_Component_Caller_20261205.md (D1-D4 + adversarial CA-1..CA-3); CHAIN-VERTEX-LINEAGE V2/B3; CHAIN-PATCH-IDENTITY BA-1; PureQuadCompletion.cpp owner_validated_typed_authority_certificate.
Do: define B3 (sourceCharts = canonical charts of all source faces incident to each chain vertex's SourceSupport) against owner_validated_typed_authority_certificate's exact acceptance conditions (file:line); freeze one test-only CB diff (pre/post blobs) that builds the sphere chain, constructs each vertex's lineage per B3 and asserts the owner check accepts every vertex, plus one corrupted-chart control that must be refused; separate immutable TB manifest/TSV; any predicted log independently derived, never copied. If the rule cannot be stated exactly, freeze nothing and name the blocker.
STOP: invented authority, a non-discriminating control, product/production change, multi-item CB, gate hiding TB213 RED, validator relaxation, tier decision.
Then: CB/TB/REV -> DEFN S1 chart-authority census (count-only, authority-dependent branch, CA-1/CA-2) -> S2 insertion-line DEFN -> owner B8/B9/B10 -> hard-feature scope -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D (B1,B4,B6,B7) -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
```

