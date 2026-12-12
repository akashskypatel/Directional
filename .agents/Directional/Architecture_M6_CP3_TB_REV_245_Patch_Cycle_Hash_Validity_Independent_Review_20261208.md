# TB-REV-245 — Independent patch and stitch cycle-hash validity review (2026-12-08 UTC)

## Situation

**ACCEPTED on the frozen scope only.** 79/79 independently accepted; 79 normalized matches. AS-1a/AU-3 patch/stitch scope accepted under refined AU-3: unset absent identities, hash valid cycles; public stitch refusals pinned, defensive branch static-only. AU-4/65D, AU-5, AX-2, AW-1 and integration open. Membership 1215/API1297 projected unregistered; CP2 491/491; TB220 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; accepted=false; route B open. No full gate, membership registration, selector promotion, insertion or production acceptance.

## Background

- [Execution](Architecture_M6_CP3_TB245_Patch_Cycle_Hash_Validity_Execution_Report_20261208.md), [definition](Architecture_M6_CP3_DEFN_P13_Patch_Cycle_Hash_Validity_20261208.md), [exact manifest](gates/Architecture_M6_CP3_CB286_TB245_Patch_Cycle_Hash_Validity_Exact_Manifest.md), [case manifest](gates/Architecture_M6_CP3_CB286_TB245_Patch_Cycle_Hash_Validity_Slice_Case_Manifest.tsv), [prior review](Architecture_M6_CP3_TB_REV_244_Certified_Lineage_Hash_Gate_Independent_Review_20261208.md).
- Review snapshot/event `2eefefdfa326ee444ce3c6649928947b9902bee7`; run `48108871641`, artifact `16188259141`; ZIP `d1ac54466f0da59c5fc8a069d49ed8d3c5ba27dc6b6ffce4e15dd1038b7daa7f`; archive `6c1fbfedd80016f405ce9fdc1ef01fb47b83850a80d93cb13cd4283abb99f17f`; 6355/6355 checks. Compile source `a0a66117d727f05a53a15907011920804d7e6a19`, run `48090550018`, job `147563066632`, package `16181514462`; ZIP `80f5cfb323aee887ec6595e2778c66f9d417a32904290bda463a1e7f28a38d38`; manifest `9337ad5eae8cc1bd5cdbc566761b3b346efe18097bb59a0a06b3553c39c5aa7c`; source archive `f97c623fb8b14f1b149c04a1578a8c705540dc8093b89132525443031aa1d2a9`. Exact archive source, 25/25 checks, three executable modes, five empty status files, GNU Multiple Precision (GMP) linkage and successful build/preflight verified. Runtime-free compile. All 443 semantic source, test, fixture and build files equal the review snapshot.
- Runtime run `48100707784`, job `147599264722`, event `f8c1d6ef50f88241bd6d00ca992b763cc9c672e6`, executor `3b23a5f9d8881cd042c46a612d3e8adbe8ae4426`; harness SHA `4ad4ce0ea26b7ea1401713fd4416fbb0d76758b4e0b60455c7103b0504a99dcc`, request SHA `0e8fafc5f8b6d9a3a5c75dc4734634d3ef523eee9dbac9b6fe11ed5a013c0155`. Wrapper/harness receipt checks: no injected environment, exact authority, exit zero; wrapper ZIP `5f73353f4dcf9c209e5d6659812d83388d14486ec5ff00371e54d2d7be80648a` (16186637316); harness ZIP `25b0ca51ae85065988dd25b1300c709923fef5624ab3f9f8c60ef5b384eec3ca` (16185468610).
- Result 16187046585 ZIP `a163fd231e83412271c2c0969f786ed6404931d561853ed5ff9272a880b0a6ef`, manifest `f6e0ec9f21aa476e320d5c5803b6dbe789114b478a86f8bd242d7fbd704bd5ab`, 242/242 checks; comparator 16172236637 ZIP `cd52f44fbc40b6809f7500907f57543daa197724157020b4d520c11dd4c73092`, manifest `cb35851e6d40358d896146f1bc3772e769cb7256d1b9c63229f624e77e18d92e`, 221/221 checks. Exact inventories; all five artifact ZIP digests independently match.

## Assessment

### Evidence and boundary

