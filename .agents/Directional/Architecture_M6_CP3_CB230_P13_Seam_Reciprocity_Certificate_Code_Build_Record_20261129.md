# CB-230 — Seam reciprocity certificate (2026-11-29 UTC)

## Situation

`M6-CP3-CB-230-P13-SEAM-RECIPROCITY-CERTIFICATE` passes the compile-only gate. Root STATUS governs formal closeout. Authorized successor `M6-CP3-CB-231-P13-QUAD-SUPPORT-HARDENING` did not start in this turn.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB230_CB231_TB201_Seam_Reciprocity_Exact_Manifest.md), [reciprocal trace intervals definition](Architecture_M6_CP3_DEFN_P13_A2b_Reciprocal_Trace_Intervals_20261129.md), RT1–RT3. [Frozen diff](Architecture_M6_CP3_CB230_P13_Seam_Reciprocity_Certificate_Exact.diff): SHA-256 `9f4439a78ce3adb2be7481e4352e78bbaf040f57105c4ffef264a14dcee8e412`, 25,271 bytes, +516/−0. Four expected paths only. Preimages and postimages match. Exact application, reverse application and whitespace checks passed. No adaptation.

The certificate checks shared span occurrence counts, opposite orientation, equal counts and exact reversed boundary source points. It makes no A2b write. The negative witnesses and typed refusals are compiled contracts, not runtime evidence. Sphere only; no production caller. Chained spans outside one logical side remain refused.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46254180227`, artifact `15307136750`, source `2033da5dfa0ff08c87ca1f8647f5b3aa56d87083`, ZIP `3662d52933c5cf5e3c80de049b787845e5eb419d3f10c885e122785e6674d0d8`, source archive `d9c13f4b781bc4acb2d0d2c54bf27331f01d76266595c2232fd3071f58253bb3`, 5979/5979 checks. |
| Application | Run `46254494517`, job `141320004000`, event `307d5ab1da0c9296a73916cc95e9e904383df718`, result `15307651551` ZIP `7e61d8e4337fe342d6851f99ca844f5f0e458fbc5d1dbc04155293390b6d1663`; log `15307990530` ZIP `e540949da10c0d836d087159e24487a5c25d768ef93163f2450e245dc9adf6af`. Transport `ebfe11f6d6bba050925b1252fb509f8b66929366a189d182bdca6745064c3ddf`, body `667d07b856a1c230936b07e20cd6cbfa5b36e8c908a2b2ed7f1fa42deda2b938`; apply/push passed; owner-authorized Drive deletion passed. |
| Source | `536910d45cc659396ba0100140827e4771073ecb`. Four paths, +516/−0. |
| Compile request | Commit `bd91d538f32ca4097a87ff15a9e030b8c7bd3ce0`; request/mailbox `m6-cp3-cb230-compile`. |
| Compile | Run `46254858564`, job `141321226429`, mailbox success; log `15307094437` ZIP `1ef4406dd5d67ad5e6c733a5b9219f3b4d44763ac19f27d7f39cb412640563a5`. |
| Candidate | Artifact `15307029950`, 47807165 bytes, expiry `2026-12-06T11:00:13Z`; ZIP SHA-256 `b606d66982ca9f74b7e84988ee7cf479e74478eae982dae693eccc05da48dba5`; SHA256SUMS 28/28, manifest `c31130faa43c0619d409e2eea005b5c16e798ab2b590c236a7c93ced53df3d63`, source archive `1844830f59a3f11b48f4304003d4ca2013742583ffaccd587608c35972ca4ca8`. Four source postimages, unchanged harness and gate manifest verified. |
| Cleanup | Snapshot trigger: run `46254807354`, receipt `15307966208`, ZIP `fa43d3426ad9413db454ce54a0d7052adebbe8e90320daf3e92a706a22ff3d11`, commit `d5e2693ef65fd2a011f1e738b87747525d01b671`. Extra request: run `46254896368`, receipt `15308160241`, ZIP `ba22211b1a04aed749474c6197c97bb8518606d7bf71a46174577c8fcc350657`, commit `cfba5b513a68c1053ba77e57cfe0a7781f6ffca2`. Both successful, runtimeExecution=false; dispatcher slot retained. |

Eight targets; preflight and build exit 0; empty source-status files; GMP/GMPXX linkage evidence. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-200 remains 1051/1051 (membership 1132); CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. NN3a/NN4a, O53/HH1/HH2, OO3/OO4, GG3 and other carried obligations remain.

Documentation audit: baseline 0 errors, one existing orientation-size warning. No policy, design, fixture, selector, harness or workflow change. Initial handoff read preceded the verified snapshot. The first compile request was written at a noncanonical path; the canonical slot was then used and the extra file was removed. Complete start checklist and cumulative tool-call count are not independently attested. No runtime or successor work.

## Recommendation

Next `M6-CP3-CB-231-P13-QUAD-SUPPORT-HARDENING` only, Code + Build. Apply the exact CB-231 diff SHA-256 `eb2507364cb2d7b8372d9607635d22b96309c6698203926b7a768cb4be5c0f83`, 15,358 bytes, +208/−3, three paths, pre/postimages per exact manifest. Compile eight GMP/GMPXX targets; no runtime. NN3a refuses multiple strict-interior hosts even if source points agree, while NN4a checks the ordinal range and charges enumeration/search work. Stop on any hash, path, patch or compile mismatch; do not adapt. TB-EXEC-201 follows on the CB-231 package, 1061-row manifest `b86a8347c9ae82124313b9893792da6918c00289c6a0538eb495862cebaf08ea`; inherited 1051 rows N1–N3-equal to TB200 `15300512488`, ten new rows PASS, receipt 1056 verbatim. Independent review follows.
