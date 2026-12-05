# M6-CP3-TB-REV-210 — independent review (2026-12-01 UTC)

## Situation

Accept the 1102-row frozen test gate. Accept AB2–AB3 on the existing staged chain logical-record scope, with the corrected derivation below. No production, CP3/497/D0/H4/V5 or tier promotion. No project binary ran in review.

## Background — immutable authority

| Item | Exact identity |
|---|---|
| Candidate | 15537711600; source `2bf74c9139ccca589064e4a23d0cab408d951800`; ZIP `1678d91725263f34499d45fc5765b694df45bfb27c05f512f5fe0297be14f963`; 28/28 checks |
| Candidate source archive | `8acba897d6abbbcbfcf40d994f4a95fca93660f1a3ce7936f21989480fd4e1e5`; five frozen postimages match |
| Reference | 15512851985; ZIP `90249c87bc127ab1f72533928fedbaa6847aba84e6d7e0a8f83038f347d5dcdb`; 2204/2204 checks |
| Result | 15541791880; ZIP `f1f89fff722c86539977fca39250f9d4d825cba27c4fbd2289ace90e88f3146a`; 2212/2212 checks |
| Run | 46742003861; job 142982037762; event `7852fc19866ac015e33f927d380466ae7981f5ca`; immutable executor candidate source |
| Manifest | `534613263cb0d855b3b1951b6850e2114f1321180005480cf5ec5a9bcf7a04e1` |
| TSV / inherited prefix | `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76` / `2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c` |
| Deferred 81 | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| Harness / diff | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` / `de777b846efcc668c401a7a55186bdf722cf1d8c10bbd76d650f38283183b62f` |
| Independent row comparison TSV | `ad4fb47ea5cbd8743a0605d386d569cb3f6329039b08d0c15959cc3ef47e7c01` |
| Review source snapshot | `b5ec42eeec516a2387ec5a5df3a2da52229a0838`; run 46755418712, artifact 15545570273; ZIP `1a9bd439a7f49d2117ff7ebd299319dd721980a63a5f5532154214b85afc4d30`; 6092/6092 checks |

## Assessment — evidence and falsifiers

Independently parsed both packaged manifests, all raw logs and CASE receipts, source postimages, membership and exact frozen inputs. All 1102 tests PASS. All inherited 1098 raw comparisons match (645 exact, 453 N1-only); four added rows match after N1 only, for 457 total. N1 normalizes GoogleTest elapsed times only. N2 is CRLF-to-LF; not needed. No N3, deletion or reordering. Membership 1183 = 1102 gated + 81 deferred; previous 1179 = 1098 + 81. Four new expectations independently derived from the prior 1094 (1099/1100) and 1097 (1101/1102) raw logs by changing the three test-name occurrences only; then N1 comparison. The same 334 existing fixture diagnostic records survive. Row 1097 exact four-term composition is not a geometry oracle.

| Row | Independent scope / falsifier |
|---|---|
| 1099 | Sphere demand exceeds built mesh records, quad and seam counts. Lower-bound witness; a demand below the observed lower bound fails. It does not prove peak storage. |
| 1100 | Independently summed state before and after refusal; an incorrect order, stage, total or stage count fails. |
| 1101 | Exact prior-three-stage budget refuses with fourth typed reason, last completion QuadSupports. Removing admission or changing stage fails; moving allocation earlier can still pass. Static order is required. |
| 1102 | Exact four-stage sum succeeds; missing, extra or larger fourth term fails the equality/success checks. Pinned sphere only. |

AB2: `RegionQuadMeshChain.cpp:84–88,97–101,116–120,162–167` checks each stage before the owning call. `QuadAssemblyResourceAdmission.cpp:428–439` validates order and checked sum before writing total/count. Fourth demand shape reads only existing counts (`:480–515`), then checked arithmetic (`:518–545`). W walk darts, R regions, Z schedule sides, O side runs, C summed side counts, L local vertices, Q quads. Points ≤ C+O including failure prefixes: each new occurrence consumes its count and one endpoint, each run contributes at most one occurrence/arc, total per side cannot exceed side count (`SeamReciprocityCertificate.cpp:145–177`). Walk owner tables/copies ≤4W; region index and supported set ≤2R; scheduled owners, spans and seams ≤4Z; incidence/occurrence/consumed arc tables and owner lists ≤7O; point records ≤C+O. Mesh has ≤2L records and Q quads (`AssembledQuadMeshGeometry.cpp:67–84`). Exact-record demand is `3(C+O)+O+Z+5`, joint seam/mesh lifetime proof below. Aggregate already accounts assembly. No stage allocation after the fourth check and before its seam call. No isolated bound on arbitrary malformed shape arguments is claimed; this is the built chain.

- ~~5 transient rationals per evaluation (`:38–58`).~~ **TB-REV-210 correction:** five is not a standalone peak. The three face weights and the accumulator coexist with the converted weight, coordinate, product and sum result in the full expression (`:38–58`). Rounding also has live error temporaries (`:20–30`); the GMP wrapper creates `mpq_class` conversion temporaries (`include/directional/numerics/ENumberGMP.h:108–148`). Under the same logical exact-record unit, 16 is a conservative upper bound for one evaluation: weight construction has at most three retained weights plus old/new vector elements and construction temporaries; the accumulation has three weights, one accumulator, four expression results, one coordinate conversion and one operator conversion at a time; rounding has three weights, one accumulator, two retained errors and at most four conversion/arithmetic temporaries. No evaluation overlaps another. This is not a GMP limb, allocator-byte or bit-width bound.
- The **combined** fourth-stage demand remains conservative on the admitted chain, without changing its value. A successful nonempty assembly requires at least one four-sided disc with all four counts positive (`FourSidedDiscQuadrangulation.cpp:346`; `RegionQuadMeshChain.cpp:131–147`; `CertifiedQuadComplexAssembly.cpp:136–139`). Its four corner-side runs are positive (`RegionCornerSides.cpp:150–163`), so C ≥ 4, O ≥ 4. At mesh evaluation the seam occurrence map, point copies and counts have already been destroyed (`SeamReciprocityCertificate.cpp:124–245`; `RegionQuadMeshChain.cpp:166–189`); only certified seam counts, ≤ Z, survive. The existing allowance 3(C+O)+O+Z+5 leaves ≥33 exact-record slots beyond Z for that evaluation, more than 16. Empty or failed assembly does not evaluate a mesh. The seam stage itself has its own count allowance and the constant five slots for count comparison/refusal temporaries. This is a lifetime argument for the joint stage, not a new standalone five-rational bound. Assembly is accounted by the preceding aggregate. Carry correction of the inaccurate source comment to the next authorized CB; no source or budget change in review.

AB3: the original definition omitted source-path and side-result copies and incorrectly described first-admission scratch as pre-admitted. Correction in the normative [definition](Architecture_M6_CP3_DEFN_P13_Seam_Mesh_Demand_Admission_20261201.md):

- **TB-REV-210 correction (AB3):** Let I be baseline incidences, T candidate traces, S singularity ports, P the total source-path pieces already in the topology plan, and W/R as above. Schedule construction also copies one oriented `ExactSourcePath` at a time (`GlobalConformityBaseline.cpp:1009–1017`; `ExactSourcePath.h:180–195`): at most P pieces plus one construction temporary, each with at most six rational endpoint coordinates. Include W schedule side counts, R boundary counts, and one exact-count temporary. Corner construction has two port maps (≤2S), one trace map (≤T), one arc table ≤W, and at most W corners and W sides with their counts. The chain retains the original `const cornerSides` result and copies it into `products.sides` (`RegionQuadMeshChain.cpp:75–81`): at most 2R result records, 2W corners and 2W sides/counts. The bounds are linear in I+T+S+P+W+R (logical records/exact numbers), including failure prefixes. No claim of a measured byte bound. The fragment shape allocates up to 3P records and 2P exact parameters **before** the first check, then includes that scratch in its first charged demand (`QuadAssemblyResourceAdmission.cpp:195–209,417–451`). It is not literally admitted before allocation; AB3 permits this stated linear bound. Triangulation shape scratch similarly charges R records. The production-wide preflight/HH2 obligation is not waived.

Thus the combined existing record bound and admission order are accepted for AB2; the explicit input-linear pre-admission bounds satisfy AB3. No change to arithmetic, budgets or source. Source comment correction is carried to the next authorized CB. HH2 remains a production-wide resource and preflight obligation, not a measured allocator/byte bound or general geometry acceptance.

## Recommendation

NEXT_TURN: M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER
Owner: definition only; runtime-free.
Authority: Architecture_M6_CP3_TB_REV_210_Seam_Mesh_Demand_Admission_Independent_Review_20261201.md; Architecture_M6_CP3_DEFN_P13_Seam_Mesh_Demand_Admission_20261201.md; Architecture_M6_CP3_TB_REV_209R_Adversarial_Review_20261201.md (AB4); Architecture_M6_CP3_DEFN_P13_Summed_Resource_Admission_Blocker_Resolution_20261201.md.
Do: Freeze at least two separate CBs: (1) default-off option and typed decline taxonomy, no caller; prove whether options participate in digests or receipts; (2) component-path caller. Specify option-on replacement versus parallel record and propagate typed declines, including budget refusal, to disposition. Preserve exact option-off equality on every frozen row and require a non-vacuous option-on product-path witness. Preserve the corrected static bound premises and the existing four-stage budget. Carry the inaccurate five-rational source comment for correction in an authorized CB.
STOP: missing or untyped decline; silent fallback; option-off difference; no product reach; missing resource authority or failure of the corrected bound premises. No caller implementation, compile, runtime or tier decision in this DEFN.
Then: its CBs/TB/REV → owner Certified-vs-D1 → 65D flip DEFN (27-row timing, O50 retirement, Amendment-19 flags, tier quality acceptance) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Do not: change budget, dispatch, veto, phi, A3 counts, breakpoints, corner ownership, tests or validator; decide the tier; promote CP3/497/D0/H4/V5.

WC2 accepted prospectively only; TB209 STOP and historical CE4 RED retained. UU3 discharged only on the frozen replay scope. TB199-KK2 pinned only; WW2, AC2/SA3/UU1/HH2, YY4 separate streams, YY5 diagnostics after 65D, OO4/RR3, O50, O53/HH1, GG3, Vase, O41/switch carried. B1 held, B2 unmeasured, J6 not exercised. Owner Certified-vs-D1 pending. Stable 67/17/50, debt1/deferred81; CP2 491/491. No accepted-green loss; no new stable event. No successor work begun.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact 1098-row prefix above; no frozen selector changes. |
| Decisive claims independently re-derived | Exact manifests, hashes, membership, source postimages, row verdicts and all raw logs; static bound/order. |
| Non-vacuity checked | Four rows and row 1097 scoped above. |
| Prior obligations discharged/carried | AB2–AB3 scoped acceptance; all dispositions above. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491. |
| New candidates/obligations recorded | Corrected static derivation and source-comment carry; tracker updated. No accepted-green loss. |
| ORIENTATION currency line | TB-REV-210, 2026-12-01 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated §3, witness reference and §7; §8 existing witness overclaim pattern, no new stable recurrence. |
| CHANGELOG | Review entry added. |
| ROADMAP | Gate and priority updated; checkpoint unchanged. |
| Selector manifest | Acceptance indexed; no selector bytes changed. |
| LESSONS | Existing gate-membership and non-vacuity lessons; no new number. |
| Consolidation under CLEAN_UP_POLICY | CB-250 build report folded verbatim to volume D3, indexed and live links updated; reference runtime authority retained. |
| Successor frozen | `M6-CP3-DEFN-P13-DISPATCH-OPTION-OFF-CALLER`; falsifiers in recommendation and handoff; not started. |
| Turn boundary held | Runtime-free; documentation only. |
| review_check.py boundary | Snapshot-only local Git history; results recorded in independent closeout evidence. No unverified green claim. |
| STATUS lifecycle maintained | Entry beacon 2026-12-01T22:01:54Z; final COMPLETE conditional on verified publication and cleanup. |
| Pushed to origin, branch in sync | Verify publication and cleanup via remote receipts before final beacon; this record does not claim an unobserved push. |

Procedure limitation: handoff/policy reads preceded snapshot materialization; first repository mutation was the entry beacon. Exact tool-call ledger incomplete. Snapshot-derived local Git baseline is not remote history.
