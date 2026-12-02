# CB-253 — chain mesh source provenance (2026-12-02 UTC)

## Situation

`M6-CP3-CB-253-P13-CHAIN-PRODUCER-CONVERSION` passes the frozen compile-only gate. No successor work started.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md) R1–R5, [AD2](Architecture_M6_CP3_TB_REV_211_Adversarial_Review_20261202.md) and [exact manifest](gates/Architecture_M6_CP3_CB253_TB212_Chain_Mesh_Source_Provenance_Exact_Manifest.md). Frozen diff SHA-256 `ccf307ebbdd055eac607a973bf951566659083875814c0c45013fd4628ef23ba`, 33,597 B, +593/−0 in exactly three paths. All preimage and postimage Git blobs and postimage SHA-256 values match. Local forward/reverse application and whitespace checks pass. Full-index transport differs only in Git blob-index metadata and the required preservation header. Commit API verifies the exact path set and postimages. The compile archive matches the patched snapshot.

The isolated `assembled_mesh_source_provenance` conversion preserves chain positions and mesh connectivity. It writes row-order source-point weights, component and sheet from the source face, zero squared distance, and SourceTriangle lineage with exact support. InputMismatch, MissingSourceFace and AmbiguousSourceSheet are typed refusals. No chart, region, sheet closure, quad lineage, hard-feature, option, caller, pipeline, validator, arithmetic, dispatch, veto, phi, budget, admission or selector change. Four frozen test witnesses appended; no existing test changed. The R1 scope and R5 caller obligations remain binding; the sphere premises remain unmeasured.

## Assessment

| Evidence | Exact authority |
|---|---|
| Snapshot | Run `46840865018`, job `143320939942`, artifact `15585056754`, source `92b189c689a89a9dc43a62baf44acae9aca2310e`, ZIP `f81d927fdac22b2fbb698eba45ff204f8a02f27b6708d9b8f7bf2a37bbb231c0`, archive `9b99b859319ece674c0327f695b0fae7f9452e273ea4f42d23ee74a5cc33dd57`, 6106/6106 checks. |
| Apply | Run `46841625231`, job `143323733699`, event `ffb390a3aed6ab8f5d0be006d8f746fe86f8654b`, receipt `15583179736` ZIP `a36e9714006f8c2c8e08c001cb0e8042dc8d60adcbd1c08278b83fbef0c590cb`, log `15583379147` ZIP `aae53c78b5ec6966d3ac05a83b28496315d539470162270d0394057a8de50c72`; full transport `3cfbc3c352b68d068d380b9bff6b87cb8ab65521befe06dd9041d08d054d56ea`, body `98c0a12bf048595974be7748203e235e50d42528c069b6330eff81cf62ff9d74`. Apply/push PASS; owner-side Drive delete PASS. |
| Source | `ad0f7518aaea22cd75c5d5abe437969320d45641`; exactly three authorized paths, 593 additions, no deletions; remote postimage blobs match. |
| Compile | Event `1a2229d25e4b03cd521d40d5eac9457627edd371`, mailbox `m6-cp3-cb253-compile`, run `46841848318`, job `143324601256`, job success; log `15585466071` ZIP `354efb0291054abeeb5b2e510353983a2d7b14b95e1b56e63a865540e0b59311`. |
| Candidate | Artifact `15584802334`, ZIP `4f095e87ed60e4c09ae916aef30ced7c5806ff0d171912ec8020cf579b44652b`, 49277731 bytes, 28/28 checks and exact inventory. Manifest SHA-256 `81ae245f03daaf1d6522e4b4bbf4369c9a0aabb386c2adf218df907e04ad3a54`; source archive `891e9d70e42670a8db0e5aabd3845fe6ac566d5330965fa0cea7d9297b142560`. Archive PAX commit matches. All 1424 archived regular files match the locally patched snapshot (dispatcher request checked against exact apply request). |
| Cleanup | Run `46841911093`, job `143324517897`, event `7425247fb910d23509dc34628c8f078c8ff1fcb9`, receipt `15584982086` ZIP `7103b17a3e5c4f0648d23e5bd8bb8ab8efb275c4889609e3e12bb438fe51da8c`, log `15585885039` ZIP `728a3b2d3e0a7f528e3f036816422fdc63322d8fa59a7a9e6c1950113d529efd`, commit `88a085cdcd5e3fb0fd4c4ddb4d0eff2288bce7ee`; snapshot trigger and cleanup manifest removed. Zero PR comments deleted. |

Eight targets compiled: `directional_core`, `directional_pipeline`, `directional_surface_cell_authority_kernel_tests`, `directional_surface_cell_producer_tests`, `directional_surface_cell_completion_tests`, `directional_surface_cell_validation_tests`, `directional_compiled_api_tests`, `directional_benchmarks`. Preflight/build exit 0; five clean source-status records; GMP ON, GMPXX and GMP link evidence, PRE_TEST discovery, `runtimeExecution=false`, `turnBoundary=Code+Build-only`. All six executable modes verified. No runtime gate credit.

TB211 independently accepted 1105/1105 on the frozen gate only. TB209 STOP and historical CE4 RED retained. CP2 491/491; stable 67/17/50, debt1/deferred81 unchanged. No production or CP3/497/D0/H4/V5 promotion. Owner Certified-vs-D1 pending.

Procedural miss: initial direct document inspection preceded snapshot materialization. All frozen source checks and editing used the exact verified snapshot; no semantic change resulted from the early reads. Full tool-call ledger is unavailable after context compaction. Local documentation drift audit passed with 0 errors and 0 warnings. No durable section or protected policy removed.

## Recommendation

Close CB-253 after durable publication. Next `M6-CP3-TB-EXEC-212`: immutable candidate `15584802334` only; exact manifest SHA-256 `ac8f631ca0cc9290f3a8fc8e2c13d3bcdae552fcd9177794d57983d948dc9689`; TSV SHA-256 `355b031c0c61f04466d670f0da84eca0481d2c3663853984218569b11519e132`, 1109 rows, membership 1190 (81 deferred). All rows PASS; rows 1–1105 raw-equal to TB211 result `15570169891` under N1/N2 only; new rows 1106–1109 follow the exact manifest. STOP on any mismatch or false sphere premise on rows 1106/1108. No N3, stripping, reordering or count contract. Preserve archive executable modes when extracting; no rebuild, relink, source, test, validator or fixture changes. No successor work started.
