# M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER — blocker resolution (2026-12-01 UTC)

Resolves the [design stop](Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_Stop_20261201.md). Review decision; the owner may override. Runtime-free.

## Verified
- None of `DispositionTier`, `DegradationCertificate` or `OutputDisposition` exists in `src/` or `include/`.
- The DESIGN §5.3 degraded producer (`DESIGN.md:259–267`) is not implemented.
- Seams refuse a missing reciprocal occurrence (`SeamReciprocityCertificate.cpp:201`), and assembly refuses an open edge (`CertifiedQuadComplexAssembly.cpp:315`).
- The stop is valid.

## Decision: option (a), component-level dispatch, staged, with the §5.2 gap carried to a hard pre-flip gate
- **DR1. Option (a) is consistent with DESIGN §6.5 (`:364–370`).**
  - The chain is one declared producer for a component.
  - `NotApplicable` lets the dispatcher try the next declared producer, which is the existing route (uniform → annulus → bounded-disk).
  - `Rejected` is terminal: the component fails with a typed failure, and nothing is substituted.
  - None of this is degradation, so §5.2 is not exercised.
  - It is option-gated and default-off. Default output is unchanged.
- **DR2. Option (b) is not chosen first.**
  - It adds a new producer, a certificate, tiers and boundary-loop seam/assembly authority all at once. That is the largest and least-tested step, and it has no consumer until a caller exists.
  - Staging (a) first gives the degraded producer a real dispatcher to plug into.
- **DR3. The §5.2 gap is a hard gate before the flip, not an optional carry.**
  - Per-disc dispatch (TODO `:625`) means choosing a producer per region. Mixing producers inside one component requires a second producer whose cells conform exactly to the A3 breakpoints and hand seams a compatible support. That is the §5.3 degraded-producer contract.
  - So 65D's per-disc requirement and §5.2 D2/D3 share one prerequisite: `DEFN-P13-DEGRADED-REGION-PRODUCER`. It covers the §5.3 producer, `DegradationCertificate`, D1/D2/D3 tier recording and boundary-loop seam/assembly authority for D3.
  - That DEFN must complete before the 65D flip DEFN. The flip may not ship component-level-only dispatch.
- **DR4. Outcome classification follows the stop record's outcome table.**
  - Domain declines (CornerSides `unsupported-arc-kind`, `unsupported-contact-node`, `turning-not-four-quarter-turns`; Triangulation `no-corner-sides`; Discs `outside-construction-domain`, `odd-boundary`, `non-positive-side`, `side-beyond-size-bound`) are `NotApplicable`.
  - Everything else is `Rejected`. Admission `BudgetExceeded` stays a typed `Rejected` carrying its stage, and is recorded as a disposition input for the later disposition stage (DESIGN `:847`).
  - Any reason the table does not list is a STOP. It is never defaulted.
- **DR5. No dead code.** The `SurfaceCellOptions` field is added in the caller CB, together with its only reader. CB-252 adds just the pure classifier, which its tests exercise exhaustively. The provenance mapping is its own slice.
- **DR6. Provenance and lineage.** Before any option-on caller, a separate DEFN defines how the chain mesh's vertex origins (from the assembled complex) map to `outputVertexProvenance` and lineage, read at `RemeshPipeline.cpp:19274` and `:17595`. If no exact mapping exists, that DEFN STOPs.

## Re-scoped resumed DEFN
`M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER` resumes. It freezes **only CB-252**:
- a pure typed classifier from `RegionQuadChainFailure` (stage, reason, admission refusal) to the §6.5 outcome per DR4, with the reason, stage and region kept;
- the TB-REV-210 AC2 comment-only hunk in `seam_mesh_resources`;
- exhaustive tests over every reason name each stage emits, plus admission refusals, so that a misclassified or unlisted reason fails;
- the TB-EXEC-211 manifest: new rows appended, RR4 uniqueness, rows 1–1102 raw-equal to TB210 `15541791880` under N1/N2 only, and the new rows' exact output derived.

No caller, no option field, no product behaviour change.

## Turn sequence
1. Resume `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER`, re-scoped to CB-252. **NEXT.**
2. `M6-CP3-CB-252-P13-DISPATCH-OPTION-OUTCOME-TYPE` (compile-only), then `M6-CP3-TB-EXEC-211`, then `M6-CP3-TB-REV-211`.
3. `M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE`: the mapping, plus a no-caller CB, TB and REV.
4. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER`: the default-off option and the component-path caller between `RemeshPipeline.cpp:13089` and `:13114`. Produced replaces the output, NotApplicable falls through to the existing route, and Rejected is a typed component failure. Witnesses: option-off equality on every row, a sphere option-on product witness, and a typed-decline fixture. Then CB, TB and REV.
5. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` (DR3): split into slices for the producer, the certificate and tiers, and D3 boundary-loop seam/assembly. Each slice gets its own CB, TB and REV.
6. The owner's Certified-vs-D1 decision, then the 65D flip DEFN (per-disc dispatch, 27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance).
7. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
