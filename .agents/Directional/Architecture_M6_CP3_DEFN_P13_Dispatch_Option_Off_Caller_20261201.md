# M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER (re-scoped) — definition (DRAFT, 2026-12-01 UTC)

## Authority

- Blocker resolution DR1–DR6.
- The stop record's outcome table.
- TB-REV-210 AC2.
- DESIGN §6.5 (`:364–370`) and `:847`.

Base `8ee0d7797`. Runtime-free. This definition freezes **only CB-252**.

## Design

- **Location: `RegionQuadMeshChain.{h,cpp}`.** The classifier belongs next to the failure type it reads, with no pipeline or `SurfaceCellOptions` dependency (DR5: no option field without its reader).
- **Type: a narrow local `RegionQuadChainOutcome{kind, stage, reason, region, admission}`** with `kind ∈ {NotApplicable, Rejected}`.
  - The §6.5 types (`SurfaceCellTracing.h:2457–2468`) do not fit. Their `NotApplicable` is empty, so it would drop the stage, reason and region that DR4 requires to be kept.
  - Using them would also pull the whole tracing header into the chain.
  - The kind's two values correspond one-to-one with §6.5 `NotApplicable` and `Rejected`. `Produced` is the chain's success value, unchanged.
- **Matching.**
  - `RegionQuadChainFailure` carries only the stage's failure-reason name (`const char *reason`) plus a typed `admission`. Stage failure enums are not retained, so matching is on that name, per stage.
  - A typed admission refusal always takes precedence and is Rejected.
  - Any name not listed, a decline name at another stage, and a null reason are all Rejected. Nothing unlisted can become NotApplicable.
- **DR4 NotApplicable set:**
  - CornerSides: `unsupported-arc-kind`, `unsupported-contact-node`, `turning-not-four-quarter-turns`;
  - Triangulation: `no-corner-sides`;
  - Discs: `outside-construction-domain`, `odd-boundary`, `non-positive-side`, `side-beyond-size-bound`.
- **Check that every emitted reason is in DR4.** I enumerated each stage's name function. Every emitted name is either in the NotApplicable set or Rejected under "everything else", including the chain's own Discs names (`input-mismatch`, `count-overflow`), Mesh's `mesh-unavailable`, and the admission refusals. No STOP.
- **AC2 comment.** In `seam_mesh_resources`, "5 rationals" is replaced by the lifetime argument:
  - up to 16 live values in one evaluation;
  - the seam scratch is destroyed before the mesh is evaluated;
  - C ≥ 4 and O ≥ 4;
  - so at least 33 spare slots remain.
  - It cites the seam and mesh demand review's derivation. No arithmetic change.

## Witnesses and falsifiers

All in `directional_compiled_api_tests`.
- **1103 `ClassifiesEveryStageReasonAsTheDeclaredOutcome`.**
  - It enumerates each stage enum's names over its full 0–255 range and compares them with a frozen list, so a new enum value fails. It adds the chain-local disc and mesh names.
  - For each name it asserts the outcome, and that the stage, reason and region are kept.
  - It also asserts that exactly 8 declines are emitted.
  - It includes wrong-stage, unlisted and null reasons.
  - **Mutations caught:** a decline dropped or added; an unknown reason defaulting to NotApplicable; a field lost; an unclassified new enum value.
- **1104 `ClassifiesEveryAdmissionRefusalAsRejectedWithItsStage`.**
  - Every admission stage × failure, at the chain stage that reports it, is Rejected with its typed refusal.
  - Decline text paired with an admission refusal is still Rejected.
  - The admission enum name sets are frozen.
  - **Mutations caught:** classifying an admission refusal by its text; losing the admission.
- **1105 `ClassifiesTheSphereSeamsAndMeshRefusalAsRejected`.**
  - The real chain refusal at the three-stage budget (the row-1101 budget) is Rejected, at the Seams stage, with admission `SeamsAndMesh` / `BudgetExceeded`.
  - **Mutation caught:** the real refusal not carried into the outcome.
- **Output:** rows 1103 and 1104 never touch the sphere and print no fixture block. Row 1105 prints the shared 334-line block once. See the manifest.

## Frozen identities

- **CB-252** diff `3a82dedd…5c0a`: 17,971 B, +308/−2.
- **TSV** `3a823d6e…0344`: 1105 rows, membership 1186.
- The blobs are in the exact manifest.

## Turn sequence

1. CB-252 (compile-only), then TB-EXEC-211, then TB-REV-211.
2. DEFN-P13-CHAIN-MESH-PROVENANCE (DR6).
3. DEFN-P13-DISPATCH-COMPONENT-CALLER: the default-off option and the caller between `RemeshPipeline.cpp:13089` and `:13114`. Produced replaces the output, NotApplicable falls through to the existing route, and Rejected is a typed component failure.
4. DEFN-P13-DEGRADED-REGION-PRODUCER (DR3; before the flip).
5. The owner's Certified-vs-D1 decision, then the 65D flip DEFN.
6. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

## Carried

- **The §5.2 region-level D2/D3 gap** is a hard gate before the flip (DR3).
- **Provenance and lineage mapping** (DR6).
- **Matching by name.** It depends on the stages' reason names. A renamed reason fails row 1103 rather than silently reclassifying.
- **Ordering** is established by static review.
- **Sphere only.**
- **YY4/YY5.**
- **Owner:** Certified-vs-D1.

## Review verification
- Review accepted the design: a narrow local outcome type, because the §6.5 `NotApplicable` is empty and would drop stage/reason/region; matching by reason name, with typed admission refusals always Rejected; an unknown or null reason is Rejected and fails row 1103.
- Independent Haiku check: all 9 items PASS. The diff applies and reverse-applies on `f89d7e70b`. Post blobs: RegionQuadMeshChain.h `cc528e00` → `ffb43a65`, RegionQuadMeshChain.cpp `c5247958` → `d88fd151`, QuadAssemblyResourceAdmission.cpp `edd5f5d0` → `37fd2d12` (comment-only), tests `9eaeed46` → `77b34fe5` (sha256 `54016b142574bba4dcaffc7a26fb537ea6f3b0c2f7200a8fb956bdbea188959b`).
- All nine reason enums are `enum class : std::uint8_t`, and each name function falls back to the non-null "unknown", so walking 0–255 is well defined.
- Row 1103's table equals every stage's emitted name set, including the chain-local input-mismatch, count-overflow and mesh-unavailable. The NotApplicable sets are exactly the DR4 declines.
- TSV prefix identical, RR4 unique, nothing deferred, membership 1186. Rows 1103–1104 touch no fixture; row 1105 builds the sphere.
- -fsyntax-only: 0 errors, warnings unchanged. This is not compile evidence.
- Carried: matching depends on the stages' reason-name strings (a rename fails row 1103 rather than reclassifying). Option-off behaviour is unchanged because there is no caller. Provenance (DR6) and the §5.2 degraded producer (DR3) remain ahead.
