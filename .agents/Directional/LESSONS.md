# Durable Lessons — DURABLE, DO NOT DELETE

This document records **reusable failure-derived engineering lessons**, not an execution log, status tracker, or collection of checkpoint narratives. Read the relevant section before planning a correction, writing a fixture or oracle, modifying authority/representation, defining a gate, or interpreting its result. These lessons supplement, but do not replace, the current frozen definitions, architecture, retention, workflow, and test contracts. Do not treat an example or prior result as proof of a new case.

**Cite a section and bold lesson title, never an ordinal.** Numbered historical entries were not stable identifiers; numbers were reused and changed as new lessons were inserted.

**Provenance and consolidation scope.** The [complete pre-consolidation LESSONS.md at commit 0314572f](https://github.com/akashskypatel/Directional/blob/0314572f256b05e9a65a2bafde4875a819a9a6a8/.agents/Directional/LESSONS.md) retains the full M0–M6 incident descriptions, derivations, counterexamples, former ordinals, reviews, and artifact references. This user-authorized consolidation removes repeated narratives and turns one-off failures into general rules; it does **not** erase that history or supersede independently frozen authority. For an exact historical claim, consult that version and its owning report rather than inferring details from a condensed rule.

## Evidence, acceptance, and scope

- **Compile, runtime, and acceptance are independent evidence.** A compiled or packaged source can be
  incomplete or wrong. A workflow trigger or control-plane/documentation commit is not execution
  evidence; a successful build is not a semantic gate. Record exact semantic source, packaged binaries,
  run/artifact identities and hashes, executed cases, verdicts, exclusions, and immutable postflight
  before claiming a result. A package lacking a selector-owning executable cannot execute that selector.
- **Prove that the requested tests actually ran.** Process exit zero, a green subset, or a suite name
  cannot establish selected-case coverage. Verify nonzero selection, exact selected identities and
  owning binaries, completed versus missing counts, execution view, and whether assertions actually
  inspected returned products. An unconditional success or discarded output may be an intentional smoke
  test, but must not be credited as behavioral coverage.
- **Assert gate identity uniqueness when preparing a manifest.** A duplicated identity makes the selected set ambiguous and invalidates the whole execution, not only the duplicated row. TB202's row 1063 duplicated an identity and forced CB-233R and TB202R. Check every identity column for uniqueness before freezing the manifest hash.
- **Separate historical baselines, candidates, regressions, and accepted gates.** A red candidate is not
  a newly introduced regression without the exact accepted-predecessor comparison. A re-proof stop
  identifies when the problem was detected, not necessarily when it was introduced. Keep inherited reds
  visible and non-gating until independently repaired; never shrink, rename, reclassify, or silently
  replace frozen selectors to obtain green.
- **Gate membership is the proof boundary.** A passing audit means the listed surface was checked, not
  that omitted families are absent. Reconcile every written obligation to an actually selected test
  identity and required binary before freezing. When extending a selector, append without changing
  accepted prefixes; verify historical hashes against the exact independent accepted files. State the
  uncovered products, stages, branches, witnesses, and cases alongside every pass.
- **Claims need their exact evidentiary owner.** An input/problem digest binds inputs, not outputs; a
  pass/fail ledger digest binds verdicts, not failure semantics. Compare output structural evidence
  separately. Use full validated digests or reference the authoritative file plus a reproducible
  derivation—never an abbreviated digest masquerading as a complete value.
- **A red does not cancel every independent observation.** Preserve admissible facts established before
  an unrelated terminal rejection (producer reached, control passed, field actually published), while
  clearly withholding acceptance. Conversely, clearing one guard merely exposes previously unexecuted
  downstream obligations; their status remains unproven until reached.
- **A claim about production must be observed in production.** The existence of a fixture, enum
  alternative, type, test name, public interface, or declaration does not establish that production
  constructs the product or emits that case. Enumerate call sites and emitting paths; demonstrate
  reachability through the real entry point and owning stage before crediting an end-to-end assertion.
- **Check evidence chronology and scope.** Prior accepted evidence does not automatically discharge a
  subsequently introduced obligation. Distinguish exact source, execution environment, fixture class,
  witness-specific assumptions, and stage ownership. Never promote a theorem established on one
  genus/topology or a single successful instance to another without proving its premises.
- **An unchanged test that turns RED is not by itself a production regression.** Before labeling it,
  check whether a deliberate contract change made the fixture's inputs insufficient (RA-92.4: the
  curved-disk fixture predated the factory's rail-provenance rule).

## Witnesses, tests, and independent oracles

- **A witness must be capable of falsifying its assertion.** Establish preconditions from the witness's
  actual geometry, topology, source provenance, producer shape, and execution path. Assert non-vacuity
  at runtime where it matters: nonempty sets, traversed stages, actual multi-face crossings, genuinely
  nonzero terms, representative cases, or triggered failure sites. A plane is not intrinsically vacuous;
  it is vacuous only for the particular invariant it cannot exercise.
- **Derive the witness from the real semantic product.** Hand-assembled “producer-equivalent”
  substitutes, hard-coded face orders, branch labels, group cardinalities, boundary/closed-rail shapes,
  raw indices copied into typed fields, and convenient fake owner maps can agree with themselves while
  missing production behavior. Use accepted producers or independent source/topology construction and
  metamorphic permutations. A reused witness must re-prove each new contract's preconditions.
- **Proofs must have discriminating counterexamples.** A control proving a test *can* fail and a
  production case showing whether it *does* fail serve different purposes. Pair difficult cases with a
  twin that changes the relevant feature only (e.g., coefficient magnitude, topology, crossing, periodic
  gauge). Verify new closed-form formulas against both easy and adversarial cases before freezing them;
  test stated assumptions, not just a computed table.
- **A test's actual assertion is its scope.** Inspect its result consumption and every field compared. A
  test named “full,” “independent,” “source-authoritative,” or “through production” may check only a
  count, a projection, or a chosen representative. One tampered field proves only one failure mode;
  structured evidence contracts need separate adversarial cases for their distinct mandatory fields and
  branches.
- **Never make a test assert today's defect as its success condition.** Hard-coding the current
  rejection code, expected absence, fixed event count, or incomplete vocabulary makes correct future
  behavior red. Assert the enduring semantic property, allowable vocabulary, non-vacuity, and exact
  rejection locus. When a guard's intended failure mode is replaced, update the oracle from the
  contract, not by allowing any failure.
- **A negative must reach the intended guard on a valid baseline.** First prove a legitimate witness
  passes; mutate one admissible dimension; verify the intended seam/rejection, not merely that an
  earlier guard rejects. If guard order changes, the original negative may become unreachable. A later
  assertion hidden behind a fatal assertion or early return has not executed. A guard ruled
  accepted-defensive has no producer-side repair target: witness it at its checked factory with a valid
  stimulus, or retire the test (RA-178).
- **Independence is derivation over the same semantic object.** Recomputing the producer's formula from
  its own output, choosing expected signs until equal, or verifying one internally consistent *proxy*
  complex does not establish correctness. Independently obtain topology/inputs or derive another theorem
  on the same authoritative object, then compare meaningful relations—not simply row counts, totals, or
  internally regenerated fields.
- **Partition and relation assertions must check structure.** Total coverage, a count of classes, or an
  injective-looking tuple is not enough: flood fill can guarantee a total partition while assigning the
  wrong owners; several inequivalent equivalence relations have the same class count. Check actual
  membership, edges, oriented incidence, complete keys, disjointness, and intended cross-stage
  consistency. When two partitions use different label spaces, match by canonical members, never equal
  numeric row IDs.
- **The oracle may be correct for only one path or witness class.** Fast and fallback branches, bounded
  versus closed surfaces, empty-rail helpers, source-boundary versus feature cases, and finite versus
  periodic charts require path-specific coverage. A selected test spanning multiple witnesses inherits
  *all* their blockers; split identities when their stages or prerequisites differ.
- **A validator must both accept valid input and detect violations.** Positive green evidence proves
  only non-rejection. Enumerate each failure site's reachability with meaningful tampering, including
  exact-once, bijection, sheet, class, orientation and consistency cases. Do not weaken correct
  rejection-only validation merely because it does not publish or choose authority.
- **A test is a control only after a run has measured it in the stated state.** Before naming a control, cite
  the run that measured its outcome; a test titled `Produced…` may never have produced. Before freezing a
  *reject* row in an outcome matrix, check whether the real producer generates that shape — a rejected shape
  that production emits routinely (middle segments of a subdivided rail) turns the plan's final TB RED (RA-85).
- **A test exercises a change only if its execution path reaches the changed code.** Before predicting
  "unchanged" as evidence for a change, trace where the test stops: a test that fails upstream of the
  change (in the consumer, before the factory runs) cannot falsify it. Add a test whose path reaches the
  change, and give it a falsifier that is readable from its failure text (RA-86.3).
- **Evaluate every truth-table row against an executable model of the rule before freezing it.** A
  row written beside a rule, rather than derived from it, can contradict that rule. A false gate then
  stops a correct implementation for a whole TB cycle. A model of a few lines catches this (RA-88.2).
- **A fixture change reaches every fixture built from it.** Before specifying or predicting one, list
  each helper and test that calls the changed builder, and say what each inherits. A derived fixture
  that edits the inputs afterwards can be left with authority that contradicts its own mesh (RA-93.3:
  the adjacent-sheet curved disk kept a rail over an edge it made interior).
- **A failure hidden behind an earlier one is unmeasured.** When an earlier failure is removed, do not
  predict the next one from an old baseline without first reading the test's history since that baseline.
  A fixture repair may have landed in between (RA-94.3: 199's cylinder half was repaired after R3).
- **Specify a negative mutation by its exact result, and check that result against every accepted image.**
  "Perturb by one ULP" is not a corruption when the rule accepts more than one rounding. RA-97.4 left
  the slot and direction open, and the chosen step landed exactly on the other orientation's valid image
  of 1/5 (RA-98.2).
- **A test counts only if its target is built and its file compiles.** Before accepting a test as
  evidence, check its file's CMake target, the CI configure flags, and that the file compiles at HEAD. The
  landed Vase diagnostics put its only falsifier in `MilestoneDClosureTests.cpp`: historical target only,
  configured OFF in CI, and uncompilable since the M1 field cutover (RA-194).
- **Check every typed-ID constructor in a frozen test against its extent.** `-fsyntax-only` cannot see
  a runtime domain contract. RA-244 froze row 951 with one shared extent of 16 for node and trace IDs,
  then used trace 38, and the test threw before reaching its witness (TB126). Size each ID extent from
  the largest index the test uses, and trace each assertion against the committed function before
  calling a test non-vacuous (RA-246).
- **Read which fields a failure locus carries before opening "introduced vs pre-existing".** A locus
  with a face and no edge excludes every site that sets an edge. Listing the remaining sites against
  the diff showed that CB144 could not be the direct cause of BunnyRandom's rotation terminal. Print
  the typed fields the result already publishes in the same TB as the next fix, not in a later
  diagnostic cycle (RA-246).
- **Before defining a fix at one rejecting site, list every consumer of the same concept.** C5 failed at
  trace-event placement. The same contact node would next fail at locus registration
  (`NodeLocus` has only vertex and edge), then at rotation, then in ten arc-range readers. List the
  event producers too: when only one producer can emit the observed shape (no edge, Interior role,
  node is not the origin), the event's class is decided without a runtime observation (RA-247).
- **A frozen census comparison must allow assertion-line moves that the CB's own diff proves.** RA-246
  appended 61 formatter lines above two assertions and then allowed only the appended terminal text,
  which made TB127 a MISMATCH. Apply RA-102.1 (normalize `file:line`) whenever a CB edits a file
  that census assertions live in (RA-247).
- **Check a frozen taxonomy's premise against the current producer before reusing it downstream.** M3
  Amendment 7's rule of one full chord per face came from the legacy face-level contact rule. The
  canonical tracer stops at exact crossings, so contact faces now hold a chord plus a stub or ray, and
  A2b rejects them however A2a′ handles the node. Ask what the producer guaranteed when the rule was
  frozen (RA-248).
- **Check whether a fixture can be hand-built before planning unit tests for a wired path.**
  `make_from_candidate` accepts only the canonical tracing, so a wired contact path has only real
  fixtures as witnesses. Factor its arithmetic into pure functions that unit tests can reach (RA-248).

- **Before activating a step that removes or re-indexes elements, census tests that index vectors by element id (`traces[contact.moving]`).** Positional lookup silently reads the wrong element once ids stop being dense. Keep a control that observes the pre-selection product for tests whose subject is the earlier stage (switch DEFN, 2026-11-28).

- **A negative witness must assert that the old oracle accepts the input and the new oracle rejects it, for the specific reason.** A rejection alone can come from an unrelated check; a mismatch string can exist without proving the intended kind (TB-REV-198 adv., 2026-11-28).

- **Certify injectivity where the predicate is defined: in the planar image of the source triangulation, not on surface cells whose corners lie in different faces.** An orientation test on such a cell has no defined predicate (TB-REV-199R adv., 2026-11-29).
- **An overflow witness must defeat every earlier checked step, or it tests the wrong guard.** TB203's row-1080 case overflowed the boundary sum before any product was formed, so the multiply guard it claimed to test never ran. Choose operands that pass each earlier checked add and conversion and fail only the guard under test, and assert those preconditions in the test.

## Semantic ownership, identity, and dataflow

- **Each semantic fact has one producing authority.** An accepted producer publishes the canonical value
  and a typed evidence product; downstream stages consume it instead of independently recomputing or
  inferring from a narrower projection. A read-only, independently derived consistency checker is
  permissible precisely because it cannot publish competing semantic state. Moving a computation to the
  right stage does not supply missing information or make an underdetermined question decidable.
- **Classify identities by their domain.** Raw row/index values, memory positions, source-face IDs,
  source-edge/vertex identities, source-chart occurrences, seam-quotient classes, regions, local sheets,
  and emitted vertices are not interchangeable. An identifier may be unique only within its source
  vertex, component, face, sector, or run. Prove injectivity and scope before using it as a key or
  tiebreak; never use world-space coincidence or an arbitrary representative as authoritative topology.
- **Representation conversions must include every consumer.** Before cutover, inventory producers,
  tests, checked validators, caches, diagnostics, serialization, adapters, and downstream API callers
  *by actual reads and semantic effects*. Convert all affected paths together, or explicitly freeze what
  remains. Translating a typed product immediately back into legacy shadow state does not finish the
  cutover. Audit assumptions by searchable predicates and dataflow, not stale source line numbers.
- **A typed product must carry every condition it claims.** Writer-only fields, defaulted optional data,
  stale mirrors, one name reused for distinct failure conditions, and lossy enum-to-string defaults
  conceal missing evidence. Publish complete source/chart, membership, transform, origin, side,
  provenance, and rejection data at the owning boundary where required. A derived view is not immutable
  merely because the writer was immutable; test its transformations and copies.
- **Origin, arrival, and carrier have different authority.** A start port cannot certify a valid
  terminal node; a recorded outgoing carrier can describe a proposed continuation that was never
  traversed; a source-edge carrier path may be exact provenance without being the semantic transform in
  the consumer's gauge. Make applicability, contact, endpoint, traversal, and direction explicit; do not
  back-fill a missing contact/locus from a seed or chart label.
- **Directed relations require directed evidence.** Unordered endpoint membership or canonical sorting
  cannot determine action direction. Derive direction from canonical semantic IDs and publish its
  transform independently of storage order; account for inverse and reversed carrier orientation. A
  downstream certificate should not have to recover a period action or transport by looking up global
  representation indices.
- **Semantic identity must survive transformations.** An invariant established when constructing a
  product can fail after copies, merges, per-chart projections, candidate filtering, or source-face
  renumbering. Exact owner/key constructors must be reused for derived caches; verify invariants on the
  consumed representation, not merely the original one. One non-null pointer may reference moved-from
  state, and two iterator endpoints from separately returned temporary containers do not form one valid
  range.
- **A scope restriction does not erase reject-only checks.** Distinguish choosing/merging/accepting
  authority from independently rejecting impossible or inconsistent values. Before deleting a “legacy”
  or “non-authoritative” guard, determine which failure it alone detects, what predicate replaces it,
  and whether a production path still relies on it. If one branch accepts an object another rejects,
  reconcile the contract rather than choosing the convenient branch.
- **Every semantic transition has a declared reference frame.** Compare local directions, regions,
  sheets, chart labels, and coordinates only after transporting both into a common gauge and applying
  source/quotient transitions. An integer-valued branch or local coordinate is not a global direction or
  seam endpoint identity; a common name or exact type does not establish a common geometric datum.
  Compose transports in one frame, prove reference independence, and check both endpoints' evidence.
- **Test an exact-identity rule against the coincidences the data already contains.** A witness that
  must "agree exactly" at every merge also meets legitimate merges: a shared rail vertex is p = 1 on one
  edge and p = 0 on the next. Run the rule over every merge the data passes through, including tolerance
  dedups and junctions, before you specify rejection (RA-96.2 A2).
- **Change a representation inside the producer that every consumer replays.** RA-189 placed the A2a
  dyadic rounding at the call sites that store a trace's next entry. But four consumers re-derive a
  segment's exit by calling the continuation resolver on the stored entry, so the replayed exit would no
  longer equal the next entry. Before specifying where a value is changed, list every caller of its
  producer. Before adding a typed failure for a boundary case, measure how often the unchanged code
  already reaches that case: exact arithmetic made 12 near-vertex exits on the prescribed sphere (RA-190).
- **Before replacing a representation that fails, find exactly where it fails and what reads it.** RA-191
  saw the face-array cut lose a slit and prescribed a new edge-side incidence product for every A1
  consumer. Two checks shrank that to one adapter. A proof showed the face array fails only when both
  endpoints are interior tips. A read of the consumers showed that transport adjacency was already keyed
  by source edge, so only the cut accounting and the `dual_cycles` basis were wrong. Also check that each
  falsifier can run through the real entry point: RA-191's tetrahedron cannot carry an admissible field
  (RA-192).

**RA-278**

- Switch only the branch a new representation creates. Replacing a whole reader (the edge-locus rank) changes ordinary configurations that the representation left unchanged.
- A new key that shares a slot with an existing key kind (an along-edge trace ray beside an edge arc) needs an explicit coincidence check. Falling through to a sort on id fields is a hidden tie-break.
- A structural check that the validator already enforces is weaker than the exact assertion it replaced. Restore exactness from an independent record.
- Before adding a field to a semantic digest, check whether an exact replay already pins it. A defaulted `operator<=>` over the record means it does.

**RA-280**

- A receipt measured before a stage cannot clear a guard that the stage feeds. Before predicting a guard never fires, list every stage that adds incidences of the guarded kind (here the cut search's saturation adds edge arcs).
- When a guard names only one side of a conflict, decide the other side by elimination over the code paths that can produce that key before ordering new diagnostics.
- A compile-only turn cannot own a decision that needs runtime evidence. Decide statically in the Review, or schedule a receipt turn and its TB first.
- When a representation becomes exact, re-check every candidate generator for configurations the old approximation hid (chord paths hid cuts overlapping slides).

**RA-281**

- Before narrowing a candidate set, read the frozen contract that defines it; record a sound restriction of a total contract as an amendment with its removal condition.
- Rank staging choices by their safety precondition: ask what an alternative would place on records that are still unsplit, not only which rules are unwitnessed.
- When a planned switch will create the configuration a fail-closed guard rejects, put the guard's replacement inside that switch's sequence.

**TB-REV-156 (adversarial continuation)**

- Before scoping a helper, grep for the geometry classifier the missing rule would consume; if it exists and is tested, freeze only the key rule and route every site through it.
- A Review told to freeze a CB exactly is not done until a diff with hashes exists; withdraw a prose successor instead of forwarding it.
- When a change moves a check earlier on a failing path, absence of the old reason in logs does not prove neutrality; give the TB an empty allowance.

**TB-REV-157 (adversarial continuation)**

- Before freezing a stop helper, check whether the producer already has an event path that applies the stop; if so, freeze only the predicate that feeds it.
- Before freezing a producer change, trace the new record through every consumer (binding, arcs) and land the consumer first.
- A test that calls an unwired consumer by hand proves nothing about production; grep that function's production callers first.
- Keep a helper's domain as wide as the receipts: a committed-only signature silently excludes an observed pending-wall contact.

**TB-REV-158 (adversarial continuation)**

- Before freezing a switch at a loop that visits each pair once, check whether the classifier it calls is role-symmetric; if not, receipt both roles first. A "100% later" census over one role is not evidence for the other.
- Put a precondition the publisher enforces (stop-record constructibility) into the switch's receipt before switching.
- Share a predicate across layers by moving it into the lower layer; never tell a producer to "reuse" a consumer function it cannot call.
- Per-row Euler predictions come from a receipt TB; a compile-only CB cannot be asked to derive them.

**TB-REV-162 (adversarial continuation)**

- Before freezing an owner derivation, list every site that writes the owner map and every gate on its seed path; "Unavailable" can be a rule gap, not real ambiguity.
- Check that a "free slit" assumption matches the orbits printed on both sides of the piece.
- A hard-coded published domain label is not evidence of a domain difference.

**TB-REV-161 (adversarial continuation)**

- When a receipt shows a downstream guard failing, read the upstream certificate flag the same receipt already printed before blaming the guard's stage.
- Receipt a stage's error through the pipeline's existing locus formatter, never a hand-picked field list (TB-REV-160 V8 missed the uncut-component evidence).
- Before freezing "diagnostic instrumentation", grep the error struct and test helpers for fields that already exist; a print-only test CB replaces a definition turn.

**TB-REV-160 (adversarial continuation)**

- Read what a "built" receipt certifies before calling it reachability: a canonical constructor's success predicate is a measured invariant.
- A compile-only turn cannot derive expectations from data; withdraw any CB whose stop gate needs a run and freeze the measuring receipt instead.
- Grep premise tests for early-return branches: a dormant branch a switch makes live is new coverage, not a premise replacement.

**TB-REV-159 (adversarial continuation)**

- Withdraw a definition turn whose remaining items need a run; freeze the staged measurement instead (a DEFN cannot measure).
- Before calling a lifetime hazard new, find the accepted path that already makes the same reference and the consumer check that fails closed on it.
- Before activating a switch on a witnessing fixture, inventory every pinned or premise assertion on that fixture; if any would move, stage the switch off by default with a receipt row.

## Geometry, topology, and mathematical obligations

- **Use the exact complex named by the claim.** Source triangles, split face fragments, embedded arcs,
  certified graph faces, cut-domain cells, quotient cells, plan regions and completion patches may be
  different complexes. They need not share boundary walks, connectivity, Euler terms, or ownership. A
  coherent calculation over a proxy complex is still an incorrect oracle for another one.
- **State topological formulas with their hypotheses.** Euler reductions require the correct vertices,
  edges and faces from the same complex; boundary cancellation needs the actual single-walk/non-pinch
  hypotheses; bridges and revisited nodes can invalidate shortcuts. For dart/face walks on a bordered
  surface distinguish capped exterior faces from bounded interior faces. Prove the formula on cases with
  interior vertices, loops, bridges, open boundaries and periodic topology—not only adjacent triangles.
- **A total surface assignment is not necessarily a valid partition.** “Assign any leftover face to the
  nearest seed” proves coverage by construction but may cross authoritative barriers. Verify the actual
  embedded cell/face partition, correct separation, source-supported boundaries, component/sheet
  independence, and orientation; no same-world-point merge may substitute for source equivalence.
- **Local and global counts answer different questions.** A local chord/fragment count cannot be
  inferred from globally shared orbit IDs without an injectivity proof. A segment-level terminal flag
  cannot decide whether an entire arc separates faces; a non-separating slit may contribute geometry
  without a new cell boundary. Measure actual directed darts, side ownership and separation.
- **A repeated node is not automatically a completed cycle.** Closed boundary tracing must account for
  consumed arcs, repeated vertices, branch/wedge incidence, orientation, and remaining unvisited
  directed edges. “Reached start” before all obligations are discharged is not evidence of a simple
  disk; arbitrary post-hoc slicing cannot replace valid directed incidence.
- **Exactness is about the decision and its premises.** Float input does not require epsilon comparisons
  for topological decisions; exact rational parameters, filtered predicates, and half-open angular
  partitions can preserve ownership. Adding a tolerance to a half-open partition creates overlaps or
  gaps. A chosen threshold is a tolerance, not a derived mathematical bound; near-tangency must be
  judged relative to scale and conditioning.
- **Mathematical guarantees inherit their domain assumptions.** Poincaré–Hopf and singularity-index sums
  constrain realizable cross-field/quad topology. A continuum theorem may not hold for a discretely
  sampled or discontinuous field without an appropriate discrete connection, matching and interpolation
  assumption. Distinguish source topology from resolution/aliasing and avoid assuming arbitrary
  singularity placement or global phase compatibility.
- **Discrete representations cannot invent absent mathematical operations.** When a field atlas stores
  only branch correspondence, it cannot silently supply parallel transport of an arbitrary geometric
  ray. When a topology solver lacks grid phase or a directed incidence rule, a downstream arrangement
  cannot reconstruct that missing decision from labels alone. Define the needed authority or fail
  closed; do not “exactify” an undefined operation by choosing a richer scalar type.
- **Follow the semantic boundary entity through the pipeline.** Scheduling/subdivision variables, cycle
  holonomy, feature constraints and canonical endpoint equivalence belong to the relevant
  source-supported boundary or quotient equivalence class, not whichever triangle row or representative
  point happens to contain them. Audit both sides of source-edge, local-sheet and periodic seam
  transitions.
- **Do not repair a conflict by removing its independent detector.** If a source-authoritative
  consistency check fires, first decide whether its invariant and scope are correct, localize the exact
  failing subcondition, compare deliberate counterexamples, and preserve any valid prior rejection
  coverage. Relaxation or new topology is authorized only from the verified shared root cause and
  normative contract.
- **A double is a lossy, mode-dependent image of an exact value.** Check the conversion's rounding
  mode before reasoning backward from a double. RA-95.3 assumed round-to-nearest and concluded
  p ≠ 1/5; GMP `get_d` truncates, and TB15 measured p = 1/5. Binding a witness to doubles bit for
  bit proves consistency, not identity, because many exact values share one double. Identity comes
  from comparing the exact values (RA-97).

- **A platform split is a determinism defect.** `mechanical_feature` passed the A3 atlas on Linux and
  failed it on arm64 from identical source. `atan2` plus a tolerance decided exact ties (branches lying
  exactly on star edges), and FMA contraction moved the outcome. RA-175 read the split as a stale
  fixture. Compute the exact answer first; neither platform is the oracle (RA-176). Attribute a split by changing one file's flags through the build system and confirming the change in the built object (ninja ≥1.13 silently rebuilds a hand-replaced object). List the affected rows by tracing fixture accessors, not by literal grep (RA-179).
- Before freezing a replacement for a reader, read every check the consumer applies to that reader's output. The region certificate needs a key for each fragment orbit, including strips that touch no corner, not only the corner owners (TB-REV-166 adversarial L3).
- Check a shape premise such as "every piece has two boundary ends" against every visit in the receipt. Terminal slits and arcs split inside a face are normal. A labelling that is local to each boundary end needs no special case for them (L4).
- Check a tie rule against the required positive cases before freezing it. Cuts sharing a boundary point are ordered exactly by where their other ends lie (L5).
- Before freezing a measurement of a plan's corners, compute what the receipts already fix: node degrees, V − E + F, and Σ degree − Σ valence at singular nodes (Poincaré–Hopf). A positive surplus means arcs that no quarter-turn sector can hold. That fixes the owner upstream, at the stage that traced them (TB-REV-191 adv. DD1–DD2).
- A stage that DESIGN gives no degraded mode (§5.2) cannot be fixed by a consumer's degradation. Place the fix at the producing stage (TB-REV-191 adv. DD2).
- Before claiming that a producer lacks a reduction or ownership step, grep its published fields and the decision record (D-numbers). `arrivalPort` and D13 already existed when TB-REV-191 adv. said "no reduction step" (A2a arrival DEFN §1).
- Before framing a removal rule as an open choice, read the stage's own event records in the gate log (row858 `slideContactArrival`/`entryCoincidence`): they showed which traces stop on which. That made the claims non-reciprocal (invariant 1 forces the direction), removal plain deletion, and the post-removal V/E/F exact. Attribute each defective region to the traces that bound it before naming an owner: two of the four slivers were near-miss doubles that no arrival rule can see (TB-REV-192 adv. EE2–EE4).
- Before wiring a product rule into a shared derivation, census which gated rows carry the affected product (AP4 DEFN: `committedSlide` lines with singular slide ends showed the identical sphere network in 27 rows). Ship the rule behind an option that defaults off, with a witness, and make the default flip its own change. Check warning multisets with locations stripped, not counts: equal counts can hide a new warning behind a removed one.

- Before freezing a typed STOP, check the published receipt for the configuration it stops; a STOP the witness must hit makes the gate RED by construction (TB-REV-167 adversarial P3).
- A count that is not exact can still be a sound bound: check which side the consumer enforces before calling it unsafe (F = 1 + E − V + C0 ≤ E + 1; TB-REV-167 adversarial P4).
- Separate what a switch decides from what it only prints; diagnostics-only repairs stay off the critical path (TB-REV-167 adversarial P5).

- Before deleting a reader's error branches, grep the last gate's logs for each code. A code that no row reaches cannot move a row's failure stage (TB-REV-168 adv. Q3).
- A cast between a private enumeration and its public mirror needs a per-value `static_assert` (TB-REV-168 adv. Q4).
- Before calling an added recomputation a performance risk, check how often its path runs and what that path already recomputes (TB-REV-168 adv. Q5).

- Before a switch TB, replay the pure helper on the published receipt in both face windings. A real face accepts exactly one winding, and the accepted windings must agree across shared edges (TB-REV-169 adv. W2).
- A receipt that prints segment-level ends cannot witness a reader that consumes arc-piece ends. Add the finer print only when a RED is ambiguous (TB-REV-169 adv. W3).

- **Before requiring a construction to cover every input, check realizability under the boundary rule: with a regular boundary (corners valence 2, others 3), some even-total four-sided boundaries have no pure-quad filling ((3,1,1,1), (4,1,2,1)). State an explicit domain with a typed refusal, and test the domain predicate both ways** (unequal-side DEFN, 2026-11-28).

- **When the producer already knows the block structure, prefer a closed-form exact construction over a solve; a solve adds premise checks and bit growth that the closed form avoids** (A4 disc embedding DEFN, 2026-11-28; DESIGN §5.1).

## Diagnostics, classifiers, and causal investigation

- **Read the printer before its label; one decomposition before per-class rules (TB-REV-165 adversarial).**
  A printer that tests `terminalPoint` before `terminalSingularity` labels singularity terminations as
  `point`. When a reader fails on several configurations (one chord, nested chords, rays, mixed), look for the
  single decomposition they share (here a boundary walk over non-crossing cuts) before freezing class rules.
  Before admitting extra valence at a singular node downstream, measure whether an arrival overlaps a port.
- **Predict outcomes by name, read the enum, and predict every line a print can emit (TB-REV-165).**
  A numeric status in a frozen prediction must come from the enum's definition (Established was 0, not 2).
  When a print covers all components, predict the agreeing lines on already-decided components too; they are
  falsification checks, not surplus. After an owner repair lets a plan advance, check whether the next reader
  still assumes the configuration the repair just admitted (here, one cut per face).
- **Select over all the geometry, then certify; exclude keys other writers reach (TB-REV-164 adversarial).**
  A certification filter applied before a geometric selection changes what the selection sees: an
  uncertified outermost chord silently promotes an inner one. Select first, then require the result to
  be certified. A seed rule that reads one writer's record must refuse keys another writer can reach
  (here, site-D vertex fans and turn-backs) unless the two provably cannot nest. Before scoping an owner
  switch, check whether the producer's search predicate reads owners at all.
- **A presence flag cannot separate missing from over-full (TB-REV-163 adversarial).** Before freezing
  a decision branch on a census flag, read whether its writer can over-record as well as under-record,
  and publish the set itself. Where several chords cross one triangle, an uncrossed edge sees only the
  nearest chord. Prove a unique owner independently (for example by intersecting neighbour orbit sets
  around a trace-free component) and use that proof as the oracle for the local rule.
- **Reduce a guard to its producers before measuring (RA-250).** Before freezing a receipt for a
  guard, list every producer that can feed it. For each one, derive from the code whether it can
  reach the guarded state; exclude unreachable branches, and name the deterministic ones as
  hypotheses with distinct receipt signatures. Make the error carry the deciding event's existing
  fields, not just the object's origin. Before calling a log-order change unexplained, check
  whether the emitting stage runs concurrently. Count every construction and diagnostic replay call path before freezing receipt cardinality; a failure-only Euler census can rerun the same rejecting helper on the same network (TB129). Trace shared fixture accessors before freezing affected rows. Log-line counts are not unique semantic identities; preserve the literal original verdict when the comparator prediction is wrong.
- **A proxy rule must satisfy every guard downstream (RA-250).** "Keep the proxy" (RA-248 FC-7)
  was never checked against the A2a′ end-cut guard. A common carrier equal to the terminator's
  incoming edge resolves to n−1 by construction. When a definition keeps a proxy, trace it
  through each consumer's acceptance predicate for every role it serves.
- **Ask how often a proxy fires before scoping its replacement (RA-251).** A pigeonhole check
  (two 2-subsets of a triangle's three edges always intersect) showed the "exception" proxy was
  the generic contact case, and that its passing branch was also wrong (edge locus). Measure a
  switch at its own predicate inside the product, across every gate row, not with one test's
  observer. Make the switch predicate as narrow as the record that justifies it (node-level
  TraceIntersection/SelfClosure, not "any contact kind"): other producers share the event kind.
- **When a guard rejects with a locus, enumerate every guard that can set that field combination and eliminate the unreachable ones from the producer before buying a receipt (RA-253).** The TB131 Review listed four candidate sites for the sphere's `InvalidCutGraphBinding`. Three were unreachable: unique keys, segment 0 has no incoming carrier, and one carrier per segment. The remaining site also implied that the cut-free build had succeeded, which was the most important new fact. Ask what a failure's stage implies about the stages before it. A loop that returns on any failure proves every earlier iteration passed. When a frozen comparator fails on logs, first check the emitter's concurrency and the comparator's coverage of that emitter class; do not spend a definition turn on it.
- **Decide crossing versus touch at a mesh edge from both faces' signs, after fixing chart orientation (RA-255).** A same-face classifier sees only a V-shaped touch in each face. The vertices opposite the shared edge lie on opposite sides of it, so the two key-ordered charts share one rotational sense, and the measured signs fix the four-ray order. Also, distinct parallel same-branch segments cannot converge inside a face: when traces later coincide, find their first shared entry, which is a vertex or edge transit, and own the repair there.
- **Before naming a repair for an exact coincidence, list every classifier outcome the producer discards at that locus and measure which occurred (RA-254).** The TB132 Review called the sphere a missing edge-endpoint contact and BunnyRandom a missing coincident-contact identity. However, the same-face queue drops both `EndpointTouch` and `CollinearOverlap`, and an overlap needs a different cure from a contact node. Merging two contacts that are really a doubled arc hides the defect. A coincidence receipt proves that two curves share a point, not how they meet; print exact orientation signs of the same-face segment pairs first.
- **State a staging trigger as the property it protects, then check that property (RA-252).** RA-251's
  "no accepted row prints lastOutgoing>0" fired on PASS rows whose proxy builds were all rejected; pairing
  each census line with its rejection receipt in the raw logs showed no accepted output was at risk. Before
  freezing a switch's test predictions, list the tests that use the affected fixture as a failing example
  or skip on its failure (rows 648/858): they become premise-tests the switch may legitimately turn RED.
- **Publish typed, lossless failures from the stage that owns them.** One error label emitted from many
  conditions is an ambiguity, not localization. Give distinct reachable causes with the complete failed
  source object, stage, branch, identity, numeric operands and authoritative support; never collapse
  distinct types into a generic compatibility name or render a missing field as though it were measured.
  Split analogous helper paths consistently, not just the first site encountered.
- **A diagnostic must be reachable on the failure path.** Check call order, early returns, exception
  paths, environment flags, output projection, and fixture selection. A field declared but never
  assigned, a diagnostic constructed below the return, or a log enabled only outside the frozen
  execution view is not evidence. Put the necessary discriminator before the failure and verify a real
  witness emits it.
- **A classifier must measure the object that failed.** The count/partition/face set built by an
  independent helper can differ from the one the rejecting consumer used. Publish original inputs and
  the actual producer-side and consumer-side identities. An error code plus face row is only a symptom
  if many unrelated witnesses share that row; classify by exact source/route/branch context.
- **Split compound predicates into independently inspectable terms.** A sum does not reveal its addends;
  a composite success/failure flag does not reveal which conjunct failed. A “not exactly one” result
  must distinguish zero from multiple; a paired two-sided scan must avoid double-counting mirrored
  incidences. Re-derive flag values from the emitted raw IDs where possible and check that the
  diagnostic itself did not silently duplicate the suspect logic.
- **Treat diagnostic reachability and outcome separately.** A branch that never executes cannot validate
  its guard. A census over established owners drops precisely the cases where no owner was established;
  a bounded first-N sample can hide rare conflicting classes. Emit unassigned/conflict states, retain
  structurally distinct counterexamples, and state search-space bounds before interpreting absence.
- **Use an unchanged control to distinguish mechanism from harness.** A sudden pass/fail reversal with
  no relevant semantic source change is a harness/selection candidate, not proof of product improvement.
  Confirm executable dispatch, fixture-root resolution, exact source, assertions, archived permissions
  and per-identity outcomes. Ledger digests alone do not capture why a test failed.
- **Diagnose causally, not by narrative proximity.** Source-line order is not call order; the first new
  red may be masked earlier behavior; a stage name, surface shape, or failure-site name can be a poor
  proxy for the actual causal predicate. Read the invoked producer/guard, compare unchanged witnesses
  across commits, and localize the earliest invalid owner without assuming the latest touched code
  introduced it.
- **A prediction must be falsifiable and reported honestly.** Enumerate the alternatives and the
  smallest observation that distinguishes them before dispatching another measurement. A new diagnostic
  subtype, classifier name, or different hash is not semantic progress by itself. Report contradicted
  hypotheses, preserved premises, and undecidable questions explicitly.
- **Bound diagnostic ladders.** Once successive turns repeatedly measure an insufficient discriminator,
  specify an explicit stop condition, an independent control, and the distinct corrective branches
  before adding instrumentation. The number of turns spent or amount of logging does not establish
  progress.
- **Treat a typed rejection as evidence, not a requested fix.** The diagnosis may belong to a different
  producer, stage, or Review than the place it surfaced. A rejection-only implementation may localize
  facts but must not silently decide ownership of a corrective measure, amend a frozen rule, or change
  acceptance.
- **A "not a member" classifier must first require that the set was published.** Non-membership is
  vacuously true of an absent set, so the rule silently admits a different failure shape (RA-91.2:
  selector 405 matched B2 although its fixture published no terminal contact).
- **Normalize `file:line` before calling a changed failure line a behaviour change.** Any edit to a test
  file shifts every gtest location below it. Read the diff hunks, or strip line numbers, before comparing
  first failures across builds (RA-102.1: ten apparent changes were one inserted `#include`).
- **A routing rule over a pair must read both members.** Branches keyed on the first occurrence of a
  relation let a mixed result read as one branch (RA-123.4: occurrence (0,1) fit B-fan, while (1,0)'s
  chart face sat across the seam).
- **Before designing around a relation predicate, ask whether its operands can differ under the producer's
  data model.** A check over two occurrences of one shared node is either tautological or unsatisfiable
  (RA-124.3: the A5 seam face clauses could never hold; a ladder of site diagnostics measured one instance).
- **Read the producer's own published audit before instrumenting its consumers.** A downstream rejection
  names where a fault was caught, not where it arose. The Vase decision planned probes at four boundaries
  and called `arrangementCells=0` unproven, while the arrangement already published `incidenceValid=false`
  and `RepeatedNodeCycle` and the count was its `cells.size()`. One run printing that audit found the
  producer; a wedge census and an independent rotation-order oracle then found both defects (RA-193).
- **For a cost defect, measure the cost and remove it in a probe before writing the plan.** A timeout
  hides the next failure. The P13-f decision read the hot sites correctly but stayed static, so it could
  not say whether removing them was enough or what failed next, and it froze an open-ended CB. One stack
  sample gave each site's share (graph rebuilds 93.5 %), and an env-switched probe with two modes
  (per-vertex, per-vertex + per-pass) gave both remaining costs and the next failure (P13-g) in two runs.
  When reuse of an immutable helper needs a binding proof, check the helper's own contract first: here
  the graph already borrowed its inputs and recorded its binding at build (RA-195).
- **Before designing a producer fix around a validator, check the validator against the source, and count every failure in the pass.** The P13-g decision treated the completion embedding check as the oracle ("do not relax it"). It asked whether the boundary or the split was wrong, but answered neither. One dump of the pass answered all three questions at once. The boundary was simple. The split could not reach the embedded quadrangulations. The check projected each quad on its own plane, so it accepted 2,552 folded or edge-on completions. A per-descriptor trace then showed that the "first failure" was one of 150, because the stage reports only the first in semantic order. Name a stage's next failure from the whole census, not from its terminal line (RA-196).
- **When a rotation-invariant subclass never fails, check the index contract between producer and consumer before the geometry.** P13-h looked like a geometry problem: folded and bow-tie closed-form grids, a bilinear target, a projection. RA-196 named those as owner candidates, and the review WIP proposed Coons targets or a boundary search. Binning the dump by grid shape showed 220 of 224 were strips, and none of the 6,862 1×1 cells failed. A 1×1 cell is the one shape no rotation of its boundary can change. Comparing geometric against assumed corners then showed every failure shifted by 1–4 vertices. The descriptor started the boundary at its smallest halfedge id, while the grid read corners from index 0. The geometric fixes would have masked a contract violation that 2,055 accepted completions also carried (RA-197).
- **Before routing a sliver to the tracer or the arrangement, count what the selection stage removes.** The P13 sliver review spent about 100 commits on trace states, wedges and proposal cycles for nine thin cells, and then blocked on "no runtime evidence". One probe of the selector's transactions showed it accepted 0 of 4,057 removals on Vase: same-face coverage and exact degrees at every junction made every optional trace permanent, so the whole candidate network reached the arrangement. A second probe showed that deleting the five offending traces only exposed three more. When a stage is meant to simplify, measure that it does before attributing what it lets through; and test a removal rule to a fixed point, not on the named cases (RA-198).
- **Before tuning a guard, check which relation it can see.** RA-198 found that the selector removed nothing and named its two guards, coverage and junction degrees, as the blockers. Relaxing both (cross-face coverage, protected-incidence degrees) removed 13 supports and still left three lenses. The lenses were support traces that meet no other trace. The selector's graph cannot express that relation: no seed trace ends on another, so every support is one flowline whose only nodes are on its rail. A crossing census found the class in one run (10 of 115 supports, all five lenses among them), and a topological rule replaced a tolerance hunt (RA-199). When a guard keeps failing to separate a class, list what its input encodes before changing its thresholds.
- **Count how widespread a defect is before studying its first witness.** The P13-j Review spent about 170 commits on node 5355, the first vertex the assembler rejected: its ring, its neighbours' keys, cache aliasing, row permutations, hard-rail policy. It then blocked on one more measurement. A per-node count in the stitcher showed 23,221 of 66,783 Vase nodes with two keys. That made the cause a rule that every corner follows (a key scoped to the halfedge leaving the node), not a property of node 5355. The same probe settled the open measurement: identical typed certificates on both sides. Two more traps sat around it. A gate test had passed on a two-component assembly because it asserted only that quads existed. And a candidate fix's timeout was read as the fix's own cost, when the run had in fact passed the failure into a slower stage. Before blaming a fix for a timeout, check which stage the run reached (RA-200).
- **Re-profile after each cost fix; the same per-query check can sit one call level down.** P13-k named three sites, and lending the label support removed the per-quad chart graph, the one RA-200 had sampled. The next samples still showed 46 % of the time in `matches_source_faces`. The binding check now ran once per chart face, inside the function just fixed, and once per label-support query. Removing a cost class means checking once per stage and handing inner queries a structure that carries its build-time check, then profiling again until no per-query instance is left. It also helped to print every issue in the rejecting report rather than its first: the first issue was `SelfIntersectingFace` (250), but most of the failure was orientation (27,966 same-direction edges) (RA-201).
- **Time the whole run, and predict the other platform from its own history.** RA-201 profiled only the stage it fixed, then registered "Vase RED within 600 s on Linux" from a 250 s macOS run. Linux timed out. The TB76 Review then froze product-code stage timing as the next turn, which needed at least two more turns to name a stage, and still not a cost owner. The evidence was already to hand:
  - TB76's own gate rows ran at macOS speed on Linux (median ratio 0.96);
  - Linux had taken 1.55–2.0× macOS on Vase alone in TB68–TB71.

  A cost specific to one large fixture and memory-bound is the explanation that fits both. Four stack samples of one scratch run then named three memory-bound scans outside the stage RA-201 fixed (RA-202). Before registering a timed outcome on another platform, profile the whole production run, and apply that fixture's measured platform ratio. Answer "where is the time" with a scratch stack sample, not with product instrumentation.

  The same applies to counts. RA-202.9 then pinned macOS's 67,829 completed Vase quads for Linux, where no run had ever produced a count, and Linux gave 67,784 (O30). Pin only typed verdicts, topological counts and values the executing platform has already produced; record the rest. When a mismatch needs a probe, name the track that can run it ("Review, Claude, scratch build"), or the Review that inherits it will block. Rows 17–29 of the turn table show that five times (RA-203).

- **Randomize unspecified order before you attribute a platform split to numerics.** O30 cost two implementation turns and two Reviews:
  - RA-203 sent it to Linux digests;
  - the ChatGPT Review read the first differing hash, the atlas, as the cause and planned a field replay.

  The atlas digest hashes exact double bits, so it and five later hashes change with any last-bit noise. One macOS build with libc++ `-D_LIBCPP_DEBUG_RANDOMIZE_UNSPECIFIED_STABILITY` instead varied Vase between 67,753 and 67,827 quads, and a 44-site sort probe found the non-injective cell key (RA-204). The method:
  - when two standard libraries disagree, first check whether the result depends on tie order;
  - measure which stage hashes carry noise (perturb the input by 1 ULP) before reading "first differing stage";
  - a key used to assign ids must be injective, or end in a unique tie-break.

- **Cross-library agreement is not determinism.** RA-204 made Linux and macOS agree by breaking cell-sort ties on halfedge ids, then called the remaining dependence of completion on cell order "not a determinism defect". DESIGN §10.1 says otherwise: canonical order uses semantic source identities, and source-face row and scheduling permutations must preserve the semantic output. A two-minute source-face row permutation of Vase then changed seeds, traces, strands and quads (O32, RA-205). Before calling an order-dependent result deterministic, run the design's metamorphic invariants: row permutation at least. A tie-break on row-derived ids is interim, never canonical.

- **A wall-clock guard is a cross-platform measurement; count the invariant the test claims.** RA-202.8 guarded "final validation reads row labels after one binding check" with `seconds < 2.0`, set from macOS's 0.7 s. Nothing counted binding checks, and the validation made 450 of them, one per output vertex (O(F×V)).
  - The guard passed on macOS and twice on Linux, then failed at 2.37 s on TB80's runner, which runs this section 3.5× macOS.
  - The TB80 Review then planned to look at the wrong boundary.
  - A thread-local count of `matches_source_faces` found the site in one probe run, and now asserts ≤ 16 checks, constant in output size.

  Before freezing a performance test, count the operation it claims to bound, and kill the regression's mutant with that count. A time bound is only a coarse backstop, set from the slowest platform (RA-206).

- **Measure what a policy changes before freezing it, and prefer the codebase's existing symmetric rule to a new failure mode.** The O32a Review froze "fail closed when a vertex seed request has several typed fans". It never measured how often that happens, and it ignored that hard-rail samples are already seeded on both sides of a barrier.
  - A one-line census over the whole gate found 0 such requests, so the policy's only effect would have been an untested capability loss on future feature-bearing inputs.
  - Seeding each unseeded fan is row-invariant, coverage-complete and the same rule rails use (RA-207).

  A determinism fix replaces a representation-dependent choice with a canonical one. It does not turn the choice into a failure.

- **A polygon predicate must not depend on corner order, and a post-hoc fix-up must be measured against the producer's own output.** Two helpers took a quad's first triangle as its normal:
  - the orientation pass, which reversed 7,630 correctly oriented Vase quads and created 27,597 same-direction edges;
  - the validator's self-intersection projection, whose verdict changed with corner order (447 vs 0 under completion's whole-polygon test).

  Both were found by diffing the stitched mesh against its post-processed copy from a rejected result in one scratch run. Before attributing a failure to a producer, census the output before and after every post-processing step. Give producer and validator one shared geometric definition, implemented independently (RA-208).

- **A downstream fix-up is removed, not repaired, and a predicate must use the polygon's own plane.** RA-208 replaced the orientation pass's first-triangle normal with the Newell normal. The pass then flipped 0 pipeline quads, because completion already rejects quads facing away from the source. It was a dead second writer of an earlier stage's product, which DESIGN §3 forbids.

  RA-208 also gave the validator completion's axis projection. That drops the coordinate nearest the normal, which can be 55° off it, and so accepted 17 Vase quads that cross in their own plane. RA-208's "35,416 → 4" relied on that shared blind spot.

  Before repairing a post-processing step, count how often it fires on correct producer output. Check a candidate predicate against the measured witnesses it is supposed to catch, in the projection it actually uses (RA-209).

- **Census every contact a first-failure validator hides, and check predicate units.** The strict validator stops at its first self-intersection. The all-pairs census showed 342 contacts, all false: a length tolerance compared with an area-unit determinant, and fans across concave quads. Fixing only the reported pair would have exposed the next false one. Before attributing a "global overlap" to a producer, count every contact under each candidate predicate. Then make the producer reject what the validator reports, at the same tolerance (RA-210).

- **Count what each output defect sits on, and prototype the fix before freezing it.** RA-211 joined every Vase quad with a >170° corner back to the arrangement node at that corner. 90% sat on degree-2 representation vertices that three count writers treat as breakpoints. The obvious fix (skip those vertices) was falsified in a scratch prototype within one turn: it exposes reflex L-corners declared convex, sliver cells and a latent side-attribution offset, and it rejects the whole mesh. Freezing it from the census alone would have regressed Vase from a produced mesh to no mesh. A struct field also changed every arrangement digest through a `sizeof`-dependent memory estimate, until it was placed in existing padding. Check digest-hashed memory estimates when a data-model change should be behaviour-neutral (RA-211).

- **Check which producer a fixture runs, and check density against the metric, before owning a quality failure.** RA-211 used four phase-front fixtures as falsifiers for legacy-fallback changes they never execute. It attributed Vase's flat corners to the count model without noticing that the layout was about 20× denser than the target. Seed provenance showed why: 1,131 of 1,416 seeds came from relief critical points that DESIGN never mentions. One environment-gated scratch probe (no relief seeds) cut the arrangement from 26,817 to 1,184 cells. The same re-entry found the report's `normalP95` failing only because of a first-triangle normal (121.56° against a true 3.74°): fix one order-dependent predicate and grep for its siblings (RA-212).

- **Before extending a producer, check that its domain is DESIGN's unit and that it reads the plan it must conform to.** A runtime-free Review saw a source-global singularity guard and chose a "singularity-capable phase front". One scratch probe showed that Vase's A2b plan already holds three certified singularity-free discs. The producers construct per source region, and none of the produced fixtures consumes A3 at all (Plane: 32 boundary edges against A3's 42). The same probe found a constraint no producer can beat: on a disk with one +¼ singularity, the field turns −270° against the rim, so any pure-quad mesh needs net +3 irregularity. Count the plan against the output, and check the fixture's gates against its field topology (Poincaré–Hopf, quad index sum), before freezing producer work (RA-213).

## Contracts, planning, reviews, and durable records

- **A Review that needs runtime is mis-scoped (RA-214).** Under `REVIEW_TURN_POLICY.md` §4.3 a Review or
  DEFN is runtime-free. If a decision needs a measurement, find the smallest *product* slice that would
  publish it, and let that slice's TB measure it. Examples are an oracle, a representation or a producer
  stage. Do not run a prototype inside the Review. Three agent blockers on this point (RA-200, RA-201,
  step 58) were called "procedural" when they were governance. A convention written in a handoff is not
  a policy exception; only the user can amend policy.
- **A Review freezes the test; a CB never designs one (RA-215).** The step-61 decision rejected the only
  witness without tracing which producer runs it. Under an A3 plan, a rail-touching region is always
  curved-disk produced. It then told CB104 to "author the smallest non-vacuous test, or stop". When a
  Review cannot name a witness, it must trace the producer dispatch under the fixture's exact options and
  freeze the test, or stop itself. Bind every falsifier to the predicate that produces its outcome. A
  tamper that no product predicate rejects (here, span attachment of a single-sided interval) is an
  oracle in the test or a registered gap, never an expected rejection.
- **An "exact" contract must name the arithmetic that decides it (RA-216).** The D7 decision required
  the nearest integer of a sum of square roots and an algebraic inverse for breakpoints, then told the CB
  to stop if that could not be built. The kernel decides one root; the only multi-radical code is
  exponential in the number of roots. Before freezing an exact rule, write the predicate that decides each
  output and check the kernel has it at the size production needs. Where DESIGN makes the quantity an
  objective, a defined exact integer function (here, run-wise integer square roots) is exact enough.
  Check that a consumer exists before specifying a representation change, and split a
  production-affecting change from an inert one.
- **Agreeing functions share one decomposition; a rounding must not erase a part (RA-217).** The D7b
  decision split runs at conditions the D7 count never uses, and failed closed when a run's floor weight
  was zero, which would have made an unconsumed placement edge case a baseline-build failure. A function
  that must agree with another reads its decomposition through one shared function. Where rounding to
  zero breaks an invariant (here, reversal at a run join), choose the rounding that cannot reach zero
  (ceiling) from the same exact quantity instead of adding a failure. Before switching a stored
  representation, grep the accepted tests for assertions on the old encoding and amend them in the
  switch CB, registered by the Review.
- **A decision without an executing turn is not progress (RA-223).** RA-222 decided a dispatch rule
  and froze only a count receipt. Look for the half of a rule that is unconditional and inert in
  production (here: a chained plan can never be built by a uniform lattice), land that half with
  a test that injects the new input, and let the test report which producer ran. Check the producer
  in the middle of a dispatch chain too: it must pass the region on, not reject it.
- **Ask what a per-region quantity depends on before publishing it upstream (RA-224).** The side
  corners looked like region state: a gauge built by transport from a root face. At a rim node that
  only its two rim arcs reach, the gauge difference is the transport across that vertex's own faces,
  so the corner is a property of the vertex and the field. Check locality first; it decides whether
  the product is a list of source vertices or a table per region. Then land the product unwired and
  prove it equal to the consumer's own derivation with a test that shares no code with it, before
  making the consumer read it. A decided mechanism ("the producer reads the product") is still a
  claim: check which of the consumer's cases the product covers.
- **A registered prediction that fails is a finding (RA-224).** RA-222 predicted the chained count
  would equal the uniform lattice; TB98 showed 10 against 8. Read each receipt against its
  prediction when the gate closes, and carry the difference into the switch's digest plan.
- **A model must take its barriers from the code it models (RA-225).** RA-224 checked a test's
  expected corner set with a Python model that assumed a transport across every interior edge. The
  atlas has none across a hard-feature edge, so TB100 closed 937/938 on the expectation, not on the
  product. Before trusting a model, list each call it replaces and read where that call can fail.
- **Check that a defect can occur before designing its cure (RA-225).** Four reviews built a 16-turn
  plan to keep corner stops apart for two fans at one node. A chain joins only at a node with
  exactly two incidences, and such a node has four, so no chain ever passes it. Trace the failing
  path through the consumer's own guard first. If the guard already excludes it, write the guard
  down as a control test and withdraw the plan. Keep the parts of a rejected plan that stand on
  their own (here: a derived witness, one owner, an exact rule).
- **A second producer does not need the plan; it needs to step aside (RA-222).** D4 asked the uniform
  producer to consume A3 or decline. Declining keeps one reader of the plan and is one line, but it
  moves three green fixtures to a producer with a stricter precondition (equal opposite sides).
  Before freezing a dispatch change, name the precondition of the producer that inherits the
  region and measure it per fixture with a test-only receipt.
- **Split a patch at the stage boundary, and re-review your own freeze (RA-221).** RA-220 froze one
  patch holding an A3 factory and three A4 consumer rewrites. The factory was testable alone; the
  consumers were not separable from each other. Split where an independent test exists and say why
  the rest stays together. The same review had re-implemented an accepted helper to dodge a linear
  search: fix the helper's cost and share it instead. A switch condition needs evidence per model
  class, not one fixture; write the conditions as a numbered obligation list.
- **Ask what the old representation guaranteed by accident (RA-220).** Per-arc counts made opposite
  sides of a region agree on structured source meshes, although A3 only solves parity. Chaining
  one kind of rail and not the other removes that agreement. Before switching a representation in
  stages, list what each consumer checks across spans (here: opposite sides equal) and whether a
  mixed stage still satisfies it. Land the consumers first, unwired, with one test where the old
  and new inputs must give the same product and one receipt that measures the case in doubt.
- **Freeze what is decided; name the rest as its own turn (RA-219).** RA-218 asked one definition
  to freeze three patches, and the third rewrote consumers of an interface the second introduced.
  The turn also reached the implementation agent, which resumed it five times and froze nothing.
  A definition closes when its independent patches are frozen and the dependent one is a named,
  Review-only turn with its rules written. Put policy (rails, stops) in the factory and let the
  validator check structure only, so the validated product does not pull in upstream inputs. Check
  a helper's contract standalone: a duplicate span hid a chain with no span until the model row
  `{0,0,4}` was written.
- **Put a change in the stage that owns the quantity (RA-218).** The D5 attempt kept A3 spans as they
  were and proposed a separate chain product next to them. Each gap that choice opened became a new
  proof gate (fragment sides, corner re-derivation, identity migration, a production join before any
  code), and the turn stalled for 13 hours without a patch. D5 changes a scheduling count, so the
  scheduler's span set changes, and the topology stage stays as it is. When a definition keeps
  growing gates, re-ask which stage owns the quantity before adding another one. Read upstream
  products (here, feature-curve corners) as authority rather than re-deriving them, and land the
  smallest pure function with hand-built tests first.
- **Plan from the current normative contract and reachable implementation.** Before freezing an
  obligation, identify the actual producer, owning stage, live branch and witness class; confirm it can
  be expressed at that checkpoint. Do not retroactively require a later milestone's capability or treat
  similarity of names as ownership. A blocked successor cannot be made a prerequisite of its own
  predecessor.
- **Keep definitions and their validation mutually traceable.** State a rule and its exact predicate
  first, then derive verification tables from that same rule. When amending a definition, review
  dependent definitions, tests, prohibited corrections, supersession/index entries, and every
  implementing consumer. Do not attach a newly written part without activating it in the authority index
  and supersession text.
- **Require actual preflight before mutation.** A design or Review precondition that fails should stop a
  proposed fix before source changes or a costly gate. A stop is valid progress when it prevents an
  unsound change; it is not an invitation to bypass the precondition. Stop rules must themselves have
  finite, operationally useful bounds rather than magic numbers or budgets derived after work is
  consumed.
- **Write corrective measures as executable obligations.** Name exact behavior to preserve, the
  producer/consumer audit boundary, permitted and prohibited modifications, witness preconditions,
  failing and control cases, and falsifiers. “Convert all consumers,” “fix the owner,” or a
  line-number-only task is incomplete without a list or a searchable predicate that will find every
  affected reader.
- **Scope Review assertions to verified evidence.** A static review debt must reproduce in exact
  reviewed source before becoming successor work. A claimed theorem needs all premises and its relevant
  witness; a proposed invariant needs independently derived falsification. When a checker flips between
  “remove” and “restore,” freeze the missing distinction before another patch.
- **Review the semantics of refactors, not just their green results.** When moving or inlining
  validation, compare normalized predicates, boundary inputs, rejection kinds, order, and emitted
  details before and after. A passing selector or unchanged call order does not prove the transformation
  preserved each guard. Cite changes by source behavior, not by a misleading abstraction label.
- **Make success and failure symmetric in reports.** Verification must state which checks were run,
  skipped, non-gating, reached, and not reached. A contract's validity should be assessed independently
  of whether a chosen witness happens to satisfy it. Report a proved partial premise and a blocking
  later conjunct separately.
- **Keep deferred obligations visible.** A checkpoint closes only when its own written exit criteria are
  reconciled with primary retained evidence, including the less visible tasks and gates; it does not
  close because the loudest current red cleared. Preserve deferred scope and owner until explicitly
  discharged, and route the next turn to the turn type the required work actually needs.
- **Document only durable decisions and reusable rules in durable locations.** Changelogs own historical
  execution facts, trackers own regression/root-cause status, handoffs own current resume state, TODO
  owns pending tasks, and lessons own general operating principles. Avoid repeating full turn chronology
  across these roles. A failed branch or one-off numeric observation belongs in the owning historical
  report unless it teaches a distinct future rule.
- **Preserve before consolidating.** Confirm acceptance, evidence and current authority before folding
  reports. Resolve or annotate binding links, validate every forward section pointer, and retain exact
  historical attribution through Git. In explicitly protected append-only ledgers, a surviving
  header/marker does not prove the content survived: compare against committed-history
  high-water/content requirements; never replace the whole ledger with a one-entry update.
- **Do not mistake authoring for execution.** A Definition or Review turn can only prove claims its
  read-only or explicitly permitted checks establish; it cannot declare runtime outcomes or implement a
  repair under a diagnostic mandate. Separate Code + Build from Test + Benchmark, and do not invent
  successor authorization from an unfinished or conditionally blocked review.
- **A limitation a specification leaves open must reappear in every later plan.** Carry it either as a
  planned unit or as an explicit exclusion with its consequence for the plan's end state. R9B left inexact
  interior-point parameters open; three later plans did not mention them. The unit plan therefore could not
  close `RP-01` until a full-pipeline diagnostic exposed the gap (RA-87.2).
- **Localize before you specify a design turn.** A definition turn asked to search an unlocalized origin
  across a 21k-line file, and to design five more items in the same turn, stopped with nothing written.
  Review then traced from the logged hexfloats and found the single rounding site (RA-95.1, RA-95.3).
  Name the suspected site and the evidence that locates it before asking for a design.
- **Give every DEFN a reachable exit.** RA-171 asked one disposition DEFN to prove the cause of 85 census
  failures and specify their repairs before TB51 could be frozen. It also allowed only "gated" or "retired",
  with no state for a known failure. The implementation agent could not probe and audited for 7 h without
  closing. Split classification (bounded) from repair (one slice per cause group), and give known
  failures a tracked DEFERRED state, so the coverage gain lands first (RA-172.1).
- **Check completeness against what is built, not against the gate's own scope.** RA-172 and RA-173
  called 916 tests "the complete inventory" because they matched the four gate binaries. The same
  package shipped a fifth test binary (23 tests) that no gate or census had ever run. A membership
  claim must be executed against the package's real test listing (P8), not asserted by Review (RA-174.2).
- **Re-observe a deferred row at current source before planning around it.** The P13 decision built a
  timeout-registration CB and TB on dispositions taken before CB55. When re-run, the three rows failed for
  three different reasons, and none was the planned one: a 23× performance defect, an O15c width overflow
  and a DESIGN slit gap. A one-fixture-per-process scratch probe with stack sampling found all three in
  minutes, and Review scratch probes are a duty, not a breach of "runtime-free" (RA-166.6 F6, RA-188.1).

- **A frozen prediction must carry every caveat of its source, and a census item marked inferred must not become a frozen prediction.** TB-REV-194: the switch DEFN froze 37 although TB-REV-192 adv. said "counts assume additive segment counts" (D7 counts are global parity-constrained roundings), and froze "fragment diagnostics unchanged" although census 2 marked diagnostics inferred (they are emitted during plan construction, one record per region) (2026-11-28).

- **Before accepting a broad "general contract" successor, census which existing components already cover each part, and split the work along DESIGN's own ownership seams (DESIGN §4.9: combinatorial constructibility versus injective embedding) into independently testable turns** (TB-REV-195 adv., 2026-11-28).
- **A budget check placed before a dispatch changes which refusal an out-of-range input receives.** HR4 admits disc sizes before the rotation dispatch, so an oversize disc now refuses `ResourceBudgetExceeded` where it refused `OutsideConstructionDomain`. Name that change in the DEFN, and pin the adjacent gated rows (1016–1019) unchanged so the gate proves it.

## Build, artifact, workflow, and tool mechanics

- **Verify the postflight guard itself.** A Python generator has its own local scope. At module scope,
  use an explicit captured inventory or module variables for a presence check; never treat a skipped
  comparison as evidence of unchanged bytes. Preserve an invalid attempt and repeat the immutable gate.

- **Preserve exact source/package authority across stages.** Pre-package and package checks must name
  the same semantic SHA unless a source change explicitly invalidates the earlier check. Control-plane
  commits and workflow markers are not implementation source. Validate full digests and manifests;
  source/archive layouts, binary identities, and runner environment must match what the actual
  executables consume.
- **Verify executable and fixture portability before interpreting reds.** Archive bytes can survive
  transfer while executable mode bits do not; preserve mode metadata and reject rather than patch an
  immutable test package in place. Extract source using its recorded directory layout; independently
  verify the fixture path *resolved by the binary*, not merely that an identically named fixture exists
  elsewhere. A harness copied from a template has validated only what the template's own tests
  exercised. If the copy adds fixture-loading tests, add a positive control that loads the same fixture
  (RA-108: the template's tests loaded no fixture, and it staged them one level too high).
- **Inspect actual tool and build API contracts.** Reusable workflow caller permissions must cover every
  nested job, even conditional branches. A workflow definition and its trigger must be ordered according
  to the documented mechanism; use the durable dispatcher where authoritative, never gratuitously
  duplicate temporary callers or reusable logic.
- **A remote push must advance the intended ref.** Verify the branch and resulting head SHA after
  writes, and use compare-and-swap or explicit ancestry authority. A command that pushes a named local
  branch may succeed without pushing working HEAD. Concurrent agents can enter the same named turn;
  inspect the current authority and avoid overwriting work rather than inferring ownership from a turn
  name.
- **Treat files, containers and tool outputs as live objects with contracts.** Materialize
  value-returned ranges before passing iterators; handle moved-from containers safely. Check that
  packaged code really executed, required fields were serialized, and path/byte authority survived each
  API boundary; neither a non-null pointer nor a successful RPC implies semantic validity.
- **Use evidence-focused tool calls.** Prefer one verified immutable package/source snapshot for many
  local inspections, structured summaries over repeated log greps, and an explicit bounded retry only
  for a diagnosed orchestration failure. Do not replay unchanged deterministic failures, perform broad
  searches to justify a specific known action, or optimize call count at the expense of exactness.
- **A frozen manifest is code for its harness.** Before freezing, run the harness's own schema
  check on it, and give observation runs (censuses) a kind whose REDs are evidence rather than
  control failures. RA-169/170 froze site text and parameterized names the harness rejected, and
  GUARD rows that would fail on any census RED; each cost a zero-execution CI turn (RA-171).
- **Reduce a floating rule algebraically before making it exact (RA-226).** The rim branch rule
  projects, normalizes and compares cosines. Written with one in-plane inner product and squared
  cosines it needs no square root, no division by a length and no assumption that the edge lies in
  the face. If an exact version seems to need the sign of `a + b√r`, look for the form that does not.
- **Test an exact predicate with inputs the rounded rule cannot separate (RA-226).** Three inputs
  within one rounding unit, or inside the old tolerance, must get three different exact answers.
  The old rule gives one answer for all three, so the test fails if the old rule is renamed.
- **Exactness is owed where one rounding unit can turn a decision (RA-226).** The tie band and the
  threshold of the rim rule are such places. The fan carry's forward test has a 45° margin under
  principal matching, so it stays; record the bound and its limit instead of replacing the code.
- **A producer that no other producer can replace must consume, not decline (RA-227).** The D4
  uniform answer (decline under a plan) did not carry over to the annulus: the bounded-disk
  producer stops at Euler ≠ 1, so a declined annulus has no producer. Check the dispatch chain for
  a successor before reusing a decline decision.
- **Read the locator before assuming where breakpoints land (RA-227).** A chained span spreads
  its ordinals over runs by weight, so a run boundary is a breakpoint only when the weights divide
  exactly. A consumer whose lattice needs a breakpoint at every source vertex cannot read a chain
  that bridges one. Measure it per edge with a receipt before freezing a reader.
- **Before a producer switch, list every gate row that runs that producer (RA-228).** The census
  covered the benchmark Cylinder only. Row 729 runs the same mesh at another length ratio, where
  A3's parity solve may give paired rims different counts. Put the measuring receipt on that row in
  the unwired CB, and make the switch CB depend on what it shows.
- **Keep a split exact when the consumer already places that exact point (RA-228).** Requiring
  `k/n` exactly lets the annulus keep its own coordinate expression, so its lattice stays
  bit-identical. Allowing any matching split would have needed a rational-to-double conversion
  with no guarantee of exactness. Narrow the rule and record which case it now rejects.
- **Gate a switch on the predicate the consumer actually needs (RA-229).** RA-228 routed on
  "unchanged counts" (`equalOutput = rimEdges`), which is stronger than "readable", meaning both
  rim edges of a strip have equal plan counts. TB109 failed the stronger test and settled nothing.
  Print the consumer's own predicate in the measuring receipt, and use count neutrality only to
  register digests.
- **Stage a pipeline-wide switch behind an off-by-default option and measure it on the real
  fixtures (RA-230).** A switch that changes every boundary fixture's plan and producer cannot be
  registered runtime-free. Landing it off by default, with a second run per fixture printing what
  it builds, keeps the gate byte-identical and gives the activation turn exact numbers to
  register. Check first that the option is not hashed into any digest.
- **A synthetic witness can expose a defect the switch did not cause (RA-231).** The smooth-rim
  disc, added to measure the switch, failed under the old schedule too. Read the old-path line of
  a paired receipt before blaming the change. A failure reported only as "aggregate" needs a
  receipt that prints every measure behind it before any cure is designed.
- **Match a measured number to the geometry before calling it a defect (RA-232).** The disc's
  Jacobian p5 0.19509 is exactly sin 168.75°, the rim angle of a 32-gon at a corner cell. That one
  check turned a "completion failure" into a fixture property. Also read how the measure is
  normalized: the size ratio treats rail edges as on target, so a low size percentile describes
  interior edges.
- **A receipt that predicts both hypotheses settles the owner in one gate (RA-233).** H1
  (grading) and H2 (parity) predicted opposite `switch-size`/`switch-spans` values, and TB114
  decided it. When every repair changes a contract the user owns, stop at a named decision with
  the costs written out, and keep only decision-independent measurements running.
- **Read the diagnostics a registered RED already prints before adding new ones (RA-235).** The
  atlas wrote vertex 49's full port partition to stderr in every census run. A parity check on
  those lines (4 classes where 4 − index = 5) located the defect class without any new run. The
  new receipt only adds what the old lines lack: the directions.
- **Turn a count mismatch into an identity before changing the counter (RA-236).** The class
  union already merges a separatrix counted twice, so `classes + straddles = 4 − index` holds
  for every valid fan. That proved edge ports cannot change any singularity that passes today,
  and let the report-only detector check the identity on every run before any wiring. An
  unfolding model fed with the receipt's directions and the repository mesh located the
  straddle exactly.
- **Before adding a mechanism, check whether the consumer already handles the same configuration
  elsewhere (RA-237).** The straddle predicate turned out to be exactly the precondition of A2a's
  grazing transit. So the edge port needs only a zero-length departure into the existing slide,
  not a new trace mode. Where the accepted rule depends on vertex numbering (the slide direction
  reads `carrier.second()`), make the producer's condition strong enough that either numbering
  gives the same answer. Prove a synthetic fixture's predictions with a model before freezing a
  test that cannot be run in the Review.
- **A sign test on one vertex weight is a proxy for a direction; name the geometry it assumes
  (RA-238).** "Negative weight on S" means "moving away from S along the edge" only when the
  face's third vertex projects inside the edge. Vertex 367's start face is obtuse at S, so the
  proxy refused a real port and the accepted grazing rule could not decide its slide. The exact
  quantity (the direction dotted with the edge, from the barycentric weights and the stored
  doubles) needs no square root. Before replacing a proxy in an accepted consumer, keep the
  change to the configurations no gate row reaches and log the rest as an obligation to measure.
  Fit the model to every logged decision first (11/11 here) so it is known to read the code.
- **When a failure prints only its code, enumerate every entry that can reach the predicate
  before guessing the stage, and print the published locus before measuring (RA-239).**
  `BranchContinuationDegenerateEntry` needs a zero barycentric weight on a corner with a negative
  direction. Checking each kind of entry (interior edge, port first step, edge-port departure,
  vertex entry) left only the vertex transit, whose owner is elected by geometry alone. The
  pipeline already kept the failure locus in `terminalFailureLocus`, but the test printed only the
  code. Make the measuring receipt fire on the exact predicate the failure needs, so green rows
  stay silent, and keep the locus print as the fallback in case the enumeration is wrong. Read
  the frozen definition of each datum the decision consumes (here AX1's arrival ray): an
  implementation can satisfy the amendment in one arrival mode and not in another.
- **When a failure has two candidate causes, test each at every failing instance, not only at the
  one that terminated (RA-240).** TB120 logged three vertex stars without outflow. A model of the
  developed fan reproduced every logged owner and every in-sector flag. The AX1 carrier-ray seed
  fixed the terminating star (137), but at the other two the AX1 owner was unchanged, and at vertex
  48 no sector's field left the vertex at all. A conformance fix chosen from the first instance
  alone would have moved accepted rows and still left BunnyRandom RED. Check whether any candidate
  could succeed at all (here: does any sector flow out?) before comparing seeds.
- **A user-owned configuration at a new location usually already has a rule elsewhere; find it
  before designing one (RA-241).** D12 = A's "two fields point at each other across a radial edge" is
  the atlas straddle at a singular vertex. That rule already decides with the exact along-edge
  advance and departs through the edge-port path, so the regular-vertex case reuses both. A
  conformance switch measured neutral on every accepted row (CB140 → TB121) needs no option
  staging. When it and an answered decision change the same stage, and each fires only on its
  own predicate, freeze them in one CB with a receipt for each.
- **The dispatcher's concurrency group holds one pending run.** A later push cancels a run that is
  still queued, so dispatch several runs only one at a time, after each has started (RA-92.1).
- **A TB runs the full current gate even when its CB touches no gate binary.** A CLI- or GUI-only CB
  still needs the gate run (`Turn_Cadence.md` §2). Build the gate targets in the same tree as the extra
  targets and stage them as the standard package, so one TB covers both (RA-187).

- **First equal face entry is not necessarily first geometric overlap (TB134).** Include edge-slide pieces before a regular vertex. Bound runtime arrival using source-backed path pieces and the actual priority policy; unknown slide starts can be enclosed by triangle inequality and convex endpoint bounds. Disjoint bounds prove order without inferring it from trace IDs. Exact onset identity still requires the exact carrier entry, not a decimal display.
- **Check the record stores a locus before defining ownership there (RA-256).** A dropped intermediate, such as a slide start used only for length, makes the locus impossible to represent downstream. Parallel same-branch traces are related by a scaling about a shared vertex, so their order along an exit edge follows from their entry order; confirm the ratio in a second face.
- **Compare the dispatch conditions of two paths that compute the same quantity (RA-257).** If only one path takes a branch (for example traced versus recomputed exit on edge-departure segments), that is a defect, not an unverified hypothesis. When a Review's only successor is another Review, land the computation every outcome needs as unwired helpers.
- **Freeze a "measure first" step in the Review that names it (RA-258).** Prose obligations get dropped when the next Review reorders the track. Before scoping a recomputation defect, read every call site's override arguments, since both sides may recompute. When a record has no dispatch flag, define the affected set geometrically and compare points by coordinates, not by edge key.
- **A switch that makes a receipt's condition impossible also makes "zero lines" a criterion that tests nothing (RA-259).** Name the real test (the fail-before row and the equality) and schedule the receipt's deletion. When a definition has stayed on the Review track through three Reviews, write it in the current Review and freeze the decision-independent helpers it implies.
- **When a recomputation defect is closed at one reader, grep every reader of the same record for the same shortcut (RA-260).** H3 was fixed in the classifier, but the same chord (entry to slide end, skipping the slide start) survives in seven geometry consumers. Before switching a representation that every segment of a kind passes through, count that kind per fixture. A contact-line census is not a census of the kind.
- **Classify each reader before listing it as a defect site, and check per-row counts before calling a defect latent (RA-261).** A field read as an end point is correct even when its use as the far end of a straight piece is wrong. A contact-line census said zero slides on the sphere rows; the proposal receipt found 1,200.
- **Before a coordinated multi-certifier switch, split consumers into layers by what they read, and measure the published case, not the proposal (RA-262).** Region and cut-graph certifiers read traversal (segment, carriers, orbits), not `sourcePath`; for grazing they were already right, so only the validator and geometry readers had to change. A pre-commit receipt counted 1,200 slides but said nothing about how many were kept, traversed and published.
- **Before scheduling a gate-invisible switch, ask which fixture will witness it and what blocks that fixture now (RA-263).** No network can be hand-built, so a cutover with no publishing fixture lands untested end to end. The sphere blocker (O47) was already defined and independent, and fixing it first creates the witness.
- **A receipt for a planned switch must call the switch's own predicate helper, and an "inert" field lands with its first reader (RA-264).** EC1 re-implemented the EC3 entry/entry rule beside the accepted `first_field_aligned_carrier_contact`, so the census would have measured a copy; its field had no reader and no injectable digest, so its only test checked `std::optional`. Move such a field to the turn whose pure helper can inject it, and freeze the successor TB in the same Review.
- **Apply a normalization from its frozen definition, not a later paraphrase, and read a census for the configurations it reveals (RA-265).** N3 (TB131) splits records at the prefix precisely to absorb the two-insertion `std::async` race; a paraphrase ("sort contiguous lines") turned the same race into a strict mismatch and held two turns. The EC1 census also showed BunnyRandom entry coincidences on consecutive edges, which is a co-directional merge, so the switch had to be restricted to transverse contacts before freezing.
- **Before freezing a consumer for a new record shape, trace what the existing dispatch already does with that shape, and give the switch its deciding measurement (RA-266).** The prose EC2b plan required a cut edge and injected network tests; reading `trace_event_position` and `build_node_loci` showed an edge-carrying contact already resolves to the struck entry, so only the face-contact classification (`{k, 0}` beside `{k, ∅}`) and the duplicate cut-crossing node were faulty, and a non-cut carrier needs no crossing at all. EC3 terminates the later trace, so the receipt now prints the arrival order and face relation the EC3 freeze needs.
- **Before defining a "missing" rule for a tie, grep the producer's existing decision table for that ordering, and trace what the existing record fields already hold in the new case (RA-267).** The TB145 Review asked a definition turn to invent symmetric semantics and a new "preceding exit" binding. But `field_aligned_contact_termination_decision` already maps `Inconclusive` to both-stop, and the pre-commit struck index equals the other trace's end when neither commits. The real gap was elsewhere: a cut edge splits only at trace crossings, so a mutual stop on a cut edge needs its own split point.
- **Read a premise test's assertions yourself before predicting its outcome, and read an Euler residual as a count before calling a failure "downstream" (RA-268).** RA-267 predicted row 393 PASS from an audit summary that omitted its strict `struckSegmentIndex <` bound. TB146's "cut-search exhaustion" already had an exact reading in the row 686 oracle: c=1, every face a disc, χ 6 vs 2. Each transverse trace crossing without a node adds +1, and the switch that registered two crossings lowered χ by exactly 2.
- **Before predicting a flag's value, read what the flag compares; and judge a falsified sub-prediction against the measurement it sits in (RA-269).** RA-268 predicted `faces=different` for the sphere's slide contacts, carrying the EC3 non-slide criterion over without asking what `faces` compares (the entered face against the wall's *sliding* face, which is the same face for a crossing). The TB147 Review then dropped the whole slide hypothesis on that sub-detail, although it measured exactly four slide contacts against a +4 residual, and it froze a prose all-pairs census instead. Read the count first. Check the code path that drops the candidate (logged → `return`; the classifier sees only a chord). Then measure ownership of the named loci with an exact test-only receipt, not a generic classifier.
- **Before freezing a consumer for a new contact, measure which side ends there; the arrival order picks the record shape (RA-270).** The TB148 Review froze an inert "slide-interior" consumer while not knowing whether the moving trace or the wall is later at the contact. If the moving trace is later, the ending record already exists (the carrier stop) and only the struck slide-piece position is new. If the wall is later, the producer never even detects the contact (no slide-vs-exit comparison). Also check every observer that will read the repaired output: a chord-reading oracle cannot see an endpoint on an edge slide, so it must switch before the TB that reads it.
- **When a freeze restates comparison rules, copy the whole frozen rule set for each scope (gate N1–N3, census N1–N4), and before freezing a repair that cuts a trace at a new kind of point, check that the production path representation can contain that point (RA-271).** RA-270 copied the gate-only rule list into a census criterion and caused a STOP. It also scheduled a slide-interior cut while `build_arcs` still writes each slide as a face chord that cannot pass through the contact.
- **Before freezing a test for a validator change, check that the case can reach the validator past any exact replay, and before adding a field to a digest, list every printed line that embeds that digest (RA-273).** The prose CB168M required an accepted two-piece arc, but `make_from_candidate` replays against the all-ones producer, so only a pure helper (or a structure-vs-replay error-code split) can witness it. It also hashed the counts into the plan digest, which the census prints (`global-topology-plan=`), so its own MATCH criterion would have failed. While a new field is a function of fields the digest already covers for every valid plan, leave it out and add it when it first carries information.
- **Before scheduling a classification turn, check whether a frozen contract already classifies the readers, and build the inventory from every builder that copies the field, not from the functions named in the last Review (RA-274).** EPO-1 already split readers into traversal and geometry, so the TB151 successor DEFN only repeated it, with no exit. RA-273's inventory named two Mandatory-only functions and missed both conformity input builders, which copy every arc's `sourcePath` into span support: a slide bend starts a new metric run there. A side rule stated as "forward orbit to F" must also be checked against the existing dart conventions (the third-edge and mandatory rules make forward the arc's left), because a trace can slide either way along its face's edge.
- **A geometry reader on a trace arc reads the arc's own published pieces, not the segment's, and a frozen wiring change needs a test that reaches it (RA-275).** RA-274 S4 told the next Review to read `exact_trace_segment_pieces`. That function returns the whole segment, but an arc that starts at a cut inside a slide owns only the edge piece after the cut, and that is exactly the arc the stop switch creates. The O49 rule must read `sourcePath` through `sourcePieceCounts` (EPO-3), the same decomposition the graph publishes. The frozen CB168P was also reachable by no fixture: the ownership function is file-local, and nothing certifies with an edge-only part. Its "strict MATCH" TB would therefore pass whether the wiring was right or wrong. When no fixture reaches a change, freeze a pure accessor with a real-producer-output test and state in the Review that the integration is still unwitnessed. Also check that a new published record does not flip an existing predicate, as writing `traceFragmentSides` for uncut faces flips `trace_crossed()`. Freeze diffs with context and preimage hashes, never zero-context insertions.
- **Before freezing a reader change, find every reader of the concept, including readers of the raw records, and trace every helper a frozen test calls (RA-276).** RA-274 built its reader list by grepping the new field and missed three ownership readers that read trace segments directly; RA-275 inherited the gap. RA-275's test also called a chord helper that returns nothing for slide segments, so it would have failed. Ask which records a switch actually changes before putting a fix on its path: O49's readers read segments, which the producer switch leaves alone. Before freezing a switch, run its own helpers over the real fixture in a test-only receipt; until then its precondition is unmeasured.
- **Before scoping a ray helper to one locus kind, read how the node builder places nodes (TB153 Review).** With no cut edges `build_node_loci` gives a mesh vertex a vertex locus only at singularity ports and mandatory-edge endpoints; any other vertex event gets the event's edge locus. A vertex-only helper would never see the sphere's slide ends, so CB169 covers both locus kinds and its receipt prints which kind each slide end has.
- **Reconcile a count discrepancy arithmetically from the match result before calling it unreproduced (TB153 Review).** The re-derivation counted 528 `slideContactArrival` lines in TB153 against the report's 492 and TB152's 504. Rows 1–967 matched and row 686 differed only in its sphere record, so 528 = 504 + 24 lines from the new row 968, and 492 is rows 1–967 minus row 686. The numbers described different row sets.
- Before switching to a stricter reader, check each new rejection against the inputs the old reader accepted on every gate row, not only the deleted codes (TB-REV-170 adv. A5).
- Read every field of a RED's exception line before freezing a receipt; a per-face record can decide the reason by elimination (TB-REV-170 adv. A1).
- A classifier that types pieces by carrier must share the geometric predicate its consumer rejects on (TB-REV-170 adv. A2).
- When a repair removes a misreading, list what the misreading supplied by accident before predicting the gate (TB-REV-171 adv. B2).
- An edge-coincident arc separates two faces: credit both incident faces, each with its own side, as cut arcs already are (TB-REV-171 adv. B3).
