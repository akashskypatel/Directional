# TB-EXEC-209 execution record — 2026-12-01

## Situation
Execution finished. Frozen gate disposition: **STOP — candidate evidence mismatch**. 1098/1098 tests PASS; inherited merged-log comparison to TB208: {'exact': 766, 'N1': 327}; to TB208R: {'exact': 784, 'N1': 309}; inherited receipt byte differences {'TB208': [], 'TB208R': []}; new-row non-GoogleTest line counts {1094: 334, 1095: 334, 1096: 334, 1097: 334, 1098: 334}. Independent M6-CP3-TB-REV-209 is required before gate credit. No successor work started.

## Background
Canonical turn M6-CP3-TB-EXEC-209, started 2026-12-01T13:55:27Z. At entry STATUS still identified CB-249 as COMPLETE with TB-EXEC-209 as successor; therefore this was the first recorded entry to TB-EXEC-209, not a recorded resume. STATUS was set to IN_PROGRESS before other mutations.

## Assessment
Snapshot: run 46661842837, job 142693417171, artifact 15494824592, source b1c4131d30a401967bc24452781a57a09d034f09. ZIP SHA-256 83e0dbc019739aeb24e3881692c529c20ca1280a0d4ef963f2938dd84de9e187. All 6077 inventory entries verified.

Candidate CB248: artifact 15490553524, source 45c2b77d1a11a916c6b29f6d8729efd5154ff329.
- ZIP 325b30c72c496434768a76c556b3f62c112c95348748db6f91045e2ec1eb0e94
- Root manifest 46ec306dea95ee4706ced7eb24c01f13b2dbb3350966027ca65e6d2caa5d7739
- Source archive 80f3270b9c3813765c70e364497aa14518cce027805fe99fa78152e694075cd4

Candidate CB249: artifact 15492822742, source 550f4b533fed55f6440ab89c538f627e14d115f6.
- ZIP ac3961a5427be8398622746390bf36cd8678708587d5db9c2e07e8df323001e0
- Root manifest 13ce9e7f921a57d98d1e757c9a1235783527952f7678df6b90286a6ccc30db86
- Source archive 63e754a20ca75fb4890159b9516a1e7bad505c0b7e433c4a7e32612ef13d7d9b

Both packages passed 28/28 integrity checks. Exact source postimages verified. Frozen gate: 1098 active rows + 81 deferred = 1179; inherited prefix matches; five appended rows.
- Gate SHA-256 2753917885991b52b89c7fe5b8530a3598e4c882019546424aa5be743e477d7c
- Deferred ledger SHA-256 fd433f54709e9fcb7637977728af00e53810ce86857011f91af8b3ca4fdd64ce
- Harness SHA-256 423f385b73c3825ce9fe18fbd5ca395287620475deb621389f0efbaa601e572c

Dispatch commit: 7ff4dd9ff76b6b6cc8d2340591feace6b3cd079c. Request blob 2be6c351bc5b96c6e9e82dfd9244d8e28492e48b. Request SHA-256 db44fae97727ce1c4b326247ef6983d3df97944a6f3ca7dc2d7c87a426fdac79. Request and mailbox key: m6-cp3-tb209-summed-resource-admission. The durable dispatcher slot contains the exact request. Both semantic and executor source are the CB249 source above; the immutable harness is unchanged. Run `46662329497`, runtime job `142695270222`, attempt 1, event SHA `7ff4dd9ff76b6b6cc8d2340591feace6b3cd079c`. Both schema-validation jobs, request parse and runtime harness-contract validation passed. Runtime completed 2026-12-01T14:33:32Z; mailbox published 14:34:07Z. Terminal run, artifact identities and comparison follow. No local binary execution, rebuild, product changes or test changes.

Reference verification on continuation: TB208 artifact `15462494323`, ZIP `ac814d5e1b29acccf71afb298bc2610614aa518275f2b649a0781d60a215ce5c`; TB208R artifact `15471809702`, ZIP `b043d6bf39f723e34a51f4f59873a849b530b0ed1bca6ed8f8ee8e2f45c0541f`. Both manifests 2194/2194, exact file inventories, 1093 passing rows, 1174 membership, exact row identity/raw hashes/resource commands, zero fragment tokens. Reference comparison: 760 exact, 333 N1, zero unequal; ten receipt groups verified. Library evidence `/Directional/TB209-reference-verification.zip`, SHA-256 `a0f50b753dbbef8047bb55a14e91859b80d94560ba3ddba06058e9c85e456fc8`. No candidate result claim.


