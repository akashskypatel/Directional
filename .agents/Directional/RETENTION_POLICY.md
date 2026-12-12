# Retention Policy

> This file requires EXPLICIT USER AUTHORIZATION to modify or delete. Any modifications or deletions must be reverted during documentation drift audit unless explicitly approved by the user.

> User-authorized 2026-12-08: named-agent operating steps and Google Drive-to-GitHub patch transport are disabled. The remaining agent-neutral requirements and role-based review duties remain in force; see `AGENT_POLICY.md`.

## Purpose

Define which project records are durable, which turn records may be retired, and the authorization required before durable information may be removed, weakened, consolidated, or replaced. This policy is maintained separately from `Future_Chat_Session_Handoff.md`.

Repository cleanup mechanics are defined in `CLEAN_UP_POLICY.md`, including the mandatory **document consolidation performed by every REVIEW turn** (user-authorized 2026-09-03; first applied at `M3-CP4c-3-TB18-REV`). That section is the standing authorization this policy requires for consolidation inside a REVIEW turn, and it is bounded: it never reaches durable project authority, normative definitions, policies, closure records or selector files, and it never authorizes replacing detailed authority with a summary. GitHub Actions workflow and remote-artifact lifecycle rules are defined in `GitHub_Workflow_Policy.md`.

## Durable project authority

The following records are durable project authority and must be retained unless the user explicitly authorizes their removal or replacement:

- `.agents/Directional/DESIGN.md`
- `.agents/Directional/REORIENTATION_PLAN.md`
- `.agents/Directional/Surface_Cell_Architecture_Independent_Design_Review_Report.md`
- `.agents/Directional/Surface_Cell_Test_Suite_Independent_Audit_And_Redesign_Plan.md`
- `.agents/Directional/GitHub_Workflow_Policy.md`
- `.agents/Directional/CLEAN_UP_POLICY.md`
- `.agents/Directional/RETENTION_POLICY.md`
- `.agents/Directional/Regression_Root_Cause_Tracker.md`
- `.agents/Directional/PR_8_Regression_Audit_Inventory.md`
- `.agents/Directional/Required_Green_Selector_Manifest.md`
- `.agents/Directional/LESSONS.md`
- `.agents/Directional/M1_Closure_Record.md`
- `.agents/Directional/M2_Closure_Record.md`
- `.agents/Directional/M3_CP2_Closure_Record.md`
- `.agents/Directional/M3_CP2b_Closure_Record.md`
- `.agents/Directional/M3_CP3_Closure_Record.md`
- `.agents/Directional/M4_CP1_Closure_Record.md`
- `.agents/Directional/Architecture_M3_CP4_DEFN_Frozen_Definitions.md`
- `CHANGELOG.md`
- `.agents/Directional/Future_Chat_Session_Handoff.md`
- `.agents/Directional/AGENT_POLICY.md`
- `TODO.md`
- `tests/TESTING_STRATEGY.md`
- On the **dedicated orphan branch `workflow-mailbox` only**, `.workflow-mailbox/**` immutable workflow run-attempt records, key-local latest pointers, and root `latest.json` global rendezvous (no source files). These records are durable and excluded from source-branch temporary cleanup, subject only to explicit future mailbox-retention policy changes. The working branch is deliberately free of `.workflow-mailbox/**`.
- `.github/workflows/agent-operation-dispatcher.yml` and `.github/workflows/agent-test-benchmark-reusable.yml` durable workflow execution infrastructure
- `.agents/Directional/agent-dispatch-request.json` durable mutable dispatcher request slot; its current contents are control-plane transport, not semantic/build/test authority

`TOOL_USE_CONSERVATION_POLICY.md` and `Patch_Application_Strategy.md` are disabled in full by user instruction on 2026-12-08. Their retained notices preserve link resolution only; neither is mandatory startup reading or active operating authority.

`.agents/Directional/LESSONS.md` is the single durable lessons record; the handoff's "Resume-critical lessons" section was moved there by explicit user authorization and now points to it. New lessons are added to `LESSONS.md` in the section that governs them, never appended to the handoff.

`TODO.md` is the single durable task index. The former root `TODO` and `MILESTONE_G_TODO.md` were explicitly authorized for consolidation into it; their actionable tasks and the pending tasks from `REORIENTATION_PLAN.md` must remain represented in `TODO.md` or their owning authoritative plan until completed.

