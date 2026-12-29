# 3.2 Identity and lineage

Part of [Phase 3 — Construction](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E06-T01 — Bind corners and sides to exact source points (M)

- **Purpose:** Equal corner identity must imply equal source geometry.
- **Depends:** E02-T06, E02-T10, and E05-T04.
- **Output / action:** Store an exact point for each corner. Bind each side path to its corner points, source chart, and wedge.
- **Test evidence:** Test a valid path, a translated copy of the same key, a displaced point, and a discontinuous side.
- **Acceptance:** The valid path ends at its corner points. Each changed point or endpoint returns a typed refusal.

### E06-T02 — Project lineage from checked equivalences (M)

- **Purpose:** Lineage must not depend on member order or duplicate records.
- **Depends:** E06-T01 and E06-T06.
- **Output / action:** Project sorted unique lineage only from checked relations with relation and wedge provenance.
- **Test evidence:** Permute members, duplicate one member, remove relation provenance, and remove wedge provenance.
- **Acceptance:** Permuted and duplicate inputs produce equal lineage. Missing provenance refuses.

### E06-T03 — Publish phase-front identities once (M)

- **Purpose:** Consumers must not invent vertex identities or quad cycles.
- **Depends:** E05-T09 and E06-T01.
- **Output / action:** Add immutable vertex identity and oriented quad-cycle products to the phase-front output. Make downstream stages consume them.
- **Test evidence:** Compare published identities with an independent reconstruction. Tamper with one vertex and one cycle.
- **Acceptance:** Valid consumers preserve published identity. Each tamper refuses. No downstream stage changes identity.

### E06-T04 — Store typed source-edge rail keys (S)

- **Purpose:** Rail identity must not depend on feature-map row numbers.
- **Depends:** E02-T02 and E05-T09.
- **Output / action:** Replace raw feature-map integers in rail fields with SourceEdgeTopologyKey values.
- **Test evidence:** Rebuild a rail after a face-row permutation (a diagnostic until E14-T03). Add a wrong-owner key.
- **Acceptance:** Permuted builds have equal typed keys. The wrong owner refuses. No rail identity field stores a raw feature-map integer.

### E06-T05 — Include seams and occurrences in source-grid eligibility (S)

- **Purpose:** A region with a seam must not pass an incomplete recovery key.
- **Depends:** E05-T09 and E06-T01.
- **Output / action:** Include source occurrences, isolation seams, topology regions, and support in the eligibility key. Keep recovery outside strict product substitution.
- **Test evidence:** Use a seam-free fixture and a multi-sheet fixture with one missing seam record.
- **Acceptance:** Complete seam evidence passes eligibility. Missing evidence returns NotApplicable or typed refusal. Strict routing never publishes source-grid recovery as D0.

### E06-T06 — Compare full typed identities (M)

- **Purpose:** A hash collision must not merge two source entities.
- **Depends:** E02-T02 and E06-T01.
- **Output / action:** Compare typed semantic values. Keep hashes as indexes or diagnostics only.
- **Test evidence:** Give two distinct identities the same forced hash. Test equal identities with different storage rows.
- **Acceptance:** Equal typed identities compare equal across row changes. Different typed identities stay distinct when hashes match.

### E06-T07 — Reconcile relation ownership and orientation (M)

- **Purpose:** Each seam, rail, periodic relation, and cut pair must have one checked owner.
- **Depends:** E05-T09, E06-T03, and E06-T06.
- **Output / action:** Derive expected relations from accepted cells and the plan. Check exact-once certificate use and opposite side orientation.
- **Test evidence:** Test missing, duplicate, and foreign relations, a cycle-closing relation, and a flipped shared side.
- **Acceptance:** Each expected relation has one certificate and one consumption row. Shared sides have opposite directions. Each mutation refuses.

### E06-T08 — Check lineage from source authority (L)

- **Purpose:** A record and its hash cannot prove their own correctness.
- **Depends:** E06-T01 through E06-T07 and E04-T07.
- **Output / action:** Recompute expected vertex and quad identity from immutable source, cells, relations, and product. Check current producers. E07-T09 adds the region chain.
- **Test evidence:** Check one valid product per current producer. Tamper with one support, cycle, origin, and hash.
- **Acceptance:** Valid products pass. Each semantic tamper refuses. A matching hash cannot hide a wrong identity.

### E06-T09 — Check identity keys ignore row order (M)

- **Purpose:** Reindexing a finished complex does not test identity construction.
- **Depends:** E06-T01 through E06-T08.
- **Output / action:** Check each identity key and relation against fixed-seed permutations of its key fields. Full arrangement rebuilds after permutation move to E14-T03.
- **Test evidence:** Use Plane, MultiFaceSeam, CloseSheets, and two coincident but unrelated sheets.
- **Acceptance:** Semantic identities and relations stay equal after permutation. Unrelated sheets stay distinct. Row or position dependence in an identity key fails the oracle.