## Terminal runtime evidence

- Run 46662329497, runtime job 142695270222, attempt 1; workflow result success; mailbox event SHA `7ff4dd9ff76b6b6cc8d2340591feace6b3cd079c`, source SHA `550f4b533fed55f6440ab89c538f627e14d115f6`, summary `durable-dispatch request_id=m6-cp3-tb209-summed-resource-admission operation=test_benchmark request_sha256=db44fae97727ce1c4b326247ef6983d3df97944a6f3ca7dc2d7c87a426fdac79`.
- Result artifact 15501335286, ZIP `314e9816c119ac7ba24dfc3e110818a2fb0d19ed0ccb31e6b274f793183aabb6`, manifest `9813e5ec214d5e430a0ce8d7513f9ef1d19fdef65b9d862fc439ce905384256a`, 2204/2204 entries verified and exact inventory. Harness log 15499880760, ZIP `e0b6d2ebeedd3ffa453cf3392315452ee0b259673c212a28d6f1728f35700b38`; wrapper log 15501345402, ZIP `a250da82db732035f70ed4c95da1f708c708a8721d8d847b0105dff759503506`. All archived raw bytes retained.
- Boundary: `{"artifact":15492822742,"source":"550f4b533fed55f6440ab89c538f627e14d115f6","state":{"planned":1098,"executed":1098,"passed":1098,"red":0,"abnormal":0,"missing":0,"skipped":0,"duplicate":0,"control_bad":0,"unexpected_pass":0,"later_positive_red":0,"red_site_bad":0,"membership":1179,"postflight":true},"error":"","compile":false,"relink":false,"configure":false,"benchmark":false,"exit":0}`. 1098 CASE records, log/ledger discrepancies []; exact membership, row identity, binary/selector, raw hashes and resource commands independently checked. Row issues: `[]`. Compile, configure, relink and benchmark flags false. No local project binary execution.
- Ledger SHA-256 `4078ee961271dcfb3ebd7ff80802513f174d1c08b7bacd3d23e425d12d9194a7`, membership SHA-256 `9015e1720843dca0eb29436ec9216e1f4a549f397534e40f66145522ef4eaf47`. References TB208 result 15462494323 (ZIP `ac814d5e1b29acccf71afb298bc2610614aa518275f2b649a0781d60a215ce5c`, manifest `ccc6582ff08b6f61332cbc3a990be336d8b7f077d3407a41957f7926d0ff87f4`) and TB208R result 15471809702 (ZIP `b043d6bf39f723e34a51f4f59873a849b530b0ed1bca6ed8f8ee8e2f45c0541f`, manifest `b89da91c3320acab5e3d25ed5bdbff1f04864e4d86cec5becb8237b06d9b3904`) verified 2194/2194 each. Reference replay reproduces 760 exact, 333 N1, zero unequal.
- Candidate merged-log comparison to TB208: `{'exact': 766, 'N1': 327}`; to TB208R: `{'exact': 784, 'N1': 309}`. Unequal rows: `{'TB208': [], 'TB208R': []}`. Inherited ledger non-log-hash differences: `{'TB208': [], 'TB208R': []}`. N1 removes only GoogleTest elapsed-time suffixes from result/framing records; N2 maps CRLF to LF. No reordering, record removal, numerical tolerance or other normalization. Candidate fragment token rows: `[]`. Historical CE4 RED remains unchanged.

### Inherited receipt groups

| Row | Records | SHA-256 | Byte equality to both references |
|---:|---:|---|---|
| 1045 | 8 | `65661a9f7faf8c9cb297d86238c14cb18fcd1c7096d2046ca872d33f89c1d97e` | PASS |
| 1050 | 8 | `763a367555df98a4a8f629f533590cf728e7c88843cd53212a463ae41d0cf46f` | PASS |
| 1056 | 1 | `de8bb5e213bad055522c2de0174542e4f06b6c3dcd8087783eb2c77b32543c6f` | PASS |
| 1067 | 1 | `7207f6435f5e5d1405ede0d5a06b773eabce8eb734978584e0bee48d7cccd20c` | PASS |
| 1072 | 1 | `f8dfd22825d80198a0fc99f47d104b15702cabd64eef2b6fbca46d801aff9fad` | PASS |
| 1083 | 10 | `9e2da4783993b1fae06c643289f4a5a48c18049be06093897851f1b104572845` | PASS |
| 1084 | 2 | `511d151913a9aa14563738aaf6321c8f9a06c5e1a5657e14bc7dc86dab07c592` | PASS |
| 1085 | 20 | `db1cc427c6e4d84c43c04103bf8954e2f64447fc5bac18ac196554765e72c5e3` | PASS |
| 1086 | 3 | `513c6c1a24e1c4b346718b4dce993cdd4d26f962a12fc4be7ed361c0fd56efcf` | PASS |
| 1087 | 10 | `469f9823772c0c8733d5fdcfb2de6297a357de28e9adf9503262dd8a024b288a` | PASS |