In addition to the durable set, retain only the current authoritative evidence/report and the single next-turn plan needed to resume work. Superseded per-turn Code + Build plans/reports, Test + Benchmark plans/reports, review plans/reports, evidence indexes, machine summaries, and temporary workflow payloads may be removed only after their necessary durable facts have been preserved according to this policy and `CLEAN_UP_POLICY.md`.

## Handoff, TODO, and changelog ownership

`CHANGELOG.md` is the durable historical record for completed changes and immutable acceptance checkpoints. `TODO.md` is the durable task index. Maintain both separately from the handoff.

- `Future_Chat_Session_Handoff.md` contains the mandatory next action, current immutable authority, live blockers, resume-critical lessons, durable operating sections/checklists, and references needed by a new agent to continue correctly.
- `TODO.md` contains active, pending, blocked, deferred, and completed task status needed to track the product, architecture, and testing roadmaps without duplicating detailed evidence.
- Do not accumulate completed milestone narratives, old artifact tables, superseded turn summaries, historical acceptance logs, or task backlogs in the handoff merely as chronological history; however, this cleanup rule never authorizes removal of sections or content explicitly marked durable.
- When a completed turn creates a durable implementation or acceptance change, add or update the corresponding newest-first entry in `CHANGELOG.md` using its documented style before removing non-durable historical detail from the handoff.
- Update `TODO.md` as tasks are completed, selected, blocked, unblocked, or newly deferred; preserve references to the authoritative plan when detailed requirements live elsewhere.
- Preserve exact implementation commits, artifact/run identities, stable regression IDs, failure classifications, and material operational lessons in the changelog when they cease to be resume-critical.
- Keep unresolved or immediately actionable information in the handoff until it is no longer needed to resume the next turn correctly.
- A changelog entry supplements authoritative per-turn reports; it does not replace the exact evidence report while that report is the current immutable authority.

## Selector files — never consolidated

Every selector file is durable, byte-frozen authority. All selector files live in **`.agents/Directional/selectors/`**:
the numbered `*Required_Green_Selector_<n>.txt` files, `M1_Full_Required_Green_Selector.txt`, the M6
`*Required_Green_Focused_<n>.txt` files, and the `*Selector_<n>_Static_Routing_Receipt.tsv` routing receipts that
belong to them. A new selector file is added there, never elsewhere. They are **not** subject to the REVIEW-turn
document consolidation in `CLEAN_UP_POLICY.md`, and no turn may consolidate, rename, merge or delete one without
explicit user authorization naming the exact files.

The apparent redundancy is the mechanism. Most of the chain are exact prefixes of their successor, but every turn
re-proves that the accepted selector is an exact prefix of the current gate, and **that check has force only
because the accepted bytes are stored independently of the gate file**. Collapsing the chain would make the check
compare a file against itself, so it could never fail. The off-chain files (a superseded or withdrawn branch) hold
unique bytes and are not reconstructible from the chain at all.

`Required_Green_Selector_Manifest.md` is the derived index of the whole set — counts, LF SHA-256, prefix parents,
appended identities and roles. It is additive and grants no authority: **where it disagrees with a selector file,
the selector file wins.** Regenerate it with `tools/selector_manifest.py` after any turn that appends a selector.
A selector filename is not an identity count — read the count from the manifest.

**Relocation record (user-authorized 2026-11-09).** By explicit user instruction, all 54 selector files (45 numbered
selectors, the M1 full selector, 6 focused selectors and 2 routing receipts) were moved byte-identically, with
unchanged filenames, from `.agents/Directional/` to `.agents/Directional/selectors/`. Every file's SHA-256 was
compared before and after the move. Their history continues under `git log --follow`. The move changed no selector
byte, identity, hash or role. `Required_Green_Selector_Manifest.md` stays at its listed path. Tools and harnesses
that read selectors are re-pointed by the implementation agent's exact patch `M6-CP3-CB114-SELECTOR-PATHS`.

## `.agents/Directional` layout — DURABLE, DO NOT DELETE

User-authorized 2026-11-09. Every turn keeps this structure, and new files go to the location that matches their role:

