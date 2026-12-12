# M6-CP3-DEFN-P13-SUMMED-RESOURCE-ADMISSION (resumed) — definition (DRAFT, 2026-12-01 UTC)

## Authority

- Blocker resolution R2(a): option 2, delivered in stages.
- The design stop record.
- The staged admission DEFN, SA1–SA3.
- The admission capacity DEFN, AC1–AC3.
- DESIGN `:46`: item 9, a global auditable budget.
- DESIGN `:847`: exhaustion is a typed refusal.
- DESIGN `:56–57` and `:250`: the tier does not apply here.

The base is `e35120f65`. This definition is runtime-free.

## Frozen

**SR1 — CB-248, staged summed admission (product).**
- `StagedResourceAdmission` admits stages in order against one budget. The default is `kQuadAssemblyResourceBudget`, which is unchanged.
  - Fragments are admitted from the plan before `build_region_fill_fragments`.
  - Triangulation is admitted from the built fragments.
  - The aggregate (discs, square maps, quad supports, assembly) is admitted from the corner sides and the built triangulations. It takes the caller's actual `embedded` flag; `admit_region_quad_assembly` gains a trailing `embedded = true`, so existing callers are unchanged.
- A stage is admitted when the admitted total, plus the stage's demand, plus the admission's own scratch, fits the budget. The sum uses the existing checked `add_resources` and `admit_resources`.
  - Fragment scratch is 3P records and 2P rationals: the face keys and edge points `region_fragment_shape` copies.
  - Triangulation scratch is one record per region.
- A refusal is typed as `StagedAdmissionRefusal{stage, failure}`. It leaves the admitted total unchanged. A stage asked for out of order is refused as InputMismatch.
- The existing staged functions are reused, not duplicated.
- Three unit witnesses cover:
  - in-order admission with exact running sums;
  - refusals that name their stage, including out of order;
  - embeds sensitivity: unembedded discs hold exactly 2 × the disc vertices fewer rationals.

**SR2 — CB-249, product chain (no pipeline caller).**
- `build_region_quad_mesh` runs the plan snapshots through schedules, corner sides, fragments, triangulation, square maps, embedded discs, quad supports, seams, the certified complex and the mesh.
- It admits each dependent stage immediately before that stage allocates:
  - `admit_fragments` at `:84`, then the fragments at `:88`;
  - `admit_triangulation` at `:97`, then the triangulation at `:101`;
  - `admit_aggregate` at `:116`, then the square maps at `:120`, discs at `:140`, supports at `:150` and assembly at `:170`.
- Before this definition, no product code composed these stages. Tests called each stage directly. Each stage keeps its own entry admission (CB-236: `FourSidedDiscQuadrangulation.cpp:351`, `RegionSquareMap.cpp:106`, `RegionQuadSupport.cpp:114`, `CertifiedQuadComplexAssembly.cpp:151`).
- A failure names the stage. On an admission refusal it carries that refusal; otherwise it carries the stage's own failure name and the region. `completed` lists the stages that ran.
- Two witnesses:
  - **Equality.** The sphere chain is equal to the test helpers' stage-by-stage composition: fragments, triangulations, maps, supports, seams and complex, and the mesh bit for bit. The admitted total is checked too.
  - **Ordering and refusal.** For budgets exactly short of the fragments, triangulation and aggregate stages, the chain stops at that stage with its admission's refusal, and `completed` is exactly the earlier stages.
    - It is not vacuous. Each budget is the exact sum of the earlier demands, computed independently in the test.
    - Removing a check lets the chain run on, because the stages' own entry checks use the default budget.
    - Moving a check after its stage is recorded as complete puts that stage into `completed`. [TB-REV-209](Architecture_M6_CP3_TB_REV_209_Summed_Resource_Admission_Independent_Review_20261201.md) confirms this cannot detect allocation before the completion record; the before-allocation obligation is unchanged.

**SR3 — Gate.**
- TB208 `c7a93fe1…5470` (1093 rows), plus rows 1094–1098 in `directional_compiled_api_tests`.
- RR4 is asserted. Membership is 1179.
- Rows 1–1093 must be equal to TB208 / TB208R with zero tolerance. See the exact manifest.

## Limits and what is not covered

- **No pipeline caller.** That is slice (b), `DEFN-P13-DISPATCH-OPTION-OFF-CALLER`. No pipeline output can change. "Before allocation" is proven only inside the chain function.
- **Not admitted by the summed admission:**
  - schedules and corner sides, which are built from the plan and are input-sized;
  - seam certification storage, which is boundary-sized;
  - mesh conversion, which is one position per global vertex.
  - These are listed, not bounded. Covering them needs new demand terms, a later CB.
- **Scratch.** The scratch terms cover only the admission's own copies. The checked arithmetic itself needs no storage.
- **The ordering witness relies on the chain's own `completed` record.** A test cannot observe an allocation directly.
- **Sphere only.** The Vase still cannot reach the chain (GG3).
- **WW2.** The square map's quadratic exact demand is unchanged and carried.
- **Budget.** The budget is not raised. Its value comes from the existing `kQuadAssemblyResourceBudget` (header `:52–53`), justified by the admission capacity DEFN. No new limit is chosen.
- **Tier.** Not decided (R1).

## Review and verification

**Independent Haiku verification, syntax only (not compile evidence); all PASS as reported by that pass:**
- Hashes, sizes and added/removed line counts match the frozen artifacts: CB-248 `1163346927bb…7617` (19,778 B, +317/−7), CB-249 `2acdd1f4…7887903` (20,101 B), TSV `2753917885…7d7` (1,098 rows). The Review re-checked the three SHAs and sizes after copying.
- Ordered apply, then reverse-apply, on `eb7c26457`, with pre and post blobs as in the manifest.
- Touched files are limited to `QuadAssemblyResourceAdmission.{h,cpp}`, the new `RegionQuadMeshChain.{h,cpp}`, `CMakeLists.txt` and `tests/SurfaceCellTracingDisplayTests.cpp`.
- No pipeline caller; no stream, printf or getenv in the product; no plan identifiers.
- `-fsyntax-only`: 0 errors; warning multisets unchanged (19 and 24; the new translation unit's 19 all come from existing headers).
- TSV: the first 1,094 lines are byte-identical to TB208 (`c7a93fe1…`); rows 1,094–1,098 are appended; RR4 unique; none deferred; membership 1,179 (1,098 + 81).
- Refusal-witness budgets are computed independently from the product stage functions, and the refused stage is asserted absent from `completed`.
- Chain equality is exact, using `bit_cast` on positions.

**What the Review checked directly:** the three SHAs and sizes after copying; the TSV line count (1,099 lines, 1,098 rows); zero duplicate row ids, identities or pairs; and the 1,094-line prefix against the TB208 file.

**Review notes, carried as obligations rather than defects of this DEFN:**
- (a) Seam storage and mesh conversion have no demand term. The mesh is the same size as the admitted assembly, but the bound is not explicit. This must be closed before the 65D flip.
- (b) `admit_region_quad_assembly` gains a trailing `bool embedded = true` default, and the doc sentence "assumes embedded discs" is removed. Old callers implicitly pass true. That is acceptable, because every current path embeds. Any non-embedding caller must pass the flag explicitly.
- (c) The ordering witness observes the chain's own `completed` list, because allocation is not directly observable. Removing a check is still detected: the stages' own entry checks use the default budget, so the chain would run on.
- (d) The witnesses cover the sphere only.
- (e) No product output changes, because nothing calls the chain.
