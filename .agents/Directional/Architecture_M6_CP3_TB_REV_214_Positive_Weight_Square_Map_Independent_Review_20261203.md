# M6-CP3-TB-REV-214 — independent review (2026-12-03 UTC)

## Situation

Accept the 1114-row frozen test gate on the exact package. The weight hypothesis is supported on the prescribed sphere: the uniform-map counterfactual preserves the historical defects and the positive-weight product removes the measured defects before optimization. This does not establish a general lifted-quad certificate or production acceptance. Formal closeout depends on the repository STATUS beacon.

## Background — immutable authority

| Evidence | Independently verified identity |
|---|---|
| Candidate | `15682165220`, source/executor `31e71fdd6c23a3e7eda99b4821fdc83b18ab3101`, ZIP SHA-256 `3e876aa3a306ab4d271ec0b4540b2334109df2acdb81105f9c702b074c1695a7`, 28/28 checks, six executable modes, five clean source-status records, GMP/GMPXX links, compile-only boundary. |
| Runtime | Run `47028457496`, job `143987362277`, event `0d413f13e90569c502a31e143d7b17e50c34dd5e`; terminal job success. Result `15686780617`, ZIP `3552dd2984ef8abfe66644a6d54876c6f6dd0b835801d08bc068f23dbb977acd`, 2236/2236 checks. |
| Comparator | TB213 `15653730204`, ZIP `d3bbea4ccfa3fd213e1ce7f631b99463544b77dd995ad56953eaccecf7bec129`, 2230/2230 checks; 1110 PASS, row 1110 RED. |
| Accepted prefix | TB212 `15588641665`, ZIP `c4ecbb2836d416ba958aeca9938a97ed0145c1f569455585590e46b7f6f4bde2`, 2226/2226 checks, 1109 PASS. |
| Logs | Harness `15685034608`, ZIP `4dfd2655fbf28342c944ce5193279cc22b7d9537d51eeeeebde4122f311aeaae`; wrapper `15686505992`, ZIP `0cbf50be45512fff7806baf7934fd29bd65081171bf98e4a0b641617188b77c9`. Both match terminal mailbox; exact executor and harness SHA; exit 0. |
| Review snapshot | Source/event `9e78ccf4faa6ad58227a7dc59e47397731cc3b02`; run `47043517386`, job `144037606049`, artifact `15690062277`; ZIP `a874210525e834851bd51f3a2365fc43386d6553c525326e56c3e038952d0fd2`, source archive `09687df13ea376eca4d2c6dc4e48b4ceadbbcffe772df6898281556ba4854834`; 6122 checks. Remote compare: 24 ahead, 0 behind, no product/test/build/harness drift. |
| Frozen inputs | Exact manifest `605525381a45a5c2e42babe5b2d6c56b538d2521383bdd5f7b4e82e825259f23`; TSV `606d8c9bba63d6c174d81dcab19fb58d0a8f4eddb1b31e118e6539002d794f22`; deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce`; harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`. All equal to package source. |

Authority: [execution report](Architecture_M6_CP3_TB214_Positive_Weight_Square_Map_Execution_Report_20261203.md), [build record](Architecture_M6_CP3_CB255_P13_Positive_Weight_Square_Map_Code_Build_Record_20261203.md), [definition](Architecture_M6_CP3_DEFN_P13_Region_Lift_Validity_20261203.md), [frozen manifest](gates/Architecture_M6_CP3_CB255_TB214_Positive_Weight_Square_Map_Exact_Manifest.md), [AF1–AF5](Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md). Exact diff SHA-256 `d74a9b0f836f896b66e66a760f74187fa5e4e3b7bb84f2bc45083cd790f07420`; all four postimage Git blob hashes equal the frozen diff and package bytes. No runtime in this review.

## Assessment

All 1114 selector identities, binary/filter pairs, row order, resource commands/exits, raw log hashes, single RUN/OK/PASS and no-skip conditions verified. Unique gated membership disjoint from 81 deferred: 1195. Accepted TB212 1109-row prefix SHA-256 `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132` and TB213 1111-row prefix `7c0c94b7c5bf594a9ede99c9be783470db2eb3201cda2fc4ce7e4a9fe7b1f96b` are byte-identical. The historical TB213 RED remains. Execution boundary: compile/relink/configure/benchmark false; postflight true; no abnormal/missing/skipped/duplicate/control-bad/unexpected-pass/later-positive-red/red-site-bad rows.

