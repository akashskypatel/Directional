# TB-EXEC-227 — region support charge immutable preflight stop (2026-12-05 UTC)

## Situation

The 32-row slice stopped before the first test. The two frozen normalized template hashes for rows 31 and 32 do not match the declared TB226 row-15 derivation. No test, benchmark, rebuild, repair or successor work occurred. This is an authority/preflight failure, not semantic RED or a product regression.

## Background

- Entry authority `cce46b5bcd458d942778ad41c247178ef132e69c`; entry beacon commit `c7da34dd1bee2242191aa08780d848163dfc5833`; verified source snapshot `b147acac80959f82dc7135b8a25f32771251ec1f` (run `47479740206`, job `145547636172`, artifact `15915488317`, ZIP SHA-256 `4ed3b71f54998a34b7c891584f6fb84c7e785e1a60175fbab10dc52f117111e3`; 6218/6218 checks).
- CB268 candidate `15915406645`; source `0b8d2fe6639bf9dcf82a1a7fb16645f0bc1dbc5c`; ZIP SHA-256 `3d19edf216807bfecf46ebbacf1b3e7a3371c6436d5213b0b145c5f31e575711`; 28/28 internal checks; 6 executable files retain mode 755, 2 static libraries; GMP/GMPXX linkage and compile-only boundary confirmed.
- TB226 result `15911850124`, ZIP SHA-256 `144fab045885426d5a81e7eb0c6c67b11423c76cbe1d05bbed76073ba54decc6`, 81/81 checks. TB221 result `15834833236`, ZIP SHA-256 `3e8a91b313e286c3fc78e6e933f6bffe1802a17853cbd8a87d057c906911dfca`, 2276/2276 checks. TB221 remains prospective only.
- Frozen [definition](Architecture_M6_CP3_DEFN_P13_Region_Support_Charge_20261205.md), [manifest](gates/Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Exact_Manifest.md) and [TSV](gates/Architecture_M6_CP3_CB268_TB227_Region_Support_Charge_Slice_Case_Manifest.tsv) match the compiled source. All eight frozen file hashes (including the three post-diff source files) match; the 26-row TSV is a byte-equal prefix of the 32-row TSV. TSV SHA-256 `90b5c685725a5b45c8803a820baa22fb54ae3bd83806e38dce8542e70053d39e`.

## Assessment

Rows 1–30: all raw and normalized comparator hash checks pass. This is preflight evidence, not new runtime evidence. TB226 row 15's retained normalized prediction equals the independent normalization of its raw log, with SHA-256 `0d2a2c00203c529a0b15c9944734f1634f0c7c6008c9df50e508db1e4728415b`. Use TB226's normalizer (CRLF to LF; replace elapsed integer milliseconds in the three Google Test footer lines with `ms`). Replace the full test identity, then the suite identity, in the normalized template. Both derivations give exactly 346 lines.

| Row | Frozen normalized SHA-256 | Derived normalized SHA-256 |
|---|---|---|
| 31 | `5c6f13129a73a8da51759949b309c5fbe14b60ed23e88fc55599c923aea538e2` | `745f34a4abcce00ba9362d094ce53a71698c0f11f6f6b11abe9b2ad5fda93324` |
| 32 | `e215ee7591cac22a782145b0d5ae5b1e9e3d689157af88f8d2199cac92c371db` | `a38b89c1b3c448c9e5e98683f81b4fed8acd4ed4034ec5ac386a1b58319baa18` |

The definition and manifest agree on the frozen values but contradict their declared derivation. The origin of the incorrect pins is not known. The mandatory immutable preflight stop applies. Do not derive expected hashes from the new candidate runtime. No runtime ledger or test result artifact exists. Retained File Library evidence `/Directional/TB227-preflight-evidence.zip` (SHA-256 `eb5eae80da25d8b5fe39e61f43d28f0bd75eb009337db407173d734e166667e7`), includes the source row, the two derived templates, all 32 comparison records, frozen manifests, and a reproducible comparison script.

## Recommendation

Keep TB-EXEC-227 current. The definition/plan owner must reconcile the declared derivation and frozen hashes under explicit authority before execution. Preserve the candidate and comparator artifacts; no product rebuild is justified by this evidence. Resume the same turn after authority reconciliation. TB-REV-227 remains the planned successor after formal closeout, not an active turn. TB220 1127/1127 strict; membership 1215; CP2 491/491; stable 67/17/50, debt1/deferred81; production `accepted=false`. No promotion or new stable event.
