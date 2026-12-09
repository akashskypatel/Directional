# M6-CP3-TB-REV-250 — independent A5 chart-binding verification review

2026-12-09 UTC. **BE-2a accepted only on the exact frozen chart-binding and actual PhaseFront input scope.** No new runtime or product mutation, registration, activation, promotion or full gate.

## Independently recomputed authority

Original archives reopened, exact ZIP and non-self manifest SHA-256 coverage recomputed:
| Artifact | ZIP SHA-256 | Manifest SHA-256 / count |
|---|---|---|
| CB291 package [16309123562](https://github.com/akashskypatel/Directional/actions/runs/48356611338/artifacts/16309123562) | fdf097a808eef8ee2665c5814dc74bb5dffbb442bcac7888ad3455fc3f853a89 | adeed7508847c00c3c195ee924fe5d3e87d9382cd8a2fb8a9faeb5bae6fd233d / 25 |
| TB250 result [16320565125](https://github.com/akashskypatel/Directional/actions/runs/48370421588/artifacts/16320565125) | 48a0ff6ddb6e5c296841ca58767de22fd6563786a90f5e8279dac6b7fc94b7ba | 4e8120490b2f9ef7db706bf33fd6bb5464e07b58a72df15fd72787b4350ed76d / 339 |
| Actual TB249 result [16241733867](https://github.com/akashskypatel/Directional/actions/runs/48213697563/artifacts/16241733867) | 2a7feff1a6b23fede7b752d041ca6ef73dfa816d5623fc2e2107aea7f4287b8d | fb976b2b47ed4f1957220f0b47801d4e1a7c7c03d9d71f57a9b093ebcd8ab47c / 304 |

Source `7b444d8b3283d7fd9bcd78432930584012ffc295`, executor `b339e209ddfdba9ac50a722feca6a5bec13e29d0`, run 48370421588, event 1e09eeadb16688d2ba505bd044a5136f210c8ea9. Source tar SHA-256 1be1bdf28f041fc8afc76d44f8108b0c939ea2a874f1c7fde5c8f04a6370b90f, PAX commit matches; every one of 1,709 source file hashes/sizes equals inventory. Pre/post inventory JSON byte-identical SHA-256 33d8b8ec3ae2b981ced2fe654b3576bb4e99805ca57b427781151bf71ba84344. Relative to prior TB249 immutable inventory, 530 non-agent/non-lifecycle paths have precisely two content changes. Live Git trees: 533 semantic entries including three gitlinks unchanged from packaged source. Exact 18,873-byte frozen patch SHA-256 e2a241d6f4355e030584536fb496e72be1bda333f2ee5394e495285a340a959a; reverse application on scratch copies reproduces preimages fea148efe09777edc070e3fb8742b4b5449b43f7 and ca2da5a71ba1cd4eb9d2050db2f246b72bdeb000, archived postimages aa674874a98ab92a6a6e872510b51037c640eb21 and 3aaf4a6eed269acd372e1012db324aa306200ee8. Old helper forwarding only correction; other old assertions and fixtures retained.

Selector 25,003 B SHA-256 f0f0d8992d5c8da04fcaa2d606dde1daccbd1ad371ecdcbdc28c1d667d19d41f, complete 23,465 B TB249 prefix exact SHA-256 0e7936be3e42056f14cc29d8a11e4957043ff1b33dd44ffdbaabff05dadf69e6. 113 unique sequential filters/identities/binaries independently matched ledger, exact raw RUN/OK/PASSED and both exits zero; 66 API/10 completion/37 producer. All 105 actual prior raw logs normalized with frozen CRLF and timing rules equal current normalized bytes and prediction bytes; rows106–113 unpredicted, all PASS. Verified GNU resource exit/RSS records; sum wall 1003.53 s, max RSS 106752 KiB, no timing attribution. Row82 exact torus receipt and normalized SHA-256 bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5 retained, early refusal only. Preflight/postflight/complete_slice/valid_execution true; no skips, RED, errors, cutoff or mutation flags. No accepted-green loss.

## Architectural verdict and non-vacuity

At RemeshPipeline.cpp:8293–8405 A8 constructs one source-bound graph after indexing, resolves every eligible wedge binding's canonical face through A0, asks chart(row), and compares full SourceProjectionChart (chart ID AND canonical face; SurfaceCellOwnership.h:122–137). Unavailable/absent chart is fail-closed for reached bindings; static only, not a new measured unavailability witness. Support/sheet/region refusals continue; isolation finding-count comparison is per occurrence and preserves earlier refusal priority. One exact A5 / SourceIncidenceMismatch / a5:wedge-chart-owner finding at cell and occurrence, absent unrelated fields. No representative-point/placement-face rule or single chart/region across a quotient. Producer at 3958–3960 uses actual PhaseFront features; wrapper 9141–9168 forwards explicit inputs; adapter 9313–9316 equality guard and 9348–9351 A6 overload choice preserved; 9452–9454 always forwards actual PhaseFront features, including null optional-pointer public/diagnostic routes.

| Row | Discriminating assertion and limit |
|---|---|
| 109 | Verified real hard-rail baseline, two actual charts; change first binding ID only to other existing and constructible-but-absent ID. Exact singleton locus, storage reversal. Removing check or accepting constructibility fails. |
| 110 | Real square; different actual face within same owner, keep chart ID and binding face/sheet. Exact singleton finding defeats ID-only predicate. |
| 111 | Actual split-isolation occurrence has >=2 bindings and sheets; valid prefix and original chart/sheet/region evidence, corrupt last binding. First-binding-only check fails. |
| 112 | Reverse both real source rows, same geometry; rebuild real products, require nonempty/multi-face wedges, one-chart typed oracle and support/region/chart multisets with multiplicity. Not full occurrence/quotient or multi-region permutation. |
| 113 | Independent literal 2x4 triangle sets and actual two hard edges; same connected source component, sorted typed members predict chart order, both charts consumed. Exact direct graph tally 1/8/16; empty features exact sorted nonempty failure set, public and diagnostic verified positives/equal mesh. Old empty-feature fallback or no chart check fails. Direct-only graph tally, not general graph proof. |

Rows106–108 existing relation-barrier/periodic/earlier-diagnostic controls pass. Five new tests discriminate frozen defect. Counterfactuals are static; no mutant execution claimed. Earlier refusal precedence established by code and inherited controls, not new simultaneous-fault matrix.

## Remaining BE-2b and prior obligations

A5 producer requires every wedge binding in one component and publishes full sorted unique typed member vector (4063–4087,4639–4678; SourceChartTransitions.h:60–80,638–661). A8 does not read occurrence chartComponent at this incidence boundary; A7 embedding (7518–7541) checks nonempty/valid and aggregates member source-component IDs, not exact graph component. A6 selected path projection may copy/compare fields without proving ownership. Authentic other chart in same source component or nonempty truncated member vector can preserve the earlier A5 binding predicates. Do not claim arbitrary malformed records survive all later A6/A7 checks. BE-2b is a carried static defect, not observed new runtime RED. [Assignment](Architecture_M6_CP3_TB_REV_250_BE2b_Component_Identity_Definition_Assignment_20261209.md) freezes the one next definition, exact component membership and every-binding checks, required negative and positive premises and refusal priority; no implementation authority. Reject representative-face, ordinal/hash, sorting/repair, and first-member shortcuts; avoid repeated full-vector work per binding.

BE-2a discharged only on exact scope. BE-1/BD-1/BC-1/ISO-1 scoped prior acceptances retained; ISO-1 early refusal only. BE-2b, BF-1/BF-2, BE-3a/3b, BE-4/BD-2, BE-5/BD-4, BD-3/5, BC-2/3, BB/BA/AZ, AX-2, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a/6b, H/V, R5d, D7, D11, HH1/HH2, HF-2, ISO-2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality REDs, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50 and O41/switch retain existing evidence and separate owners. M7 distinct. BF-1 actual A4 owner and BF-2 uniqueness/full fan must precede typed publication; BE-3 exact lineage and A6 equivalence/A7 projection remain distinct. HF-2 not proved universal ISO prerequisite. Membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED; route B open; production accepted=false. No checkpoint move.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Exact selector and 105-row prefix hashes above; all 105 actual inherited logs rederived. |
| Decisive claims independently re-derived | Three original archives, exact manifests, raw identities/exits/resources, 1,709 source records and live 533 semantic entries, both patch pre/post. |
| Non-vacuity checked | Five new tests and three controls; static counterfactuals/limits above. |
| Prior obligations discharged/carried | BE-2a scoped discharge; explicit retained IDs and owners above. |
| Stable accounting | Membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED; route B open; production accepted=false. |
| New candidates/obligations recorded | No new observed regression; BE-2b carried and bounded in tracker. |
| ORIENTATION currency line | TB-REV-250, 2026-12-09 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Scope updated, fixtures and defect history updated in orientation reference, BE-2b priority, prior BE-1/BE-2a discharged. |
| CHANGELOG | Entry prepended, historic evidence links reconciled. |
| ROADMAP | Checked, no checkpoint/milestone move, no edit. |
| Selector manifest | n/a; no required-green registration or selector change. |
| LESSONS | Existing single producing authority, structural partition/relation assertions, actual executed path lessons; no duplicate. |
| Consolidation under CLEAN_UP_POLICY | Superseded CB290 and TB249 reports retained verbatim in volume D3; exact preimages indexed, live links repaired; current CB291/TB250 retained. |
| Successor frozen | Exactly one `M6-CP3-DEFN-P13-A5-CHART-COMPONENT-IDENTITY`, definition only; falsifiers/STOP in assignment and identical next-turn block in TODO/handoff. |
| Turn boundary held | Runtime-free, no product/test/fixture/build/selector mutation. |
| review_check.py boundary | Invoked on source archive, four history-dependent FAILs because no local git history; not claimed script PASS. Connector independently verifies genuine baseline 8b7299b43764a6ba3444e5bc774a2f1b65e99731 ancestor, all 4 handoff and 1 orientation protected headings retained, tracker baseline has none, code/selector tree identity. |
| Documentation drift audit | Original archive script 0 errors/2 existing budget warnings; candidate exact live-text/tree equivalent structural/policy/link/next-turn/budget checks 0 errors, 2 warnings (handoff and ROADMAP exceed budgets). No protected policy/normative edits or local Git checkout claimed. |
| STATUS lifecycle maintained | Entry 2026-12-09T18:52:18Z, latest resume 2026-12-09T20:29:18Z; final direct COMPLETE beacon after durable docs, exact successor above. |
| Pushed to origin, branch in sync | Direct connector expected-head publication and remote tree/ref verification; no local git clone or git status -sb claimed. |

No temporary repository state or new Directional execution.
