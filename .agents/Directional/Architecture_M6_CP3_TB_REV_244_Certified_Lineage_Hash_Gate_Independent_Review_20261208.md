# TB-REV-244 — Independent certified lineage hash gate review (2026-12-08 UTC)

## Situation

**ACCEPTED — S3b-1 only.** 72/72 independently accepted and normalized logs match; S3b-1 certified-only stored identity/hash consistency. P1 region -2 and record ordering pinned; combined older failure witnesses carried. Default-path hashes, exact typed authority and integration open. Membership 1215/API1297 projected unregistered; CP2 491/491; TB220 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; accepted=false; route B open. No full gate, registration, insertion, promotion or production acceptance.

## Background

- [Execution](Architecture_M6_CP3_TB244_Certified_Lineage_Hash_Gate_Execution_Report_20261208.md); [definition](Architecture_M6_CP3_DEFN_P13_Certified_Lineage_Hash_Gate_20261208.md); [manifest](gates/Architecture_M6_CP3_CB285_TB244_Certified_Lineage_Hash_Gate_Exact_Manifest.md); [prior review](Architecture_M6_CP3_TB_REV_243_Chain_Face_Cycle_Hash_Independent_Review_20261208.md).
- Review source/event `d939d9a21949783a4e0c468841939e5273a10475`, snapshot run `48076000490`, job `147511146991`, artifact `16174339055`, ZIP `21a0eef4965ebbef13907f9b840e854e982e6e6dc7120bdd8790e8e2d8553af6`, archive `ad2fbf1372f662ea31d427af8c6f70a8395a13be3b2230baece25582ee70a0c4`, 6348/6348 checks. Compile source `89a1ee5684b6edb777bc9d7584fdd63e7cb0d354`, run `48059831264`, package `16166438648`, ZIP `4b87cc2a7dd1a2fb9918ccc6af8b2cd0c2bee4b678d61a2e6fb8ee0f64dc10e8`, manifest `f4bd43cd334113fd95d49a837938693d7149559025f52f03a60f33f09ed84430`, source tar `02b7d47f1d782b06a98a864b61bbe687fbc80ecb3ce37c257cc021575cd388f3`. Tar comment exact source, 25/25 manifest and exact inventory, 443 source/test/fixture/build files byte-identical to review snapshot. Three executable modes 755, five empty source status files, build and preflight exit 0, GMP linkage, runtimeExecution=false.
- Runtime [48067195839](https://github.com/akashskypatel/Directional/actions/runs/48067195839), job `147480475031`, executor `8018a986ae106a3939b8fdb6287e88cf7fb583d8`, event `f3492bd59fb312a94e9f943a98a211bb161e9d2a`, harness `77988c05013021b396668c00f9fddfd97d036ffe072484166e3a7e66207f4109`. Server jobs: both schema, parse, runtime and mailbox success; compile, drive_apply, noop skipped. Wrapper confirms exact authority, no injected environment, exit 0. Harness ZIP `625160bb30996ffb21de494935c56589496ec8e13dcaff436e882f57eb7e1b31` (16171686581); wrapper ZIP `bd584a94d8529659b0565648f0d7634be37506ed24b7aa5dad667fee22ed062b` (16171857638), independently rehashed.
- Result 16172236637 ZIP `cd52f44fbc40b6809f7500907f57543daa197724157020b4d520c11dd4c73092`, manifest `cb35851e6d40358d896146f1bc3772e769cb7256d1b9c63229f624e77e18d92e`, 221/221 checks; TB243 result 16158925072 ZIP `1045cf4bf6b61873eaa4221184643ea4d202b9b125cb15fe49c602c3108fb955`, manifest `d645ea7e6d5eb21a642a3fad0f8d303ca10d6f9faf008f19cf17f4b5a18d561e`, 191/191 checks. Both inventories exact.

## Assessment

### Evidence and boundary

Manifest SHA `6310868146519ea5ee6835d02ee2509743138365ba543c15f3069c156997dcf9`; TSV `0a8fadec4153193a04c357418cccc847e77992598187b931f51db63e6557c56b`; TB243 TSV `832e0b422a873dee214737c2f8dced1b16101a3d36cba4cfc0e4772f1eb7663b` is exact byte prefix. Diff `9d1760f53e616d34c995887024c5ae266fd663bcde55ad08f208add1a89b03c2`, +508/-5, three source pre/post blobs verified by reverse and forward apply in a separate directory; no previous test assertion changed. Header change is documentation only. Independent Python read of each raw log confirms one exact RUN, OK and PASS, no FAIL/SKIP, raw digest, process exit, exact binary and filter, measured wall/RSS, normalized equality against previous raw log or renamed TB243 row 59, ten frozen new prediction hashes, and ledger agreement. 65 API, four producer, three completion. Immutable pre/postflight true; no compile/configure/relink/repair/benchmark. No runtime or compilation in this review.

Total 795.20 s; 62 carried 642.41 s vs 542.32 s (+18.46%); ten new 152.79 s. Maximum 53.92 s, peak 106984 KiB (row 5); previous peak 106404 KiB. No 600 s STOP. Runner variation not controlled; no causal performance conclusion or stable event.

### Source and non-vacuity

- `PureQuadCompletion.cpp:4330–4463`: existing vertex, quad, paired, row, region/backend and duplicate checks precede new checks. Shared file-local certified check runs only for mesh backend CertifiedRegionAssembly. It checks valid stitch then authoritative identities in row order, resolves four corner references to unique vertex rows, rejects unset hashes, then compares both stored hashes with the shared forward-cycle encoding from actual corner order. Both gates use the same check, completed gate uses explicit lineage inputs, patch gate uses mesh records. New named string failures preserve the existing contract. No caller or writer changes; `AssembledQuadMeshGeometry.cpp:680` is the certified mesh producer. `PatchDescriptor.cpp:2898` and `RemeshPipeline.cpp:14488` remain the production call sites; neither is wired to this chain. Hash equality is not exact typed authority equality (AU-4 stays at 65D).
- Row 14 is the existing real chain completed-gate control; row 63 tests both gates, three modes, all 5976 vertex and 5974 face records, non-paired positive. Rows 64/65 independently remove each identity or hash; row 66 independently tampers each nonzero hash and also changes valid corner identities; row 67 makes a corner unresolved. Each has a positive control and exact named refusal, so a deleted check changes the result. Row 68 combines old failures with invalid certified fields, and has real paired controls for rejecting and diagnostic modes. Row 69 checks the competing certified reason order. Row 70 checks all three pairs of conflicting record fields on both four-record fixture and actual chain. Row 71 rejects region -2 for certified and other backend branches. Row 72 mutates certified fields on the same positive chain and verifies refusal in certified mode and acceptance in all six other backends across three call modes. Rows 19–28 retain earlier default-path and record controls.
- **AW-1 (P1 partial discharge):** record pairwise precedence, region -2 and older-before-certified cases proved on pinned inputs. TB-REV-238-P1 also named simultaneous missing vertex/paired and record error. Row 68 pairs each old fault with a new certified fault, not a record fault; row 70 is within record checks. Static order is correct, but direct cross-old precedence witness remains open. Carry to the next authorized gate-test change; exact reason and flags with competing fields are the falsifier. No additional microturn or test edit here. Non-stable coverage gap, not a failed frozen row. A repeated corner reference within one quad is not separately rejected by this lineage-consistency check; geometry validity remains a different gate. Exhaustive malformed corner counts, duplicate vertex IDs, mesh/explicit row mismatches and simultaneous corner/unset faults are not claimed covered; retain before integration. Do not weaken gate precedence or count a single-negative test as conflict evidence.
- **AW-2:** AP-2/AT-4 certified stored consistency accepted; AU-4 exact typed equality still requires independent consumer authority at 65D. AU-3/AS-1a default-path writer and pre-aggregation hash proof next; AU-5 producer orientation unresolved. Choose AP-2's already authorized default-path sequence rather than immediate all-backend gate enforcement (would refuse existing zero hashes) or insertion (missing independent authority). No new owner decision on route B, precision or tier.

### Carried obligations and accounting

CP2 header+491 rows SHA `483f11016d1f51049921aed879c2b23f523d045efc1a2833889a12bb9852a038`; TB220 `06698fc1820ef215747d6487e02773fad1087e607c7c65490fb4eac989a8162f`; TB221 `080bc2f420827781e5343c9ab5bbcbf1d98a4704cfe856295d48c6c1b5386296`; TB220 exact prefix of TB221. Rehashed independently; no membership or stable/debt changes. AN-4: retain TB221 row 1134 silence discrepancy, TB213 RED, historical STOP and production RED. AM-3 S1 pinned; AM-4 exact source resolved; AM-1 row13/14 scoped discharge; AM-2 S3 carry. AI-1 static equivalence/comment correction; AI-2 log equality pinned; AI-3 vertex and quad now pinned, integrated validation open; AI-4 unchanged. AJ-1/2/3/5 pinned; AJ-4 actual quad mapping scoped discharge. AH-2/3 pinned; AH-4 conditional phase-front. AG-2 negative reuse non-vacuity and :2898 direct witness open; AG-3/CA-4b deferred until aggregate caller; AG-4/5 census complete; B7 insertion open. CA-5a/6a lifetime, CA-6b hard feature, relation-owner and mid-pass refusal, strict-validator graph count, AABB hit count H, production V remain open. B1, B3 wiring, B4–B10, R5d integrated lineage, D7 chain QuadsIntersect, vertex-star winding, general-input D11, resource sizes/HH1/HH2, owner route B/QR5, bounded precision, Certified-vs-D1 remain open. Four residual production quality failures (reverse P95/max, field P95, size P95). AP-1 pinned gate invariants accepted; P1 competing failure precedence and region -2 witness assigned S3b. AP-2 valid=true is not completeness. AP-3 direct writer witnesses scoped discharge; AO-3 shared predicate limitation retained. AO-4/AP-4 sequence retained. Exact S1 tag/framing oracle remains required before promotion or encoding change. No full gate, insertion or production acceptance.

For this review update the carry: AP-2 and AT-4 certified stored-identity/hash subclaim accepted; P1 partial as AW-1 above; AS-1a/AU-3 default path; AU-4 at 65D, AU-5 cross-producer orientation. AS-2 and AT-2/3 remain pinned only; AS-3/4, AQ-3, AR-2/3 and row permutation/isolation-seam coverage remain open. AV-1/2/4/5 scoped discharge; AV-3/6 retained. Other obligations in the prior paragraph remain unchanged. No stable event, debt, selector membership, full gate or production promotion. CP2 prefix, TB220 and TB221 hashes independently recomputed, TB220 exact prefix of TB221. No TB221 rerun.

## Recommendation — successor only, not started

Historical successor (superseded by AX-4):

    ```text
    NEXT_TURN: M6-CP3-DEFN-P13-DEFAULT-PATH-CYCLE-HASH
    Owner: runtime-free DEFN only; freeze exact diff, manifest and test slice.
    Authority: Architecture_M6_CP3_TB_REV_244_Certified_Lineage_Hash_Gate_Independent_Review_20261208.md; TB-REV-238 AP-2/AP-4; TB-REV-243 AV-5; AS-1a/AU-3.
    Do: census and correct default-path phase-front and source-grid face-cycle hash writers before aggregation; require valid stored identities, emitted corner order, independent forward-fold witnesses before aggregation. Freeze P1 remaining conflicting old failure controls at the next gate-test change. Keep certified scope and controls.
    STOP: hashing invalid identities, hash-only typed authority, weakened precedence, all-backend enforcement before writer proof, changed protected paths or integration. No code/build/runtime in DEFN.
    Then (each step CB/TB/REV): CA-6b -> isolation-seam -> degraded producers -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
    ```

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | 62-row exact prefix; CP2/TB220/TB221 digests above. |
| Decisive claims independently re-derived | All raw logs, normalized predictions, inventories, source bytes, resource values and exact diff. |
| Non-vacuity checked | Positive and tamper cases, exact reasons, AW-1 remaining coverage. |
| Prior obligations discharged/carried | IDs and dispositions above. |
| Stable accounting | 67/17/50, debt1/deferred81; CP2 491/491; TB220 1127/1127; TB221 prospective. |
| New candidates/obligations recorded | AW-1 P1 carry, timing observation non-stable; tracker updated. |
| ORIENTATION currency line | TB-REV-244, 2026-12-08. |
| ORIENTATION §3 / §4 / §7 / §8 | Updated §3/§7 in place; §4 fixture reference updated; §8 no new pattern. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current scoped acceptance updated; no checkpoint movement. |
| Selector manifest | No registered selector or full gate change; scoped slice recorded. |
| LESSONS | Existing 160, 170, 171; no new pattern. |
| Consolidation under CLEAN_UP_POLICY | CB-284 record folded verbatim into D3; indexed, references repaired. Current immutable authorities preserved. |
| Successor frozen | M6-CP3-DEFN-P13-DEFAULT-PATH-CYCLE-HASH; falsifiers in Recommendation. |
| Turn boundary held | Runtime-free; no product, test, fixture, build, benchmark or selector bytes changed. |
| review_check.py boundary | Local snapshot check: product and selector checks PASS; exit 1 because historical rewrite commit 8b7299b43 and its three durable source blobs are absent from snapshot Git history. All protected headings against the exact snapshot preimage preserved; historical ancestry check remains unverified. |
| STATUS lifecycle maintained | Entry beacon before snapshot; final beacon after verified publication; started 2026-12-08T13:57:40Z. Prior beacon was TB-EXEC-244 complete, so review entry has no resume timestamp. |
| Pushed to origin, branch in sync | Connector-mode publication requires verified apply result and exact branch head; no local clone or fabricated git status. Final status remains authority. |

## Adversarial review (AX)

- AX-0: Closeout of the TB-REV-244 adversarial review. Documentation only: handoff budget condensation, TODO sequence and successor replacement. No code, test, fixture, DESIGN, policy, ORIENTATION, ROADMAP or dispatch-request change.
- AX-1: Writer census (coordinator-supplied; not re-verified in this closeout). Seven PureQuadFaceLineage writers. Per-patch cycle hashes at PureQuadCompletion.cpp:1782-1784 and stitch hashes at :3803-3806 are written without valid(). Phase-front RemeshPipeline.cpp:9221-9229, source-grid :11996-12003 and source-grid template :12047-12052 leave hashes 0. Certified chain AssembledQuadMeshGeometry.cpp:669-681 writes hashes after a valid() check. Component-remap copy :18940 adds no hashes. Aggregate rewrite at :17326 and :17405.
- AX-2: Phase-front and source-grid vertex lineage carry no stitch or authoritative identities, so their hashes cannot be fixed without identity-authority design. They move to the degraded-producers step.
- AX-3: Default-path validity scope: per-patch and stitch writers refuse an invalid corner identity through the existing failure channel (AU-3), with a reachability witness, and AS-1a equality with an independent forward fold before aggregation.
- AX-4: Successor is M6-CP3-DEFN-P13-PATCH-CYCLE-HASH-VALIDITY, replacing M6-CP3-DEFN-P13-DEFAULT-PATH-CYCLE-HASH (historical successor above).
- AX-5: Non-lossy handoff condensation applied: Turn Sequence; Currency row (all counters kept); First unresolved row; tb243_review and tb244_execution CLP summary sentences (keys and paths unchanged). Rejected: option (a), dropping CLP pairs; option (b), moving CLP-adjacent content.
- AX-6: handoff remains 16682 B (> 16,000 B budget) after non-lossy condensation (condensed: Turn Sequence, Currency words, First unresolved, two CLP summary sentences); the TB-REV-244 closeout pushed it to 16819 B; further reduction requires a user decision on CLP retention/the budget; no CLP pair or DURABLE text dropped. DOCUMENT_BLOAT warning accepted.

Live block (also in the handoff Mandatory next turn and the TODO NEXT fence):

```text
NEXT_TURN: M6-CP3-DEFN-P13-PATCH-CYCLE-HASH-VALIDITY
Owner: runtime-free DEFN; freeze diff/manifest/TSV.
Authority: TB-REV-244 record, Adversarial review (AX-1..AX-4).
Do: per-patch (PureQuadCompletion.cpp:1782) and stitch (:3803) hash writers refuse an invalid corner identity via existing failure channel (AU-3); show reachability. Witness AS-1a: per-patch and stitch hashes equal an independent forward fold before aggregation.
STOP: hashing invalid identities, encoding change, gate change, phase-front/source-grid scope.
Then (each step CB/TB/REV): CB-286/TB-245 -> CA-6b -> isolation-seam -> degraded producers (phase-front/source-grid identities+hashes, AX-2) -> Certified-vs-D1 -> 65D -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch
```
