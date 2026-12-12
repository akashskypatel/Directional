# M6-CP3-TB-REV-253-R1 — Adversarial review and BF-2b boundary decision

Date: 2026-12-10 UTC. **Retain BF-2a acceptance on exact CB294/TB253 scope. Complete the authorized successor DEFN with one bounded implementation: actual A4 canonical-corner source-support binding.** This review and definition execute no Directional runtime and apply no product/test patch. The five prospective successor tests are not runtime evidence.

## 1. Verdict and independent evidence

Origin was fetched before reading project authority. The latest completed review was TB-REV-253, with `M6-CP3-DEFN-P13-A5-CELL-INTERIOR-FAN-VERIFICATION` pending. This continuation independently challenges that verdict and completes the authorized definition; it does not invent a TB-REV-254 before TB254 exists. The active formal lifecycle is the successor DEFN, incorporating this review under the existing DEFN/review cadence.

The [original review](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-253-r1-folded-tb-rev-253-2026-12-10-utc) is correct on its stated elementary uniqueness scope. Original CB294, TB253, TB252, harness and wrapper archives were reopened. The [recomputed evidence](evidence/Architecture_M6_CP3_TB_REV_253_R1_Recomputed_Evidence_20261210.json) records independent hashes, actual logs, inventories and static binary inspection.

| Claim independently checked | Result |
|---|---|
| CB294 immutable implementation | `7a646b59a8535d291a41be10082ccbb7683916bd`; compile run `48472100917`, package `16366288835` |
| TB253 immutable execution | Run `48480620560`, result `16371350957`, harness log `16370882599`, wrapper log `16370832690` |
| Exact selected process outcomes | 127/127 PASS; exact filters/binaries, one RUN/OK/PASSED per process, zero process/resource failure, no skipped/missing case |
| Actual original TB252 comparison | 122/122 normalized bytes equal; 57 raw logs equal; original result `16354933901` |
| Complete non-self checksum coverage | CB294 25/25; TB253 384/384; TB252 369/369; total 778 |
| Immutable inventory | Exact pre/post bytes; 1,736 archived source files agree with Git; package, predecessor and execution-view inventories agree |
| Actual semantic delta | Only `src/pipeline/RemeshPipeline.cpp` +18/-0 and `tests/SurfaceCellTransitionQuotientTests.cpp` +447/-0 |
| Static test coverage | One compiled test body for every selected identity, 127/127; no test/discovery binary executed in this review |
| Frozen patch | SHA256 `b70ecf72d981af65e45893c1ff0638b5f2dabe6b50e6d9ca002765b42f949b29`; independent forward/reverse replay reproduces exact Git pre/postimages and unchanged inherited test prefix |