### New frozen cases — verbatim raw logs retained in the result artifact

| Row | Identity | Verdict / exit | Raw bytes | SHA-256 | Non-GoogleTest lines |
|---:|---|---|---:|---|---:|
| 1094 | `QuadAssemblyResourceAdmission.StagedAdmissionAdmitsTheSphereStagesInOrderAgainstOneBudget` | PASS / 0 | 42948 | `715e98d952bc0202e5de7bae50a2a533c74bba402d8b977871cb0f848d0539b8` | 334 |
| 1095 | `QuadAssemblyResourceAdmission.StagedAdmissionRefusalNamesItsStage` | PASS / 0 | 42876 | `53eda18539a96215e404087cb2148b90a00442ae2c7f347ee3da80e4e1cd1973` | 334 |
| 1096 | `QuadAssemblyResourceAdmission.StagedAdmissionUsesTheActualEmbedsFlag` | PASS / 0 | 42885 | `6a2816ff532f4359bb35b0fcb8f16974d9239a9490038a7c2b7e179962091ac2` | 334 |
| 1097 | `RegionQuadMeshChain.SphereChainEqualsTheStageByStageComposition` | PASS / 0 | 42853 | `d43fc1632e77a05616284b462af40d8dc0f56871813092c97da932486b7d0304` | 334 |
| 1098 | `RegionQuadMeshChain.RefusesEachStageBeforeItRunsWhenTheBudgetIsShort` | PASS / 0 | 42865 | `c1f2950a5938c46146f7664ece54c3516d226b1a47e3f7d3ba75f2888c0743d2` | 334 |

The frozen text predicts no output beyond GoogleTest records. Each of the five new raw logs contains the same ordered 334 extra diagnostic records (SHA-256 `45fde38184c29e6bab32a098f53ce89d71b9fe6a7ce09ab4fb034adfc5e0ce7a`, joined by LF without terminal LF): 244 `FieldTransportAtlas.partition`, 30 `FieldAlignedCurveNetwork.slideProposal`, 30 `committedSlide`, 12 `slideCoincidence`, 12 `slideContactArrival`, and 6 `entryCoincidence`. The witnesses call the shared prescribed-sphere inputs and thus reach existing atlas/network diagnostic emitters; this is a prospective output-expectation discrepancy, not evidence of an introduced product regression. Independent review must decide the scope of the frozen text. The observed extra lines remain in the raw archive; do not strip them or classify them as acceptable without independent review. No new stable regression count is claimed on the basis of this discrepancy alone.

## Recommendation

Independent `M6-CP3-TB-REV-209` only. Reopen the result, original/replay references and exact frozen manifest. Independently verify all verdicts, receipt bytes, comparison and new-row raw output; adjudicate any discrepancy before further work. Do not grant gate credit or change stable accounting, acceptance, tier or product. No production or CP3/497/D0/H4/V5 promotion. HH2/AC2/SA3/UU1, seam and mesh conversion demand, scratch scope, owner tier decision, YY4/YY5, OO4/RR3, O53/HH1, GG3, Vase, O50 and O41 remain subject to their frozen obligations. CP2 491/491; last strict predecessor TB207 1091/1091; replay reference TB208 1093/1093; historical CE4 RED; stable 67/17/50, debt1/deferred81.

## Procedure and limits

The initial attempt had direct reads before snapshot verification; this continuation reused the verified exact snapshot and checked that only report/control/status files changed. Existing run located by its exact event SHA; no duplicate dispatch. Previous temporary-state cleanup run 46663008411 succeeded. The full cumulative checklist and tool-call ledger are not independently attested. No source/test/fixture/selector/harness/workflow changes or runtime repair.
