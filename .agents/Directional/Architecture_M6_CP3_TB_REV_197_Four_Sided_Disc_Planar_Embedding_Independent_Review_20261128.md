# M6-CP3-TB-REV-197 — independent four-sided disc planar embedding review (2026-11-28 UTC)

## Situation

Accept the 1023-row test gate and the isolated exact unit-square embedding within the accepted UC4 combinatorial domain. Do not accept arbitrary input topology, the complete four-sided domain, source-region composition or production construction. DD5 remains open for the latter work. The next turn is `M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN`. This review does not execute that definition.

## Background — immutable authority

| Evidence | Verified identity |
|---|---|
| CB-222 candidate | `15271934635`, compile run `46167842465`, source `44b6367b1a293ae367e5369798dcb002a184dda2`, ZIP `244683d7e161bf83275dc5d26be37c85ae14b953725a8c743e11d3c19e0cfd07`, 28/28 checks; source archive `7f52c16d5f4f47698d70ccf4fd64cd71440172b9b273823c69e23c68c74d002d`. |
| TB197 result | `15273792349`, run `46169698911`, ZIP `ec69e6fc861137ddaa460a1e394bcb270587107bc01fb1caa4019fde41f38ee0`, 2054/2054 checks. [Execution report](Architecture_M6_CP3_TB197_Four_Sided_Disc_Planar_Embedding_Execution_Report_20261128.md). |
| TB196 comparator | `15265246492`, run `46148326661`, ZIP `ed16ec508923a3edd8448a040cc2b48cd5e5eaf7f8fd43ace40c775f23749a14`, 2046/2046 checks, source `eb55a07a728037b3942dbe20871c37233e0364d2`. |
| Review source snapshot | Run `46173596910`, job `141067332991`, artifact `15274663326`, source `ae18cf047900d6fa0866a6e133a8afe8266e729c`, ZIP `a0bc21d47ff3cd7e5a456103e542fe06fef7b4c5b04b532d3e1ffc49149332b4`, archive `670523f5b7dcc136fc37eeb346a5026abc5d69a49caf0c32decfeff62b964dae`, 5930/5930 checks. Resume head `8aeb6b216d6adce3b204a65fa0cb842bc2d1a9f8` differs only in STATUS. |

PR #8 remains draft/open/unmerged. Independently checked all three outer digests, all 4128 internal checksums and exact manifest coverage. Candidate source archive matches the recorded source. Compile and preflight exit 0, eight targets, five empty source-status records, GNU Multiple Precision (GMP and GMPXX) links, `exactArithmeticBackend=GMP`, `runtimeExecution=false`. The TB result records zero exit, postflight true, and no configure, compile, relink or benchmark. No review-time Directional execution.

Source identity: connector comparison proves the candidate source is an ancestor of the snapshot with no product/test/fixture/build change. The local SHA-256 census independently matches all 424 files under src, include, tests, benchmarks, cmake and CMakeLists.txt. The frozen diff is 27130 bytes, SHA-256 `3752b0b92ac33e56a64e00531a0a84ff1d49b0d94aebad7794df92fb4d73100d`. Reverse application reproduces all three preimages. Reapplication reproduces all three packaged postimages byte for byte. The harness `m6_cp3_targeted_artifact_harness.sh` hashes to `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`.

## Assessment — independent gate and geometry

### Exact test evidence

Header plus rows 1–1019 equal the TB196 manifest byte for byte. Manifest hashes independently computed:

| Rows | SHA-256 |
|---:|---|
| 491 | `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038` |
| 1008 | `ca16b66da3cb52e77a3540c79f9357e3e9e59b211bae872f87d58f60c4434081` |
| 1010 | `c9f6325eee41ebead3d516d3bfcbef3141c9dee8c7051cef1e08ad146f60e9f5` |
| 1013 | `b910f2a96626660f46042c34360a8062c7546f35fb1980432d038ba8f41d2fc2` |
| 1015 | `34a4e86406f043739c56eec6bc104615bee05fc08960be2dc6ae4a303b43b821` |
| 1019 | `6c8be9c29548a346d97bcd2fb82f1b30cdc6c72f18e4da1806c02865cb29833b` |
| 1023 | `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433` |

Deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`, 81 identities. Join each selector row to the exact binary/test pair, ledger result, raw log SHA-256, one RUN/OK/PASSED marker and resource exit status. The new gate has 1013 GUARD and 10 POSITIVE rows. All 1023 PASS. Membership is 1104 unique binary/test pairs, 1023 gated and 81 deferred. Zero missing, skipped, duplicate, abnormal or failed rows. All inherited non-log-hash ledger fields match. Of 1019 inherited logs, 762 are exact and 257 differ only in GoogleTest elapsed time (N1). No N2/N3 or material mismatch. Row858 is N1 only (`e3d26a46a095a64f34b93f1d7129d61e0b61c8c4df434b6c10a08b4df082d7bf` to `24a5b99d2b72a66e09ec4baac3a766ce773211dcf25fd7543f3d16437ae4d01e`). Four new guard logs have the exact frozen names and each passed.

### ED1–ED5 proof and implementation review

ED1: DESIGN §3 assigns A4 the `RegionCellComplex`, consuming A0–A3, and A7 the evaluation of geometry from A0 and A6. A7 cannot choose region-local placement without a second writer or a changed stage input. ED1 therefore holds: A4 owns exact interior support. The current positions are a pure intermediate, not a production product. Search of include/src/tests finds only the two definitions, declarations and tests; no production caller.

ED2: the implementation uses exact rationals and no linear solve. The four outer sides have positions j/n_k in their oriented square intervals. Nonuniform A3 breakpoint locations must map to these uniform parameters through a later source-region map. No A3 position changes are authorized. The composition problem and the local-solve decision remain separate. DESIGN §5.1 forbids a default global linear system or numeric factorization.

ED3: for UC4's positive integer spoke lengths g1..g5, hg, hu, hv, the side equations give A=g1+g3, B=g2+g4, C=g3+g5+hg+hv, D=hu+hg+g5+g2 and g1+g4=hu+hv. Hence X1 and X5 are strictly interior to two adjacent square sides. Their chord partitions the square into a strictly convex pentagon and a triangle. Each positive spoke end is strictly inside one polygon side. Consecutive spoke ends and the intervening polygon corner form a triangle on the outer side of the segment joining the ends. The centroid of all spoke ends lies strictly on its inner side. Thus each four-corner block (hub, spoke end, polygon corner, next spoke end) is strictly convex and counter-clockwise. The blocks partition each fan polygon. Their side samples agree because the shared chord has the same integer subdivision count and opposite orientation. The two fans may select different spoke endpoints on the chord, but each is one node of that common chain.

For a bilinear map Q(u,v)=p+bu+cv+duv, det(∂Q/∂u,∂Q/∂v)=det(b,c)+u det(b,d)+v det(d,c). This is affine and positive at all four corners of a strictly convex counter-clockwise block. It is positive throughout the square. The straight segment boundary and the positive determinant give an injective map onto the block. Each subrectangle has four strictly positive turns because its restriction is bilinear. The grid case is the rectangular special case. The source builder shares chain IDs and computes the same evenly divided side points on all incident blocks. Reverse/apply evidence and row1020 confirm that the combinatorial IDs and cells do not change.

Independent static arithmetic: a separate Python Fraction derivation reconstructed macro-polygon blocks from the side equations, sampled all bilinear subcells, and compared exact geometric directed edges, prescribed boundary segments, strict corner turns and total area. Results: 5000 odd refusals, 2700 outside-family refusals, 100 grids and 2200 unequal fills in [1,10]^4. Add 24 sphere symmetry runs (8 grid, 16 fan): 2324 supported runs, 119753 quads, no failed check. Minimum positive corner turn 1/36750 at (30,35,35,32); maximum denominator 20 bits. This is independent arithmetic, not a rerun of C++ or an unrestricted domain proof.

ED4: the verifier checks index bounds, ordered positive side lengths, exact boundary coordinates, four strict corner orientations and signed area 1. It never calls the placement function. The oriented-disc premise is explicit in the API documentation and is essential. Interior directed edges cancel in the chain boundary, leaving the square winding number (one inside, zero outside). A positive convex cell contributes +1 to every interior point. This proves single coverage away from edges. At an interior edge the opposite orientations give local coverage on both sides; around an interior vertex the positive oriented fan has positive integer local degree. Single coverage forces that degree to be one. The square boundary is simple, so no distinct boundary points coincide and no interior fan can reach outside it. Together these facts prove injectivity of the certified disc, including its edges and vertices. The area check is redundant for a certified oriented disc with exact square boundary but is useful against a missing face.

The verifier is not a stand-alone topology certificate. For example, a square boundary at vertices 0–3 and an unrelated positive unit-area quad at vertices 4–7 would satisfy its geometric checks. The stated contract excludes that input. A later caller must preserve the independently certified oriented disc and exactly one position per vertex. Do not credit the present verifier with arbitrary-complex validity. No new stable event. Carry this ED4 premise to region composition and production acceptance.

ED5: shared `build_four_sided_disc` validates each count, then parity, then selects grid or the first feasible rotation. Both entry points use this function; the same typed semantic refusal follows from the shared control flow. The embedded builder alone stores positions. The ordinary grid path may form temporary corner values but stores no positions. The per-side cap is not a safe total allocation bound (HH2); the heavier exact embedding adds memory. No allocation-exception equivalence, platform-wide bound or performance claim is inferred.

### Guard non-vacuity and outstanding obligations

| Row | Independent source inspection |
|---|---|
| 1020 | For every small tuple, requires the same typed refusal or a produced disc equal to the combinatorial result, exactly vertexCount positions, verifier acceptance, and 2300 produced inputs. Reject-all or malformed positions fails. It compares membership against the same producer, so HH1 is NOT discharged. |
| 1021 | Requires valid embedding and equal topology in the three actual sphere count schedules in all eight rotations/reflections. A lost grid case, wrong boundary or inverted cell fails. It does not require the same interior connectivity in each symmetry. |
| 1022 | Requires baseline acceptance and five distinct typed failures: reflected interior vertex (nonpositive corner turn), boundary[1] shift (exact boundary mismatch), reversed quad 0 (negative turn), out-of-range quad vertex (malformed), dropped quad (area mismatch). Each assertion requires a failure; the first three check the relevant locus where specified. The removed quad keeps all remaining turns positive. It would pass without the area test, so the area guard is non-vacuous. |
| 1023 | Requires a produced embedding on four inputs and equality of every disc and exact position across repeats. No production or cross-process performance claim. |

HH1: Row1020 improves embedding evidence per input but uses `quadrangulate_four_sided_disc` as its domain/refusal reference. Balanced producer membership swaps can still evade the aggregate count. Preserve the independent runtime per-tuple oracle obligation at domain completion. O53/II1 remains: 256 fillable outside UC4, 244 impossible, 2200 undecided; do not change A3 counts to fit UC4. HH2 remains: at 2^16 equal sides, (65537)^2 vertices and 2^32 quads; checked aggregate size and memory budget with typed refusal required before any unbounded caller. ED1/II3 is decided; ED2/II4 isolated closed-form proof is discharged within UC4, not source-region composition. II2 fill-domain and composition steps remain. II5 reciprocal trace intervals (65B) precede acceptance of any produced disc. GG1–GG4 and CR1–CR4 retain pinned corner and construction witness acceptance. GG3 rail/cut corner extension remains before Vase. UC2 remains subject to owner override. FF1–FF4 dispositions unchanged; D7 exact count oracle carried, not a precondition; DD5 source-bound fill, composition and sphere integration remain open. O51 pinned, row971 measured contract discharged; O52 sliver quality (M7/O23), O50 open, B1 held, B2/V5 unmeasured. J6 not exercised; O42/O43, S4/S6/S7/W6, chain switch, parameter deletion → V3b → R1 → O48 and CB-207D remain held.

Stable accounting remains 67 events / 17 categories / 50 recurrences, debt1/deferred81 and CP2 491/491. No accepted-green loss, new stable regression or CP3/497/D0/H4/V5/production promotion. No new generic lesson. Existing **Gate membership is the proof boundary**, **Partition and relation assertions must check structure**, and **Compile, runtime, and acceptance are independent evidence** apply.

## Recommendation — one bounded successor, not started

```text
NEXT_TURN: M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN
Owner: Definition only, runtime-free. A4D2 part 3 (fill domain), not region-to-square composition or production wiring.
Authority: Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md; Architecture_M6_CP3_DEFN_P13_A4_Disc_Domain_Construction_20261127.md A4D1–A4D5; Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md ED1–ED4; DESIGN §3, §4.9, §5, §7.4.
Define the region's exact source-attached fragment polygons from the certified A2b disc and A2a′ fragment ownership. Bind every boundary occurrence to the existing A3 breakpoint locations and counts without duplication or recomputation. Define deterministic identity, orientation, complete reciprocal incidence, source component/sheet, exact polygon coverage, disk certificate and typed refusal. Check existing producer and consumer coverage first. Freeze one bounded Code + Build successor and its per-input independent falsifiers, only after the premises and owner are established.
Falsifiers: a missing/duplicate fragment or boundary occurrence, wrong source chart or sheet, changed A3 count/breakpoint, lost hard boundary, incompatible reciprocal incidence, disconnected/non-disk domain, unproved orientation/coverage or unsupported arithmetic. STOP on any missing authority or unresolved normative/owner decision. No local solve or composition decision in this slice; ED4 topology premise, O53/HH1/HH2, ED2 composition and 65B obligations remain carried.
Then only after separate CB/TB/REV: DEFN region composition -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Seven exact hashes above; 1019 inherited rows byte-identical in selector; all results N1 or exact. |
| Decisive claims independently re-derived | Artifact integrity, source comparison, reverse/reapply, exact ledger/membership joins and log normalization, ED1–ED5, separate 2324-run rational geometry calculation. |
| Non-vacuity checked | Rows1020–1023 inspected above; HH1 and ED4 limits carried. |
| Prior obligations discharged/carried | ED1–ED5 isolated scope, II1–II5, HH1/HH2, GG/CR/FF/DD, O51/O52/O50/O53, D7, B1/B2, J6 and held items above. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491; 1023 gate on candidate 15271934635 and result 15273792349. |
| New candidates/obligations recorded | None stable; HH1/HH2/O53 and explicit ED4 topology premise retained in tracker and successor conditions. |
| ORIENTATION currency line | TB-REV-197, 2026-11-28 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Accepted gate, isolated planar witness and live priority updated; existing premise-test pattern applies, no new generic pattern. |
| CHANGELOG | One review entry. |
| ROADMAP | Current test-gate acceptance and next definition updated; no checkpoint transition. |
| Selector manifest | Additive review acceptance entry; frozen selector/gate bytes unchanged. |
| LESSONS | Existing titles cited above. |
| Consolidation under CLEAN_UP_POLICY | CB221 compile and TB196 execution records folded in full into Vol D3 with original filenames, role, hashes and lines; active links repaired. Current CB222/TB197 evidence and independent comparator authority retained. |
| Successor frozen | `M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN` only. Falsifiers and stop conditions above. |
| Turn boundary held | Runtime-free; no product, test, fixture, selector, harness, benchmark, build or workflow mutation. Scratch arithmetic is not project runtime. |
| review_check.py boundary | Synthetic Git snapshot lacks historical rewrite object; historical checks cannot pass. Actual product/selector byte comparison, staged path inventory, preserved durable headings, apply/whitespace and document audit performed separately. Authority tool cannot resolve the historical commit locally; remote compare and independent 424-file census establish the source relationship. |
| STATUS lifecycle maintained | Entry IN_PROGRESS at 2026-11-28T18:00:34Z, resumed 2026-11-28T18:25:59Z. Final direct write only after verified remote commit and cleanup. Root STATUS governs formal closeout. |
| Pushed to origin, branch in sync | Require the dispatcher applied-commit receipt and remote branch comparison before final STATUS. No local origin-tracking ref exists in this snapshot. |

Procedural limits: the first response used direct handoff/policy reads before the required snapshot; this is a tool-conservation miss. The review uses the verified snapshot after that point. The start checklist was not fully independently attested. Do not infer semantic acceptance from procedure. No source repair or successor work.

Cleanup receipt: run `46176139086`, artifact `15275776957`, SHA-256 `841c687de6f5c5f57287aef7932b0d3734b37cc9b00e64a32d0ed6b04f10888d`, commit `2b258f391be84b1c35a7abf9b4ba67f9c5e45545`; temporary snapshot marker removed; zero PR comments deleted; `runtimeExecution=false`. Documentation audit: 0 errors, 5 warnings (two existing size-budget warnings and three authorized protected navigation changes). Four historical-object checks could not pass in the synthetic snapshot.
