# CB-236 — Aggregate resource admission (2026-11-29 UTC)

## Situation

`M6-CP3-CB-236-P13-AGGREGATE-RESOURCE-ADMISSION` passes the compile-only gate. Root STATUS governs formal closeout. No successor work started.

## Background

[Exact manifest](gates/Architecture_M6_CP3_CB234_CB236_TB203_Production_Readiness_Exact_Manifest.md), [frozen diff](Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Exact.diff), SHA-256 `7aef2a9e945dbf5966f0a1ff1cc8ecb6fbd211b8046c644c054620ed4d753934`, 47,416 bytes, +652/−24, 12 paths. All frozen preimages (including absence of the two new paths), postimages, exact path inventory, forward/reverse application and whitespace checks passed. Full-index transport differs only in Git index abbreviations. No adaptation.

HR3/HH2: the frozen aggregate resource admission computes checked storage demand for disc quadrangulation, embedding, square map, quad support and assembly. Budgets are 2^24 records and 2^26 exact numbers. Overflow and over-budget demands have typed refusals. Work limits charge integer bookkeeping; square-map elimination has an up-front square-size charge. Assembly occurrence matching uses a keyed lookup. Four new guards (1079–1082) compile: exact disc demand, overflow refusal, aggregate/stage budget refusal and mid-assembly work-limit exhaustion. None executed. No production caller.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46323525289`, job `141537024714`, artifact `15334687431`, source `3017f6a9f1e3a708cf3dfe8760c53c57db64cf55`, ZIP `1ad3497961ecc6c55ed2b6d05e9b4c3492f19e740abe94c095dad759dfecc8f3`, source archive `55560d18338dde3e1f0edc7486eec76cee43cd90abae3897485e2ded6adbe00d`, 6008/6008 checks. |
| Application | Run `46323838371`, job `141538039982`, event `4b0b037d41b2dd98bad840cf265ec1c0d49bf3a8`, receipt `15335082856` ZIP `a25761dbf70cd0290fa09cc034ddab0f25da38b87d96aaa5c7fff3e00ac4581d`; log `15334744163` ZIP `79dba7f0aa4220edbaa0c4a7f642e4fd500eda6212270687e2de331e4c924c4e`. Transport `352f5611c2460cddedeae0143d9cf1a71c77e9fbd0e12fe3e2f31a43ba04bc44`, body `7055848c73f9cc14067295c7ca3026bd05ff2396292c308d6c7811b54da1b2ec`. Apply/push, 12/12 remote blob identities and owner-authorized Drive deletion passed. |
| Source | `e52f327cff10df2b1d5f58705e6fc556259ab375`, exactly the 12 manifest paths, +652/−24. |
| Compile request | Commit `bb292d1aafa6c8c2784e3f534b8e68b411e7c7cd`, request/mailbox `m6-cp3-cb236-compile`. |
| Compile | Run `46324069766`, job `141538776284`, mailbox success. Log `15335480636` ZIP `b0b56bf92d6ecaf8aeda028850fbb1019eab8730e7a227fc0c47eff550f33a67`. |
| Candidate | Artifact `15335445782`, 48219906 bytes, expiry `2026-12-06T23:37:01Z`, ZIP `d2aaadd56ae86810abfc069c3c6694e5398c2e40956e105879e5d8e3eec23e4d`, SHA256SUMS 28/28, manifest `9086248ca00f5ae06db476ac0c07c56f65508dff057703dc36d562350a484f8b`, source archive `31b67bd57bc23c081b80c29b253cc9ec1634c682b79b0f11c289cbe714d7d152`. All 12 postimages, unchanged harness, gate, deferred ledger and frozen CB-236 diff verified. Compared 1328 archived regular files with the locally patched snapshot: 1327 match; only the dispatcher request differs. |
| Cleanup | Run `46324139462`, receipt `15335172887` ZIP `af0d728cab28df26d5d5db1bff6ec35ae7825291531f5a23decffee07291424f`, commit `e6bc102dffa0b790848e6bd39d3af0b7a9d99df8`. Snapshot trigger and cleanup manifest removed; zero PR comments deleted, runtimeExecution=false. |

Eight targets compiled. Preflight and build exit 0. Five empty source-status records. GMP/GMPXX link evidence and GMP ON verified. `exactArithmeticBackend=GMP`, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. No tests ran. Last accepted TB-REV-202 1072/1072 (membership 1153); CP2 491/491; stable 67/17/50, debt1/deferred81. No production or V5/CP3/497/D0/H4 promotion. PP1, RR1, HH2, OO4, O53/HH1 and GG3 remain runtime or production obligations.

Initial direct authority reads preceded verified snapshot acquisition. Corrected to snapshot mode; full start-checklist compliance and cumulative tool-call ledger are not independently attested. No policy, design, fixture, selector, harness or workflow change. Documentation audit: no errors; existing ORIENTATION size warning retained.

## Recommendation

Next `M6-CP3-TB-EXEC-203` only after formal closeout. Use the immutable CB-236 candidate and the frozen exact manifest. No rebuild or adaptation. The 1082-row gate has SHA-256 `4ee8019f537412e48974e6a1bb127200d847012eddf59f02fe3348f8ab12c455`, harness `423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c`, deferred ledger `fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce` (81, membership 1163). Comparator TB202R artifact `15325175434`. Preserve rows 1016–1019 and 1042–1072 and the five exact receipt comparisons; row 1078 is the determinism falsifier. No production caller or promotion. Conditional review TB-REV-203 owns acceptance.
