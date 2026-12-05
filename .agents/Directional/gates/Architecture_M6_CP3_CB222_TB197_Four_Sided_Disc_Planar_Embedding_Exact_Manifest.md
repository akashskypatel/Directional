# CB-222 exact manifest and TB-EXEC-197 contract (2026-11-28 UTC)

Authority:
- [A4 disc embedding DEFN](../Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md) (slice 1);
- [TB-REV-196 adv.](../Architecture_M6_CP3_TB_REV_196_Adversarial_Review_20261128.md) II2–II4;
- DESIGN §4.9, §5.2/§5.3, §16.2.

CB-222 is Code + Build only:
- apply exactly one diff;
- compile the eight GMP/GMPXX targets with `runtimeExecution=false`;
- STOP on any hash, path, patch or compile mismatch, and do not adapt.

## `M6-CP3-CB-222-P13-FOUR-SIDED-DISC-PLANAR-EMBEDDING` — planar embedding of a four-sided disc, compile only, not wired

Diff [`Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Exact.diff`](../Architecture_M6_CP3_CB222_P13_Four_Sided_Disc_Planar_Embedding_Exact.diff): SHA-256 `3752b0b92ac33e56a64e00531a0a84ff1d49b0d94aebad7794df92fb4d73100d`, 27,130 B, +479/−21. It applies on the CB-221 source state.

| Path | Preimage SHA-256 (CB-221 postimage) | Postimage SHA-256 |
|---|---|---|
| `include/directional/geometry/FourSidedDiscQuadrangulation.h` | `33e5661bef66a0a3b324e99c5dab6e3403be1384b32c5a4c37d30d4fc5933394` | `8de5e547f2cf6a63f139cb698559f6b7d017a0828fd52d792f6e85331433eedc` |
| `src/geometry/FourSidedDiscQuadrangulation.cpp` | `07702b42733c227dc03b25d2de9cc74d5c2a1919a7b721773ba96dabdc6e24e3` | `24c02265235cbc3c981fc2023f500235571ecf7aaec97c6b8ba1c9f4a504c560` |
| `tests/FourSidedDiscQuadrangulationTests.cpp` | `7a8c094f27638e7dfdf4dc875819412a188d8214c939dee2c524f7288149cd8b` | `df15e3be592d26b1c3e6e5b3253ea5946dba13de86aa2fa2d9b8df8ee209189f` |

Pre- and postimage hashes were computed by applying the diff in a temporary detached worktree at HEAD, which was then removed.

Content:
- `embed_four_sided_disc_in_unit_square`: exact rational, closed form, no solve. It fails exactly as `quadrangulate_four_sided_disc` does.
- `verify_planar_quad_disc_in_unit_square`: typed failures `MalformedInput`, `BoundaryPositionMismatch`, `CellNotStrictlyConvex`, `AreaMismatch`.
- No production caller.

## `M6-CP3-TB-EXEC-197` — full gate on the CB-222 package

**Inputs:**
- the CB-222 package;
- harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`;
- the **1023-row manifest** `Architecture_M6_CP3_CB222_TB197_Four_Sided_Disc_Planar_Embedding_Full_Gate_Case_Manifest.tsv`, full SHA-256 `775b76622142ef05ea734b46b55aabcf6bf7156d4f6e85dbc13f1afc7152a433`. Its header plus rows 1–1019 are byte-identical to the TB-EXEC-196 manifest (`6c8be9c2…833b`). It appends four GUARD rows (1020–1023) on binary `directional_surface_cell_completion_tests`, suite `FourSidedDiscQuadrangulation`;
- deferred `fd433f54…64ce` (81), so membership is 1104.

**Comparisons:**
- All 1023 rows must PASS.
- Rows 1–1019 (row 858 included) must be N1–N3-equal to TB196 result `15265246492` (ZIP `ed16ec508923a3edd8448a040cc2b48cd5e5eaf7f8fd43ace40c775f23749a14`).
- Rows 1020–1023 must PASS.

**Falsifiers.**
- Any row-1020 per-tuple failure falsifies the ED3 placement or injectivity argument. Record the tuple and quad; do not repair.
- Row 1022 failing to reject a tamper falsifies the verifier.
- Any change in rows 1016–1019 falsifies behaviour neutrality.

**Not allowed.** Production wiring, A3 counts or breakpoints, corner ownership, sliver deletion, B1 or fallback repair, dispatch or veto change, CP3/497/D0/H4 promotion, and gate credit before TB-REV-197.

**Verification.**
- Independent Haiku pass, syntax only; not compile evidence.
- The diff applies on `a4269fd7d` and reverses exactly; hash, size and counts match; all six pre/post hashes match.
- `-fsyntax-only` gives 0 errors pre and post. Warnings go 0→3 per file, all in the existing `ENumberGMP.h` (2× `-Wunused-parameter`, 1× `-Wdeprecated-copy`), none in new code.
- No plan identifiers. Failure order preserved (post `src` :344–362). The non-embedding path creates no positions.
- The four existing tests are unchanged.
- Static exact-`Fraction` check of the placement rule: 2324 runs / 119,753 quads, 0 failures, maximum denominator 20 bits, minimum corner orientation 1/36750.
