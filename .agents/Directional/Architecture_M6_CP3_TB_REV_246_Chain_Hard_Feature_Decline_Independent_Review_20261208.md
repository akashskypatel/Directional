# M6-CP3 TB-REV-246 — independent review of chain hard-feature decline (2026-12-08 UTC)

## Situation

**Verdict: accept HF-1 on the frozen test scope only.** 81/81 selected tests pass and their normalized records agree with the frozen predictions. This is not a full-gate pass, a production acceptance, an integrated dispatcher proof or a new stable event. Review ran no product binary and made no product, test, fixture, benchmark, build or selector change.

## Background — exact evidence

- Compile run `48124477395`, package `16197377154`, source `656393435c28849af5706f75a27fc9a404e399fe`, archive SHA-256 `c002655f758e2edef45c645d205ac9d29ef77b37de2a128d970530a113795ed1`. Package ZIP `00f9960a5c5fb8e01810412e1ec1cf2ca143b50958c0a2c2d456e47047fc588b`; 25/25 listed file hashes; three executable targets, GNU Multiple Precision (GMP) evidence, preflight/build exit 0, all five source-status files empty; compile-only command boundary. No rebuild.
- Execution run `48129441469`, workload job `147701679403`, event `ae0db7c67432e803b8599f8d33d0f83b8501a1ef`, executor `d0c7827cb253e7a0397bdafd2647a881e1e58e71`; harness `chain_hard_feature_decline_artifact_harness.sh`, SHA-256 `045f9f8ee0935782bbff8f5ff8b5278e111f2bb913be8638d7a80c59bcb29125`. Result `16200776788`, ZIP `8164dd15a24d373007dffe71b7e23a337c5cbe58c8f74bbaaf930690d4291bbe`; 248 exact manifest entries, manifest `7c70c5e9ced56214cea0068d33b632a888d38e8b73c36e8144153bd7fc40aaf6`; ledger `079ab8a5d52f1c9425dd256a2b121a1f58054e6db5260cc8899a969c3bbf78a9`; boundary `cec4d364828e376725139dba413916ecdcd75030f2c9c4ce52af9c52ac71d9a0`. Harness log `16200776792`, digest `1112615d458b2cf1a507a437c13a060f92a593b7e432ca2bbce32fba90914b75`; wrapper `16199918729`, digest `dae84c2b0a641b5a97ea1a544e511c8a0bc9a9dc7f2b75c1c7035d5464de95f1`. Server artifact inventory agrees. Comparator TB245 result `16187046585`, 242 exact entries, ZIP `a163fd231e83412271c2c0969f786ed6404931d561853ed5ff9272a880b0a6ef`.
- Review snapshot `c4a6289b2f81d3816138d13283c8dcfec0d18a18`, run `48137973666`, artifact `16202746564`, ZIP `7aae3ce92104855110b6370845773c16b24ea9be87834b90c2f26abf69838c31`; 6360 file hashes verified. Compared 511 files across source, headers, tests, benchmarks, CMake, Python, packaging and tutorial with the immutable compile source: exact inventory and bytes. Git ancestry cannot be proved from the archive-only local repository. No claim of historical ancestry from a synthetic local commit.
- Exact frozen [definition](Architecture_M6_CP3_DEFN_P13_Chain_Hard_Feature_Decline_20261208.md), [execution](Architecture_M6_CP3_TB246_Chain_Hard_Feature_Decline_Execution_Report_20261208.md) and [prior review](Architecture_M6_CP3_TB_REV_245_Patch_Cycle_Hash_Validity_Independent_Review_20261208.md). Independently re-hashed diff `e86c98071310c9ae104d60bf21fc8d9af34fb493ca67cc885a94664f86f4d60b`; manifest `fa25b75ccb659120506b27abf1b866487c5e5f172fba6ef4f23e3304ac7c1c73`; slice `fdd4cd1afba0e26b8b49214ec9bb9b851b3eb7fd4ad89660fe4f79968c80b984`. Header plus 79 rows exactly hash to TB245 `a2c5268ba47e4291afc3131f45cb45989aeef19174881587efbaeeb9a185d70c`. Reverse and forward application in an isolated directory reproduced the frozen pre/post blobs: GlobalConformityBaselineTests.cpp `34448f5e3ca9d3502b0f9cdea819144669ec5763` → `b73e98a329962ee65e2034241a6f69c076c86858`; SurfaceCellTracingDisplayTests.cpp `01a7d302f488bb24a62fb0276ea9917b6b17bad8` → `1f8945dca01a19fb00e44cc77b420f8edd27c823`. +106/−0; no old assertion changed.

## Assessment — independent verification

