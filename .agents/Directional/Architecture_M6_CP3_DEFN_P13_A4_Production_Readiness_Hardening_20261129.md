# M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING — exactly-once, determinism, resource admission (2026-11-29 UTC)

## Situation

This turn was narrowed by [TB-REV-202 adv.](Architecture_M6_CP3_TB_REV_202_Adversarial_Review_20261129.md) RR1–RR2. It freezes three narrow compile-only CBs and one shared gate. Each CB serves one DESIGN §2.1 Certified item:

| CB | §2.1 item | What it covers |
|---|---|---|
| CB-234 | 5 | Exactly-once consumption |
| CB-235 | 8 | Determinism under a permutation of the source-face rows |
| CB-236 | 9 | A global, auditable budget |

All are sphere-pinned, with no production caller. This turn is runtime-free: nothing was built or run, and no product, test or selector byte changes on the branch.

Sub-agents hit rate limits twice and were resumed against unchanged origin `91098bf8e`. That origin differs from `dce15d51b` only in STATUS.

## HR1 — CB-234: exactly-once consumption (item 5)

**Seam inventory (PP1).** The seam certificate now derives its expected inventory from the A2b plan's region walks. `schedule.sides[i].arc` is the walk's oriented arc (`GlobalConformityBaseline.cpp:1047`). It requires every arc used twice to be certified exactly once, by exactly its expected owners, with each side's consumed count equal to its scheduled count.

New refusals:
- a missing expected seam;
- a wrong owner;
- an under-consumed side.

**Origin audit.** In the assembly, every region-local vertex must belong to exactly one global class, and no class may hold the same origin twice.

**Witnesses**, each with its specific reason:
- **Both schedules omitted.** Without the new check, the earlier certificate would already refuse this input, but with `InputMismatch`. So this witness discriminates the reason, not acceptance versus refusal.
- **Wrong owner.**
- **Under-consumed side.**
- **A duplicate origin that cancels an omission.**
- **Reversed orientation.** `InconsistentOrientation` is reached honestly by reversing every quad of one region.

**Accepted deviations:**
- The expected inventory covers every arc used twice, not only `Trace` arcs. This is a superset.
- Which span each arc is bound to is A3 data. It is checked by the baseline validator, not re-derived here.
- **Latent GG3 issue:** a chained span would be refused by the new under-consumption check, because corner-side counts add `spanCount` once per walk side. No chain occurs on the sphere. This is carried to rail/cut corners.

## HR2 — CB-235: source-face row-permutation determinism (item 8, RR1)

This is a tests-only change.
- The test reads the sphere `.obj` and raw field itself (`run_fixture`, tests:55–74).
- It permutes the F rows with a fixed, documented, non-trivial permutation, and remaps every input indexed by face row.
- It re-runs the whole chain: fragments, triangulation, square map, quad support, seams and assembly.
- It requires the assembled complex to be identical up to canonical identity. The exact vertex-point multiset, the quad cycles of exact points, the seam classes and the OO3 census must all match, with no tolerance.
- A failure is a product defect. It is recorded, not adapted to.

## HR3 — CB-236: aggregate resource admission (item 9, HH2)

**Admission.** `QuadAssemblyResourceAdmission` computes, with checked arithmetic, the exact vertex, quad, triangle and exact-number storage counts of every stage. The disc counts come from the construction's own block sizes and rotation order (`FourSidedDiscQuadrangulation.cpp:298–326`, `:341–360`).
- Overflow is refused.
- The counts are compared against documented budgets: 2^24 records and 2^26 exact numbers.
- The admission runs before any allocation, at each stage's entry: quadrangulation, embedding, square map, quad support and assembly.

**API.** Each stage gains a trailing budget parameter with a default. New refusal reasons are appended to each stage.

**Behaviour change.** One linear scan of occurrences in the assembly became a keyed lookup with the same results. The square map's elimination loops are covered by its up-front n² charge.

**Not counted:** integer bookkeeping maps are charged to the work limits instead of the storage budget.

**Witnesses:**
- each disc's admitted demand equals the construction's exact size;
- an overflowing size product is refused before allocation; **TB-REV-203 correction:** the compiled row1080 input proves boundary-addition overflow, not product overflow. This requirement is unchanged; [TB-REV-203](Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md) owns the corrective witness.
- an over-budget aggregate, and an over-budget stage, are refused;
- `WorkLimitExceeded` part-way through the assembly, at a budget computed from the charged steps, while the default limit succeeds.

## HR4 — Frozen successors

The exact identities are in the [exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md).