The current 27,614-byte selector has SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`. Its header plus 122-row prefix is exactly the original 26,656-byte TB252 selector, SHA256 `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`. Distribution is 66 API / 10 completion / 51 producer. All 127 actual TB253 logs were independently normalized for successor inheritance; the ordered `row<TAB>normalized_sha256<LF>` digest is `26e00d8f4ba712e1d4986153a5c599498ed324aebbfa3c0b6a38ab87b4f430e4`. This includes the five rows that had no fabricated byte predictions in TB253.

Archive SHA256 values are CB294 `49aed08b7d2a649b4a87c0083f06f9b320589b6a13c51e2f94d0601646fd4bb9`, TB253 `bc01bc053c08830e8024dc523950c094120405bf7f9098e5d7b50140615472a4`, and TB252 `fe1afa0f4675dfe3f9189d3380d98530c8ddaf493ef38b99c112323094146379`. Current inventory SHA256 is `4a085103f45ebfd2324a6542434baf6eb9a704f1185aafb977df8ed58dde0a68`; source tar SHA256 is `aa89be189af144af12dd0df2d9fdd1b40830312fde362223584e27536d27d6f0`.

Evidence limits are retained. ZIP entries lacking mode metadata do not supply an independent complete ZIP-mode proof. Static ELF inspection observes GMP on all three selected binaries and GMPXX on API/producer; the packaged generated GMP/GMPXX command is for the authority-kernel target, not a completion-specific observed command. No extra per-target command claim is made. Build success and these linkage observations do not expand runtime acceptance.

## 2. Code and test adjudication of BF-2a

At the pinned source, `RemeshPipeline.cpp:8540–8562` creates a fresh `std::set<SourceFaceTopologyKey>` for each occurrence after every earlier whole refusal partition and before A6. It compares the complete typed three-vertex face key, reports one finding per affected occurrence, continues through all occurrences and never sorts, deduplicates or repairs submitted vectors. The existing finalizer gives deterministic full findings. Genuine distinct faces, shared sheet/chart ordinals and face reuse across different occurrences stay legal.

The five tests distinguish authentic duplicate binding, nonadjacent repetition, multiple copies, multiple affected occurrences, genuine distinct-face and multi-sheet positives, source-row permutation and earlier complete refusal priority. Removing the new predicate leaves the isolated authentic duplicate accepted by the old consumed-input path; that is a static counterfactual, not an executed mutant. Complete binding-tuple equality is extensionally equivalent after existing authentication on these witnesses; no fictional test is claimed to distinguish equivalent predicates. The separately carried mixed-component later-binding runtime witness remains unproved.

No code defect in this elementary predicate warrants withdrawing BF-2a. The important remaining defects concern additional independent conjuncts that its test scope deliberately does not establish.

## 3. Substantive findings and architectural realignment

### BF-2b-1 / P1 — Actual cell ownership does not bind the actual canonical corner's support

BF-1 authenticates the actual A4 cell domain and region. A8 then authenticates an A5 occurrence's point against that occurrence's submitted support. It never reads `phaseFront.cells()[...].corners[role]`. Two internally consistent downstream copies therefore do not establish which actual A4 source entity owns that canonical corner.

A decisive static falsifier is available without inventing an A5 product: start with genuinely produced square A4/A5/A6/A7, copy the A4 draft, replace one actual corner with a different-support genuine donor corner, and republish the draft through `SurfacePhaseFrontProduct::make`, leaving A5/A6/A7 unchanged. The factory's cell loop (`SurfaceCellTracing.cpp:10784–10798`) checks unique IDs and valid regions, and its body never reads cell corner payloads. All old A8-consumed inputs remain equal, so the old acceptance decision remains equal. Rotating the four actual corner records additionally preserves the cell's support multiset while changing its role binding.

The altered A4 is **diagnostic tampering of an input derived from a genuine baseline**, not a valid regenerated producer output. The independent verifier must detect that boundary mismatch. The successor exact patch adds only this reader: resolve each actual A4 corner through the existing shared source-support kernel and compare the resulting complete typed entity with its corresponding A5 occurrence. It reads A5 IDs only as previously authenticated lookup keys. No producer rerun, world-space comparison, new cache or second authority is introduced.

**Critical scope:** `SourceSupport` identifies a vertex, edge or face; it carries no point parameter. Equal source-edge or source-face support does not prove equal points. This slice neither establishes exact point coincidence nor closes BG-1. The existing support kernel and RA-9 tolerance remain unchanged; exactness describes typed-entity equality under that kernel, not a new exact barycentric classifier.

### BF-2b-2 / P1 — Actual incoming/outgoing anchors are not independently authenticated

A8 never reads A5 `directedSideAuthority`. Using that submitted vector alone as the expected endpoint of another submitted vector would leave the missing A4 binding unchecked. Actual immutable A4 already publishes `boundaryPaths`, `corners` and `orientationValidated`; a later independent endpoint slice must check the first positive outgoing and last positive incoming segment and the RA-1 interior face for edge-collinear spans against those actual paths and A0 source winding/region/barriers.

A cleared actual A4 boundary path, with unchanged accepted downstream records, illustrates the missing reader statically. The correction is separately scoped because positive-length selection, collinear winding, source boundaries and hard rails have distinct semantics and falsifiers. Current producer positivity uses reconstructed position `squaredNorm()==0`; a different exact barycentric predicate must not be substituted silently. Source-coordinate binding remains BG-1-owned.

### BF-2b-3 / P1 — Unique authenticated faces do not prove order, coverage or exact directed seams

On a genuine ordinary-square multi-face occurrence whose bindings share a sheet and have no isolation transitions, omitting one binding while retaining a nonempty sequence preserves the current predicates. Reversing the sequence does too. BF-2a checks uniqueness only, and no later A8 partition consumes the ordered fan. On the genuine split-square, deleting its wedge-isolation list is vacuous under the current per-entry check; duplicating an authentic transition also passes that check, and swapping from/to passes its unordered sheet-pair comparison (`RemeshPipeline.cpp:8371–8401`). These are static counterexamples, not newly executed REDs.

Future independent fan verification must use authenticated actual support and endpoint anchors. It can check submitted consecutive pairs against elementary A0 oriented adjacency, retaining uniqueness and exact endpoints, without constructing a replacement route. Face-interior support is a singleton; edge support is restricted to actual incident faces; vertex support follows the source-winding predecessor-edge incidence within the owning region/component and cannot cross a hard rail. The same-face endpoint convention and accepted A4 interior premise must be explicit, not inferred from endpoint equality alone.

RA-8's orientation distinction must survive the implementation: **bindings run outgoing → incoming; isolation evidence runs incoming → outgoing.** A5 reverses both crossing order and each transition direction (`RemeshPipeline.cpp:4668–4672`). The complete inventory check must account for that reverse orientation. It must reject missing, extra, duplicate, reversed and foreign seam evidence without changing the submitted vector.

The existing two-face squares cannot prove a disconnected sequence of three or more distinct faces. A real sufficiently large accepted fan is a prerequisite of that later slice's exact freeze. No synthetic multi-face positive, skip or hypothetical constructor is substituted here. Full oriented-fan and exact seam-inventory changes remain separate bounded definitions and CB/TB/REV sequences.

## 4. Completed successor definition and acceptance trajectory

The [BF-2b definition](Architecture_M6_CP3_DEFN_P13_A5_Cell_Interior_Fan_Verification_20261210.md) freezes the first independent correction, its exact unapplied two-path patch, five appended tests, complete refusal partition, prospective 132-case manifest and all 127 actual inherited predictions. The first correction is independently useful even though later fan obligations remain open. This follows the existing lessons **Freeze what is decided; name the rest as its own turn** and **Split a patch at the stage boundary**.

Only `M6-CP3-CB-295-P13-A5-A4-CORNER-SUPPORT-BINDING` is immediately authorized for the Implementation Agent. It applies the exact patch and compiles/packages three GMP-backed targets without runtime. It is followed by immutable `M6-CP3-TB-EXEC-254`, then independent `M6-CP3-TB-REV-254`. Side-anchor, fan and seam work is not folded into CB295. The [handoff](Future_Chat_Session_Handoff.md) and [TODO](../../TODO.md) contain the same exact NEXT_TURN and sequence.

BF-2a is accepted; BF-2b-1 is defined, unimplemented and unexecuted. BF-2b-2/3 and exact seam inventory remain open. BF-1, BE-1, BE-2a, BE-2b and BD-1 retain only their frozen scopes; ISO-1 remains early refusal, not mesh-stage sheet isolation. BG-1 source extent/coordinates, BE-3a lineage unions, BE-3b actual A6 equivalence then A7 projection, BE-4 vertex/quad publication and BE-5 eligibility retain separate owners. No single-region/component-per-quotient rule or representative-face identity is authorized.

Also carried unchanged with their existing owners: BD-3/5, BC-1/2/3, BB/BA/AZ, AX-2, HF-2/CA-6b, ISO-2, AU-4/65D, AU-5, AW-1, CA-4b/5a/6a, H/V, R5d, D7/D11, HH1/HH2, AN-4/TB221 row1134, resource/precision, production insertion, route B/QR5, four quality failures, CH3 B, OO4/RR3, YY4/YY5, AC2/SA3/UU1, O53/HH1, GG3, Vase, O50, O41/switch and M7. Their exact dispositions remain in the tracker and task index; this review does not weaken or silently close them.

Membership **1215**; accepted CP2 **491/491**; TB220 last strict accepted gate **1127/1127**; TB221 prospective; stable **67 events / 17 categories / 50 recurrences**, debt **1**, deferred **81**; historical TB213 RED retained; route B open; production **accepted=false**. There is no new executed regression, full-gate acceptance, registration, checkpoint promotion or production claim. The new support/anchor/fan counterexamples refine an existing P1 verification obligation; they are not accepted-green losses.

## Review closeout

| Duty | Answer |
|---|---|
| Accepted selector prefix re-hashed | Original TB253 127-row SHA256 `776e7380071859882aa66065a0992f60730cc6c582283db0806283e10eeb55cd`; original TB252 122-row prefix `e7827c35e513d29f8705448e7bbee1de836a01e3421bb6ccf8bbb4d6f0af537e`; neither is registered full gate. |
| Decisive claims independently re-derived | Original five archives, 778 checksums, all 127 exact outcomes, 122 actual predecessor byte comparisons, source/immutable inventories, exact patch replay and 127 static symbols. |
| Non-vacuity checked | BF-2a's five genuine runtime controls retained; static actual-A4 corner falsifier and precisely classified prospective negatives/positives frozen for CB295. No runtime-mutant claim. |
| Prior obligations discharged/carried | BF-2a retained only; BF-2b split and all named obligations above carried with owners. |
| Stable accounting | 67/17/50, debt1/deferred81; membership1215; CP2 491/491; TB220 strict1127/1127; no promotion. |
| New candidates/obligations recorded | BF-2b actual corner, endpoint and directed-fan/seam gaps refined in tracker; static, no new stable event. |
| ORIENTATION currency line | TB-REV-253-R1 and successor DEFN, 2026-12-10 UTC. |
| ORIENTATION §3 / §4 / §7 / §8 | Current scoped acceptance and next implementation updated in place; prospective witness state and new instance of existing owner-binding pattern recorded in reference. |
| CHANGELOG | One combined adversarial-review/successor-definition entry. |
| ROADMAP | Checked; no checkpoint or production-readiness transition, no new milestone claim. |
| Selector manifest | Registered selectors unchanged; prospective scoped 132-case manifest and inherited predictions separately frozen. |
| LESSONS | Existing single-owner, independent-derivation, exact finding, frozen-patch and bounded-definition lessons applied; no duplicate lesson. |
| Consolidation under CLEAN_UP_POLICY | Original TB-REV-253 preserved verbatim in D3 with byte hash, recovery commit and folded index; current runtime/build/frozen authorities retained. |
| Successor frozen | Only CB-295-P13-A5-A4-CORNER-SUPPORT-BINDING; exact patch/tests/inheritance and stop rules in completed definition and manifest. |
| Turn boundary held | Runtime-free; no product/test/fixture/build/registered-selector mutation; prospective patch only. |
| review_check.py boundary | PASS: no product/test/fixture/build/registered-selector mutation; all durable sections preserved. |
| Documentation drift audit | Zero errors. Protected-document edits are authorized by the user's explicit alignment/DEFN/handoff request and changes authorization; pre-existing handoff/ROADMAP size warnings do not change authority. Original review and consumed assignment preserved verbatim; no broken live links. |
| STATUS lifecycle maintained | Canonical successor DEFN entry and final completion via direct GitHub connector; exact CB295 successor at completion. |
| Pushed to origin, branch in sync | The final direct canonical STATUS COMPLETE beacon is the publication receipt after the configured-ref documentation push; its named successor is CB295. Final local/remote equality is verified at that head. |