| Scope | Finding |
|---|---|
| Individual filters and raw logs | 81 unique rows: 66 compiled API, 5 producer, 10 completion; exactly one requested test ran and passed per row; no failed or skipped row. |
| Carried rows 1–79 | 79/79 match TB245 after timing-only normalization. |
| New rows 80–81 | 2/2 predicted logs match independently reconstructed templates (old row 18 and 59 respectively, test/suite names replaced only). |
| Execution boundary | Preflight/postflight PASS; no compile/configure/relink/repair/benchmark; wrapper and workload exit 0; no environment injection. |
| Resource limits | Sum 828.82 s; max 56.20 s (row 5), under 600 s per-row limit; peak 106792 KiB. Carried elapsed 813.41 vs 792.64 s (+2.62%); peak prior 106156 KiB. No controlled cost attribution. |

### BA-1 — prove refusal, not general rail support

The public plan construction reaches `validate_candidate_structure` (`GlobalTopologyPlan.cpp:2874–2905`): each mandatory edge must own Mandatory arc pieces, and those pieces must occur on a region boundary. `GlobalConformityBaseline.cpp:978–1050` creates a schedule side per walk arc or refuses. `RegionCornerSides.cpp:37–41,84–115` checks the network/plan binding digest and each incoming/outgoing arc. An arc other than Trace or a missing trace ID refuses with `UnsupportedArcKind`. `RegionQuadMeshChain.cpp:111–126` runs Schedules then CornerSides, before admissions or mesh construction, with no products on either failure. Its stage-sensitive classifier at :75–99 maps the named CornerSides reason to NotApplicable (not a terminal rejection). A different earlier error can refuse the input first. Therefore a valid bound plan with a mandatory rail cannot publish chain products; the exact stage/reason is pinned for row 80 only. The digest is the existing binding guard, not proof of collision-free identity. The three null/empty rail arguments in `AssembledQuadMeshGeometry.cpp:575,579,585` are not an accepted general hard-feature authority.

Row 80 constructs real square boundary rails, a real network, cut graph, topology and baseline (`GlobalConformityBaselineTests.cpp:2387–2467`). It requires nonempty rails and mandatory edges/arcs; the first schedule walk is non-Trace at the first node. The direct stage failure has a side whose adjacent arc is Mandatory; the chain must refuse with the exact stage, reason, first region, no admission, only Schedules complete, no products and NotApplicable. Removing or bypassing the arc discriminator cannot satisfy this oracle merely by failing elsewhere. No mutation run was made. Rail membership is only a one-way `any_of`, and there is no rail-removed counterfactual or interior crease case. The square log's no-singularity premise matches observed bytes; it is not a general field theorem.

Row 81 (`SurfaceCellTracingDisplayTests.cpp:13348–13361`) reads the prescribed sphere snapshots, requires a network with no mandatory edges and a nonempty Trace-only plan, and uses the full-budget sphere-chain helper (:6720–6723) to require a products variant with nonempty sides and quads. This pins positive reachability rather than an all-fail implementation. The test does not separately pin every stage or establish production quality. The two new rows are non-vacuous for their stated outcomes. Accept HF-1; correct the overly categorical definition summary, not the frozen oracle. A dedicated rail check would duplicate the existing refusal and change failure precedence; reject that option.

### BA-2 — boundaries and retained obligations

HF-2 / CA-6b owns real rail identity, graph split, hardRails typed field, accepted interior hard-feature input, wrong-address and two-owner controls. Falsifier: any mandatory rail input publishes chain products before HF-2, or the accepted sharp case loses its rail/owner identity. No empty-set assumption, positional merge, weakened validator or synthetic success. Isolation-seam sheet authority must be defined before AX-2 and HF-2; G4-B004's exact-once M6 representative consumption and independent verification remain open. HF-1 does not close the already accepted M5 producer half or change it. The choice to defer interior-rail support is the frozen HF-2 boundary, not a new deferral.