Frozen manifest SHA-256 `474c698534580e2d6ded382813e5f5c47eda259a8ab5b75fbae351affd60e2c4`; 79-row TSV `a2c5268ba47e4291afc3131f45cb45989aeef19174881587efbaeeb9a185d70c`; prior 72-row TSV `0a8fadec4153193a04c357418cccc847e77992598187b931f51db63e6557c56b` exact prefix. Frozen diff `fe8da78f215e3d6f0a50fd462c81c30eccff09a1a3c0533ebe67ca67223d25f9` +297/-6. Reverse and forward apply in scratch confirm all three pre/post blob hashes specified in the definition; no prior test assertion changed. Header clarifies unset; source changes only two writers. Independently parsed each raw test log, checked one expected RUN, OK and PASS, exit, no FAIL/SKIP, raw hash, binary/filter, measured wall and resident memory, normalized bytes against 72 comparator rows and seven reconstructed template predictions; compared ledger, harness and resource entries. 65 compiled API, four producer, ten completion. Pre/postflight PASS; no compile/configure/relink/repair/benchmark. No test execution or build in this review.

Total 792.64 s; prior 795.20 s (-0.32%); seven additional cases each show 0.00 s at timer resolution, not zero work. Max 53.81 s; peak 106156 KiB (row 5); prior peak 106984 KiB. No 600 s STOP; uncontrolled runner variation prevents causal speed claim. No observed accepted-green loss or new stable event.

### Source and non-vacuity

- `PureQuadCompletion.cpp:1520–1521,1731,1741` clears per-patch authoritative identity on every successful ownership path; topology-only branch clears stitch identity. At :1786–1795 the writer checks all four `valid()` values before calling the unchanged cycle encoding, otherwise stores 0. This meets refined AU-3, not the withdrawn universal refusal requirement. Rejecting every patch would break the documented producer contract. Source-aware patches retain their valid stitch folds. Reader census: digest `RemeshPipeline.cpp:2848–2849` has no product caller; benchmark reads published output, not original patches; certified gate reads only certified region assembly; aggregate and stitch rewrite the fields. Single-component completed-patch snapshots expose the intended changed stored values but current source has no pre-aggregate product consumer of them. Chain writer, aggregate rewrite, phase-front and source-grid paths unchanged. No blanket all-backend claim.
- `stitch_pure_quad_patches` admits valid stitch keys and validates typed authority before output; authoritative key checked before pending output and again at output vertex emission. Corners index checked emitted rows. :3809–3816 refuses invalid identity before either hash. Static reachability proof: public input cannot reach this defensive failure; rows 77–79 verify exact earlier `MissingTypedStitchIdentity`, `InvalidTypedStitchAuthority`, `InvalidAuthoritativeStitchIdentity` refusals. They do not kill deletion of the final defensive branch. No fabricated direct failure witness or synthetic product path.
- Row 73 directly invokes the ownership writer after replacing stored hashes with nonzero sentinels, on a produced nonempty plane patch. It checks four valid stitch and zero valid authoritative identities, independent nonzero forward fold, authoritative hash zero, and wrong-value detection. Row 74 checks eight nonempty completed cylinder patches; row 75 checks nonempty topology-only output, zero valid identities and zero hashes, and detects the old invalid-identity fold. Row 76 checks eight stitched quads, both cycles valid and both stored values equal the independent forward fold; perturbing either hash reduces the exact match count. The old writer would violate rows 73–75. Row 76 is a positive encoding/unchanged-stitch control, not a direct defensive-branch mutant witness. The test reference expands identity hashing and finds the least forward rotation independently; it shares identity ordering and validity predicates, not the product fold. Hash equality is not exact typed authority or orientation proof. No mutant execution claimed.
- **AY-1:** AS-1a pre-aggregate observation and refined AU-3 default per-patch/stitch scope discharged. Final defensive branch static-only. Mixed valid/invalid cycles are not independently produced on these public paths; exact typed authority (AU-4) and cross-producer orientation (AU-5) still open. Falsifier for 65D/integration: wrong complete typed identity or cyclic orientation must be rejected by independent authority even when a stored hash matches. No gate relaxation or cross-backend inference.
- **AY-2:** AX-2 phase-front/source-grid identities and hashes remain a distinct degraded-producer step; do not fabricate identity solely to fill a hash. AW-1 cross-old competing fault precedence remains open for the next authorized gate-test change. No new observed regression candidate.

### Carried obligations and accounting

