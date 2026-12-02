# M6-CP3-TB-REV-211 — independent review (2026-12-02 UTC)

## Situation

Accept the frozen 1105-row test gate and the isolated DR4 outcome classifier. No project runtime executed during review. No production or checkpoint promotion; no successor work begun.

## Background — immutable authority

| Item | Exact identity |
|---|---|
| Candidate | 15567105363; source `ef60317247e41edc5a3fe682f5cdfb7571ef2b0f`; ZIP `abc5302ae68f6beb303c4725f1b9974f84a036dd011d20e6ff07d4164edc0b05`; 28/28 checks, eight GMP/GMPXX targets, compile only |
| Reference | 15541791880; ZIP `f1f89fff722c86539977fca39250f9d4d825cba27c4fbd2289ace90e88f3146a`; 2212/2212 checks |
| Result | 15570169891; ZIP `a60eccc1d96e28a24c26e984b8ca0b5c97fbc09d3331a72518d1368533351013`; 2218/2218 checks |
| Run | 46804100946, job 143197863364, event `2a6344d898bf1248db761e6ef8e4e1f478f6a9e9`; runtime job succeeded, compile skipped |
| Exact manifest | `cca510ab219e52bfee2025c0d203f59dc3ab6b15b1d9bab52667ee700e98052f` |
| Gate / prior prefix | `3a823d6e3369dbe900ac6996f91848788eca27a9610d5be020fd1ba70e8b0344` / `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76` |
| Deferred / harness | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` / `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| Independent comparison TSV | `070e911ddee4ca5a7e61e823931089858ce2ceccae0345ac26023fad1cb491c7` |
| Review snapshot | `98fcc508c9f548680a1d6640e7066466cc0315ab`; run 46821508400, artifact 15575993518, ZIP `5d0c3b1f9982059e4f99b1574022c8ae0eff9d3db059ed64ff7f86b940477aa9`; 6101/6101 checks |

## Assessment

Independent read-only parser checked exact inventories, all 1105 row identities, raw hashes, filter/RUN/OK/PASS records, resource commands and exits, ordered CASE receipts and membership; the same ledger/log checks passed for the 1102 reference rows. The 1102-row prefix is byte-identical; 1186 unique members = 1105 gated + 81 deferred. 593 exact and 509 N1-only inherited comparisons; three new N1-only comparisons. N1 removes only GoogleTest elapsed-time fields. N2 (CRLF to LF) was not needed; no N3, stripping or reordering. Independently derived 1103/1104 from TB210 row 1101 by replacing three name occurrences and removing exactly the 334-line fixture block, hash `cdd9197fa7caaa6e0b0ed5bb2a95a0b44a06510901b9454734712a21d40fc64a`. Row 1105 retains that block once and changes only the name. All expected logs match under N1. Negative controls preserve non-GoogleTest elapsed text and name differences. Four exact source postimages match both compile archive and review snapshot; frozen diff `3a82dedd972e197680ef00a9e0998a81bbe67258e24dada0c11a13f67cff5c0a` reverses to all four expected preimages and reapplies. Removal of full-line comments yields identical admission source before and after. AC2 comment correction is discharged only; no arithmetic or general resource-bound change.

| Row | Independent scope and falsifier |
|---|---|
| 1103 | Tests enumerate each 8-bit failure-name enum over all 256 values, excluding the unknown sentinel, and compare exact expected name lists. Chain literals input-mismatch, count-overflow and mesh-unavailable are separately enumerated. Eight domain declines in three stages; all others rejected. Wrong stage, reason, region, extra enum name, missing decline or false decline can fail. The test does not automatically discover new direct chain literals; static census verifies those three current literals. |
| 1104 | Four admission stages times three reasons, plus synthetic admission with domain-decline text. Wrong classification, lost admission payload, reason, stage or spurious region fails. |
| 1105 | Real pinned sphere budget covering first three stages refuses the fourth: Rejected, Seams, SeamsAndMesh/BudgetExceeded. This is a real chain refusal, not a caller or a proof of peak storage. |

`RegionQuadMeshChain.cpp:70–97` constructs Rejected with original stage, reason, region and admission before checking the exact stage/name pairs. Admission presence or null reason returns Rejected. Empty/unlisted text and unlisted stages also default to Rejected; the latter two are static conclusions, not dedicated runtime cases. The eight NotApplicable pairs agree exactly with DR4: CornerSides unsupported-arc-kind, unsupported-contact-node, turning-not-four-quarter-turns; Triangulation no-corner-sides; Discs outside-construction-domain, odd-boundary, non-positive-side, side-beyond-size-bound. All other emitted reasons reject. Static audit of run.failed and refused_by_admission establishes literal coverage and preservation for current producers. A future unlisted emitted reason is a review STOP, even though the runtime default rejects. The reason pointer borrows producer storage; current producer names are static and test strings live through the comparison. A future caller must not retain a dangling reason pointer. No caller, option field or production dispatch claim. DR1–DR3, DR5–DR6 integration remains open.