- **`.agents/Directional/` (top level):** documents only. That means policies, durable project authority, `DESIGN.md`, the handoff, ORIENTATION, the tracker, LESSONS, closure and consolidated records (including the `M6_Consolidated_Record_Vol_*` volumes), `Architecture_M6_Frozen_Definitions.md`, and the current per-turn artifacts. The current per-turn artifacts are the current review record and reports and the next-turn exact `.diff` patches. `agent-dispatch-request.json` also stays at its listed path. Per-turn artifacts are folded into the consolidated records once superseded (`CLEAN_UP_POLICY.md`).
- **`.agents/Directional/gates/`:** the current gate inputs that a turn passes to the gate harness: the current gate case manifest(s), the census case manifest, and the current deferred ledger. The handoff and TODO name these by their `gates/` path.
- **`.agents/Directional/selectors/`:** every byte-frozen selector file and its routing receipts (§ Selector files).
- **`.agents/Directional/tools/`:** scripts, harnesses and tool documentation.
- **`.agents/Directional/tools/data/`:** any data file a tool reads by a fixed path, such as harness case lists or source inventories. A tool may read a selector from `selectors/` and turn inputs passed as arguments from wherever they live. Any other fixed-path input belongs in `tools/data/`.
- **`.agents/Directional/evidence/`:** historical evidence data files that no tool reads but that records cite, often by pinned SHA-256. Examples are red inventories, classification tables and superseded case manifests kept as accepted evidence. They are byte-frozen: never edited, consolidated into a document, or deleted without explicit user authorization naming the files.

A file moved between these locations is moved byte-identically with an unchanged name. References to it are updated in the same change, or by an exact patch scheduled as the next implementation turn. When a file in `gates/` is superseded, it leaves `gates/`. It is folded per `CLEAN_UP_POLICY.md` unless a retained record cites it as evidence; in that case it moves byte-identically to `evidence/`.

## Evidence retention

- Raw machine-readable evidence that is still the sole authority for a claim is not stale and must be retained until its necessary facts have been folded into an appropriate durable/current record.
- Never remove the current immutable source/package authority until its necessary facts are captured in the succeeding authoritative report and durable/live records.
- External GitHub Actions artifact retention is governed by `GitHub_Workflow_Policy.md`; repository-side cleanup does not imply deletion of immutable external artifact history.

## Durable-information mutation prohibition — user authorization required

This policy is durable and must remain in force unless the user explicitly changes it.

- Destructive edits to durable information are prohibited unless they are within the approved documentation scope of a Review turn explicitly authorized by the user, or the user explicitly authorizes the destructive edit and its scope. No other turn type—and no general instruction to update, clean, condense, reconcile, keep concise/current, remove stale evidence, or reduce file count—grants that authority.
- A destructive edit includes deleting a durable document; removing findings, rationale, decisions, invariants, design or architecture detail, policies, acceptance criteria, historical evidence or provenance, stable IDs, artifact identities, failed-attempt lessons, unresolved blockers, or resume guidance; replacing detailed authority with a summary; weakening or obscuring prior meaning; or moving information without a durable, traceable replacement.
- **Any section explicitly marked durable in any durable document is itself protected durable authority. Such a section must not be deleted, collapsed into another section, renamed away, replaced with a summary, or stripped of its durable meaning unless the user explicitly authorizes that destructive edit and its exact scope.** Additive/corrective edits are allowed only when the section remains present and its prior durable meaning is preserved.
- Protected information includes design, architecture, policy, remediation and roadmaps, plans, audit/review findings, regression/root-cause history, testing strategy, workflow/process rules, TODO/handoff recovery state, and any other record whose purpose is durable project memory.
- Routine stale per-turn evidence cleanup applies only to records expressly classified as temporary after all necessary facts have been preserved. It never authorizes destructive edits to protected durable information.
- Never remove, weaken, consolidate, reinterpret, or replace a durable document or mandatory instruction merely to reduce file count.
- The REVIEW-turn document consolidation defined in `CLEAN_UP_POLICY.md` is the one standing exception to the authorization requirement above, and only within its written scope: superseded per-turn reports, review records, build reports and consumed plans, folded into their family's consolidated record with their exact filenames and verdicts indexed, after their durable facts are already retained elsewhere. It is a preservation procedure, not a reduction target, and it grants no authority over any document listed as durable project authority above.
- Without the required authorization, edits must be additive or narrowly corrective and must preserve all prior durable meaning. If classification or authority is uncertain, stop and ask the user before editing.
- Before an authorized destructive edit, inventory the information at risk, define the exact authorized scope, and verify the resulting diff against that scope.

## Policy maintenance

Policy content normally belongs in dedicated policy documents rather than being duplicated broadly. `Future_Chat_Session_Handoff.md` is an explicit exception for user-designated durable handoff sections, start/end checklists, resume-critical lessons, and resume-critical policy reminders. Moving policy text between dedicated durable documents is permitted only when the destination preserves the full durable meaning and provenance of the moved rule and no explicitly durable source section is deleted without authorization.