CP2 header + 491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; prospective TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. TB220 is exact prefix of TB221; CP2 prefix exact. No membership or stable/debt change. AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry except scoped discharges. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad pinned, integration open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and PatchDescriptor.cpp:2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants; P1 partial discharge per AW-1, cross-old case open. AP-2 valid=true is not completeness; AT-4 certified stored consistency accepted; AP-3 direct writer witnesses scoped; AO-3 shared predicate limitation; AO-4/AP-4 sequence. Exact S1 tag/framing oracle remains required before promotion or encoding change. AS-1a/AU-3 discharged as AY-1; AS-2 and AT-2/3 pinned only; AS-3/4, AQ-3, AR-2/3 and row permutation/isolation-seam coverage open; AV-1/2/4/5 scoped discharge; AV-3/6 retained. AU-4 at 65D, AU-5 orientation. AW-2 certified scope only; AX-2 degraded producers open. All standing prior obligations remain as recorded in TB-REV-244. No full gate, registration or acceptance of integrated output.

## Recommendation

Follow the existing CA-6b sequence. The standing owner delegation permits selecting the design-conforming order, not changing the product tier. Choose hard-feature scope before isolation-seam, rather than extending hash guards into degraded producers now or activating the certified caller without typed authority. The next definition must resolve actual rail authority or explicitly decline unsupported inputs; retain wrong-address and two-owner controls. B8/B9/B10 remain prerequisites to 65D, not to this definition. No successor work in this turn.

Historical successor (superseded by AZ-4):

    ```text
    NEXT_TURN: M6-CP3-DEFN-P13-HARD-FEATURE-SCOPE
    Owner: runtime-free DEFN; freeze exact bounded diff/manifest/TSV, not implementation.
    Authority: Architecture_M6_CP3_TB_REV_245_Patch_Cycle_Hash_Validity_Independent_Review_20261208.md; CA-6b, TB-REV-212 and TB-REV-233; dispatch S2 definition.
    Do: define hard-feature rail-identity authority for the chain or an explicit NotApplicable decline. Freeze wrong-address binding refusal and valid two-owner control; compare full identities and refusals with per-call authority.
    STOP: invalid/wrong-owner graph accepted or reused; erased hard-rail identity, blanket empty-feature assumption, weakened owner checks, invented tier/production acceptance; unresolved authority must fail closed.
    Then (each step CB/TB/REV): isolation-seam -> degraded producers (AX-2) -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
    ```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | CP2/TB220/TB221 hashes above; 72-row slice prefix exact. |
| Decisive claims independently re-derived | Exact artifact inventories, raw and normalized logs, predictions, source bytes, diff pre/post blobs, resource and boundary receipts. |
| Non-vacuity checked | Direct producer and tamper cases; stitch refusal static-only as specified; no mutant execution. |
| Prior obligations discharged/carried | IDs and dispositions above. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; TB220 1127/1127; TB221 prospective; membership1215. |
| New candidates/obligations recorded | AY-1/2 in tracker; no new stable event. |
| ORIENTATION currency line | TB-REV-245, 2026-12-08. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 superseded state replaced; §4 reference updated; §8 no new pattern. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current scoped acceptance updated; no checkpoint movement. |
| Selector manifest | n/a: no selector added or accepted. |
| LESSONS | Existing 160, 170, 171; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | TB244/TB245 superseded execution continuations folded verbatim into D3, indexed and live links repaired; current authorities retained. |
| Successor frozen | M6-CP3-DEFN-P13-HARD-FEATURE-SCOPE; falsifiers in Recommendation. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/build/benchmark mutation. |
| review_check.py boundary | Local snapshot: product and selector checks pass; historical rewrite ancestor and three durable blobs unavailable from the snapshot Git history. Snapshot preimage durable headings preserved. Historical ancestry/ledger scan not attested (both tools exit 1 for unavailable rewrite baseline). Handoff 17162 B exceeds 16000 B budget; retain live CLP references rather than silently drop authority. |
| STATUS lifecycle maintained | Entry beacon 2026-12-08T16:39:41Z before snapshot; predecessor complete, initial review entry, no resume timestamp. Final beacon follows verified publication and cleanup. |
| Pushed to origin, branch in sync | Connector-mode publication; exact apply receipt and final branch head must be verified before COMPLETE. No local clone or fabricated git status. |