1105/1105 independently accepted for the frozen test gate only; 593 exact, 512 N1-only, zero additional N1/N2 or unequal logs; membership 1186 (81 deferred). DR4 classifier and AC2 comment correction accepted on the isolated scope. TB209 STOP and historical CE4 RED retained. UU3 discharged on the frozen replay scope only. CP2 491/491; stable 67/17/50, debt1/deferred81. No CP3/497/D0/H4/V5 or production promotion. Owner Certified-vs-D1 PENDING before the flip. WW2, AC2/SA3/UU1/HH2 production-wide bounds/preflight, YY4/YY5, OO4/RR3, O50, O53/HH1, GG3, Vase and O41/switch carried; B1 held, B2 unmeasured, J6 not exercised. TB199-KK2 pinned only. AB2–AB3 accepted only on existing chain logical-record model. No new stable event or accepted-green loss.

## Recommendation

NEXT_TURN: M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE
Owner: definition only; runtime-free.
Authority: Architecture_M6_CP3_TB_REV_211_Dispatch_Outcome_Classifier_Independent_Review_20261202.md; Architecture_M6_CP3_DEFN_P13_Dispatch_Option_Off_Caller_Blocker_Resolution_20261201.md (DR6); DESIGN.md §6.5 and §5.3.
Do: Define the exact mapping from assembled-complex vertex origins to outputVertexProvenance and lineage consumed by RemeshPipeline.cpp. Specify source-owned identity, component/region ownership, and cardinality. Freeze a bounded implementation and immutable test gate only after proving a valid mapping; include positive and negative provenance/lineage witnesses and preserve the accepted gate prefix and option-off behavior.
STOP: No exact mapping exists; missing, duplicate, ambiguous or cross-component origins; a fabricated provenance record; a witness that cannot fail when its mapping is wrong; an unfrozen source or gate. No caller, option field, product mutation, compile, runtime or tier decision in this DEFN.
Then: its CB/TB/REV -> DEFN-P13-DISPATCH-COMPONENT-CALLER (+CB/TB/REV) -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: change dispatch/veto/phi/budget/admission arithmetic, weaken tests/validator, promote CP3/497/D0/H4/V5.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact 1102-row prefix above; selectors unchanged. |
| Decisive claims independently re-derived | All inventories, row verdicts/logs/receipts, membership, expected output, source postimages and comment-only diff. |
| Non-vacuity checked | Three rows and static scope above. |
| Prior obligations discharged/carried | DR4 isolated classifier and AC2 comment corrected; production obligations above remain. |
| Stable accounting | 67/17/50; debt1/deferred81; CP2 491/491. |
| New candidates/obligations recorded | No observed new regression. Future caller must preserve reason lifetime and reject unlisted emitted reason at review; tracker updated. |
| ORIENTATION currency line | TB-REV-211, 2026-12-02 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | §3 and §7 updated; §4 no production witness change; §8 no new defect pattern. |
| CHANGELOG | Entry added. |
| ROADMAP | Gate and priority updated; checkpoint unchanged. |
| Selector manifest | Acceptance indexed; no selector bytes changed. |
| LESSONS | Existing gate-membership and non-vacuity lessons apply; no new number. |
| Consolidation under CLEAN_UP_POLICY | CB-251 build report preserved verbatim in volume D3, indexed; live links repaired. TB210 reference retained. |
| Successor frozen | `M6-CP3-DEFN-P13-CHAIN-MESH-PROVENANCE`; scope and falsifiers above; not started. |
| Turn boundary held | Runtime-free; documentation only. |
| review_check.py boundary | Product and selector checks PASS against verified snapshot. Historical rewrite-base ancestry and three durable preimages FAIL locally because snapshot has no remote Git history. Separate exact GitHub compare proves ancestry of `8b7299b43764a6ba3444e5bc774a2f1b65e99731`; all protected headings from its three fetched preimages remain present. Local checker history limitation retained. Drift audit: 0 errors, 1 roadmap size warning (16212 B). |
| STATUS lifecycle maintained | Entry 2026-12-02T06:01:17Z; final COMPLETE conditional on verified publication and cleanup. |
| Pushed to origin, branch in sync | Apply/push PASS, run 46823095069, result 15576202598, log 15576945681, exact 11 documentation paths verified. Owner Drive deletion PASS. Cleanup PASS, run 46823330710, result 15576161278, remote branch head matches cleanup receipt. Snapshot-only local Git is not origin history. |
