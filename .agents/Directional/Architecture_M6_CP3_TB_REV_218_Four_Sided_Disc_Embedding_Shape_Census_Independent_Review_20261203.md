# M6-CP3-TB-REV-218 — independent four-sided disc embedding shape census review (2026-12-03 UTC)

## Situation

Accept **1125/1125** for the frozen test gate and pinned sphere census only. All three pre-registered D6 hypotheses hold. Route the construction correction to `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING` after formal closeout; do not start it in this review. CH3 route B and production `accepted=false` remain. No compile, relink, configure, benchmark, Directional execution, or product/test/fixture/selector/harness change.

## Background — exact evidence

Authority: [D6 definition](Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md), [exact manifest](gates/Architecture_M6_CP3_CB259_TB218_Four_Sided_Disc_Embedding_Shape_Census_Exact_Manifest.md), [CB259](Architecture_M6_CP3_CB259_P13_Four_Sided_Disc_Embedding_Shape_Census_Code_Build_Record_20261203.md), [TB218 execution](Architecture_M6_CP3_TB218_Four_Sided_Disc_Embedding_Shape_Census_Execution_Report_20261203.md), [TB-REV-217 adversarial TR1–TR7](Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md).

| Object | Independently verified authority |
|---|---|
| Snapshot | Source `608e2a80b08aa5089e16e3d7c50ea20366185e83`, run 47226107715, job 144680801685, artifact 15784288329, ZIP `4f0e1b0fa3c50848e0a0b2cd7e52a934f7b776652407d8a45b1ec9e4d6acc881`, source tar `3ae94f0898126cae356100104d1fc002e103482381a617aac83d05d43a3f625f`; 6150/6150 checks. GitHub compare: source b10fe88 is merge base, 30 ahead/0 behind; only documents/control paths changed. 442 packaged code/build files match snapshot bytes. |
| Compile package | Source `b10fe88c57e2150891de76095f28ecdcd85bb759`; run 47200563068, candidate `15771907236`, ZIP `ac88cba58bf08bbaff2788c5fd1b8a81af3f7b02f8b0f8192eece12f191b576c`, source tar `9435074c6b912b640f6b17f17934753f9fa6be85894c86d47343b7ec377f0813`; 28/28 exact inventory, six executable modes, eight targets, five empty source-status files, compile and preflight exits 0, GNU Multiple Precision (GMP/GMPXX) linkage and runtimeExecution=false. |
| Frozen gate | Manifest `bd7ef41ac96f8a0a445015878603a004bdcf2da3245755a92ad5b7e95bf8dc58`; TSV `cf7ad225ba3b56e8f66161047881cb069ffe5d7d4893b9d2d5986c96bfd321f3`; header+1123 exact prefix `60504caa9e9e7f13ca0133f05db61cd2f6b1e81a8affa975d0e504ed34de32d4`; deferred `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`; diff `0b9ab7d3bc98dc9120f02b0fa547873d1654377e12334d75ecd4b311ee616218`; test postimage SHA `12c8a8fdd274ff971d8efddd7cc437e32bbf1bdf5f045a9a68b72464cbd46b6d`. Frozen files match package and snapshot. |
| TB218 | Run 47204085898, job 144603636695 success, event `dcf8999156dc2344a6470c07f2c6028e4087bfe0`, result 15780961441, ZIP `54681eb8e7d77eeb898b4e60e4646f01cfde366b0ea061c3c9e1d30c6dc4d5ab`, manifest `6277f54660b60628b78e736334add65b0c7121e07eec8d75de164003b4962014`; 2258/2258. Wrapper 15781775769 ZIP `65cd267239a36576e5bea11a1fa2ee30b3c9ca13531c8febc1da7d1b1304daa1`; harness 15781605941 ZIP `8cf64f5cc181d61e5fc792e52fd9cfc1b22c141249fff89adcff3a62d42c78aa`. Mailbox and archived bytes agree; wrapper source/event/harness and exit match. Compile/apply/noop skipped. |
| TB217 comparator | Result 15758614626, run 47158062839, source `08259ecbbf531cda087ef6d9827363d18ca7a6f1`, ZIP `bf23bffb942c122b1a6c1583abbdf6d903ed37dedd8f4bdebdd5942f462385b0`, manifest `7cf9152a62ee7c5e65263ca8d9b28ce4ffd8037c88a8c7d1e96bcfab9f126ce6`; 2254/2254. |

