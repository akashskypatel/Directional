# CB-251 — continuation (2026-12-01 UTC)

## Situation

`M6-CP3-CB-251-P13-SEAM-MESH-DEMAND-ADMISSION` remains incomplete. The frozen source patch is committed. Compilation is pending verification; do not apply the diff again or start TB-EXEC-210.

## Background

[Definition](Architecture_M6_CP3_DEFN_P13_Seam_Mesh_Demand_Admission_20261201.md) and [exact manifest](gates/Architecture_M6_CP3_CB251_TB210_Seam_Mesh_Demand_Admission_Exact_Manifest.md). Frozen diff SHA-256 `de777b846efcc668c401a7a55186bdf722cf1d8c10bbd76d650f38283183b62f`, 23114 B, +316/-5, five paths. All five preimages, postimages and postimage SHA-256 values match. Local forward/reverse application and whitespace checks passed. Remote commit and all five remote postimage blobs verified.

| Evidence | Authority |
|---|---|
| Snapshot | Run 46737450010, job 142965199063, artifact 15536710993, source `f7a57f7537017074fbfdf0c023e5bedbf544e92d`, ZIP SHA-256 `789339b92eb2eec3930fc85fc08d3bc8048df44bcf1166ca988caa66da17f16e`, source archive `64be1b12d393be87ea9da392667386a431c65f00ace8c38ce0bf503e6fc0c109`, 6089/6089 checks. |
| Apply | Run 46738227913, job 142968251887, event `7f678c3e630d3a0ed0f1dfa6604acb840a589189`, receipt 15534944203 ZIP `315accc7aaccb6e9e6edb6e6f7b788aeb8eaa4a6f1dedbbc71de5383da62a3ad`, log 15536636726 ZIP `614f32eb8529b65a9a3d6f5d6c2ebcd666ecb65af2be2290e19c62720e91453b`. Transport SHA-256 `1e54f7097738d2108087bf1d264a42e91e7533b247bfc5325757ed0dd19a8066`, diff body `822993343ec289b092b8746062217e55a2bfc011a39a05e79260d3e0ecc9fd7b`. Apply/push and Drive retirement PASS. |
| Semantic source | `2bf74c9139ccca589064e4a23d0cab408d951800`, exact five paths. |
| Cleanup | Run 46738828375, job 142970245634, event `183dc918c342cf50c85614bd226497dc8fb046e0`, receipt 15535979288 ZIP `7fb97455740867ac2844b29d0feeaae5c5f0a593a7793a9ba683070ba67790ab`, cleanup commit `b4712c9017192895285195f7648786e983530d59`. Snapshot marker and manifest removed. |

## Assessment

The initial compile request `bf0bd3ef717662b24dea399641be7627c282870c` included an unsupported retention_days field. Strict schema rejects it before compile; no terminal mailbox evidence was available. Corrected request event `f7781ff5e58ae6a7ed0074bf491787f4830be823`, key `m6-cp3-cb251-compile-r1`, same semantic source and eight authorized targets. The result was not verified when recording this note. No test or benchmark execution, no local compile, no successor work. Initial document drift audit 0 errors/0 warnings. Stable 67/17/50, debt1/deferred81; CP2 491/491; WC2 acceptance 1098/1098 only. TB209 STOP and historical CE4 RED retained; no production or CP3/497/D0/H4/V5 promotion.

## Recommendation

Resume CB-251 with original start time 2026-12-01T20:24:29Z and new resume time. Resolve branch authority and read `.workflow-mailbox/m6-cp3-cb251-compile-r1/latest.json` exclusively on ref `workflow-mailbox`. Match event/source, fetch exact jobs/artifacts, verify package and logs, archive source, all target files, GMP/GMPXX evidence, source status, PRE_TEST, exit codes and runtimeExecution=false. Do not duplicate an active or successful compile. STOP on actual hash, source or compile mismatch; do not adapt the diff. If verified PASS, complete build record, handoff, TODO, changelog and document audit. Publish final STATUS only after durable documentation and cleanup. Authorized successor `M6-CP3-TB-EXEC-210` remains unstarted; frozen TSV SHA-256 `09a116ae7701d84432c7a120380eb50adf8087b01851a841659b47b1d956ff76`, 1102 rows, 1183 membership. Owner tier decision pending.

The verified work-preservation patch remains in the Directional File Library under its original filename `Directional__M6-CP3-CB-251-P13-SEAM-MESH-DEMAND-ADMISSION__base-f7a57f753701__work-preservation.patch`. It is already applied. The fuller continuation note is `CB251-continuation.md`.
