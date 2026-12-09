# M6-CP3-DEFN-P13-A5-A4-CELL-OWNER-BINDING — bounded successor assignment

Frozen by TB-REV-251 and **refined by [TB-REV-251-R1](Architecture_M6_CP3_TB_REV_251_R1_Adversarial_Review_20261209.md)**, 2026-12-09 UTC. Owner: Implementation Agent in the Definition role. This turn freezes one actual-A4-to-A5 ownership contract. It does not implement, compile or execute Directional.

## 1. Required contract and minimal scope

The immutable A4 SurfacePhaseFrontProduct owns cells(), their typed CellId/sourceTopologyRegion and sourceTopologyRegions()/hardFeatureEdges() (SurfaceCellTracing.h:2108–2118, 2321–2343). A5 reads that owner; current A8 APIs do not receive it (RemeshPipeline.h:1625–1651). Frozen M6 §§3.2–3.4 require **every accepted A4 cell exactly once**, four canonical corner occurrences, and the actual owner region.

Freeze a minimal immutable A4 input or constrained read-only view tied to that actual product. Inventory every public verify/verify_records/wrapper/adapter caller and test helper. Production must use the actual A4 topology/region/sheet/hard-feature authority; no copied unchecked owner map, pointer/hash/ordinal identity, optional bypass, or compatibility overload that silently skips binding.

Require all of these together:

1. Unique typed A4 owner lookup and valid membership of its region in the same A0.
2. **Exact equality of unique CellId domains: set(A5.cells.id) == set(actual A4.cells().id).** Submitted foreign cells and omitted actual cells are distinct failures. Preserve existing duplicate and canonical four-corner ownership checks.
3. Every occurrence names an actual A4 cell, and its claimed topologyRegion equals that cell's actual region.
4. The supplied A0 region/component/sheet/seam and hard-feature authority cannot disagree with actual A4. Matching F and vertex count alone does not establish this equality.

The same input/index supports these domain/owner checks, so they form one bounded semantic boundary. Do not add fan traversal, A7 projections, position verification or typed output identity. A4/source topology binding does **not** discharge BG-1 coordinate binding: A4's constructor does not take V.

## 2. API and refusal compatibility to settle before freezing code

Inspect source 07ceb5695e6e805e33e50ee5700c614da8065b49 and all current callers. Freeze exact typed findings (stage, code, site, cell/occurrence, absent unrelated loci), aggregate/sort behavior and partition priority for foreign cell, omitted cell, wrong region and split source authority.

Preserve complete earlier A0/A5 identity/source-incidence/chart-component refusal partitions. Inherited TB251 row 113 explicitly passes empty hard features against a genuine hard-rail baseline and requires the exact a5:wedge-chart-owner finding set (tests:13112–13144). A new early authority-equality error would change that contract; deriving all parameters solely from A4 would remove its malformed-input surface. Define a safe explicit record/diagnostic seam and check placement that preserve the current evidence while leaving no production bypass. Do not merely promise unchanged logs without the concrete API plan. If that is impossible within the present contract, stop for review.

Freeze lifetime/ownership and static cost. Actual A4 must be used for expectations; deriving an expected cell map from submitted A5 records would be circular. No representative point/placement-face proxy and no single-region rule for all members of a quotient class.

## 3. Independently discriminating witness matrix

All new tests are prospective. Establish the genuine baseline and exact premises in assertions before mutating copied records or substituting a supplied authority. Carry all 117 TB251 filters and derive inherited predictions from actual logs.