1105 unchanged inherited raw logs: 644 exact, 461 equal after N1 (only recognized GoogleTest elapsed-time suffixes); no N2-only or material differences. No N3, stripping or order relaxation. Five named-field receipts satisfy the frozen contract: 1045 free counts 18/21/3/15/3/18/18/20, all maps built; denominator bits 75/46/11/67/10/71/73/45 → 761/413/136/636/49/790/747/391. 1050 full support receipts equal. 1072 pure quads, nonmanifold=0, chi=2, no inversion, degeneracy, T-junction or intersection, no opposed normals. 1083 faces 7270, sharing-vertex pairs 29074; 26385787 pruned + 7954 tested = C(7270,2) − 29074 = 26393741, unprunable faces 0; quad/pair/opposed/validator intersections 2/6/1/3 → 0/0/0/0. No hit lines. 1086 region 1 and 7 free/moved counts 21 and 20 respectively, V/E/F 7272/14540/7270, zero hits; only tested pair count differs. Row 1085 N1-only equality preserves all 11 faces (2337, 2338, 2367, 2397, 6154, 6264, 6266, 6269, 6270, 6271, 6338). Four derived expected raw log hashes before normalization: 1110 `606af4b4bdeabd384fe8863b32a3a8231230c7c2fe1f45b2b70a77efc2da33d0`, 1112 `cf38aff1744d1f4b324211a268a47354f23e57d157d125898487f606b0007cef`, 1113 `6a24404f52b4c0cf9317b2af51e1f01b6fbb66c0dacaa3d3f21d3c87c3481681`, 1114 `8f0405296f6132d89824012466fc886c004d8e9da7a9f5ece638096a12c1d21c`. Each matches under N1. Derive them by substituting exact test names (suite name as applicable) into TB212/1108 and TB213/1097, 1046, 1078.

### Non-vacuity and scope

- 1042 and 1103 PASS, equal logs. In `RegionSquareMap.cpp:266–318`, the exact linear system uses strictly positive source-dependent weights from evaluated double positions converted to GMP rationals; these are not unrounded exact 3D positions. The cancellation-free half-angle branches and rounded positive square root/weight avoid a uniform fallback. The image-orientation certificate remains a parameter-domain check (`:365`), not a lifted-quad certificate.
- 1051 requires unchanged boundary positions after a source-point tamper and typed BoundaryNotConforming. A separate face-point shift beside a free corner must move a free position or give only DegenerateSourceNeighbourhood (`SurfaceCellTracingDisplayTests.cpp:3121–3255`). The old uniform weights would leave positions unchanged. PASS does not identify which accepted branch executed; no separate branch receipt.
- 1085 uses the uniform map control on the same triangulation/boundary with unchanged downstream stages. 1112 uses the product chain, asserts nonempty quads, tested pairs >0 and no quad/pair/opposed hits (`:7205–7221`). The changed geometry, not a deleted assertion, distinguishes the pinned causal intervention. 1086 is not an independent uniform-vs-product control once the product is weighted; retain the paired 1085/1112 evidence.
- 1110 directly calls the strict source-authoritative validator, asserts actual authority use, positive quad count, exact face count, provenance, chart, ordered boundary and feature-rail flags, acceptance and no issues (`:7078–7098`). No optimizer or production dispatcher is run. 1111's F1–F4 typed negative controls remain equal and PASS. The closed hard-feature-free sphere cannot establish hard-feature producer validity.
- 1113 first requires the original map to build, collapses the source face and independently finds the first free-corner triangle with zero exact cross product of evaluated positions; requires the exact typed refusal and triangle, not just failure (`:7227–7287`). 1114 sorts the exact multiset of canonical source points and coordinates, requires free vertices and most face rows to move, and compares equality (`:7292–7351`). It establishes the pinned permutation, not every permutation or a region-owner bijection.

### Cost and carried obligations

All 1114 resource records: max 155.75 s (row 1111), 4294.29 s total, none over 600 s, no timeout marker or 124. Common 1111 rows: wall 1785.94→4214.66 s (+135.99%), CPU 1809.88→4243.15 s. CP2 control rows wall 212.91→269.15 (+26.41%); pre-map prefix 917.72→1165.08 (+26.95%); map onward 868.22→3049.58 (+251.25%). Larger denominators and downstream location are plausible contributors; different uncontrolled hosted runners preclude exclusive attribution. TB214-COST non-stable; later paired controlled cost measurement under a separately authorized resource/capacity definition. No change to time limit, no rerun.

- AF1/AF2 discharged for the pinned pre-optimizer sphere's measured defect; QD1 compression-tail rejection retained, QD2 product intervention supported. No global geometry proof. OO4/RR3 broader scope carried.
- AF3 carried to the lifted-quad certificate DEFN. Production strict rejection still precedes optimizer; no optimizer rescue. Local validity cannot by itself prove pairwise validity across region boundaries.
- AF4 carried: owner confirmation of inversion/intersection not D1-eligible, no weakening; calibrated item-10 thresholds and Certified-vs-D1 decision remain owner-gated before 65D.
- AF5 carries R5(a–e), R5d per-quad lineage/remap (unverified), post-optimizer validator reach, DR3, hard-feature and isolation authority, degraded producer, owner decision. Orientation currency/priority and reference updated; policy wording remains owner-authorized only.
- AC2/SA3/UU1/HH2 global summed production budget, pre-allocation admission, 27-row cost measurement remain open; UU3 discharged for frozen replay only, historical CE4 RED retained; YY4 first authorized harness change and YY5 after 65D; O53/HH1, GG3, O50, O41/switch carried. TB209 historical STOP retained. Stable 67 events/17 categories/50 recurrences, debt1, 81 deferred, CP2 491/491; no new stable event or production/checkpoint promotion.