| CB | Diff | SHA-256 | Size | New gate rows |
|---|---|---|---|---|
| CB-234 | [`…CB234_P13_Exactly_Once_Consumption_Exact.diff`](Architecture_M6_CP3_CB234_P13_Exactly_Once_Consumption_Exact.diff) | `2bba6da2076973053a1704da36a95eadd1d9ea8b81790895f39d2b7bd74d7106` | 23,861 B, +342/−6 | 1073–1077 |
| CB-235 | [`…CB235_P13_Source_Row_Permutation_Determinism_Exact.diff`](Architecture_M6_CP3_CB235_P13_Source_Row_Permutation_Determinism_Exact.diff) | `bd69f70aa8d8548e0105e161b4c4804f23981cf2b2c63ef90bd51d0fef4656c5` | 9,235 B, +173/−0 | 1078 |
| CB-236 | [`…CB236_P13_Aggregate_Resource_Admission_Exact.diff`](Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Exact.diff) | `7aef2a9e945dbf5966f0a1ff1cc8ecb6fbd211b8046c644c054620ed4d753934` | 47,416 B, +652/−24 | 1079–1082 |

**Gate.** The 1082-row TSV has SHA-256 `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`. Its header plus rows 1–1072 equal the corrected TB202R TSV `bf77e4e0…cce7`. Membership is 1163. **RR4 was asserted when the gate was prepared:** all 1082 identities, binary/test pairs and row ids are unique.

**TB-EXEC-203:**
- All 1082 rows must pass.
- Rows 1–1072 must be N1–N3-equal to TB202R result `15325175434`.
- **Rows 1042–1072 and receipts 1045, 1050, 1056, 1067 and 1072 must be unchanged apart from timing. The hardening must not change valid output.**

**Falsifiers:**

| Failing row | What it falsifies |
|---|---|
| 1078 | Determinism under §2.1 item 8. Record it; do not adapt. |
| Any change in rows 1042–1072 | Valid output changed. STOP. |
| 1073–1077 or 1080–1082 | A witness is vacuous. |

**Authoring and review.** An Opus sub-agent wrote the three diffs against HR1–HR3 with no stop. I reviewed the independence of the expected inventory, the honesty of the witnesses, the latent chained-span conflict, and the admission placement.

**Verification** (independent Haiku pass, syntax only; this is not compile evidence):
- All three diffs apply in order on `91098bf8e` and reverse-apply in order exactly. Their hashes, sizes and line counts match.
- The test-file chain is `4272b292…` → `b3d12116…` → `dfb4a692…` → `0039db92…`.
- The new files hash to `4af76fbd…` (header) and `bbaa8d1a…` (implementation).
- **CB-234's 6 deletions:** one doc-comment line, plus the seam certificate's walk-use count and its counted-side set, which the new owner-keyed walk and schedule inventories replace.
- **CB-236's 24 deletions:** `workLimit` signatures replaced by budget parameters, the quadrangulate and embed bodies, and the assembly's `find_if` occurrence match.
- No test-file line is deleted, and CB-235 only appends.
- `-fsyntax-only` gives 0 errors at every step. The warning lists of existing files are unchanged, and the new `.cpp`'s warnings all come from existing headers.
- There are no plan identifiers, and CMake adds one file.
- `admit_resources` is called only at the four stage entries (`CertifiedQuadComplexAssembly.cpp:151`, `RegionQuadSupport.cpp:114`, `FourSidedDiscQuadrangulation.cpp:351`, `RegionSquareMap.cpp:106`). That is the intended wiring; nothing in the pipeline calls it.
- **The expected inventory is independent:** `walkOwners` comes from the plan's `regions[r].boundary`.
- **The origin audit refuses both kinds of fault:** a duplicate at the mark check, a missing origin at the final scan (`:105–128`). The test asserts `OriginNotExactlyOnce`.
- **CB-235 compares points, not indices:** the vertex-point multisets, the quad point cycles and the seam point runs, after permuting F and the per-face raw data.
- **Admission uses checked add and multiply** (`QuadAssemblyResourceAdmission.cpp:13–20`).
- **Budgets:** 2^24 records and 2^26 rationals. The sphere's sizes are far below these.
- **Note.** The disc admission runs before the rotation dispatch, so a very large input now refuses `ResourceBudgetExceeded` where it used to refuse `OutsideConstructionDomain`. That is outside the tested range. TB-EXEC-203 still requires rows 1016–1019 unchanged; a change there would falsify the CB.

## Turn sequence

1. CB-234 — NEXT. Compile only.
2. CB-235. Compile only.
3. CB-236. Compile only.
4. TB-EXEC-203, then TB-REV-203.
5. Sphere quality census (OO4/RR3): a diagnostic CB, then the owner's Certified-vs-D1 question.
6. 65D per-disc dispatch: an option-off build first, then a separate flip.
7. Four-sided domain completion (O53, HH1).
8. GG3 rail/cut corners, chained seams and the HR1 chained-span conflict → Vase → O50 → O41 and the switch.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | RR1 is frozen in HR2. RR2 and PP1 are frozen in HR1. HH2 is frozen in HR3. The two missing assembly witnesses are now covered. OO4, O53, HH1 and GG3 are carried, along with the new latent chained-span conflict. |
| Owner questions | None in this turn. The Certified-vs-D1 question comes at the census. |
| Boundary | Runtime-free. Definition, frozen diffs and manifest only. |