| Witness | Required premise and isolated falsifier |
|---|---|
| Coherent donor tuple | Reuse actual same-support/different-region producer pair from TB249 row 105, carried in TB251. Assert distinct actual CellIds, exact A4 victim/donor region owners, equal support and nonempty bindings. Copy only donor region/component/full wedge/sheet/isolation tuple onto victim; retain victim ID/point/placement and A6/A7. Show preceding source/chart/component predicates remain satisfied. Require new exact actual-owner finding and storage-order stability. |
| Submitted foreign owner | Construct a typed CellId absent from actual A4 and coherent A5 corner/cycle references so an old schema failure does not mask lookup. Distinguish absent owner from wrong region of an existing owner. If immutable construction makes a candidate impossible, document it and use the legal record seam; never mutate private A4 state. |
| Nonempty omitted actual component | Use overlap_fixture(): two real disconnected squares, existing verified positives TB251 rows 89, 91, 93,101. Partition actual A4 CellIds by actual region/component; require both nonempty and no relation/class/forest/path/support/loop crosses the partition. Remove one whole component from copied A5/A6/A7, preserve all surviving typed IDs and semantic payloads, and recompute only copied counts/census. Keep full actual A4/A0/V/F. Require complete omitted-A4-cell findings and permutation stability. A nonempty-only guard or contains-only lookup must not satisfy this test. |
| Empty submitted domain | Keep genuine nonempty actual A4 and valid A0/V/F; empty all copied A5/A6/A7 record vectors, zero counts/census and preserve required invariant flags. Require actual-cell omission, not a stale-count failure. This complements, and cannot replace, the nonempty proper-subset test. |
| Split source authority | If separate A4/A0 inputs remain expressible, use genuine mismatched products. Ordinary square versus split-isolation square shares V/F but differs in sheets; establish the isolating CellId/region premises before crediting it. Otherwise prove from type/call graph that split authority is unrepresentable in production and preserve the explicitly checked diagnostic seam. |
| Positive and earlier-priority controls | Genuine multi-region same-support quotient, multi-binding/multi-sheet, source-face permutation and storage-order controls remain valid. Preserve row 113 and the full earlier refusal partition, including faults on different occurrences and current component findings. |

The omission test must account explicitly for A5 cells/occurrences/ownedRelations; A6 relationCertificates/relationConsumptions/selectedForest/selectedPaths/classes/classedCells and optional closedComplexView; A7 vertices/topology/sourceSupportCertificates/whole boundaryLoops; and all corresponding count/census fields. Do not reconstruct a smaller A4 or renumber surviving IDs, which would change the owner domain under test.

## 4. Deliverables and stop conditions

Produce an exact reviewed **unapplied** product/header/test/helper diff, all pre/post Git blobs, failure-contract table, caller/lifetime census, minimal independently inspectable assertions and a prospective selector/manifest preserving the117-row prefix. Authorize and number exactly one separate Code + Build turn only after this definition is complete; its immutable TB and independent REV follow separately.

Stop on missing real donor/partition premises, unresolved source equality/lifetime/bypass, unsupported API migration, changed inherited full findings, source/selector drift, or scope requiring other stage repairs. Do not patch to make a RED prediction disappear.

BF-2a uniqueness; BF-2b full oriented fan/side/seam; BG-1 actual source geometry; BE-3 lineage/equivalence; BE-4 identity; BE-5 eligibility; HF-2/ISO-2 and M7 remain separately owned. No registration, activation, promotion or full gate. Membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED; route B open; production accepted=false.

## Exact handoff

```text
NEXT_TURN: M6-CP3-DEFN-P13-A5-A4-CELL-OWNER-BINDING
Owner: Implementation Agent, Definition role; one bounded A4-to-A5 verification contract.
Authority: TB-REV-251-R1 and the revised BF-1 assignment; DESIGN §§5–9; frozen M6 §§3.2–3.4.
Pin: source 07ceb5695e6e805e33e50ee5700c614da8065b49; CB292 package 16334468548; TB251 run 48421613650/result 16343474438. Preserve all 117 filters and actual inherited findings.
Define: actual immutable A4 input through every verifier entry point; same A0 topology/region/sheet/hard-feature authority; exact equality of unique A4 and A5 CellId domains; each occurrence's exact actual-cell region. No unchecked owner map or compatibility bypass.
Falsifiers: coherent authentic donor-tuple splice; submitted foreign CellId; nonempty whole-component omission with original surviving IDs; empty submitted domain; same-topology split source authority. Establish real producer premises and exact complete findings before freezing tests.
Compatibility: explicitly preserve row 113's omitted-hard-feature findings and rows 114–117's whole-partition priority; settle the explicit malformed-input seam and new authority-check placement.
Deliver: one reviewed unapplied diff, exact API/caller census, failure sites/order, witness assertions, pre/post blobs and prospective selector/manifest for one separate CB. Then separate immutable TB and independent REV; later turn IDs are frozen by this definition.
Stop: missing real premise, unresolved source/lifetime or bypass, prior semantic finding drift, or an API migration that cannot fit this boundary. Return to review; do not weaken an inherited assertion.
Separate: BF-2 uniqueness/full fan, BG-1 A7 source-geometry binding, BE-3 lineage/equivalence, BE-4 identity, BE-5 eligibility, HF-2/ISO-2 and M7. No product/test change, compile/runtime, registration, activation, promotion or full gate in DEFN.
Preserve: BE-1/BE-2a/BE-2b/BD-1 scoped acceptance; ISO-1 early refusal only; membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; route B open; production accepted=false.
```
