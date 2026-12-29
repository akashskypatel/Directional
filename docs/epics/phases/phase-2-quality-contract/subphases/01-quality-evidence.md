# 2.1 Quality evidence

Part of [Phase 2 — Quality and contract](../README.md).

[Plan entry](../../../README.md) · [Geometry index](../../../Geometry-epics.md) · [Evidence](../../../Implementation-evidence.md)

The epic goals, scope, and cross-phase notes remain in the linked indexes.

## Task cards

### E03-T01 — Define each quality measure

**Depends on:** E01-T08.  
**Test evidence:** Formula review against docs/DESIGN.md and hand-calculated fixtures.  
**Accept:** One versioned table defines field alignment, relative size, approximation distance, angle, aspect ratio, scaled Jacobian, warpage, and irregular valence. It gives each formula, units, sample set, statistic, and exemption.

### E03-T02 — Build a licensed reference corpus

**Depends on:** E01-T08.  
**Test evidence:** Manifest validation checks each file hash and license record.  
**Accept:** The manifest lists the design cases, the representative matrix, at least three noisy scans, and at least two meshes above 100,000 faces. Every fixture has a source, license, hash, and expected-tier owner. Replace any fixture with unknown license terms.

### E03-T03 — Measure field and size quality independently

**Depends on:** E03-T01.  
**Test evidence:** Hand-calculated field and size fixtures with known source points, field rays, and target size.  
**Accept:** The oracle reads only the source mesh, declared field, target size, and output. It checks assigned axis labels along full lifted paths and straight output chords. It reports intrinsic and export error separately. It reports each size measure and worst entity.

### E03-T04 — Recompute source overlays and lineage

**Depends on:** E03-T01, E03-T02.  
**Test evidence:** Small overlays with known rational intersections, source fragments, feature paths, and cell owners.  
**Accept:** The checker rebuilds the source-to-output overlay from immutable source data. It checks full fragment coverage, reverse quad coverage, source and cell inventories, rail intervals, cut twins, and support keys. It does not accept producer certificates as proof.

### E03-T05 — Recompute topology and embedding

**Depends on:** E03-T02.  
**Test evidence:** Valid quad patches plus fixtures with a T-junction, bad vertex link, duplicate face, inversion, and forbidden contact.  
**Accept:** The checker tests face cycles, reciprocal sides, vertex fans, boundary loops, component topology, and intersections. It distinguishes allowed shared subcomplexes from all other contacts.

### E03-T06 — Check oracle results with exact fixtures

**Depends on:** E03-T03–T05.  
**Test evidence:** Hand-computed products and one controlled fault per checked property.  
**Accept:** Each oracle agrees with the hand result. Each controlled fault fails the named check. Row order and certificate contents do not change an oracle result.

### E03-T07 — Record an early raw baseline

**Depends on:** E03-T02, E03-T06.  
**Test evidence:** Two runs on one platform and one run on each other supported platform.  
**Accept:** The report records commit, platform, compiler, flags, case, producer result, failure stage, available mesh, and raw measures. It records refusals and missing measures. It does not require a disposition tier or a passing product.

### E03-T09 — Separate hard validity from soft quality

**Depends on:** E03-T01.  
**Test evidence:** Tests for source coverage, topology, hard rails, inversion, and named quality misses.  
**Accept:** The policy lists every hard predicate and every soft measure. A soft miss can map to D1. No hard predicate can map to D1, D2, or D3. The design, policy, and verifier agree.