CP2 header + 491 rows `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 prospective `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`. Recomputed from actual TSV bytes; TB220 exactly prefixes TB221, CP2 prefix unchanged. Stable 67/17/50, debt1/deferred81; membership 1215; previous projected 1297 plus two tests, unregistered. No selector promotion or accepted-green loss.

AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry except scoped discharges. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad pinned, integration open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and PatchDescriptor.cpp:2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants; P1 partial discharge per AW-1, cross-old case open. AP-2 valid=true is not completeness; AT-4 certified stored consistency accepted; AP-3 direct writer witnesses scoped; AO-3 shared predicate limitation; AO-4/AP-4 sequence. Exact S1 tag/framing oracle remains required before promotion or encoding change. AS-1a/AU-3 discharged as AY-1; AS-2 and AT-2/3 pinned only; AS-3/4, AQ-3, AR-2/3 and row permutation/isolation-seam coverage open; AV-1/2/4/5 scoped discharge; AV-3/6 retained. AU-4 at 65D, AU-5 orientation. AW-2 certified scope only; AX-2 degraded producers open. All standing prior obligations remain as recorded in TB-REV-244. No full gate, registration or acceptance of integrated output.
AZ-1 corrected by frozen definition and BA-1; AZ-2 HF-1 discharged, HF-2 and CA-6b carried; AZ-3 sequence retained; AZ-4 no new guard; AZ-5 all obligations carried; AZ-6 landing-page size debt retained. BA-1/BA-2 recorded in tracker. No new stable event.

## Recommendation — one next definition

Use the already ordered isolation-seam successor, rather than implement rail threading or activate a production caller. The precise delimited identifier is fixed here under the standing owner delegation. The definition must determine whether the actual chain can reach an isolation-seam case without the HF-1 refusal. Do not assume reachability or run the successor in this review.

Historical successor (superseded by BB-4):

    ```text
    NEXT_TURN: M6-CP3-DEFN-P13-ISOLATION-SEAM-SHEET-AUTHORITY
    Owner: runtime-free DEFN; freeze one bounded exact diff/manifest/TSV or report the missing premise.
    Authority: Architecture_M6_CP3_TB_REV_246_Chain_Hard_Feature_Decline_Independent_Review_20261208.md; DESIGN exact source/region/sheet and isolation-seam authority; M6 frozen definitions G4-B004 and R5; TB-REV-245 AZ-3.
    Do: census the actual chain's sheet, region, source identity and seam-certificate consumers against the typed A0/M5 products. Define a positive produced seam witness and wrong/missing-owner and order-reversal falsifiers; prove exact-once consumption without recreating producer facts. Scope the first reachable slice, or explicitly record the earlier domain refusal. No implementation or runtime in DEFN.
    STOP: no reachable typed witness; unresolved sheet/region ownership; positional merging, reapplying seam transport as quotient transport, fabricated certificate, weakening refusal/verification, new tier or activation. Do not credit G4-B004 or production without separate evidence.
    Then (separate turns): degraded producers (AX-2) -> HF-2 (CA-6b) -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
    ```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | CP2/TB220/TB221 and 79-row TB245 slice prefix, exact hashes above. |
| Decisive claims independently re-derived | Exact archive/manifest checks, raw log/filter normalization, predictions, resources, semantic inventory and frozen diff reverse/forward pre/post blobs. |
| Non-vacuity checked | Two real producer cases; source discriminator and positive reachability; no mutant run; residual limits above. |
| Prior obligations discharged/carried | BA-1/2, AZ-1–6 and prior IDs above. |
| Stable accounting | 67/17/50; debt1/deferred81; membership1215; CP2 491/491; TB220 1127/1127 strict, TB221 prospective. |
| New candidates/obligations recorded | BA-1/2 in tracker; HF-1 scoped discharge; no new stable event. |
| ORIENTATION currency line | TB-REV-246, 2026-12-08. |
| ORIENTATION §3 / §4 / §7 / §8 | §3/§7 updated; §4 witness state in orientation reference; §8 no new pattern. |
| CHANGELOG | Review entry added; original execution entry retained as history. |
| ROADMAP | Scoped current authority updated; no checkpoint move. |
| Selector manifest | n/a: no selector added or accepted. |
| LESSONS | Existing 160, 170, 171; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | n/a: no separate superseded CB287 continuation at the review snapshot; current execution authority, prior comparator and frozen definition retained. No unrelated archival deletion. |
| Successor frozen | M6-CP3-DEFN-P13-ISOLATION-SEAM-SHEET-AUTHORITY; falsifiers and STOP in Recommendation. |
| Turn boundary held | Runtime-free; no product/test/fixture/selector/build/benchmark mutation. |
| review_check.py boundary | Product/test/build and all selector byte checks PASS; script exits 1 only because the archive lacks the historical rewrite commit and three baseline durable blobs. Ledger history check exits 1 for the absent rewrite base. Current snapshot comparison preserves every durable heading and prior ledger line; documentation drift audit: zero errors, six warnings (three authorized landing-page changes and pre-existing size excesses). Historical ancestry not independently attested. |
| STATUS lifecycle maintained | Entry 2026-12-08T19:04:58Z before snapshot; predecessor COMPLETE authorized review entry, no resume timestamp. Final beacon only after publication/cleanup verification. |
| Pushed to origin, branch in sync | Connector-mode application: verify exact apply receipt and branch head before COMPLETE; no local clone or fabricated git status. |

## Adversarial review (BB)

Census at `5b5bc2b69`, static; nothing run.

- BB-0: TB-REV-246 is accepted on its frozen HF-1 scope (81/81). BA-1 and BA-2 stand. The AZ-1 correction is confirmed; HF-2/CA-6b are carried.
- BB-1: Reachability of isolation sheets on the chain is unknown, not shown.
  - Sheets are connectivity labels from `classify_source_surface_labels` (`SurfaceCellTracing.cpp:9165`, `:9390-9398`); the pipeline sets them at `RemeshPipeline.cpp:12808`. Seam certificates are `SurfaceIsolationSeamTransportCertificate` (`SurfaceCellTracing.h:1673`; built at `SurfaceCellTracing.cpp:20123`/`:21298`). Their consumers are default-path only (`RemeshPipeline.cpp:3308`, `:3414-3428`, `:3865-3904`; `PureQuadCompletion.cpp:1264`, `:2745`).
  - The chain path (plan, baseline, corner sides, fragments, triangulation, square map, quad support, `RegionQuadMeshChain.cpp`) has no sheet or isolation-seam reference. Its `certify_seam_reciprocity` is region-seam reciprocity, not isolation seams.
  - The only sheet handling is provenance closure at `AssembledQuadMeshGeometry.cpp:539-552`, which refuses `AmbiguousSourceSheet` per point when support rows span sheets. No chain writer of `lineage.sourceIsolationSheets` was found; the only writer is `PureQuadCompletion.cpp:429`, so chain identities likely carry empty `isolationSheets` (unverified).
  - `GlobalTopologyArcKind` is closed (Mandatory/Trace/Cut). Whether an isolation seam appears as a Cut arc (refused at CornerSides) or not at all is unknown.
  - No chain fixture is multi-sheet. `split_isolation_fixture` (`tests/SurfaceCellTransitionQuotientTests.cpp:841`) is never run through the chain.
  - Per the AZ-1 lesson, this is recorded as unknown reachability, not as a fail-open claim.
- BB-2: The successor was monolithic and premature. A census, a positive produced seam witness, wrong/missing-owner and order-reversal falsifiers, and an exact-once proof together need a reachable multi-sheet chain run, which does not exist and may be refused earlier. Split:
  - ISO-1 (next, reachability): statically trace how sheets and isolation seams enter the network/cut graph/plan (Cut arc or absent). Then freeze a witness that runs a real multi-sheet/multi-component fixture (e.g. `split_isolation_fixture`, through real producers) into `build_region_quad_mesh`. Outcomes: if refused, pin the exact stage and reason (as HF-1 did); if accepted, pin per-vertex sheet provenance and whether typed `isolationSheets` is empty; if no real fixture can build the chain inputs, STOP and record the missing premise.
  - ISO-2 (only if ISO-1 shows acceptance): sheet authority in chain identities (`isolationSheets`, the G4-B004 exact-once seam certificate). If ISO-1 shows refusal, ISO-2 moves after HF-2, next to the chain's general-input work.
- BB-3: G4-B004's M6 half and R5's OrdinaryFront isolation-seam identity stay open, with no credit.
- BB-4 (decision, standing rule): reachability first. Rejected: defining sheet authority before reachability is known (speculative, no witness); skipping to degraded producers (AX-2), which leaves the seam premise unknown; the TB-REV-246 combined turn.
- BB-5: Everything else is carried.
- BB-6: The TB-REV-246 closeout grew the handoff to 17,782 B. Condensed non-lossily in this closeout: Currency row, First unresolved row, Turn Sequence paragraph, `tb246_execution` CLP summary sentence (keys and paths unchanged). Handoff 17782 B → 17234 B. CLP and DURABLE text are otherwise untouched. The size budget is still a user decision.

Live block (also in the handoff Mandatory next turn and the TODO NEXT fence):

```text
NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-ISOLATION-SHEET-REACHABILITY
Owner: runtime-free DEFN; freeze diff/manifest/TSV or record missing premise.
Authority: TB-REV-246 record, Adversarial review (BB-1..BB-4); DESIGN sheet/region domains; G4-B004.
Do: trace how isolation sheets/seams enter network, cut graph and plan (Cut arc or absent); witness a real multi-sheet fixture (e.g. split_isolation_fixture via real producers) through build_region_quad_mesh: refusal -> exact stage/reason; acceptance -> per-vertex sheet provenance and typed isolationSheets state. Sphere chain unchanged.
STOP: synthetic network/plan, assumed reachability, sheet-authority implementation (ISO-2), weakened checks; no real fixture builds chain inputs -> record missing premise.
Then (each step CB/TB/REV): ISO-2 if accepted -> degraded producers (AX-2) -> HF-2 (CA-6b) -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```

- BB-1 correction (Review agent error; DEFN-P13-CHAIN-ISOLATION-SHEET-REACHABILITY): chain typed `isolationSheets` is populated — the closure's non-A5 fallback sets one selected sheet per vertex (`PureQuadCompletion.cpp:1036-1048`) and valid authoritative identity requires it non-empty; not "likely empty". It is a per-vertex choice, not the G4-B004 exact-once seam certificate. Outcome refusal (torus, non-Trace walk arc), so ISO-2 follows HF-2.
