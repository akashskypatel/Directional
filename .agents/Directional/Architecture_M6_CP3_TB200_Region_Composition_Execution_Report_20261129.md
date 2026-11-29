# TB-EXEC-200 — region composition (artifact-only execution)

## Situation

2026-11-29 UTC. 1051/1051 PASS. Membership 1132 (81 deferred). All 1041 inherited rows match TB199R (778 byte-identical, 263 N1). All ten new region composition guards pass. Run 46235398631, result 15300512488, 2110/2110 internal checks. Independent review pending. Last accepted gate: TB-REV-199R 1041/1041. CP2 491/491, stable 67/17/50, debt1/deferred81 unchanged. No production, V5 or CP3/497/D0/H4 promotion. No successor work started.

## Background

Authority: [CB-229 record](M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb229_p13_quad_vertex_support_code_build_record_20261129md), [exact manifest](gates/Architecture_M6_CP3_CB228_CB229_TB200_Region_Composition_Exact_Manifest.md), [composition DEFN](Architecture_M6_CP3_DEFN_P13_A4_Region_Composition_20261129.md), NN1-NN5. Sphere only. No production wiring.

| Authority | Exact identity |
|---|---|
| Candidate artifact | 15299291615 |
| Source and executor | `6b87473dcffcfb769f8148621dcf9a1cca0e4d8d` |
| Candidate ZIP | `a956dd43149559677fb6bbb93a3cdbad6345ce8ece9bc1680fcdfe78058c9d2e` |
| Root checksum manifest | `a38d27dbec8f5fbd8b7d7e0f6c2771e51047af8f9090191722aae0a9f3d62642` |
| Source archive | `98aa99fd9154df26de90fcef98a033709b2e7e31b8f022d8a91dc21303194d5c` |
| Harness | `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c` |
| 1051-row manifest | `3e9630c9b3cf92bd7056aa138adfc3e3ca7783964a076d2fcb84bcae519f0c39` |
| 81-row deferred ledger | `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` |
| Comparator TB199R | 15295435625, ZIP `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba` |
| Dispatch request | `871422b103cf9608502795c9389140c328a014d551f3eaa0138d57079ad269ea` |
| Dispatch event commit | `828d0a3ffb27e07b2e29b9ab8f3be23efca1e10d` |
| Mailbox | `m6-cp3-tb200-exec` on ref `workflow-mailbox` |
| Execution | [Run 46235398631](https://github.com/akashskypatel/Directional/actions/runs/46235398631), attempt 1, runtime job [141260292840](https://github.com/akashskypatel/Directional/actions/runs/46235398631/job/141260292840) |

Both validators and the parser passed. Compile, drive_apply and noop skipped. Runtime and mailbox publication succeeded. The wrapper log records start 06:52:32Z, finish 07:14:17Z and harness exit 0. Mailbox publication 07:14:38Z. The dispatcher event is not the tested source.

## Assessment

| Archive | ID | ZIP SHA-256 | Internal checks |
|---|---|---|---|
| Candidate | 15299291615 | `a956dd43149559677fb6bbb93a3cdbad6345ce8ece9bc1680fcdfe78058c9d2e` | 28/28 |
| TB199R | 15295435625 | `efa824ce5b3399006aabc481c8753b792e995cbcd5ef260cc248d15da5ec68ba` | 2090/2090 |
| TB200 result | 15300512488 | `4482cd5a254c804128d5cd4de591fc11569e4570027344dd732bccecc2ae481b` | 2110/2110 |
| Harness log | 15300780657 | `2485420b44d6dd78959553c34213494036022ca46f8f89c3afd48d85fa3e60db` | ZIP verified |
| Wrapper log | 15300238311 | `7815fbaa74d257ffaf9d4cbda3c6504357a0a8de7ea90c366d62f41b948c247c` | ZIP verified |

Result SHA256SUMS `5b586bf4c073c7e0777f9c62167f1f80b7fcc4cfb3b950b5ccf122a723afa5cd`; ledger `d0776c0a8d7a3a8c4f0c470aa174bd07f3cdb715f05a9c119c11df710e4701cb`; membership `0c3cb9e3365de34415c69578a8ec4c5a9a4d81f3678a9e0eae3aa92c00331469`; execution boundary `847553c15a7936776286380e62d2b8dcacaa994d9f8d6fede514b1dfc741d037`.

Candidate source-status files empty. Eight compile targets and GMP/GMPXX linkage verified before execution. Harness, selector and deferred ledger hashes verified. The first 1041 manifest rows plus header reproduce TB199R manifest SHA-256 `c6b6e7dfe72ea30dffab4379a8345081863562be39e38a6cd62f482c7430df24`. Static harness self-check passed. No rebuild, relink, configure, benchmark or repair. No local compiled binaries ran.

All 1051 rows executed once with exact filter, exit 0, one pass, zero skipped. Verified ledger identity, raw log SHA-256, GoogleTest filter/start/pass records, process exit and filter in resource records, raw/resource file inventories. Membership exactly equals 1051 gated + 81 deferred binary/test/state tuples across five binaries. Execution boundary and harness log agree: zero red, abnormal, missing, duplicate, skipped, bad control, unexpected pass, later-positive red or bad red site; postflight true.

| Inherited comparison | Rows | Exact | N1 | N2 | N3 | Unexplained |
|---|---:|---:|---:|---:|---:|---:|
| TB199R to TB200 | 1041 | 778 | 263 | 0 | 0 | 0 |

N1 removes elapsed GoogleTest time values only. N2 normalizes CRLF. N3 compares the complete region-support-projection diagnostic multiset with multiplicity and ordered non-record remainder. All non-log-hash ledger fields equal. No accepted-green loss, unexpected semantic difference or new regression candidate.

Rows 1042–1051 all PASS: square-map certificate, genus upstream refusal, repeat equality, receipt, reason-specific tampers; quad source support conformity, shared image-edge point equality, repeat equality, receipt and reason-specific tampers. No frozen falsifier fired. This is isolated sphere evidence, not production acceptance.

Row 1045 exact receipt, SHA-256 `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` (LF separators, no final LF):

```text
SphereRegionSquareMap region=0 built=1 freeVertices=18 minTwiceArea=0.000303 maxDenominatorBits=75
SphereRegionSquareMap region=1 built=1 freeVertices=21 minTwiceArea=0.000000 maxDenominatorBits=46
SphereRegionSquareMap region=2 built=1 freeVertices=3 minTwiceArea=0.007133 maxDenominatorBits=11
SphereRegionSquareMap region=3 built=1 freeVertices=15 minTwiceArea=0.000446 maxDenominatorBits=67
SphereRegionSquareMap region=4 built=1 freeVertices=3 minTwiceArea=0.006735 maxDenominatorBits=10
SphereRegionSquareMap region=5 built=1 freeVertices=18 minTwiceArea=0.000017 maxDenominatorBits=71
SphereRegionSquareMap region=6 built=1 freeVertices=18 minTwiceArea=0.000419 maxDenominatorBits=73
SphereRegionSquareMap region=7 built=1 freeVertices=20 minTwiceArea=0.000000 maxDenominatorBits=45
```

Rows 1 and 7 of this receipt print zero to six decimal places. The receipt converts exact numbers to double and uses std::to_string. It does not establish an exact zero area. Row 1042 passes the exact strict orientation assertion. Independent review must check the certificate and receipt distinction; do not infer exact positive magnitudes from this print.

Row 1050 exact receipt, SHA-256 `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` (LF separators, no final LF):

```text
SphereRegionQuadSupport region=0 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1248
SphereRegionQuadSupport region=1 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1242
SphereRegionQuadSupport region=2 built=1 quads=32 quadVertices=66 boundaryVertices=66 onSharedImageEdgeOrVertex=64 faceInterior=62
SphereRegionQuadSupport region=3 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=130 faceInterior=1248
SphereRegionQuadSupport region=4 built=1 quads=32 quadVertices=66 boundaryVertices=66 onSharedImageEdgeOrVertex=64 faceInterior=62
SphereRegionQuadSupport region=5 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1248
SphereRegionQuadSupport region=6 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=130 faceInterior=1248
SphereRegionQuadSupport region=7 built=1 quads=1201 quadVertices=1268 boundaryVertices=132 onSharedImageEdgeOrVertex=131 faceInterior=1242
```

Summed per-row wall time 1292.00 s; peak per-row resident memory 91304 KiB (row899). TB199R 1157.25 s / 91320 KiB. Ten rows were added; no controlled performance comparison or performance regression claim.

## Recommendation

Independent `M6-CP3-TB-REV-200` must re-verify exact artifacts, inherited comparisons, the NN1-NN5/RC1-RC4 test and producer contracts, receipt interpretation, negative controls and work bounds. Keep sphere-only scope. Do not wire production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, or promote CP3/497/D0/H4/V5. Preserve O53/HH1/HH2, O50, D7, II5 and remaining obligations. Next DEFN 65B only after independent acceptance. PR #8 remains draft/open. Formal closeout is governed by root STATUS.
