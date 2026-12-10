# M6-CP3-TB-EXEC-255 — BF-2b-2 actual A4 side-anchor verification execution

2026-12-10 UTC. **Complete frozen execution: 140/140 exact PASS, 132/132 actual TB254 normalized matches, eight new unpredicted cases PASS.** No independent BF-2b-2 acceptance yet. Sole successor M6-CP3-TB-REV-255. No full gate, registration, activation or production promotion.

## Immutable provenance

Authority: [definition](Architecture_M6_CP3_DEFN_P13_A5_Side_Anchor_Verification_20261210.md), [exact manifest](gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Exact_Manifest.md), [CB296 build](Architecture_M6_CP3_CB296_P13_A5_Side_Anchor_Verification_Build_Report_20261210.md), [original TB254](Architecture_M6_CP3_TB254_A5_A4_Corner_Support_Binding_Execution_Report_20261210.md).

| Item | Exact verified identity |
|---|---|
| Semantic source | a7eebf76e7e521243995682e2ded826f46fe86c5 |
| Compile run/package | [48638773811](https://github.com/akashskypatel/Directional/actions/runs/48638773811) / [16453056272](https://github.com/akashskypatel/Directional/actions/runs/48638773811/artifacts/16453056272), 42,809,082 bytes |
| Package ZIP SHA256 | 13eb1e68789915a10a9aa9e8bc90931e4de3388f4795fe5ce42df0d82a264b08 |
| Executor/harness | efabbe65dbdc558796ff74169ffdfe80fccb8767; [harness](tools/a5_side_anchor_artifact_harness.sh), blob f74376d8b629fd015fe387d9b5477e6f3fc766a2, 34,202 bytes, mode100755, SHA256 2ebb44873e830f5869e7ba240c484cc63dae981ccd1e71607e33510d91b65084 |
| Dispatch | c3bc538ebe17546c84d54092522a89fdca5eb3af; m6-cp3-tb-exec-255; request SHA256 3aa8d86b3dfef79aeb5cb09ed8821a9cacba254cca3623dc3abef13ee2138fb9; environment {}; retention14 days |
| Mailbox | workflow-mailbox/m6-cp3-tb-exec-255; key-local latest and immutable attempt1 blob b43be3ebeb45f68f09bfa415b631f45e4b5dbf8c; exact event/source/run/request and success |
| Runtime run/job | [48642784062](https://github.com/akashskypatel/Directional/actions/runs/48642784062) / 149496975361 SUCCESS; validators, parse, runtime and mailbox SUCCESS; compile/noop/drive_apply skipped |
| Result | [16454817956](https://github.com/akashskypatel/Directional/actions/runs/48642784062/artifacts/16454817956), 869,954 bytes; ZIP SHA256 1c006b8bd7b2e04a29a9c61b3567bfde018b11bdb5b7ff4ca906f705e8ee72f7 |
| Harness log | [16454388479](https://github.com/akashskypatel/Directional/actions/runs/48642784062/artifacts/16454388479), 21,086 bytes; ZIP SHA256 0ee1d199757a406a1cbb55023bf5e51d9493ffe2867a147f0d09f6f8afccc210 |
| Wrapper log | 16455202056, 574 bytes; ZIP SHA256 9d1020b3c111ddd58ff6b025a105f686f42c27345bd09a97c3487ecbb40d6a06; exact executor/source/harness, environment_keys empty, harness_exit=0 |
| Original comparator | TB254 run48622658290 / [16445198323](https://github.com/akashskypatel/Directional/actions/runs/48622658290/artifacts/16445198323), 855,381 bytes; ZIP SHA256 2cc5b3d600cfbc07104a9396130d9c72b2d0410f61ecb62dacafb3228687ead8 |

Reopened all five original ZIPs: exact byte sizes, archive hashes, unique entries and CRCs. Recomputed unique complete non-self checksum coverage **420/420 result, 399/399 original predecessor, 25/25 package = 844/844**; respective SHA256SUMS hashes 147ed6423126bec9de3bb978f7060cc326d2f260d728016968b268d0ba2b0c78, 3c485be4d9ba09cb99736f0431022d9e3744bd812c283c6a37fde2d86874b1c2, 478477ad6520ae1eaaa954a071afa21675963bd4772739cfa05448769dae96b1. Every harness JSON row equals its archived ledger row; FINAL equals execution boundary. Wrapper 20:41:47Z–20:58:57Z; mailbox 20:59:33Z. One dispatch, attempt1, no retry.

## Exact execution receipts

Archived 30,043-byte [selector](gates/Architecture_M6_CP3_CB296_TB255_A5_Side_Anchor_Verification_Slice_Case_Manifest.tsv) SHA256 ca965ed83123e5b28c6f279ef60751342d6e598c380d8dc85a6c38cc8c6f1771; byte-identical original 28,591-byte header+132-row prefix SHA256 bced8c0353610395489b767e12aab80e40f0810786c489bb78053f86959ef370. All 140 unique GUARD/PASS identities and exact binary/filter pairs match selector; 66 API/10 completion/64 producer. For all 140 raw logs checked exactly one RUN, OK, PASSED, no SKIP/FAIL, process/resource exit0, exact recorded fresh-process binary/filter command, RSS and elapsed time. Original TB254 raw logs normalized using only frozen CRLF and GoogleTest timing substitutions; 132/132 original identity, binary, test, raw and normalized hash tuples match archived inheritance JSON SHA256 287f4893cf1a3a990b3e7fbc5a52f96aa24a994fa617607ff890d30648f249d5. All132 original-derived normalized byte strings match both current prediction files and current normalized raw bytes; 46/132 raw byte-identical. Ordered normalized digest 6b104393fa1f05fbdac59a0872f24184686607a7b85ea09129951261f1cbe9a5. Prior rows1–127 predicted,128–132 unpredicted; current rows1–132 predicted,133–140 unpredicted.

| Row | New producer test (M6CP3.) | Raw SHA256 | Normalized SHA256 |
|---:|---|---|---|
|133|VerifierRejectsMissingAndZeroOnlyA4SidePaths|b3395853663a8c275325d5bb4d23a3ca82f594c1af522771ae76365ef12ed472|d6d22651aec71937ba134835c1e7d1f4d430c01464255af5336e131e64590ed2|
|134|VerifierRejectsInvalidA4SideAnchorInputs|3fd8e020ba1bea63e42ab3d526c45435cc2bc7c9838bc1072edeecbabe55bf4c|2d396e38d394495d676e4b318380c3402eb8a3360e81caa640d2886cfe7d0611|
|135|VerifierBindsIncomingAndOutgoingWedgeAnchors|968a2724fb4b7ea9ce9cf433d853ca639a0afdc89f3e4a10a181d3092115e726|cb3fb04989d5f1c06f47c56ed50b3d61e0cb74920716b58fc7a70aa510432914|
|136|VerifierBindsPublishedSideEndpointAnchors|dcd292fb539c0f9425e85dc5c3b4412ecd6d84a236e73217b44d63dc790c5d16|445eae7101dc147cb598e5ade5bdfbda4f9de9da84b00b6f5c50419bc7899005|
|137|VerifierUsesActualA4SidePathAndSourceWinding|081b90ab51d916a8f4c627b0e24792e061615db0246787569fb7433c2ac32166|079674a92153ea04f44bcaaf377c38d744f027b00f8e0526432f60a40fdcd59e|
|138|VerifierPreservesGenuineSideAnchorsAndZeroSegments|80286754ee64be93b5497feae551f0fb51a57fc4edf6b59cb2bfaac0d83269f5|922317d0b9f443a280d6f259a6a8db3e8ee7f3d19a8f4c8c9fdc1e1c140dd435|
|139|VerifierPreservesSideAnchorBinary64ZeroPredicate|7998c4691c33b2570caebf8da9f20b6097c87c73151d995a0e6008cb4019bff7|eead52e62fff3a48c8fa4b0810334f051cf097731ea60da6fba61d16fe7af92c|
|140|VerifierPreservesEarlierPartitionsBeforeSideAnchors|3a39b90926342a7d397ee1b82fca018d10493263bd6d864618baaee348179dce|0b78c6ebf927fa3251d604d6de203695f543a8a99f74600f8e37790d62f1bf40|

Row82 original raw eeb3f382fd285ab4f8c938b63b31fdecfefe2e01b6b6cfde3503fccdac40643b; current raw e99e6c7af33debe883328c740ee0ed0b116b3cdad6b86e6b247015d4ebe82cce; identical normalized hash bb31e4cc49df26d221a81b2a4c44feec211203577acaf1778d722ccf29e9f1c5. Exact unchanged single receipt: `ISOLATION_SHEET_CHAIN_RECEIPT sheets=3 multiSheetRegions=1 isolationSeams=12 cutWalkArcs=56 stage=corner-sides reason=unsupported-arc-kind region=0 completed=1 outcome=not-applicable`. ISO-1 early refusal only; no later consumer/mesh-stage claim.

## Immutable inventories, resources and boundaries

Current pre/post inventory byte-identical SHA256 d036c299218a266758f6a64422260b7ab0db361c8d3b07a599ba499706649889; original prior pre/post byte-identical SHA256 08abd9b9ff1b47a811ca3e7ec4ac647ef6ad78d812f5377ec61bc7c6e42ef2de. Zero inventory errors. All1,757 archived regular source entries recomputed from tar bytes/sizes/modes (group/other write masking); tar SHA256 13d876c0801ddd525d0ec9bc80609dbb666ed2bc726e667c5445d60e93b4178b, PAX exact source. All26 package and400 original-result inventory byte/size records match ZIP contents; 33 execution-view records unchanged. All six frozen executor authority files and semantic executor roots/single files match archived source bytes/sizes. Executor harness inventory and wrapper confirm frozen hash. Exact semantic inventory delta vs TB254 only src/pipeline/RemeshPipeline.cpp and tests/SurfaceCellTransitionQuotientTests.cpp (CB296 +145/+365). GMP/GMPXX/PRE_TEST authority remains CB296; no local compile/runtime. Boundary planned/attempted/executed/passed140, normalized_equal132, complete_slice/valid_execution/preflight/postflight/runtimeExecution true, no cutoff or unexecuted/errors. No configure, compile, relink, repair, benchmark, discovery, registration, activation, full gate or semantic promotion. Wall sum 1,018.81 s, peak RSS106,532 KiB observational only, not comparative benchmark.

## Disposition and continuation

Zero semantic RED, new candidate or accepted-green loss; no stable accounting change. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false. BF-2b-2 remains pending independent Review; BF-1/BE-1/BE-2a/BE-2b/BD-1/BF-2a/BF-2b-1 and ISO-1 retain only prior scoped verdicts. Retain actual CB296/TB255/TB254, frozen definition, exact patch/selector/manifest/inheritance and harness. No temporary repository caller, marker or payload; durable dispatch slot retained. No stale evidence removed while needed by Review.

**Next solely M6-CP3-TB-REV-255:** independently reopen original CB296/TB255/TB254 artifacts and source, rederive all decisive byte identities, exact patch and scope, 140 fresh-process outcomes, 132 actual normalized matches, eight complete assertion bodies, inventory equality, and all prior R1 named obligations. Inspect non-vacuity of actual A4 orientation/paths, missing/zero-only/invalid segment refusals, independent source winding, both wedge and span endpoints, binary64 underflow control, genuine positives and earlier-priority partitions. Adjudicate endpoint-anchor binding only. Full ordered fan and directed wedge seam inventory, BH-1a/b side payload, BG-1a/b/c source V/corner points/path geometry, BE-3/4/5, HF-2/ISO-2 and other obligations remain separate. If scoped acceptance, ordered-fan DEFN next; otherwise preserve findings and assign bounded corrective authority. No successor execution or review in this turn.