## Assessment

Independent offline parser checks every manifest registration, ledger field, raw hash, exact single RUN/OK, exit, command/filter, resource time, uniqueness and membership. All 1123 inherited non-hash fields equal; 790 raw logs byte-equal and 333 equal under N1 GoogleTest timing suffixes and N2 CRLF only. All 1125 PASS (1115 guards/10 positives); 1206 members, 81 deferred, no overlap. Execution boundary has zero RED, abnormal, skip, missing, duplicate or unexpected pass; postflight true. Receipt count 258/86; eight regions, six 1201-quad and two 32-quad discs, 7270 quads total. Block counts and dimensions agree with per-disc counts; rank lines monotonic and no NaNs. Row 1125 has 84 distinct region/local-quad pairs, all expected. Two all-region lifted rank lines equal comparator row 1121; all 20 aspect/minimum-angle worst records match global quad ID and binary64 value. No stop or upper-bound miss: max row 329.54 s, total 5398.83 s; 1124 53.69 s, 1125 99.78 s, new sum 153.47 s, within D7 planned ceiling 450 s and STOP 600 s. No performance improvement claim; runners uncontrolled. 1124 is slightly below its 55 s point estimate.

**Non-vacuity:** The new test helpers call the disc embedding stage on actual A3 counts, require exact equality with chain disc positions and support quad order, require eight regions and the six/two size split, derive layouts, hubs, blocks and rings from observable product data and assert premises. A missing or invalid derivation fails; the test does not assert quality. All inherited logs including 1119–1123 equal. The review evaluates the frozen predicates below, not new thresholds. The planar metrics use the product evaluator on rounded square coordinates; this is measured shape, not an independent exact geometry proof. P2 uses the individual quad's angle, never the block minimum. Scope is the pinned sphere; no general claim or new acceptance gate.

### D6 routing

| Hypothesis | Independent result | Disposition |
|---|---|---|
| P1 | 14/14 distinct pairs from aspect and high size-ratio worst lists; all pentagon spoke blocks 1 quad wide, own square aspect 13.247842180860234–17.814201867397166 (limit 10). | Holds; aspect and high-size defect family construction-first. |
| P2 | 20/20 distinct pairs from minimum-angle and warpage lists. 18 within two rings of a hub; remaining (0,244) and (6,302) have rings 5/3, own square min angle 12.965069422833336° (<30°). All 20 own angles 5.659842331665288–12.965069422833336°. | Holds; angle/warpage family construction-first. Warpage itself is measured after lift; planar shear is not a proof of sole cause. |
| P3 | Regions 0,1,3,5,6,7 each have 1080 bulk quads, minimum-angle P5 21.985622089065856° (<35°); pooled 6480 same. Regions 2/4 are grid controls, no bulk quads. | Holds in all six; attribute interior angle/field failure to construction under D6 and re-measure. Not proof that field-frame error is absent or all lift distortion explained. |

P1 pairs: (0,0), (0,31), (0,32), (0,33), (1,30), (1,31), (3,0), (3,29), (5,31), (5,32), (6,0), (6,1), (6,29), (6,30).

P2 pairs: (0,211), (1,211), (3,211), (5,211), (6,211), (7,211), (0,31), (6,29), (0,241), (6,212), (0,213), (1,213), (5,213), (7,213), (1,271), (3,271), (6,271), (7,271), (0,244), (6,302).

All six unequal-side layouts have g2=g3=g5=1; g1/g4 are 31/29, 30/30 or 29/31; hg=3, hu=hv=30. This confirms the repeated defect family exists before lift. P1 does not test low size-ratio ranks or all surface-distance errors. D6 does not establish how much each lift adds to the shape defect, that balanced embedding will meet production limits, or that all distance errors disappear. Regions 2/4 remain O52 strips (1×32); grid-class minimum angle 90°, aspect 32, not a shape-quality acceptance. Preserve exact premise certificates and quality metrics unchanged.

### Obligations