## Adversarial review (AZ)

- AZ-0: TB-REV-245 is accepted on its frozen scope (79/79). AY-1 and AY-2 stand: the defensive stitch branch is static-only; AU-4, AU-5, AX-2 and AW-1 stay open.
- AZ-1: Correctness risk (census at a64ce0aeb; coordinator-supplied, not re-verified in this closeout). Mandatory edges are the input's hard-feature rails: FieldAlignedMandatoryEdge carries a HardRailId (SurfaceCellTracing.h:550), built at SurfaceCellTracing.cpp:5704-5750, and GlobalTopologyPlan.cpp:991-1018 makes them region boundaries. The chain nevertheless drops rail authority: closure nullptr (AssembledQuadMeshGeometry.cpp:583-584), chart graph empty_hard_feature_edges() (:586-587), canonical_authoritative_identity nullptr (:589-590). build_region_quad_mesh takes no hard-feature argument (RegionQuadMeshChain.cpp:102-106). No chain writer sets the hardRails typed field (SurfaceCellOwnership.h:45). The default path passes the real set (RemeshPipeline.cpp:12626-12628, then :13358). No guard on the chain path refuses hard-feature input, so the TB-REV-237 premise ("passing no hard-feature edges is valid only while the chain refuses non-Trace arcs") is unverified in code. A hard-feature input could reach the chain and get identities and charts that silently omit its rails: fail-open. No chain fixture has hard features; the sphere has none (TB-REV-231), so there is no observed regression.
- AZ-2: The TB-REV-245 successor was monolithic. Split: HF-1 (next, fail closed): verify the TB-REV-237 premise, then add an early typed chain refusal for any input with mandatory/rail edges, before mesh publication; the DEFN chooses and records the stage (Schedules/CornerSides or a new reason) and the exact predicate (mandatory edge or non-Trace arc). HF-2 (later, chain hard-feature authority): thread the rail set, add hardRails identities, the chart split and a hard-feature fixture the chain accepts. CA-6b two-owner and wrong-address witnesses need an accepted hard-feature chain run, so CA-6b moves to HF-2.
- AZ-3: Sequence: HF-1 → isolation-seam → degraded producers (AX-2) → HF-2 → Certified-vs-D1 → 65D. HF-2 must precede Certified-vs-D1 and 65D, because the chain cannot replace the default path on sharp inputs without rails.
- AZ-4: Decisions under the standing rule: fail-closed decline first. Rejected: implementing full rail authority now (monolithic, no fixture); keeping the empty-set assumption (fail-open; violates the "unresolved authority must fail closed" STOP); the TB-REV-245 combined turn.
- AZ-5: Everything else is carried unchanged.
- AZ-6: The TB-REV-245 closeout grew the handoff to 17,162 B, above the 16,000 B budget. Condensed non-lossily in this closeout: the Turn Sequence paragraph, the Currency row (AS-1a/AU-3 wording) and the First unresolved row; handoff 17162 B → 16958 B. CLP and DURABLE text are untouched. The budget and CLP retention still need a user decision.

Live block (also in the handoff Mandatory next turn and the TODO NEXT fence):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-HARD-FEATURE-DECLINE
Owner: runtime-free DEFN; freeze diff/manifest/TSV.
Authority: TB-REV-245 record, Adversarial review (AZ-1..AZ-4).
Do: chain fails closed on hard-feature input: verify the TB-REV-237 non-Trace-arc premise; add an early typed build_region_quad_mesh refusal for any mandatory/rail edge, before mesh publication. Witnesses: real hard-feature fixture refused with exact reason; sphere chain unchanged.
STOP: silent acceptance of rails, empty-set identity on rail input, weakened checks, rail authority work (HF-2).
Then (each step CB/TB/REV): CB-287/TB-246 -> isolation-seam -> degraded producers (AX-2) -> chain hard-feature authority (HF-2, CA-6b) -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

- AZ-1 correction (Review agent error; DEFN-P13-CHAIN-HARD-FEATURE-DECLINE verification): a complete fail-closed guard already exists — every mandatory edge becomes a Mandatory region-boundary arc or the plan is refused, and CornerSides refuses any non-Trace arc before admission (RegionCornerSides.cpp:111-115). The TB-REV-237 premise holds; the chain was not fail-open. HF-1 reduces to witnesses; HF-2 unchanged.