## Recommendation

NEXT_TURN: M6-CP3-DEFN-P13-REGION-LIFT-CERTIFICATE
Owner: definition only, runtime-free; AF3, DESIGN §4.9 and §6.5.
Authority: Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md; Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md (AF1–AF5); Architecture_M6_CP3_DEFN_P13_Region_Lift_Validity_20261203.md; frozen TB214 gate and package.
Do: define exactly which lifted-quad predicates a region producer can establish on authoritative source points before returning Produced. Census actual intra-quad and non-adjacent intersection/orientation predicates and cross-region obligations, separate parameter-domain positivity from lifted geometry and calibrated quality; define typed Rejected outcomes, scope, bounded work and ownership. Freeze one bounded code/build diff and immutable test gate only if the definition establishes non-vacuous positive and negative witnesses. The positive pinned sphere must remain Produced and pass 1110/1112; a deliberately invalid lift that still has a positive parameter map must reject at its responsible stage with the actual typed reason and offending authority, without relying on a later validator. Distinguish any global pair check not owned by one region; define its owner without assuming local certificates imply global validity.
STOP if the invalid-lift witness cannot reach the named guard, the proposed certificate is vacuous or inferred from parameter positivity, authority or bounded work cannot be established, a frozen inherited change lacks a pre-registered derivation, or a fix requires weakening the strict validator, optimizer rescue, tier choice or production wiring. No new CB until its exact diff and falsifiers are frozen by the DEFN.
Then: CB-256 / TB-EXEC-215 / TB-REV-215 only if the definition authorizes them; retain the subsequent quad-lineage, caller, hard-feature, isolation and degraded-producer sequence. No successor work in TB-REV-214.
Do not: rebuild, relink, run candidates, mutate product/tests/fixtures/TSV/harness, add caller/option field, decide tier, promote CP3/497/D0/H4/V5.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | TB212 and TB213 exact prefix SHA-256 above; selector TSV bytes unchanged. |
| Decisive claims independently re-derived | All four archive manifests, log artifacts, raw ledger/membership/resource rows, five receipt comparisons and four expected logs, pair count and timing, four postimage blobs. |
| Non-vacuity checked | 1051, 1085, 1110–1114 static predicates and observed verdicts above; no general lift or production claim. |
| Prior obligations discharged/carried | AF1/2 pinned; AF3/4/5, QD1/QD2, R5, DR3 and other carried obligations above. |
| Stable accounting | 67/17/50, debt1/deferred81, CP2 491/491; accept exact TB214 gate only. |
| New candidates/obligations recorded | TB214-COST, root cause not established; tracker and successor scope updated. |
| ORIENTATION currency line | TB-REV-214, 2026-12-03 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Gate, current priority and fixture reference updated. Existing pattern retained, no new recurring defect ID. |
| CHANGELOG | Review entry added. |
| ROADMAP | Current gate and definition priority updated; no checkpoint transition. |
| Selector manifest | Accepted frozen gate indexed; no frozen selector or TSV mutation. |
| LESSONS | Existing evidence acceptance and non-vacuity lessons apply; no new general pattern. |
| Consolidation under CLEAN_UP_POLICY | CB254 build folded into volume D3, exact name, hash, original text and recovery commit indexed; TB213 RED and TB212 reference retained. |
| Successor frozen | One definition turn, exact scope/STOP rules above; not started. |
| Turn boundary held | Runtime-free; documentation only; no product/test/fixture/selector/build/harness/workflow mutation. |
| review_check.py boundary | Product/selector path and hash checks PASS. Four local ancestry/baseline-source checks fail because the verified snapshot lacks history; independently remote compare proves rewrite commit `8b7299b43764a6ba3444e5bc774a2f1b65e99731` ancestor (9749 ahead, 0 behind), and exact baseline files have 4/1/0 protected headings, all preserved. No false claim of full local PASS. |
| STATUS lifecycle maintained | Entry 2026-12-03T05:33:23Z; repository showed previous EXEC COMPLETE, so new canonical review entry; final beacon only after verified application and cleanup. |
| Pushed to origin, branch in sync | Verify exact remote patch application and cleanup before publishing COMPLETE; snapshot scratch Git has no origin history. |

Procedure limitations: initial direct document reads preceded exact snapshot verification; complete initial checklist not certified. Local evidence script first masked row 1086 receipt families separately, giving a false script assertion; corrected the mask and re-ran all comparisons. Local snapshot Git required explicit trust of the exact extracted directory; no remote history simulated. Tool ledger incomplete after context compaction. Local document drift audit compared the exact snapshot baseline; policy-protected handoff, orientation and roadmap updates are required by REVIEW_TURN_POLICY and user-authorized review. No implementation or runtime work.