CH1–CH5 remain as in TB-REV-216; CH3 B, ten production quality failures, measured validity passes on this fixture only. QR5 option (i) remains withdrawn per TR1–TR7; owner packet only after residual re-attribution. AF1/AF2 and AF3/BG2–5 isolated slice 1 accepted only on pinned scopes; AF4 owner confirmation and AF5/R5(a–e) caller, R5d lineage, BG6 emitted-double limitation, A8 cross-region pairs, BG1 scaling, OO4/RR3 general validity, DR3 hard-feature/isolation, AC2/SA3/UU1/HH2 production admission and 27-row timing carried. UU3 frozen replay only; YY4 at first harness change, YY5 after 65D. TR5 chart authority cost (~272 s) remains for caller. O53/HH1, O52, GG3, Vase, O50, O41/switch, B1 held, B2 unmeasured, J6 unexercised. Owner Certified-vs-D1, AF4 confirmation, ORIENTATION move and REVIEW_TURN_POLICY §3.1 wording pending; ROADMAP bloat warning retained. Historical TB213 RED, TB209 STOP, CE4 RED stand. Stable accounting 67 events / 17 categories / 50 recurrences; debt1/deferred81, CP2 491/491. No new stable regression, no CP3/497/D0/H4/V5 promotion.

## Recommendation

Sole successor `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING`. Define the construction correction within the certified pentagon-triangle family. Keep the theorem domain, A3 counts, boundary positions, exact strict-convexity certificate and resource bound. Register every changed inherited UC4/chain row before execution; preserve every other inherited row. Re-measure 1119–1123 and census evidence. CB-260 → TB-EXEC-219 → TB-REV-219; re-attribute residual then rebuild owner QR5 packet only for residual. No successor definition, algorithm selection, code or execution in this turn. Keep pair-intersection, scaling, lineage, caller, hard-feature/isolation, degraded producer, owner tier decision, 65D and later obligations in existing order. No quality threshold, tier, optimizer, fallback, acceptance policy or unrelated product change authorized.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact 1123 prefix and full 1125 TSV above; no selector promotion. |
| Decisive claims independently re-derived | Exact package/result inventories, 1125 registered cases, 1123 logs, 258/86 receipts, two aggregate and 20 worst joins, P1/P2/P3 and cost. |
| Non-vacuity checked | Exact stage/chain equality, nonempty layout and samples, identity/derivation checks, narrow per-quad falsifiers. |
| Prior obligations discharged/carried | See obligations above; no general discharge. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491; frozen 1125 test gate only. |
| New candidates/obligations recorded | Construction family supported for pinned sphere, residual attribution after correction; tracker updated. |
| ORIENTATION currency line | TB-REV-218, 2026-12-03 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Current frozen gate/priority updated; no fixture state change or new recurring pattern. |
| CHANGELOG | Entry added. |
| ROADMAP | Updated current gate/route; no checkpoint move. |
| Selector manifest | Additive frozen gate index; selector bytes unchanged. |
| LESSONS | Existing evidence/acceptance, non-vacuity and causal-scope rules apply; no new rule. |
| Consolidation under CLEAN_UP_POLICY | CB258 compile report folded verbatim into D3, indexed and live links repaired. TB217 retained for comparison. |
| Successor frozen | One balanced-embedding DEFN; scope and D6 route in handoff. |
| Turn boundary held | Runtime-free, documentation only; no product/test/selector/harness/build/fixture changes. |
| review_check.py boundary | Scratch snapshot lacks historical rewrite object; full historical checker PASS not claimed. Local product/selector byte checks PASS; historical baseline/three source checks unavailable. GitHub source compare and current-snapshot durable heading check used. |
| Document drift | 0 errors, 4 warnings (three authorized living-document changes and existing ROADMAP size warning). |
| STATUS lifecycle maintained | Entry 2026-12-03T23:17:50Z; final direct beacon after verified publication/cleanup. |
| Pushed to origin, branch in sync | Remote apply and cleanup verification required before COMPLETE; tar snapshot has no origin tracking ref. |

Procedural disclosure: direct policy/document reads before snapshot materialization and late snapshot marker registration were procedural misses; frozen analysis used verified snapshot. Offline candidate parser initially rejected the documented `./` checksum path format; fixed parsing, no evidence changed. Local scratch repository required safe-directory setting. Full tool ledger unavailable; full mandatory historical boundary checker cannot be established from tar snapshot. No successor work performed.
