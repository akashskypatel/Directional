**Standing rule (owner delegation, user 2026-12-07):** Owner delegation (user, 2026-12-07): at any decision point choose the design-conforming, production-quality option, record rationale and rejected options, continue; protected files and test strength unchanged.

**Current review (2026-12-15 Pacific):** [REV265](CHANGELOG.md#2026-12-15-pacific--tb-rev-265-periodic-side-carriers-accepted-on-tested-scope) accepts only the tested CB306/TB265 periodic carrier scope. All 184 cases ran: 182 PASS and two unchanged BI-1 RED. All 182 prior results match. Carrier geometry, face-gauge conversion and positive cut-copy separation are reached. Occurrence-mismatch refusal is not proved. The [local-route definition](.agents/Directional/Architecture_M6_Frozen_Definitions.md#periodic-local-side-routes) is complete. **M6-CP3-CB-307-P13-PERIODIC-LOCAL-SIDE-ROUTES** is complete. It applied the exact shared A4 writer patch and compiled three new tests plus the existing legacy selection. TB266 is next and must require 188 PASS, preserve 182 PASS outputs and repair rows 176 and 177. Cut/fan refusal, reversal, clipping and independent event verification retain separate cycles. No registration, checkpoint or production promotion.

**Prior execution (2026-12-14 UTC):** [TB261](CHANGELOG.md#2026-12-14-utc--tb261-bounded-disk-side-route-execution) **COMPLETE**; run 49332687757/result 16781946701/log 16782411626. All 175 PASS; 170 unchanged normalized outputs (73 raw), two repaired witnesses and three new PASS; 1,079 manifest entries and 2,899 equal immutable inventory records verified. REV261 accepts only the tested bounded route scope; no registration or promotion.

**Prior execution (2026-12-14 UTC):** [TB262](CHANGELOG.md#2026-12-14-utc--tb262-periodic-chart-side-route-witness-execution) **COMPLETE** on valid execution scope: source `f45a421077d8d7f7737b5f2cef43b07eedc0850e`, package 16789233092, run 49355525859/result 16793986595/log 16794211314; all 177 ran, 175 PASS and two semantic RED. All 175 actual TB261 normalized outputs match (51 raw), 1,094 primary checksums and 2,913 equal immutable records verified. Row 176: four empty A4 receiving routes; row 177: eight empty A5 receiving-span/aggregate event vectors. No orchestration error, accepted-green loss or promotion. REV262 confirms both failures and preserves the prior scoped acceptances. CB304 compiled the branch correction; REV263 accepts only the tested side-branch scope. Production accepted=false.

**Latest execution (2026-12-15 UTC):** [TB265](CHANGELOG.md#2026-12-15-utc--tb265-periodic-side-carrier-execution) **COMPLETE** on valid execution scope: source `a011ac639ab9dc515a0bddcb760e1df9cbdc5d84`, package 16834387223, run 49452901660/result 16839903012/log 16839768491; all 184 executed, 182 PASS and two unchanged BI-1 RED. All 182 actual TB264 verdicts, exits and normalized outputs match (52 raw); both new carrier tests PASS. All 1,138 primary checksums and 2,946 equal immutable records verify. No accepted-green loss, orchestration error or promotion. TB-REV-265 is complete; CB-307 is complete; TB-EXEC-266 is next; production accepted=false.

**Prior execution (2026-12-15 UTC):** [TB264](CHANGELOG.md#2026-12-15-utc--tb264-periodic-corner-branch-execution) **COMPLETE** on valid execution scope: source `18318400fc5cb56bfec125c543a4785f467d8902`, package 16827739495, run 49432712266/result 16830289752/log 16830706116; all 182 executed, 180 PASS and two unchanged BI-1 RED. All 179 actual TB263 verdicts, exits and normalized outputs match (100 raw); all three new corner tests PASS. All 1,123 primary checksums and 2,934 equal immutable records verified. No accepted-green loss, orchestration error or promotion. REV264 accepts BJ-2 only on the tested scope. Production accepted=false.

**Prior execution (2026-12-14 UTC):** [TB263](CHANGELOG.md#2026-12-14-utc--tb263-periodic-side-branch-execution) **COMPLETE** on valid execution scope: source `399628cae1df787366085f99e317dd65390d9cd0`, package 16805025921, run 49388812328/result 16809306343/log 16809841115; 179 executed, 177 PASS and two unchanged semantic RED. All 177 actual TB262 normalized outputs, verdicts and exits match (52 raw); 1,107 manifest entries and 2,922 equal inventory records verified. Both new tests pass. No accepted-green loss or promotion. REV263 is complete; CB-305 is complete; TB-EXEC-264 is complete; TB-REV-264 is complete; CB-306 is complete; TB-EXEC-265 is complete; TB-REV-265 is complete; CB-307 is complete; TB-EXEC-266 is next; production accepted=false.

**Latest build (2026-12-15 UTC):** [CB307](CHANGELOG.md#2026-12-15-utc--cb307-periodic-local-side-routes-compile-and-package) **COMPLETE**; source `5cebdabb5057a926ddbadfd0e02f3762b4cf8a43`, package 16911676971/run 49604145583, executor `34be2937234606e2509079e3063f552508ef6abd`; exact two-file patch, 610 checksums, 188 static bodies, 184 actual TB265 records and seven typed bindings verified. GMP/GMPXX/PRE_TEST; no runtime. TB-EXEC-266 is next; production accepted=false.

**Prior build (2026-12-15 UTC):** [CB306](CHANGELOG.md#2026-12-15-utc--cb306-periodic-side-carriers-compile-and-package) **COMPLETE**; source `a011ac639ab9dc515a0bddcb760e1df9cbdc5d84`, package 16834387223/run 49442817451, corrected executor `d238d346e2b26260df4b1871db67fd87320dfbbc`; 25/25 new package checksums, 25/25 CB305 and 553/553 TB264 checksums, 184 static bodies, 182 actual predecessor records and three executable modes. GMP/GMPXX/PRE_TEST; no runtime. [CB306R](CHANGELOG.md#2026-12-15-utc--cb306r-periodic-side-carrier-executor-binding-correction) verified the exact typed seven-field reconstruction and executable mode. No rebuild; TB-EXEC-265 is complete; TB-REV-265 is complete; CB-307 is complete; TB-EXEC-266 is next; production accepted=false.

**Prior build (2026-12-15 UTC):** [CB305](CHANGELOG.md#2026-12-15-utc--cb305-periodic-corner-branch-binding-compile-and-package) **COMPLETE**; source `18318400fc5cb56bfec125c543a4785f467d8902`, package 16827739495/run 49428641348, executor `fdcfa53c54f19936f13911fe1614604738f96205`; exact four-file patch, 25/25 package and 545/545 TB263 checksums, 182 static bodies, 179 actual predecessor records, three executable modes and seven harness bindings. GMP/GMPXX/PRE_TEST; no runtime. TB-EXEC-264 is complete; TB-REV-264 is complete; CB-306 is complete; TB-EXEC-265 is complete; TB-REV-265 is complete; CB-307 is complete; TB-EXEC-266 is next; production accepted=false.

**Prior build (2026-12-14 UTC):** [CB304](CHANGELOG.md#2026-12-14-utc--cb304-periodic-side-branch-binding-compile-and-package) **COMPLETE**; source `399628cae1df787366085f99e317dd65390d9cd0`, package 16805025921/run 49380925783, executor `cb361b5944ec448ded74b7d7f57fec4c24adb8eb`; exact two-file patch, 25/25 package and 537/537 predecessor checksums, 179 static bodies, 177 actual TB262 baseline records, three executable modes and seven harness bindings. GMP/GMPXX/PRE_TEST; no runtime. TB-EXEC-263 and TB-REV-263 are complete; CB-305 is complete; TB-EXEC-264 is complete; TB-REV-264 is complete; CB-306 is complete; TB-EXEC-265 is complete; TB-REV-265 is complete; CB-307 is complete; TB-EXEC-266 is next. Production accepted=false.

**Prior build (2026-12-14 UTC):** [CB303](CHANGELOG.md#2026-12-14-utc--cb303-periodic-chart-side-route-witness-compile-and-package) **COMPLETE**; source `f45a421077d8d7f7737b5f2cef43b07eedc0850e`, package 16789233092/run 49348588720, executor `d528145b3c645d4fa0b6d8f8d0ca45e5b6919269`; 25/25 package and 532/532 predecessor checksums, 177 unique static bodies, all 175 actual TB261 baseline records, exact one-file patch and seven harness bindings verified. GMP/GMPXX/PRE_TEST; no runtime. TB-EXEC-262 complete; TB-REV-262 complete; CB304 complete; TB-EXEC-263 complete; TB-REV-263 complete; CB-305 complete; TB-EXEC-264 complete; TB-REV-264 complete; CB-306 complete; TB-EXEC-265 complete; TB-REV-265 complete; CB-307 next; production accepted=false.

**Prior build (2026-12-14 UTC):** [CB302](CHANGELOG.md#2026-12-14-utc--cb302-bounded-disk-side-routes-compile-and-package) **COMPLETE**; source `823d3d03a12c8b62103f30d4c90f96f1ffe511fe`, package 16727505885/run 49235705376, executor `37b2379cc3bb4fbbd8bbfef21e7f27b4227b34c9`; 25/25 package and 522/522 predecessor checksums, 175 unique static bodies, exact two-file patch and seven harness bindings. GMP/GMPXX/PRE_TEST; no runtime. TB-EXEC-261 and TB-REV-261 complete; CB303 complete; TB-EXEC-262 complete; TB-REV-262 complete; CB304 complete; TB-EXEC-263 complete; TB-REV-263 complete; CB-305 complete; TB-EXEC-264 complete; TB-REV-264 complete; CB-306 complete; TB-EXEC-265 complete; TB-REV-265 complete; CB-307 next; production accepted=false.

**Prior build (2026-12-14 UTC):** [CB301](CHANGELOG.md#2026-12-14-utc--cb301-bounded-disk-side-carriers-compile-and-package) **COMPLETE**; source `bf2be7cd4e6e80040187be9b6ccff234c027bc14`, package 16705730705/run 49183989652, executor `946cff6c80e27b7fe7f54f6c1484f1f0580d1add`; exact +123/+230/-0, 25/25 package and 516/516 predecessor checksums, 172 unique static bodies, all 170 actual TB259 predictions, GMP/GMPXX/PRE_TEST, seven harness bindings, no runtime. TB260 is invalid; CB-301R is complete; TB260R is complete (170 PASS/2 unchanged RED); REV260 accepts the carrier scope; bounded-route DEFN complete; CB302 complete; TB-EXEC-261 complete; TB-REV-261 complete; CB303 complete; TB-EXEC-262 complete; TB-REV-262 complete; CB304 complete; TB-EXEC-263 complete; TB-REV-263 complete; CB-305 complete; TB-EXEC-264 complete; TB-REV-264 complete; CB-306 complete; TB-EXEC-265 complete; TB-REV-265 complete; CB-307 next; production accepted=false.

**Prior build (2026-12-13 UTC):** [CB300](CHANGELOG.md#2026-12-13-utc--cb300-bounded-disk-side-route-witness-compile-and-package) **COMPLETE**; source `5fd3402d426bc4ab772699f6b4a38a18cbe44977`, package 16701037265/run 49173116079, executor `e02838a933031742a541c505b54e4388076f1f46`; +239/-0, 25/25 package and 500/500 predecessor checksums, 170 static bodies, all 168 actual TB258 predictions, GMP/GMPXX/PRE_TEST, no runtime. TB259 and REV259 complete; CB-301 is complete; TB260 is invalid; CB-301R is complete; TB260R is complete (170 PASS/2 unchanged RED); REV260 accepts the carrier scope; bounded-route DEFN complete; CB302 complete; TB-EXEC-261 complete; TB-REV-261 complete; CB303 complete; TB-EXEC-262 complete; TB-REV-262 complete; CB304 complete; TB-EXEC-263 complete; TB-REV-263 complete; CB-305 complete; TB-EXEC-264 complete; TB-REV-264 complete; CB-306 complete; TB-EXEC-265 complete; TB-REV-265 complete; CB-307 next; production accepted=false.

**Prior build (2026-12-12 UTC):** [CB298](CHANGELOG.md#2026-12-12-utc--cb298-corner-wedge-seam-inventory-compile-and-package) **COMPLETE**; source aa33aa72e18a42dfe454e16761258d0260d46ab3, package 16599903142, run 48935234113; executor 1f4f2e782c9df9e45e1820c4ae4a89dd1a567b7e; exact +34/+502/-2, 25/25 package and 442/442 predecessor checksums, 156 static test bodies and 147 actual TB256 predictions; GMP/GMPXX/PRE_TEST, no runtime. TB-EXEC-257 passed; TB-REV-257 scoped accepted; production accepted=false.

**Prior build (2026-12-10 UTC):** [CB296](.agents/Directional/Architecture_M6_CP3_CB296_P13_A5_Side_Anchor_Verification_Build_Report_20261210.md) **COMPLETE**; source a7eebf76e7e521243995682e2ded826f46fe86c5/package16453056272/run48638773811, executor efabbe65dbdc558796ff74169ffdfe80fccb8767; exact +145/+365, 25/25 package and399/399 predecessor checksums,140 static unique bodies,132 actual TB254 predictions; GMP/GMPXX/PRE_TEST, no runtime. TB-EXEC-255 and scoped REV255 complete; ordered-fan definition complete; CB297 subsequently compiled; no production acceptance.

**Prior invalid attempt (2026-12-14 UTC):** [TB260](CHANGELOG.md#2026-12-14-utc--tb260-invalid-predecessor-receipt-authority) **COMPLETE (invalid orchestration)**; run 49193194278/result 16708549503/log 16709137188, zero of 172 executed. Stale TB258 row82 raw hash; all 170 actual TB259 records match the frozen data. No semantic credit. [CB301R](CHANGELOG.md#2026-12-14-utc--cb301r-predecessor-receipt-authority-correction) **COMPLETE**; corrected executor `85969426887ca659342bd7c1dad1c38253d84a8d`. Corrected TB260R completed on the unchanged package; invalid evidence retained.

**Prior valid execution (2026-12-14 UTC):** [TB260R](CHANGELOG.md#2026-12-14-utc--tb260r-bounded-disk-side-carrier-execution) **COMPLETE**, valid semantic RED; source `bf2be7cd4e6e80040187be9b6ccff234c027bc14`, package16705730705/run49202580291/result16713223352/log16714115738; 170 PASS/2 unchanged RED, 170 inherited normalized matches (91 raw), 522/516/25 primary checksums and 89 invalid-attempt checksums, 2887 equal immutable records. Both carrier tests pass. REV260 accepts only the carrier scope; no registration or checkpoint promotion. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.

**Prior execution (2026-12-13 UTC):** [TB259](CHANGELOG.md#2026-12-13-utc--tb259-bounded-disk-side-route-witness-execution) **COMPLETE**, valid semantic RED; source `5fd3402d426bc4ab772699f6b4a38a18cbe44977`, package16701037265/run49177152447/result16702838529/log16702743690; 168 PASS/2 RED, 168 original normalized matches (68 raw), 516/500/25 checksums, 2865 equal immutable file records including 1765 source files. No accepted-green loss. REV259 confirms BI-1 as a non-stable source defect. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.

**Prior execution (2026-12-13 UTC):** [TB258](CHANGELOG.md#2026-12-13-utc--tb258-side-span-carrier-verification-execution) **COMPLETE**; source 0a8c0f83e09cb092432d9c610674c6dd621b1653/package16648234787/run49053839141/result16650179313/log16650189440. 168/168 exact PASS, 156 actual TB257 normalized matches (57 raw), twelve new PASS, 500/467/25 primary checksums, equal 2,830-file immutable inventories including 1,763 source files; no RED, registration or promotion. REV258 accepts BH-1a on this frozen scope only. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.

**Prior execution (2026-12-12 UTC):** [TB257](CHANGELOG.md#2026-12-12-utc--tb257-corner-wedge-seam-inventory-execution) **COMPLETE**; source aa33aa72e18a42dfe454e16761258d0260d46ab3/package16599903142/run48998158737/result16627531308/log16627436000. 156/156 exact PASS, 147 original TB256 normalized matches (75 raw), nine new PASS, 467/442/25 complete non-self checksums, equal immutable inventories (2,804 file records, 1,762 source files), zero RED. RA-8 scoped accepted by TB-REV-257; no promotion. Membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; stable67/17/50; debt1/deferred81; TB213 RED; route B open; production accepted=false.

**Prior execution (2026-12-10 UTC):** [TB255](.agents/Directional/Architecture_M6_CP3_TB255_A5_Side_Anchor_Verification_Execution_Report_20261210.md) **COMPLETE**; source a7eebf76e7e521243995682e2ded826f46fe86c5/package16453056272/run48642784062/result16454817956/log16454388479. 140/140 exact PASS,132 actual TB254 normalized matches (46 raw),eight new unpredicted PASS,420/399/25 checksums (844),equal immutable 1757-file source inventories,zero RED. REV255 accepts actual A4 endpoint anchors only; full fan/seams, side payload and actual source geometry remain separate. Membership1215;CP2 491/491;TB220 strict1127/1127;TB221 prospective;stable67/17/50;debt1/deferred81;TB213 RED;route B open;production accepted=false.

**Prior build (2026-12-10 UTC):** [CB295](.agents/Directional/Architecture_M6_CP3_CB295_P13_A5_A4_Corner_Support_Binding_Build_Report_20261210.md) **COMPLETE**; exact +27/+346 two-path patch; source 86bf042a463bf03cdcb504885002d5a6a19eaf98, package 16434282969/run 48609143085; 25/25 package and 384/384 predecessor checksums, 132 static bodies and all127 actual TB253 predictions; GMP/GMPXX/PRE_TEST, no runtime. TB-EXEC-254 and scoped TB-REV-254 complete; side-anchor definition and CB296 complete; TB255 and scoped REV255 complete; ordered-fan definition, CB297, TB256 and scoped REV256 complete; wedge-seam definition complete; CB-298, TB-EXEC-257 and scoped TB-REV-257 complete; no production acceptance.

**Prior build (2026-12-10 UTC):** [CB294](.agents/Directional/Architecture_M6_CP3_CB294_P13_A5_Wedge_Uniqueness_Build_Report_20261210.md) complete on compile/package scope, exact source 7a646b59a8535d291a41be10082ccbb7683916bd, package 16366288835/run 48472100917, 127 static bodies and all 122 actual TB252 predictions verified; no runtime. TB253 execution and scoped REV253 acceptance complete.

**Prior execution (2026-12-10 UTC):** [TB254](.agents/Directional/Architecture_M6_CP3_TB254_A5_A4_Corner_Support_Binding_Execution_Report_20261210.md): run 48622658290/result 16445198323/log 16444832415, immutable CB295 source 86bf042a463bf03cdcb504885002d5a6a19eaf98/package 16434282969; 132/132 exact PASS, 127/127 actual original TB253 normalized matches (63 raw byte-identical), five new unpredicted PASS, 399/384/25 checksums (808), identical pre/post inventories with 1,746 archived source files; exact two-path semantic delta. Zero RED, candidate or stable loss; no rebuild, repair, discovery, registration, activation, full gate or promotion. BF-2b-1 independently accepted on frozen scope by TB-REV-254; side anchors subsequently accepted by REV255; ordered fan subsequently accepted by REV256; exact seams, BG-1, BE-3/4/5 and all other carried obligations remain open. Stable67/17/50, debt1/deferred81, membership1215, CP2 491/491, TB220 strict1127/1127, TB221 prospective, TB213 RED, route B open, production accepted=false.

**Prior execution (2026-12-10 UTC):** [TB-EXEC-253](.agents/Directional/Architecture_M6_CP3_TB253_A5_Wedge_Uniqueness_Execution_Report_20261210.md) **COMPLETE**; 127/127 exact PASS, 122/122 actual original TB252 normalized matches, five new unpredicted PASS, 384/369/25 checksums, equal 1,736-file source inventories, zero RED. Run 48480620560/result 16371350957, immutable CB294 package 16366288835/source 7a646b59a8535d291a41be10082ccbb7683916bd. Independent BF-2a review complete on frozen scope; no registration or promotion. Stable 67/17/50, debt 1/deferred 81, membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; TB213 RED; route B open; production accepted=false.

**Prior execution (2026-12-10 UTC):** [TB-EXEC-252](.agents/Directional/Architecture_M6_CP3_TB252_A5_A4_Cell_Owner_Binding_Execution_Report_20261210.md) **COMPLETE**; 122/122 exact PASS, 117/117 actual TB251 normalized matches, five new cases PASS, 369/355/25 checksums, equal pre/post inventories (1,727 source files), zero RED. Run 48448343840/result 16354933901. BF-1 independently accepted on frozen scope by TB-REV-252; no registration or promotion. Source ed0cb58fdb243e94a8f07f4f5c6391763d9edce4/package 16354590799, stable 67/17/50, debt 1/deferred 81, membership 1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; TB213 RED; production accepted=false; route B open.

**Prior execution (2026-12-09 UTC):** [TB-EXEC-251](.agents/Directional/Architecture_M6_CP3_TB251_A5_Chart_Component_Verification_Execution_Report_20261209.md) **COMPLETE**; 117/117 exact PASS, 113/113 actual TB250 normalized matches, four unpredicted new cases PASS, 355/339/25 checksums, identical pre/post inventories (1,716 source files); no RED. Source `07ceb5695e6e805e33e50ee5700c614da8065b49`, package `16334468548`, run `48421613650`, result `16343474438`; no rebuild, repair, registration or promotion. BE-2b independently accepted on frozen scope by TB-REV-251; BF-1 definition, CB293, TB252 and independent TB-REV-252 complete on frozen scope. Stable 67/17/50, debt 1/deferred 81, membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; TB213 RED; production accepted=false; route B open.

**Prior execution (2026-12-09 UTC):** [TB-EXEC-250](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-252-folded-tb250-execution-2026-12-10-utc) **COMPLETE**; 113/113 exact PASS, 105/105 actual inherited normalized matches, all eight unpredicted appended cases PASS, 339/339 result, 304/304 prior and 25/25 package hashes verified; pre/post immutable inventories identical (1,709 archived source entries), zero RED. [Run 48370421588](https://github.com/akashskypatel/Directional/actions/runs/48370421588), result `16320565125`, harness log `16320145681`; source `7b444d8b3283d7fd9bcd78432930584012ffc295`, package `16309123562`. BE-2a independently accepted on exact scope by TB-REV-250; no rebuild, repair, registration or promotion. Stable 67/17/50, debt 1/deferred 81, membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; TB213 RED; production accepted=false; route B open.

**Prior execution (2026-12-09 UTC):** [TB-EXEC-249](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-250-folded-tb249-execution-2026-12-09-utc) **COMPLETE**; 105/105 exact PASS, 86/86 inherited normalized bytes match actual TB248, 304/304 result, 262/262 prior and 25/25 package hashes verified; pre/post inventories equal (1,701 archived source entries), zero RED. BE-1 independently discharged on its frozen scope. [Run 48213697563](https://github.com/akashskypatel/Directional/actions/runs/48213697563), result `16241733867`, harness log `16241104702`. Source `c60253ba3ead46c09b92105c20246639de80c39e`, package `16240304248`; no rebuild/repair/registration/promotion. Stable67/17/50, debt1/deferred81, membership1215; CP2 491/491; TB220 strict1127/1127; TB221 prospective; TB213 RED; production accepted=false; route B open.

**Prior execution (2026-12-09 UTC):** [TB-EXEC-248](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-249-folded-tb248-execution-2026-12-09-utc) **COMPLETE**, [run `48194652003`](https://github.com/akashskypatel/Directional/actions/runs/48194652003), result `16232438478`, harness log `16233052663`. Frozen 86/86 exact selections PASS; all 82 inherited normalized TB247 logs match; 262/262 result and 250/250 prior internal checksums independently verified. Pre/post immutable inventories identical (1,690 source entries), no new RED or regression. Source `06bc06147d36d254230d49d46f10453193b48210`, package `16231586273` unchanged. BD-1 was independently discharged on its scoped row-binding contract by TB-REV-248; no registration/acceptance promotion. Membership1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; production accepted=false; route B open.

**Latest compile (2026-12-10 UTC):** [CB-293](.agents/Directional/Architecture_M6_CP3_CB293_P13_A5_A4_Cell_Owner_Binding_Build_Report_20261210.md) COMPLETE; exact three-file patch, source `ed0cb58fdb243e94a8f07f4f5c6391763d9edce4`, run `48444187187`, package `16354590799`; 25/25 package and 355/355 prior hashes, 1,730 Git entries, all three post/preimages, 122 static bodies and 117 actual inherited predictions; GMP/GMPXX/PRE_TEST, no runtime. TB-EXEC-252 complete; BF-1 independently accepted on frozen scope by TB-REV-252.

**Prior compile (2026-12-09 UTC):** [CB-292](.agents/Directional/Architecture_M6_CP3_CB292_P13_A5_Chart_Component_Verification_Build_Report_20261209.md) COMPLETE; exact two-file patch, source `07ceb5695e6e805e33e50ee5700c614da8065b49`, run `48406287799`, package `16334468548`. 25/25 package and 339/339 prior hashes verified, 1,719 exact Git entries, both post/preimages, 117 static bodies and 113 actual inherited predictions. GMP/GMPXX, no runtime. TB251 execution complete and BE-2b independently accepted on frozen scope.

**Prior compile (2026-12-09 UTC):** [CB-291](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-251-folded-cb291-build-2026-12-09-utc) COMPLETE; exact two-file patch, source `7b444d8b3283d7fd9bcd78432930584012ffc295`, run `48356611338`, package `16309123562`. 25/25 package and 304/304 prior hashes verified, both postimages, 113 static bodies and 105 actual inherited log identities. GMP/GMPXX, no runtime. TB250 execution complete; BE-2a independently accepted on exact scope.

**Prior compile (2026-12-09 UTC):** [CB-290](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-250-folded-cb290-build-2026-12-09-utc) COMPLETE, compile/package only; source `c60253ba3ead46c09b92105c20246639de80c39e`, package `16240304248`, run `48210918663`. Both postimages and old test prefix verified; 25/25 package and 262/262 predecessor checksums; 443-path inventory differs only at two frozen paths. Three GMP targets, 105 static test-body matches, no runtime. BE-1 independently accepted by TB-REV-249 and retained by R1; TB249 execution complete. Membership 1215; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50; debt 1/deferred 81; TB213 RED; production accepted=false; route B open.

**Prior compile (2026-12-08 UTC):** [CB-289](.agents/Directional/Architecture_M6_CP3_CB289_P13_Source_Grid_Authority_Binding_Build_Report_20261208.md) complete, compile only. Exact three-file patch +58/-0; source `06bc06147d36d254230d49d46f10453193b48210`, package `16231586273`, run `48189020354`; 25/25 internal hashes verified, three authorized GMP targets compiled. New supplied-authority refusal witness compiled without runtime in CB-289. BD-1 narrowly accepted by TB-REV-248; no broader AX-2 or degraded-output claim. Membership 1215; CP2 491/491 accepted; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED retained; production accepted=false; route B open.

**Prior review (2026-12-08 UTC):** [TB-REV-247-R1](.agents/Directional/Architecture_M6_CP3_TB_REV_247_R1_Adversarial_Review_20261208.md) retains ISO-1 on torus refusal scope:82/82 and81/81 carried logs independently verified. BD-1 was the supplied source-grid authority mismatch; its exact CB-289 repair was subsequently executed and narrowly accepted by TB-REV-248, retained by R1. BD-2 separates PhaseFront publication, source-grid eligibility and M7 degradation; BD-3 rejects the universal HF-2 prerequisite; BD-4 requires isolation-seam inventory/consumption; BD-5 carries relational-oracle limits. Membership1215; CP2491/491; TB2201127/1127 strict; TB221 prospective;67/17/50,debt1/deferred81; TB213 RED; accepted=false; routeB open. No promotion.

**Prior review (2026-12-08 UTC):** [TB-REV-246](.agents/Directional/Architecture_M6_CP3_TB_REV_246_Chain_Hard_Feature_Decline_Independent_Review_20261208.md): 81/81 independently accepted and normalized matches (79 carried, two new); HF-1 scoped boundary-rail decline and rail-free sphere control. Earlier refusals remain valid; no interior crease or integrated caller proof. Membership 1215; previous projected 1297 plus two unregistered tests; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; production `accepted=false`; route B open. Historical next definition superseded by the frozen ISO-1 execution. TB-REV-247 subsequently accepted.

**Prior review (2026-12-08 UTC):** [TB-REV-245](.agents/Directional/Architecture_M6_CP3_TB_REV_245_Patch_Cycle_Hash_Validity_Independent_Review_20261208.md): 79/79 independently accepted; 79 normalized matches. AS-1a/AU-3 patch/stitch scope accepted under refined AU-3: unset absent identities, hash valid cycles; public stitch refusals pinned, defensive branch static-only. AU-4/65D, AU-5, AX-2, AW-1 and integration open. Membership 1215/API1297 projected unregistered; CP2 491/491; TB220 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; accepted=false; route B open. Historical next `M6-CP3-DEFN-P13-HARD-FEATURE-SCOPE` superseded by the frozen HF-1 definition and TB246 sequence.

**Prior review (2026-12-08 UTC):** [TB-REV-244](.agents/Directional/Architecture_M6_CP3_TB_REV_244_Certified_Lineage_Hash_Gate_Independent_Review_20261208.md): 72/72 independently accepted and normalized logs match; S3b-1 certified-only stored identity/hash consistency. P1 region -2 and record ordering pinned; combined older failure witnesses carried. Default-path hashes, exact typed authority and integration open. Membership 1215/API1297 projected unregistered; CP2 491/491; TB220 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED; accepted=false; route B open.

**Prior review (2026-12-07 UTC):** [TB-REV-236](.agents/Directional/Architecture_M6_CP3_TB_REV_236_Chain_Vertex_Lineage_Producer_Independent_Review_20261207.md): 14/14 pinned tests independently accepted; 13 inherited normalized logs and one same-suite template match. The pinned sphere chain produces 5976 vertex-lineage and provenance records against the frozen reference; 5974 quads have no quad lineage. The gate refuses `MissingOutputQuadLineage`; paired predicate false on real provenance. No integrated pipeline caller or acceptance. Membership 1215; projected 1253 (38 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. Next `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-PRODUCER` only after formal closeout.

**Latest slice execution (2026-12-08 UTC):** [TB247](.agents/Directional/Architecture_M6_CP3_TB247_Chain_Isolation_Sheet_Reachability_Execution_Report_20261208.md): 82/82 PASS; 81/81 inherited normalized logs match. Row 82 has no predeclared byte prediction. Preflight and postflight PASS. Result `16214789945`. ISO-1 independently accepted on frozen refusal scope. Row 82 declines at CornerSides, `unsupported-arc-kind`, region 0; no admission or products. Membership 1215; no registration or promotion. CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt 1/deferred 81; TB213 RED; production `accepted=false`; route B open. Reviewed by TB-REV-247.

**Prior slice execution (2026-12-08 UTC):** [TB246](.agents/Directional/Architecture_M6_CP3_TB246_Chain_Hard_Feature_Decline_Execution_Report_20261208.md): 81/81 PASS, 81/81 normalized log matches (79 carried, two new); preflight/postflight PASS; result `16200776788`. HF-1 independently accepted on frozen scope. Row 80 witnesses real boundary-rail decline at CornerSides, `unsupported-arc-kind`, NotApplicable, no products; row 81 witnesses rail-free Trace-only sphere completion. Membership 1215; previous projected API membership 1297 unregistered; two additional tests remain unregistered. CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No full gate, registration, promotion or production acceptance. Next `M6-CP3-DEFN-P13-ISOLATION-SEAM-SHEET-AUTHORITY` after formal closeout.

**Prior slice execution (2026-12-08 UTC):** [TB245](.agents/Directional/Architecture_M6_CP3_TB245_Patch_Cycle_Hash_Validity_Execution_Report_20261208.md): 79/79 PASS, 79/79 normalized log matches (72 carried, seven additional); preflight/postflight PASS; result `16187046585`. Patch/stitch cycle-hash validity execution only; independently accepted on pinned scope. Membership 1215; projected compiled API 1297, not registered; four new completion tests and three existing completion witnesses, none registered. CP2 491/491; TB220 strict 1127/1127; TB221 prospective; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No full gate, registration, promotion or production acceptance.

**Prior slice execution (2026-12-08 UTC):** [TB244](.agents/Directional/Architecture_M6_CP3_TB244_Certified_Lineage_Hash_Gate_Execution_Report_20261208.md): 72/72 PASS and 72/72 normalized log matches (62 carried, ten new); preflight/postflight PASS; result `16172236637`. S3b-1 execution accepted by TB-REV-244 on the pinned scope only. No semantic regression or cost STOP in the frozen scope. Membership 1215; projected compiled API 1297, not registered. Stable 67/17/50, debt1/deferred81; CP2 491/491; TB220 strict 1127/1127; TB221 prospective; TB213 RED retained; production `accepted=false`; route B open. No full gate, registration, promotion or production acceptance.

**Prior slice execution (2026-12-08 UTC):** [TB243](.agents/Directional/Architecture_M6_CP3_TB243_Chain_Face_Cycle_Hash_Execution_Report_20261208.md): 62/62 PASS and normalized log matches; result `16158925072`; independently accepted for S3a-2b-ii only. No full gate or promotion.

**Prior slice execution (2026-12-08 UTC):** [TB241](.agents/Directional/Architecture_M6_CP3_TB241_Shared_Quad_Cycle_Encoding_Execution_Report_20261208.md): 50/50 PASS, 50/50 normalized matches; result `16135647899`; independently accepted for S3a-2a only. No promotion.

**Prior slice execution (2026-12-07 UTC):** [TB239](.agents/Directional/Architecture_M6_CP3_TB239_Chain_Quad_Lineage_Writer_Execution_Report_20261207.md): 40/40 PASS, 40/40 normalized log matches; preflight/postflight PASS; result `16116200358`. S2 execution evidence accepted on the pinned scope by TB-REV-239. No new observed regression candidate on the frozen scope. Membership 1215; projected compiled API 1268, not registered. Stable 67/17/50; debt1/deferred81; TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; TB213 RED retained; production `accepted=false`; route B open. No full gate or promotion.

**Prior slice execution (2026-12-07 UTC):** [TB238](.agents/Directional/Architecture_M6_CP3_TB238_Quad_Lineage_Gate_Invariants_Execution_Report_20261207.md): 53/53 PASS and normalized matches; result `16101434598`; scoped evidence accepted at TB-REV-238. No promotion.

**Prior slice execution (2026-12-07 UTC):** [TB236](.agents/Directional/Architecture_M6_CP3_TB236_Chain_Vertex_Lineage_Producer_Slice_Execution_Report_20261207.md): 14/14 PASS; 13/13 inherited normalized logs match; 1/1 same-suite template matches; preflight/postflight PASS. Row 12 tests the pre-writer mesh under the frozen retargeting ruling. Row 14 asserts that the product mesh has 5976 vertices and 5974 quads, 5976 valid vertex provenance and vertex-lineage records equal to the reference, empty quad lineage, all vertices mapped, not all quads mapped, no paired-only boundary rejection, and completed-output gate refusal `MissingOutputQuadLineage`. No quad producer or integrated production acceptance. Membership 1215, projected 1253 (38 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No full gate or promotion. Result `16017406458`. Reviewed at TB-REV-236 below.

**Prior review (2026-12-06 UTC):** [TB-REV-235](.agents/Directional/Architecture_M6_CP3_TB_REV_235_Chain_Lineage_Gate_Witness_Independent_Review_20261206.md): 13/13 pinned tests independently accepted; 11 inherited normalized logs and two cross-suite templates match. At the reviewed TB235 source, the product chain mesh has no vertex or quad lineage; the test-only vertex writer exposes the quad-lineage failure; synthetic quad records pass the gate. This is a gate witness, not a production producer or pipeline run. Membership 1215; projected 1252 (37 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. Historical successor was split by the coordinator; the vertex slice is accepted at TB-REV-236.

**Current compile (2026-12-08 UTC):** CB-287; [compile evidence](.agents/Directional/Architecture_M6_CP3_TB246_Chain_Hard_Feature_Decline_Execution_Report_20261208.md#background). Frozen two-test-file diff +106/-0; source `656393435c28849af5706f75a27fc9a404e399fe`, package `16197377154`; three GMP targets, no runtime in CB. TB246 execution verified and independently reviewed.

**Prior compile (2026-12-08 UTC):** CB-286; [compile evidence](.agents/Directional/Architecture_M6_CP3_TB245_Patch_Cycle_Hash_Validity_Execution_Report_20261208.md#background). Frozen three-file diff +297/-6; source `a0a66117d727f05a53a15907011920804d7e6a19`, package `16181514462`; three GMP targets, no runtime in CB. TB245 execution verified; independently accepted on pinned scope.

**Prior compile (2026-12-08 UTC):** CB-285; [compile evidence](.agents/Directional/Architecture_M6_CP3_TB244_Certified_Lineage_Hash_Gate_Execution_Report_20261208.md#background). Frozen three-file diff +508/-5; source `89a1ee5684b6edb777bc9d7584fdd63e7cb0d354`, candidate `16166438648`; three GMP targets compiled, no runtime in CB. TB244 execution complete; independently accepted at TB-REV-244.

**Prior compile (2026-12-08 UTC):** [CB-284](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-244-folded-cb284-2026-12-08-utc): exact five-file frozen diff +417/-19; source `4ce15643286d40c20bad9bbe7a80471ab0032fb4`, candidate `16155931880`; three GNU multiple precision targets verified. Runtime and independent review accepted on pinned scope.

**Prior compile (2026-12-08 UTC):** [CB-282](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-242-folded-cb282-2026-12-08-utc): exact five-file frozen diff +278/-50; source `b8ad8a3c37945c9e0198778493e87ad9ccc22b5d`, candidate `16131864508`; three GMP targets verified, no runtime. Reviewed on TB241 scoped slice.

**Prior compile (2026-12-07 UTC):** [CB-280](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-240-folded-cb280-2026-12-08-utc): exact five-file diff +419/-19; source `a1d497b194e48fc7ce99352ef713dbddc0139c73`, candidate `16112373691`; all three GMP targets verified, no runtime. Membership 1215; projected compiled API 1268 (not registered). Runtime evidence: [TB239](.agents/Directional/Architecture_M6_CP3_TB239_Chain_Quad_Lineage_Writer_Execution_Report_20261207.md); reviewed at TB-REV-239.

**Prior compile (2026-12-07 UTC):** [CB-279](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-239-folded-cb279-2026-12-07-utc): exact three-path diff +137/-3; source `81d05f860f41f20756c2e336fe9387b9079720c2`; candidate `16099306742`; three GMP targets; reviewed only on TB238 slice. No registration or promotion.

**Previous compile (2026-12-06 UTC):** [CB-277](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-237-folded-cb277-2026-12-07-utc): exact three-path diff +105/-10; source `235a494582e4a41b65f69acdd9b7f68a41a3f0e1`; candidate `16016014126`; one GMP/GMPXX target, compile verified; row 12 retargeted by ruling, one new product-path witness compiled, not run. Membership 1215, projected 1253 (38 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. Next `M6-CP3-TB-EXEC-236` only after formal closeout.

**Previous slice execution (2026-12-06 UTC):** [TB235 slice](.agents/Directional/Architecture_M6_CP3_TB235_Chain_Lineage_Gate_Witness_Slice_Execution_Report_20261206.md): 13/13 PASS; 11/11 inherited normalized logs match; 2/2 new templates match; preflight/postflight PASS; result `16012560252`. Row 12 assertions: the pinned chain mesh has 5976 vertices and 5974 quads, both lineage arrays empty, both mapped flags false, no paired-only boundary rejection, and `MissingOutputVertexLineage`. Row 13 assertions: test-only vertex provenance supplies 5976 valid records; empty quad lineage fails with `MissingOutputQuadLineage`. Adding synthetic valid quad lineage records makes the extracted gate pass. This is not a product lineage producer or integrated pipeline result. Membership 1215, projected 1252 (37 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No full gate or promotion. Independent review accepted the pinned witness; see current review.

**Prior slice execution (2026-12-06 UTC):** [TB233 slice](.agents/Directional/Architecture_M6_CP3_TB233_Validator_Chart_Authority_Once_Per_Call_Slice_Execution_Report_20261206.md): 8/8 PASS; 7/7 inherited normalized logs match; 1/1 template matches; preflight/postflight PASS; result `15996706533`. CA-6c validator count witness accepted by [TB-REV-233](.agents/Directional/Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md); one pass, 5976 records. Membership 1215, projected 1247 (32 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No full gate or promotion.

**Prior slice execution (2026-12-06 UTC):** [TB232 slice](.agents/Directional/Architecture_M6_CP3_TB232_Chart_Authority_Tally_Scope_Slice_Execution_Report_20261206.md): 7/7 PASS, 6/6 inherited normalized logs match, 1/1 template matches; preflight/postflight PASS; result `15985305987`. Independent review accepted on pinned scope. Membership 1215, projected 1246 (31 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No full gate or promotion.

**Prior slice execution (2026-12-06 UTC):** [TB231 slice](.agents/Directional/Architecture_M6_CP3_TB231_Authority_Set_Preparation_Slice_Execution_Report_20261206.md): 6/6 PASS, 4/4 inertness matches, 2/2 template matches; preflight/postflight PASS; result `15974525450`. Independent review accepted pinned slice only. No full gate or promotion. Membership 1215, projected 1245 (not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open.

**Prior review (2026-12-06 UTC):** [TB-REV-234](.agents/Directional/Architecture_M6_CP3_TB_REV_234_Shared_Chart_Graph_Owner_Independent_Review_20261206.md): 11/11 pinned tests independently accepted; eight inherited normalized logs and three new templates match. CA-4 slice A: 5976 valid and equal identities with one bound graph (192 face rows, 288 distinct edges) instead of 5976 builds; both call routes refuse the nonincident chart. Wrong binding is ignored: 5976 valid and equal identities; 5977 builds including the unused graph (1147584 face rows, 1721376 distinct edges). Count-only, no timing claim or production wiring. CA-5a, CA-6a lifetime, CA-6b hard-feature scope, relation-owner refusal, mid-pass refusal, unmeasured strict-validator graph count, AABB hit count H and production V remain open. Actual aggregate-path call count and reachability remain unproved. B1, B3 production wiring, B4–B10, R5d and other standing obligations remain open. Membership 1215; projected 1250 (35 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

**Prior review (2026-12-06 UTC):** [TB-REV-233](.agents/Directional/Architecture_M6_CP3_TB_REV_233_Validator_Chart_Authority_Once_Per_Call_Independent_Review_20261206.md): 8/8 pinned tests accepted; seven inherited normalized logs and one new template match. CA-6c accepted for the one strict validator call on 5974 sphere quads: one preparation pass, 5976 records. TB220 row 1110 unchanged; its normalized log matches after test identity substitution. No timing claim. Build count, AABB hit count H, production V, mid-pass refusal, CA-4 aggregate wiring, CA-6b and relation-owner refusal remain open. Membership 1215; projected 1247 (32 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

**Prior review (2026-12-06 UTC):** [TB-REV-232](.agents/Directional/Architecture_M6_CP3_TB_REV_232_Chart_Authority_Tally_Scope_Independent_Review_20261206.md): 7/7 pinned tests accepted; 6/6 inherited logs and 1/1 template match. CA-5 slice A accepted for scoped counting under same-thread, last-in-first-out lifetime contract. Build/pass guards are outside record loops; no timing claim. Mid-pass refusal tally remains static-only; CA-6c validator count witness subsequently accepted by TB-REV-233; CA-4 slice A accepted by TB-REV-234; aggregate wiring, CA-6b, relation-owner refusal, H and production V remain open.

**Prior review (2026-12-06 UTC):** [TB-REV-231](.agents/Directional/Architecture_M6_CP3_TB_REV_231_Authority_Set_Preparation_Independent_Review_20261206.md): 6/6 pinned slice accepted; four inherited controls and two new templates match. On 5974 sphere faces, prepared authority resolves every face with full result equality; complete-record visits fall from 35,700,624 to 5,976 (one pass). CA-6 replay and static equivalence accepted under the unchanged-input lifetime contract; relation-owner count refusal, production V and AABB hit H remain unwitnessed. CA-5 scoped tally subsequently accepted in TB-REV-232. CA-4 slice A subsequently accepted; aggregate wiring open. Membership 1215; projected 1246 (31 prospective filters, not registered). TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion.

**Prior chart-set review:** [TB-REV-229](.agents/Directional/Architecture_M6_CP3_TB_REV_229_Chain_Chart_Set_Independent_Review_20261206.md): B3 pinned positive and nonincident negative accepted; DC-1/DC-2 discharged; B3 production wiring and B7 remain open.

**Prior review (2026-12-05 UTC):** [TB-REV-228](.agents/Directional/Architecture_M6_CP3_TB_REV_228_Region_Certificate_Charge_Independent_Review_20261205.md): D1–D8 accepted for the pinned 35-row slice 2c only; 5 raw, 27 N1/N2, 3 template matches. All eight exact and one-short certificate budget witnesses and limit/8 witnesses pass. Membership 1215; projected 1239 (24 unique prospective additions to TB221, no registration). TB220 1127/1127 strict; TB221 prospective only. CP2 491/491; stable 67/17/50, debt1/deferred81; production `accepted=false`. Overflow runtime witness, production sizes, and owner decisions remain open. No promotion.

**Prior full-gate review (2026-12-04 UTC):** [TB-REV-221](.agents/Directional/Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md): 1134/1134 assertions PASS; all 1127 inherited logs equal (784 exact, 343 N1/N2), membership 1215 (81 deferred), D9 PASS, receipt sum 184. D7 predicate and C1 wiring evidence accepted on the pinned sphere/test scope. Row 1134 falsifies the frozen silence prediction: 334 ordered existing fixture diagnostics, equal to TB220 row 1112. TB221 is a prospective comparison reference, not a clean literal frozen-gate acceptance; TB220 1127/1127 remains last strict accepted gate. No product regression or new stable event. Production `accepted=false`; route B pending; no CP3/497/D0/H4/V5 promotion. CP2 491/491; stable 67/17/50, debt1/deferred81.

**Previous compile (2026-12-06 UTC):** [CB-275](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-235-folded-cb275-2026-12-06-utc): exact three-path diff +143/-7; source `afb48d7c88e152a2576828a0f42a0c7470d80fe9`; candidate `16003248949`; one GMP/GMPXX target, 23/23 package checks, 1589/1589 archived regular files match. Three new tests compiled, not run. Membership 1215, projected 1250 (35 prospective filters, not registered); TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`; route B open. No promotion. Next `M6-CP3-TB-EXEC-234` only after formal closeout.

**Previous compile (2026-12-06 UTC):** [CB-274](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-234-folded-cb274-2026-12-06-utc): exact test-only diff +43/-0; source `5990c61d123c170fbb9b8d89b6bb1d9c34b38e61`; candidate `15995127687`; one GMP/GMPXX target, 23/23 package checks, 1582/1582 archived regular files match. One new count witness compiled, not run. Membership 1215, projected 1247 (not registered); TB220 strict 1127/1127; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`. Next `M6-CP3-TB-EXEC-233` after formal closeout only.

**Previous compile (2026-12-06 UTC):** [CB-273](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-233-folded-cb273-2026-12-06-utc): exact four-path frozen diff +226/-60; source `ed9948cf7107b922833965bb5d110e44ba490ff3`; candidate `15977686495`; only `directional_compiled_api_tests`, GMP/GMPXX, no runtime. Membership 1215, projected 1246 (not registered); TB220 strict 1127/1127; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`. Next TB-EXEC-232 after formal closeout only.

**Previous compile (2026-12-06 UTC):** [CB-272](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-232-folded-cb272-2026-12-06-utc): exact three-path frozen diff +445/-194; source `148004c31decaf75c2487af7b5be856e894e5805`; candidate `15973790617`; only `directional_compiled_api_tests`, GMP/GMPXX, no runtime. Membership 1215, projected 1245 (not registered); TB220 strict 1127/1127; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED retained; production `accepted=false`. Next TB-EXEC-231 only after formal closeout.

**Previous compile (2026-12-06 UTC):** [CB-271](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-231-folded-cb271-2026-12-06-utc): exact four-path diff +156/-0; source `33801598dea09b09822c2f49ffa7821fa4a2f84a`; candidate `15968977621`; one GMP/GMPXX target, two new tests compiled without runtime at the compile stage. Membership 1215, projected 1243 (not registered); TB220 strict 1127/1127; CP2 491/491; stable 67/17/50, debt1/deferred81; TB213 RED preserved; production `accepted=false`. TB-EXEC-230 runtime is recorded below.

**Prior compile (2026-12-06 UTC):** [CB-270](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-230-folded-cb270-2026-12-06-utc) PASS, source `639066eb89080df48fa09adb792a9f90b9ba6d51`, candidate `15962359905`; exact test-only compile, no runtime at compile.

**Earlier compile (2026-12-05 UTC):** [CB-269](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-229-folded-cb269-2026-12-06-utc) PASS, source `09c7fd2b6c2ce622df82e45f076ec332640edd24`, candidate `15950371183`; eight GMP/GMPXX targets, five-path frozen diff, no runtime at compile.

**Previous compile (2026-12-04 UTC):** [CB-264](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-224-folded-cb264) PASS, source `d9121a9f5dcdc8867827c7f007b9e2b6616f965f`, candidate `15869922273`, eight GMP/GMPXX targets, no runtime. Exact frozen three-path diff +154/-34; TB220 strict acceptance unchanged.

**Prior slice execution (2026-12-06 UTC):** [TB230 slice](.agents/Directional/Architecture_M6_CP3_TB230_Chart_Authority_Cost_Census_Slice_Execution_Report_20261206.md): 4/4 PASS, 2/2 inertness matches, 2/2 template matches; preflight PASS, postflight PASS; result `15969494940`. Independent review accepted pinned census only; see TB-REV-230. No full gate or promotion.

**Prior accepted slice execution (2026-12-06 UTC):** [TB229 slice](.agents/Directional/Architecture_M6_CP3_TB229_Chain_Chart_Set_Slice_Execution_Report_20261206.md): 2/2 PASS, 2/2 template matches, preflight/postflight PASS, result `15963562544`; Independently accepted on pinned scope; DC-1/DC-2 discharged. No full gate or promotion.

**Prior accepted slice (2026-12-05 UTC):** [TB228 slice](.agents/Directional/Architecture_M6_CP3_TB228_Region_Certificate_Charge_Slice_Continuation_20261205.md): 35/35 PASS; 5 exact, 27 N1/N2, 3 template; preflight/postflight PASS; result `15951402369`; no STOP. Independently accepted for slice 2c only. No full gate or promotion.

**Prior accepted slice:** [TB227 slice](.agents/Directional/Architecture_M6_CP3_TB227_Region_Support_Charge_Slice_Execution_Report_20261205.md): 32/32 PASS; result `15946492790`; independently accepted for slice 2b only.

**Prior slice execution (2026-12-04 UTC):** [TB222 slice](.agents/Directional/Architecture_M6_CP3_TB222_Region_Map_Scaling_Census_Slice_Execution_Report_20261204.md): 13/13 PASS; all seven inherited logs equal (five exact, two N1/N2), all six receipts byte-identical to D4; postflight PASS, result `15855043626`, no STOP. Independent D6 decision pending. No full gate, membership change or promotion.

**Current full-gate execution (2026-12-04 UTC):** [TB221 execution](.agents/Directional/Architecture_M6_CP3_TB221_Region_Pair_Intersection_Full_Gate_Execution_Report_20261204.md), result `15834833236`; see [TB-REV-221](.agents/Directional/Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md) for disposition. No rerun; TB220 remains last strict accepted gate.

**Previous full-gate execution (2026-12-04 UTC):** [TB220 execution](.agents/Directional/Architecture_M6_CP3_TB220_Four_Sided_Disc_Balanced_Embedding_Execution_Report_20261204.md): 1127/1127 PASS; 1111 inherited logs equal (785 exact, 326 N1/N2); 1208 members (81 deferred); immutable postflight PASS; no D6/D8 STOP. Result `15811638805`; independent residual Review accepted. Production `accepted=false`. Owner route-B decision pending in parallel; pair definition and review complete.

**Previous full-gate execution (2026-12-03 UTC):** [TB218 execution](.agents/Directional/Architecture_M6_CP3_TB218_Four_Sided_Disc_Embedding_Shape_Census_Execution_Report_20261203.md): 1125/1125 PASS, 1123 inherited logs equal (790 exact, 333 N1/N2), membership 1206 (81 deferred), receipts 258/86 lines, two aggregate and 20 worst-quad derivations equal, no STOP. Result `15780961441`; independent review accepted (P1/P2/P3 hold).

**Previous review (2026-12-03 UTC):** [TB-REV-218](.agents/Directional/Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md) accepts 1125/1125 for the frozen test gate and pinned shape census only; 1123 inherited logs equal (790 exact, 333 N1/N2), 1206 members (81 deferred), 258/86 receipt lines, two aggregate and 20 worst-quad derivations equal. P1 14/14, P2 20/20, P3 6/6: construction route; production `accepted=false`, CH3 B retained. Its successor `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING` is frozen. No checkpoint promotion. Adversarial record: [TB-REV-218 adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md) AR1–AR9. DEFN BALANCED-EMBEDDING frozen 2026-12-04: [definition](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md).

**Previous accepted runtime outcome (2026-11-30 UTC):** [TB-REV-203R](.agents/Directional/Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md): 1082/1082 independently accepted for the frozen test gate only; 1081 unchanged rows equal (566 exact, 513 N1, 2 N3), all five receipts identical, membership 1163 (81 deferred). SS1 discharged for the isolated size-only multiplication witness; HH2 production aggregate admission remains open. CP2 491/491; stable 67/17/50, debt1/deferred81. No production or checkpoint promotion. Next `M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS` after formal closeout only.

**Previous accepted runtime evidence (2026-11-29 UTC):** [TB-REV-202](.agents/Directional/Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md): 1072/1072 accepted for the pinned sphere test gate, TB202R result `15325175434`; 1061 inherited equal (647 exact, 410 N1, 4 N3); 1153 members (81 deferred). OO3 V7272/E14540/F7270, χ2, valences 3:14/4:7252/5:6 accepted for the prescribed sphere only. OO4: three intersection issue records and one non-positive source-normal dot product, no geometric validity or tier claim. CP2 491/491; stable 67/17/50, debt1/deferred81. Prior [TB-REV-201](.agents/Directional/Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md) candidate 15307923494, result 15309579314; 1061/1061 accepted, 1051 inherited match (783 exact, 267 N1, one N3), 1142 members, 81 deferred. Sphere only. No production or promotion.
- **TB-REV-217 adv. TR1–TR7:** unequal-side pentagon-triangle spokes g2=g3=g5=1 with centroid hubs is the root-cause candidate for the repeated aspect, size, warpage and distance defects; QR5 option (i) withdrawn; embedding shape census next.
- **TB-REV-194 adv. FF1:** both TB-EXEC-194 STOPs were reviewer prediction errors (merged-arc count 37, fragment diagnostics); the 983 count was arithmetic (984).
- **TB-REV-194 adv. FF2:** the D7 re-derivation is not a precondition of the corners definition; it is an optional independent oracle item.
- **TB-REV-194 adv. FF3:** O52 slivers 2/4 are ordinary four-corner discs with equal opposite sides; a quality item (DESIGN §4.11, Amendment 30), not a validity defect.
- **TB-REV-194 adv. FF4:** DD5 unequal-side construction is the binding blocker for 6 of 8 sphere regions (predictions in the corners NEXT_TURN).
- TB191 comparator: 1008/1008 independently accepted for the test gate only; CP2 491/491 unchanged. Membership 1089 = 1008 gated + 81 deferred; 766 exact, 239 N1/N2, one authorized row858 change; rows1007/1008 PASS. Sphere: 14 regions, 60 sides, 30 opposite-direction equal-count pairs, all positive/even. Genus_two: 14 regions, 184 sides, 92 paired arcs, no other arcs (aggregate receipt). No produced sphere, schedule activation, production or checkpoint promotion. Stable 67/17/50, debt1/deferred81.
- **TB-REV-191 adversarial** ([record](.agents/Directional/Architecture_M6_CP3_TB_REV_191_Adversarial_Review_20261127.md)): upholds the gate and CB-214. Its findings:
  - DD1: the 34 incidences are 24 port traces plus 10 singularity arrivals that claim no port.
  - DD2: sliver regions 2, 4, 5 and 10 are separatrix connections traced from both ends. That is an A2a defect, since DESIGN §5.2 gives A2a no degraded mode.
  - DD3: `interiorSingularityFree` is sound.
  - DD4: the corners DEFN is resequenced after the A2a fix.
  - DD5: A4 unequal-side construction is added to the sequence.
- **A2a arrival DEFN** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A2a_Singularity_Arrival_Port_Ownership_20261127.md)):
  - Ownership is already D13 = A.
  - Before CB-215, A1 published one ray per separatrix class. All 10 sphere arrivals slide along the radial edge that a class straddles while that port keeps its own trace (O51, partial co-traces).
  - It froze CB-215 (A1 rays) and CB-216 (A2a classifier), then TB-EXEC-192.
  - It corrects TB-REV-191 adv. DD2's "no reduction" claim.
- **TB192 measurement:** 1091 members (1010 gated + 81 deferred), 770 exact inherited logs, 237 N1/N2 and 12 authorized row858 lines. All 10 sphere arrivals match existing traced ports. Rows1009/1010 PASS. O51 open, AP4 user decision pending. No production acceptance or checkpoint promotion.
- **TB-REV-192 adversarial** ([record](.agents/Directional/Architecture_M6_CP3_TB_REV_192_Adversarial_Review_20261127.md)): upholds the gate. From row858 tracing records:
  - EE1: all 10 claimed ports are confirmed exactly (sphere = cube graph, 12 separatrices).
  - EE2: no claim is reciprocal, so invariant 1 forces removing the claimed trace.
  - EE3: no kept trace stops on a removed one, so removal needs no re-trace. Prediction: 14 traces, V12/E18/F8. Rule A0 (remove + typed fail-closed) recommended over the fixed point A.
  - EE4: correction, slivers 2/4 are the near-miss doubled separatrices n1–n5 and n2–n6. AP4 cannot remove them (invariant 8), so O52 is opened.
  - EE5: classifier hardening (unique, branch-consistent, candidate-level) gets its own CB first.
- **AP4 DEFN:**
  - PC1: A0 chosen against DESIGN (§7.2 step 7 selection, D13 placement, §10.1, §5.2).
  - PC2: 27 gated rows carry the sphere, so the rule ships off by default and gets its own switch.
  - PC3: CB-217 unique classification `d3d3102e…aff8`.
  - PC4: CB-218 deletion `b0be915a…cfab5`, witness rows 1012/1013.
  - PC5: TB-EXEC-193 requires rows 1–1010 N1–N3-equal to TB192.
- **TB-REV-195 adv. GG1 (upheld):** every TB195 prediction matched; guards 1014/1015 non-vacuous (reversed walk turns 1, not 4).
- **GG2 (split DD5):** no existing component fills a four-corner disc with unequal opposite counts and interior vertices (ClosedForm needs equal pairs; Pattern/BoundedCombinatorial boundary-only and capped at 128 < 132); no Tutte embedding exists. Split into combinatorial construction → injective embedding → sphere wiring, each DEFN → CB → TB.
- **GG3 (corner rule before Vase):** CR1 refuses Mandatory/Cut arcs; genus_two's refusal is inferred from cut arcs; Vase rails need the D5/O38 rim-corner product and a typed corner extension before the Vase row.
- **GG4 (parity falsifiers):** for even total, a − c ≡ b − d (mod 2); odd/odd regions 0, 3, 5, 6; even/even regions 1, 7; slivers 2, 4 (0, 0); the combinatorial step needs an exhaustive small-case sweep covering both classes.
- **Unequal-side DEFN (UC1–UC5):** CB-221 compiled and TB-REV-196 accepted the isolated test gate and UC4 combinatorial domain (not wired): a pure combinatorial quadrangulation of four-corner discs on the UC4 domain (grid; pentagon–triangle), reviewer-default irregular-vertex policy UC2 (owner may override), UC3 impossibility for (3,1,1,1) and (4,1,2,1). The isolated embedding is now accepted by TB-REV-197. HH1/HH2 are carried, not accepted-green losses.
- **TB-REV-198 adv. LL1–LL5 (2026-11-28):** KK1–KK3 owned by CB-225 (test-only); LL3 `DividingEdgeOnOneSide` premise replaces JJ2; LL4 boundary square positions move to the composition DEFN; LL1 own error in the FD1/FD2 oracle claims. Record: [adversarial review](.agents/Directional/Architecture_M6_CP3_TB_REV_198_Adversarial_Review_20261128.md).
- **A4 disc fill-domain DEFN (2026-11-28):** FD1 CB-223 breakpoint source point in the A3 module (JJ3; O50 duplicate removal carried); FD2 CB-224 exact region fill fragments with the exact coverage oracle (JJ5); TB-EXEC-198 gate of 1030 rows. Both diffs frozen; no production caller. Record: [fill-domain DEFN](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A4_Disc_Fill_Domain_20261128.md).
- **TB-REV-197 adv. JJ1–JJ5 (2026-11-28):** JJ1 HH1 not discharged by row 1020; JJ2 fill domain shaped by the composition map (no triangle with all vertices on one square side); JJ3 breakpoint evaluator moves to the A3 module (CB-223; O50 duplicate); JJ4 route (A) exact per-region solve under a budget; JJ5 per-face exact coverage oracle. Record: [adversarial review](.agents/Directional/Architecture_M6_CP3_TB_REV_197_Adversarial_Review_20261128.md).
- **A4 disc embedding DEFN (2026-11-28):** decides II3 (ED1: A4 owns interior source support; A7 only evaluates) and II4 (ED2/ED3: closed-form exact placement on the unit square, no solve). CB-222 slice 1 and TB-EXEC-197 (1023 rows) frozen; HH2 and O53 carried. Record: [embedding DEFN](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md).
- **TB-REV-196 adv. II1–II5 (2026-11-28):** O53 opened (four-sided domain gap; 2200 of 2700 undecided, 256 fillable beyond UC4, 244 impossible); II2 embedding needs a source-side domain; II3 placement owner open (A4 vs A7); II4 theorem premises and arithmetic; II5 65B out of sequence. HH1/HH2 carried to step 6. Record: [adversarial review](.agents/Directional/Architecture_M6_CP3_TB_REV_196_Adversarial_Review_20261128.md).
- **Turn sequence (superseded by the fill-domain DEFN; from TB-REV-197 adv.):**
  1. `M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN` (NEXT, narrowed): freeze CB-223 (A3-module breakpoint location evaluator, JJ3) and CB-224 (exact fragment polygons from A2a′ orbits, per-face exact coverage oracle, sphere/genus_two receipts), plus one shared TB.
  2. CB-223 → CB-224 → TB-EXEC-198 → TB-REV-198.
  3. DEFN fill-domain triangulation and boundary binding (JJ2 side-assignment premise, typed refusal) → CB → TB → REV.
  4. DEFN region composition (route A under JJ4; exact orientation check on every mapped triangle and quad) → CB → TB → REV.
  5. DEFN 65B → CB → TB → REV.
  6. DEFN four-sided domain completion (O53, HH1, HH2) → CB → TB → REV.
  7. DEFN sphere region construction (first production caller, `RegionCellComplex`).
  8. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.
- **Turn sequence (superseded by TB-REV-197 adv.; from the A4 embedding DEFN):**
  1. `M6-CP3-CB-222-P13-FOUR-SIDED-DISC-PLANAR-EMBEDDING` (COMPLETE, compile only) → 2. `M6-CP3-TB-EXEC-197` (execution PASS, artifact only) → `M6-CP3-TB-REV-197` (COMPLETE, isolated gate accepted).
  3. `M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN` (NEXT, A4D2 part 3) → CB → TB → REV.
  4. DEFN region composition (ED2 contract) → CB → TB → REV.
  5. DEFN 65B → CB → TB → REV.
  6. DEFN four-sided domain completion (O53, HH1/HH2) → CB → TB → REV.
  7. DEFN sphere region construction.
  8. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.
- **Turn sequence (superseded by the embedding DEFN; realigned by [TB-REV-196 adv.](.agents/Directional/Architecture_M6_CP3_TB_REV_196_Adversarial_Review_20261128.md)):**
  1. `M6-CP3-DEFN-P13-A4-DISC-EMBEDDING` (NEXT, narrowed by II2–II4): definition only; slice 1 is a pure disc-in-polygon embedding.
  2. CB-222 → TB-EXEC-197 → TB-REV-197.
  3. DEFN fill domain (A4D2 part 3) → CB → TB → REV.
  4. DEFN region composition (II3 owner product) → CB → TB → REV.
  5. DEFN 65B → CB → TB → REV (II5).
  6. DEFN four-sided domain completion (O53; HH1/HH2) → CB → TB → REV.
  7. DEFN sphere region construction (first production caller).
  8. Rail/cut corners (GG3) → Vase row → 65D (O50) → O41 and the switch.
- **Turn sequence (superseded by TB-REV-198 adv.; from the fill-domain DEFN):**
  1. `M6-CP3-CB-223-P13-BREAKPOINT-SOURCE-POINT` (COMPLETE, compile only): A3-module breakpoint source point (FD1).
  2. `M6-CP3-CB-224-P13-REGION-FILL-FRAGMENTS` (COMPLETE, compile only): exact fragment rings and coverage oracle (FD2).
  3. TB-EXEC-198 (execution PASS, 1030 rows; row1029 receipt recorded) → TB-REV-198 (independent gate accepted; formal closeout governed by STATUS).
  4. `M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION` (NEXT after closeout) → CB → TB → REV.
  5. DEFN region composition (exact uniform solve under a budget, JJ4) → CB → TB → REV.
  6. DEFN 65B → CB → TB → REV.
  7. DEFN four-sided domain completion (O53, HH1, HH2) → CB → TB → REV.
  8. DEFN sphere region construction.
- **Turn sequence (superseded by TB-REV-218 adv.; from the TB-REV-217 adversarial review):**
  1. `M6-CP3-CB-258` / `TB-EXEC-217` / `TB-REV-217` — COMPLETE; TB-REV-217 adversarial TR1–TR7 corrects attribution, QR5 withdrawn.
  2. `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS` — frozen 2026-12-03 (definition, CB-259 diff, TB218 TSV 1125 rows/membership 1206, manifest).
  3. `M6-CP3-CB-259-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS` / `M6-CP3-TB-EXEC-218` / `M6-CP3-TB-REV-218` — COMPLETE; frozen 1125 gate accepted; P1/P2/P3 hold.
  4. **NEXT** `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING` → CB-260 → TB-EXEC-219 → TB-REV-219 (residual only).
  5. Owner route-B decision, if a residual remains (blocks 65D and quality-stage DEFN, not validity slices).
  6. `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` → CB-261 → TB-EXEC-220 → TB-REV-220.
  7. `M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-262 → TB-EXEC-221 → TB-REV-221.
  8. `M6-CP3-DEFN-P13-QUAD-LINEAGE` (R5d).
  9. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; TR5 chart-authority cost).
  10. Hard-feature scope DEFN.
  11. Isolation-seam sheet authority.
  12. `M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER` slices (hard pre-flip gate).
  13. Owner Certified-vs-D1, then the 65D flip DEFN.
  14. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
- **Turn sequence (superseded by the balanced-embedding DEFN; from the TB-REV-218 adversarial review):**
  1. `M6-CP3-CB-259` / `TB-EXEC-218` / `TB-REV-218` — COMPLETE; adversarial AR1–AR9 (scope corrected, work split into two slices).
  2. **NEXT** `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING`.
  3. `M6-CP3-CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS` → `M6-CP3-TB-EXEC-219-DISC-SLICE`.
  4. `M6-CP3-CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION` → `M6-CP3-TB-EXEC-220` → `M6-CP3-TB-REV-220` (residual only).
  5. Owner route-B decision, if a residual remains.
  6. `DEFN-P13-REGION-PAIR-INTERSECTION` → CB-262 → TB-EXEC-221 → TB-REV-221.
  7. `DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-263 → TB-EXEC-222 → TB-REV-222.
  8. `DEFN-P13-QUAD-LINEAGE` (R5d).
  9. `DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; TR5).
  10. Hard-feature scope DEFN.
  11. Isolation-seam sheet authority.
  12. `DEFN-P13-DEGRADED-REGION-PRODUCER` slices.
  13. Owner Certified-vs-D1, then the 65D flip DEFN.
  14. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
- **Turn sequence (superseded by the TB-REV-220 sequencing continuation; from the balanced-embedding DEFN):**
  1. `M6-CP3-CB-259` / `TB-EXEC-218` / `TB-REV-218` — COMPLETE; adversarial AR1–AR9 (corrected by DEFN D9).
  2. `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING` — frozen 2026-12-04 (hybrid balanced spoke choice, diagonal hub5; CB-260/CB-261 diffs; TB219 22-row slice TSV; TB220 1127-row TSV, membership 1208; manifest).
  3. `M6-CP3-CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS` — compile PASS, candidate `15792117956`; `M6-CP3-TB-EXEC-219-DISC-SLICE` — PASS, 22/22, postflight PASS. No Review on PASS.
  4. `M6-CP3-CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION` — compile PASS, candidate `15806165605`; `M6-CP3-TB-EXEC-220` — PASS, 1127/1127; `M6-CP3-TB-REV-220` — residual review adjudicated; owner route-B decision pending.
  5. Owner route-B decision, if a residual remains.
  6. `DEFN-P13-REGION-PAIR-INTERSECTION` → CB-262 → TB-EXEC-221 → TB-REV-221.
  7. `DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-263 → TB-EXEC-222 → TB-REV-222.
  8. `DEFN-P13-QUAD-LINEAGE` (R5d).
  9. `DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; TR5).
  10. Hard-feature scope DEFN.
  11. Isolation-seam sheet authority.
  12. `DEFN-P13-DEGRADED-REGION-PRODUCER` slices. (re-evaluate DEFN D11 general-input regression)
  13. Owner Certified-vs-D1, then the 65D flip DEFN.
  14. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
- **Turn sequence (superseded by the region-pair-intersection DEFN; from the TB-REV-220 sequencing continuation):**
  1. `M6-CP3-CB-259` / `TB-EXEC-218` / `TB-REV-218` — COMPLETE; adversarial AR1–AR9.
  2. `M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING` — frozen 2026-12-04 (diffs, TSVs).
  3. `M6-CP3-CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS` — PASS; `M6-CP3-TB-EXEC-219-DISC-SLICE` — PASS 22/22.
  4. `M6-CP3-CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION` — compile PASS, candidate `15806165605`; `M6-CP3-TB-EXEC-220` — PASS, 1127/1127; `M6-CP3-TB-REV-220` — residual evidence adjudicated, owner decision pending.
  5. Owner route-B decision — PENDING (owner; parallel, does not block validity definitions). On option 1 (keep gate): residual-quality census DEFN; options 2/3 need DESIGN/policy or Certified-vs-D1 authority.
  6. **NEXT** `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` → CB-262 → TB-EXEC-221 → TB-REV-221 (route-independent validity; decoupled from route B by TB-REV-220 continuation).
  7. `DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-263 → TB-EXEC-222 → TB-REV-222.
  8. `DEFN-P13-QUAD-LINEAGE` (R5d).
  9. `DEFN-P13-DISPATCH-COMPONENT-CALLER` (R5 a–e; TR5).
  10. Hard-feature scope DEFN.
  11. Isolation-seam sheet authority.
  12. `DEFN-P13-DEGRADED-REGION-PRODUCER` slices. (re-evaluate DEFN D11 general-input regression)
  13. Owner Certified-vs-D1, then the 65D flip DEFN.
  14. YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
- **Turn sequence (superseded by the TB-REV-221 adversarial review; from the region-pair-intersection DEFN):**
  1. CB-259 through TB-REV-220 (incl. balanced-embedding DEFN and sequencing continuation) — COMPLETE.
  2. Owner route-B decision — PENDING (owner; parallel, does not block validity definitions). On option 1 (keep gate): residual-quality census DEFN; options 2/3 need DESIGN/policy or Certified-vs-D1 authority.
  3. `M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION` — frozen 2026-12-04 (Mesh-stage separation certificate; slices A/B; D7 reaching negative row 1128 accepted, chain wiring row 1134).
  4. `M6-CP3-CB-262-P13-REGION-PAIR-INTERSECTION` — COMPLETE; `M6-CP3-TB-EXEC-221-SEPARATION-SLICE` — COMPLETE; `M6-CP3-CB-262B-P13-REGION-PAIR-INTERSECTION-CHAIN` — COMPLETE; `M6-CP3-TB-EXEC-221` — COMPLETE (assertions PASS; frozen row 1134 output discrepancy); `M6-CP3-TB-REV-221` — COMPLETE (D7/C1 accepted; silence prediction false; TB221 prospective reference only).
  5. `DEFN-P13-REGION-MAP-SCALING-CENSUS` → CB-263 → TB-EXEC-222 → TB-REV-222 → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
- **Turn sequence (superseded by the map-scaling census DEFN; from the TB-REV-221 adversarial review):**
  1. CB-259 through TB-REV-221 adversarial (incl. pair-intersection DEFN, CB-262/262B, TB-EXEC-221) — COMPLETE.
  2. Owner route-B decision — PENDING (owner; parallel, does not block validity definitions). On option 1 (keep gate): residual-quality census DEFN; options 2/3 need DESIGN/policy or Certified-vs-D1 authority.
  3. **NEXT** `M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS` → `M6-CP3-CB-263-P13-REGION-MAP-SCALING-CENSUS` → `M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE` → `M6-CP3-TB-REV-222` (exact-solve DEFN only if the rule requires it).
  4. `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
- **Turn sequence (superseded by the TB-REV-222 adversarial review; from TB-REV-222):**
  1. CB-259 through the TB-REV-221 adversarial review — COMPLETE.
  2. Owner route-B decision — PENDING (owner; parallel, does not block validity definitions). On option 1 (keep gate): residual-quality census DEFN; options 2/3 need DESIGN/policy or Certified-vs-D1 authority.
  3. `M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS` — frozen 2026-12-04 (test-only synthetic grid census, m = 4/6/9 in two vertex orders; predicted branch EXACT-SOLVE; D2b: solve order follows source-vertex numbering).
  4. `M6-CP3-CB-263-P13-REGION-MAP-SCALING-CENSUS` — COMPLETE (compile only); `M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE` — PASS (13/13); `M6-CP3-TB-REV-222` — slice accepted, D6 EXACT-SOLVE; **NEXT** `M6-CP3-DEFN-P13-REGION-MAP-EXACT-SOLVE`.
  5. DEFN-P13-QUAD-LINEAGE (R5d) → DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) → hard-feature scope DEFN → isolation-seam sheet authority → DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  - **Open item:** the next full gate (at the next product-code CB) registers the 6 census rows; membership goes from 1215 to 1221.
- **Turn sequence (historical; current authority is TB-REV-247-R1, from TB-REV-231 adversarial review AC-1..AC-4):**
  1. `M6-CP3-TB-REV-231` — accepted on pinned scope; successor realigned to CA-5 slice A (AC-4).
  2. `M6-CP3-DEFN-P13-CHART-AUTHORITY-TALLY-SCOPE` — COMPLETE (CA-5 slice A; scoped thread-local tally; default-path cost structural; earlier unscoped proposal withdrawn per AC-2).
  3. CB-273 (exact diff; compile verified) → TB-EXEC-232 (execution verified) → TB-REV-232 (accepted, AD-1..AD-4) → `M6-CP3-DEFN-P13-VALIDATOR-CHART-AUTHORITY-ONCE-PER-CALL` (CA-6c, slice B; frozen) → CB-274 (compile verified) → TB-EXEC-233 (execution verified) → TB-REV-233 (accepted, AE-1..AE-4) → DEFN SHARED-CHART-GRAPH-OWNER (CA-4; frozen) → CB-275 (compile verified) → TB-EXEC-234 (execution verified) → TB-REV-234 (accepted on pinned scope; AG-1..AG-5) → S2 DEFN (static census, no CB; AH) → CHAIN-LINEAGE-GATE-WITNESS DEFN (frozen) → CB-276 (compile verified) → TB-EXEC-235 (execution verified) → TB-REV-235 (pinned witness accepted; AI-1..AI-4; AJ-1..AJ-5) → **NEXT** `M6-CP3-DEFN-P13-CHAIN-VERTEX-LINEAGE-PRODUCER` (vertex slice) → CB/TB/REV → DEFN chain quad-lineage producer → CB/TB/REV → hard-feature scope (incl. CA-6b) → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1, B4, B6, B7; requires owner B8/B9/B10; re-enter DEFERRED aggregate hoist CA-4b only if the aggregate path gains a product caller) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  4. Owner, in parallel: route B; bounded-precision map positions; B1.
- **Turn sequence (superseded by DEFN-P13-CHAIN-PATCH-IDENTITY; from DEFN-P13-CHAIN-VERTEX-LINEAGE adversarial review AZ-1..AZ-4):**
  1. `M6-CP3-DEFN-P13-CHAIN-VERTEX-LINEAGE` — COMPLETE (realigned AZ-1..AZ-4; flip feasibility undetermined pending AZ-1/AZ-2).
  2. **NEXT** `M6-CP3-DEFN-P13-CHAIN-PATCH-IDENTITY` (per-region patch product, seam identity, C4 binding, backend-value code facts; flip-feasibility gate).
  3. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (sliced) → slice CB/TB/REVs → hard-feature scope → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1–B4) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  4. Owner, in parallel: route B; bounded-precision map positions; B1.
- **Turn sequence (superseded by DEFN-P13-CHAIN-VERTEX-LINEAGE; from DEFN-P13-QUAD-LINEAGE adversarial review AY-1..AY-4):**
  1. `M6-CP3-DEFN-P13-QUAD-LINEAGE` — COMPLETE (realigned by review AY-1..AY-4; wiring deferred to the 65D flip).
  2. **NEXT** `M6-CP3-DEFN-P13-CHAIN-VERTEX-LINEAGE` (vertex lineage fields, AY-2 operation value, L5 controls; flip-feasibility verdict; no CB diff).
  3. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (sliced; TR5, D5b sizes, AX-2 aggregate admission) → its slice CB/TB/REVs → hard-feature scope → isolation-seam → degraded producers → Certified-vs-D1 → 65D flip (lineage L4 wiring + L5 controls) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  4. Owner, in parallel: route B; bounded-precision map positions.
- **Turn sequence (superseded by DEFN-P13-QUAD-LINEAGE; from TB-REV-228 adversarial review, AX-1..AX-3):**
  1. `M6-CP3-TB-REV-228` adversarial review (AX-1..AX-3) — IN_PROGRESS; COMPLETE on closeout.
  2. **NEXT** `M6-CP3-DEFN-P13-QUAD-LINEAGE` (R5d); bounded CB/TB/REV if required.
  3. `M6-CP3-DEFN-P13-DISPATCH-COMPONENT-CALLER` (defines aggregate admission, AX-2) → hard-feature scope → isolation-seam → degraded producers → Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  4. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215 now; projected 1239 at next full gate (24 distinct additions; no registration); D5b (incl. support pair counts); owner bounded precision; replay tests kept as oracle; support overflow branch lacks runtime witness.
- **Turn sequence (superseded by TB-REV-227 adversarial continuation; from TB-REV-227):**
  1. `M6-CP3-TB-EXEC-227-SUPPORT-CHARGE-SLICE` — PASS (32/32 frozen rows PASS; [execution](.agents/Directional/Architecture_M6_CP3_TB227_Region_Support_Charge_Slice_Execution_Report_20261205.md)).
  2. `M6-CP3-TB-REV-227` — COMPLETE on formal closeout (slice 2b accepted only).
  3. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` slice 2c (`certify_region_quad_lift` charge) → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region and pair sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  4. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215; next full-gate projection 1236 (exact manifest, +2 new tests) before registration; D5b (incl. support pair counts); owner bounded precision; replay tests kept as oracle; support overflow branch lacks runtime witness; certificate charge remains open.
- **Turn sequence (superseded by the TB227 blocker resolution; from DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION slice 2b):**
  1. `M6-CP3-CB-268-P13-REGION-SUPPORT-BIT-COST-ADMISSION` — COMPLETE (compile only; [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-228-folded-cb268)).
  2. **BLOCKED** `M6-CP3-TB-EXEC-227` (0/32; [preflight stop](.agents/Directional/Architecture_M6_CP3_TB227_Region_Support_Charge_Preflight_Stop_20261205.md)). Reconcile the two frozen template hashes before execution.
  3. `M6-CP3-TB-REV-227`.
  4. Slice 2c DEFN (`certify_region_quad_lift` charge) → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region and pair sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  5. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215; reconcile projected next full-gate membership (exact manifest 1236) before registration; D5b (incl. support pair counts); owner bounded precision; slice-2 replay-test decision (retire or keep; replays kept as oracle).
- **Turn sequence (superseded by DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION slice 2b; from TB-REV-226 adversarial continuation, AV-1..AV-3):**
  1. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` (slice 2b: product charge must equal census replay per sphere region; replays kept as oracle).
  2. `M6-CP3-CB-268`.
  3. `M6-CP3-TB-EXEC-227` slice.
  4. `M6-CP3-TB-REV-227`.
  5. Slice 2c DEFN (`certify_region_quad_lift` charge) → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region and pair sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  6. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215→1234 at the next full gate; D5b (incl. support pair counts); owner bounded precision; slice-2 replay-test decision (retire or keep; AV-1 keeps replays as oracle); AV-2: declared W/W−1 re-pins for every unit-count support pin.
- **Turn sequence (superseded by TB-REV-226 adversarial continuation; from DEFN-P13-REGION-SUPPORT-BOX-STORAGE):**
  1. `M6-CP3-CB-267-P13-REGION-SUPPORT-BOX-STORAGE` — COMPLETE (compile only; [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-227-folded-cb267)).
  2. `M6-CP3-TB-EXEC-226-SUPPORT-BOX-STORAGE-SLICE` — COMPLETE (26/26 PASS).
  3. `M6-CP3-TB-REV-226` — COMPLETE (isolated slice 2a accepted; SL1 discharged).
  4. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` — slice 2b DEFN (support charge, limit/8 pin, replay decision) → its CB/TB/REV.
  5. Slice 2c DEFN (`certify_region_quad_lift` charge) → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region and pair sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  6. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215→1234 at the next full gate; D5b (incl. support pair counts); owner bounded precision; slice-2 replay-test decision (retire or keep).
- **Turn sequence (superseded by DEFN-P13-REGION-SUPPORT-BOX-STORAGE; from TB-REV-225 adversarial continuation):**
  1. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BOX-STORAGE` (slice 2a: SL1 storage; AU-1..AU-3).
  2. `M6-CP3-CB-267`.
  3. `M6-CP3-TB-EXEC-226` slice.
  4. `M6-CP3-TB-REV-226`.
  5. Slice 2b DEFN (support charge, limit/8 pin, replay decision) → CB/TB/REV → slice 2c DEFN (`certify_region_quad_lift` charge) → CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region and pair sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  6. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215→1233 at the next full gate; D5b (incl. support pair counts); owner bounded precision; slice-2 replay-test decision (retire or keep); AU-2: choose count-or-no-new-numbers for SL1 in 2a.
- **Turn sequence (superseded by TB-REV-225 adversarial continuation; from DEFN-P13-REGION-SUPPORT-LOCATION-WORK):**
  1. `M6-CP3-CB-266-P13-REGION-SUPPORT-LOCATION-WORK` — COMPLETE (compile only; [build](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-226-folded-cb266)).
  2. `M6-CP3-TB-EXEC-225-SUPPORT-LOCATION-SLICE` — COMPLETE (25/25 PASS, result `15903679124`; independently accepted).
  3. `M6-CP3-TB-REV-225` — COMPLETE (slice only; SL1 open).
  4. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` slice 2 (size-aware support+certificate charge, limit/8 sphere pin, replay-test decision) → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region and pair sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  5. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215→1233 at the next full gate; D5b: compare production region free-vertex counts and support pair counts with the map admission boundary (n≈169 row / 121 hash census) in DISPATCH-COMPONENT-CALLER; owner chooses bounded precision or limit value if exceeded; owner: bounded-precision map positions; slice-2 replay-test decision (retire or keep); SL1: checked local/aggregate exact-number count adds 4 per triangle, independent tight-budget and overflow witnesses before broader admission.
- **Turn sequence (superseded by DEFN-P13-REGION-SUPPORT-LOCATION-WORK; from TB-REV-224 adversarial continuation, AT-1..AT-4):**
  1. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-LOCATION-WORK` (slice 1: closed-box location filter; D6 = branch b).
  2. `M6-CP3-CB-266`.
  3. `M6-CP3-TB-EXEC-225-SUPPORT-LOCATION-SLICE`.
  4. `M6-CP3-TB-REV-225`.
  5. `DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` slice 2 (size-aware support+certificate charge, limit/8 sphere pin, replay-test decision) → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region and pair sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  6. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215→1231 at the next full gate (6 map census + 2 map rows + 8 support census rows); D5b: compare production region free-vertex counts and support pair counts with the map admission boundary (n≈169 row / 121 hash census) in DISPATCH-COMPONENT-CALLER; owner chooses bounded precision or limit value if exceeded; owner: bounded-precision map positions; slice-2 replay-test decision (retire or keep).
- **Turn sequence (superseded by TB-REV-224 adversarial continuation; from DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION):**
  1. `M6-CP3-CB-265-P13-REGION-SUPPORT-CHARGE-CENSUS` — COMPLETE (test-only, compile only; candidate `15891611730`; [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-225-folded-cb265)).
  2. `M6-CP3-TB-EXEC-224-SUPPORT-CHARGE-CENSUS-SLICE` — COMPLETE (23/23 PASS; [execution](.agents/Directional/Architecture_M6_CP3_TB224_Region_Support_Charge_Census_Slice_Execution_Report_20261204.md)).
  3. `M6-CP3-TB-REV-224` — COMPLETE (23/23 independent slice acceptance; [review](.agents/Directional/Architecture_M6_CP3_TB_REV_224_Region_Support_Charge_Census_Independent_Review_20261204.md)).
  4. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` re-entry on the receipts (D6 branch a/b/STOP) → its CB/TB/REV (→ slice 2 CB/TB/REV if split) → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  5. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215→1231 at the next full gate (6 map census + 2 map rows + 8 support census rows); D5b: compare production region free-vertex counts with the map admission boundary (n≈169 row / 121 hash census) in DISPATCH-COMPONENT-CALLER; owner chooses bounded precision or limit value if exceeded; owner: bounded-precision map positions; re-entry DEFN applies D6 to the independently reviewed census receipts; decide retire/keep the replay census tests; product support charge and checked admission remain open.
- **Turn sequence (superseded by DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION; from the TB-REV-223 adversarial review):**
  1. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` (sphere margin first; AS-1).
  2. CB-265 (slice 1 location reduction, or the charge if margin ≥8x).
  3. `M6-CP3-TB-EXEC-224` slice.
  4. `M6-CP3-TB-REV-224`.
  5. Slice 2 CB/TB/REV if split; then `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  6. Owner, in parallel: route B; bounded-precision map positions.
  - **Open items:** membership 1215→1223 at the next full gate (6 census + 2 new map rows); D5b: compare production region free-vertex counts with the map admission boundary (n≈169 row / 121 hash census) in DISPATCH-COMPONENT-CALLER; owner chooses bounded precision or limit value if exceeded; owner: bounded-precision map positions; AS-1: derive sphere support charge before freezing a support charge diff.
- **Turn sequence (superseded by TB-REV-223 adversarial review; from DEFN-P13-REGION-MAP-BIT-COST-ADMISSION):**
  1. `M6-CP3-CB-264-P13-REGION-MAP-BIT-COST-ADMISSION` — COMPLETE (compile only).
  2. `M6-CP3-TB-EXEC-223-MAP-BIT-COST-SLICE` — COMPLETE; slice accepted.
  3. `M6-CP3-TB-REV-223` — COMPLETE (D6–D8 slice only).
  4. **NEXT** `M6-CP3-DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  5. Owner, in parallel: route B; bounded-precision map positions (DESIGN amendment, AR-D).
  - **Open items:** membership 1215→1223 at the next full gate (6 census + 2 new map rows); D5b: compare production region free-vertex counts with the map admission boundary (n≈169 row / 121 hash census) in DISPATCH-COMPONENT-CALLER; owner chooses bounded precision or limit value if exceeded; owner: bounded-precision map positions.
- **Turn sequence (superseded by DEFN-P13-REGION-MAP-BIT-COST-ADMISSION; from the TB-REV-222 adversarial review):**
  1. **NEXT** `M6-CP3-DEFN-P13-REGION-MAP-BIT-COST-ADMISSION` (narrowed from `M6-CP3-DEFN-P13-REGION-MAP-EXACT-SOLVE`; AR-A..AR-G).
  2. `M6-CP3-CB-264` (compile).
  3. `M6-CP3-TB-EXEC-223-MAP-BIT-COST-SLICE`.
  4. `M6-CP3-TB-REV-223`.
  5. `DEFN-P13-REGION-SUPPORT-BIT-COST-ADMISSION` → its CB/TB/REV → `DEFN-P13-QUAD-LINEAGE` (R5d) → `DEFN-P13-DISPATCH-COMPONENT-CALLER` (incl. TR5, production region sizes) → hard-feature scope DEFN → isolation-seam sheet authority → `DEFN-P13-DEGRADED-REGION-PRODUCER` slices (re-evaluate D11) → owner Certified-vs-D1 → 65D flip DEFN → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
  6. Owner, in parallel: route B; bounded-precision map positions (DESIGN amendment, AR-D).
  - **Open items:** membership 1215; projected 1252 (37 prospective filters; not registered); owner bounded-precision map positions.

## Current next turn

```text
NEXT_TURN: M6-CP3-TB-EXEC-266
Owner: Implementation Agent.
Type: Test + Benchmark execution only; immutable artifact, no rebuild or repair.
Definition: .agents/Directional/Architecture_M6_Frozen_Definitions.md#periodic-local-side-routes
Semantic source: 5cebdabb5057a926ddbadfd0e02f3762b4cf8a43
Executor: 34be2937234606e2509079e3063f552508ef6abd
Harness: .agents/Directional/tools/periodic_local_side_route_artifact_harness.sh
Harness SHA256: 64eb9d51c6772c762047a3820b36897f2d3637915cad84fa48078d22a10b2d4a
Package: 16911676971 / compile run 49604145583 / 43,732,658 bytes
Package SHA256: 06a836e80eab68a2490fd446dd74d015c1b6d54f547307c745a5ecaa55040987
Manifest SHA256: 3fee1e1efe8df2763b870c225bab7070c662a7dbe0b4b5600e4ff86331847488
Source archive SHA256: ac8268c57d4fa2f07ee8a790cf647997eaf1ce6753dfe6eb3de44cdd17e91ea4
Selector: .agents/Directional/turn-payloads/periodic-local-side-routes/periodic_local_side_route_selector.tsv
Selector SHA256: fb559d9a10b486bba9e8b39e178cf714762e188059b4ca559478014b7b6883ba
Prior result: 16839903012 / run 49452901660 (TB265).
Use the durable dispatcher with the pinned executor, empty environment, artifact prefix m6-cp3-tb-266 and mailbox key m6-cp3-tb-266. Extract with unzip/tar to preserve archived modes; do not repair modes.
Run all 188 selected tests once in fresh processes without a runtime cutoff. Require 188 PASS, 182 unchanged normalized outputs and both exact repair predictions for rows 176 and 177. Preserve original RED logs, all raw/resource records, equal immutable inventories and the 570-entry manifest. Do not rebuild, reconfigure, relink, repair, discover, change normalization, register tests or promote a checkpoint.
Then: M6-CP3-TB-REV-266. Review decides local-route scope only. Reached cut mismatch and invalid-fan refusals remain separate.
Production accepted=false.
```

The [local-route definition](.agents/Directional/Architecture_M6_Frozen_Definitions.md#periodic-local-side-routes) freezes one shared A4 route writer and three functional tests. The bounded-disk helper body is unchanged after extraction. The periodic call follows final orientation and carrier binding. A1 owns directed transport and absolute effort. A5 consumes the result. The existing legacy test protects the established missing-atlas failure owner.

REV265 accepts only carrier geometry, branch conversion and positive cut copies on the tested fixture. Periodic BI-1 remains RED. The proposed route tests require ordinary crossings, distinct cell-interior vertex paths, non-identity transport, effort cancellation and a reached embedded-barrier refusal. They do not prove cut-mismatch or invalid-fan refusal. Those cases have their own next definition after REV266. REV261 retains bounded routes on tested scope. BI-2, clipped endpoints, BH-1b, multiple-event order and BG-1 remain separate.

## Active bounded turn sequence — wedge-seam inventory

Completed: BF-1 (CB293/TB252), BF-2a (CB294/TB253), BF-2b-1 (CB295/TB254/REV254-R1) and BF-2b-2 (CB296/TB255/REV255) retain only their frozen scopes. The REV252 recheck retains BF-1. REV255-R1 retains the completed ordered-fan definition. CB297 compiled the exact patch; TB256 passed all 147 cases. REV256-R1 retains BF-2b-3 on the exact scope. CB-298 and TB-EXEC-257 are complete on their frozen scopes. TB-REV-257 and REV257-R1 retain RA-8 only on its frozen scope. The BH-1a definition, CB299, TB258 and REV258 are complete on the frozen scope. REV258-R1 retains that result and the exact completed bounded-disk witness definition. Rows 11b–11g are complete. REV260 accepts the carrier representation only on the tested scope; both route requirements were RED at that review. Row 11h completes the exact route definition. Rows 11h-a through 11h-c are complete; REV261 accepts the bounded route scope. Row 11i freezes the exact periodic witness. Rows 11i-a through 11i-d are complete. REV262 confirms the periodic omission and the publication definition freezes only side branch binding. Rows 11i-e through 11i-h are complete. REV263 accepts side branches on tested scope and completes the corner definition. Row 11i-h-a is complete. Row 11i-h-b is complete. Row 11i-h-c and the separate carrier definition in row 11i-i are complete. Rows 11i-i-a through 11i-i-c are complete. REV265 accepts only the tested carrier scope. Row 11i-j completes the local-route definition. Row 11i-j-a is the sole next turn. Local routes, refusal cases and later verifier changes retain separate cycles.

| Order | Separate bounded turn / deliverable | Evidence required before advancing |
|---|---|---|
| 1 | COMPLETE: CB295 | Exact +27/+346 patch; immutable GMP package. |
| 2 | COMPLETE: M6-CP3-TB-EXEC-254 | 132/132 PASS;127 actual matches;808 checksums. |
| 3 | COMPLETE: M6-CP3-TB-REV-254/R1 | BF-2b-1 typed-entity acceptance only. |
| 4 | COMPLETE: M6-CP3-DEFN-P13-A5-SIDE-ANCHOR-VERIFICATION | Exact +145/+365 patch; eight tests;140/132 freeze; unapplied. |
| 5 | COMPLETE: CB296 | Exact +145/+365 patch, immutable GMP/PRE_TEST package;140 static bodies,132 original predictions. |
| 6 | COMPLETE: M6-CP3-TB-EXEC-255 | 140/140 PASS;132 actual normalized matches; eight new PASS;844 checksums. |
| 7 | COMPLETE: M6-CP3-TB-REV-255 and M6-CP3-TB-REV-255-R1 | Endpoint scope retained. All 140 tests passed. All 132 original outputs and 844 required checksums match. |
| 8 | COMPLETE: M6-CP3-DEFN-P13-A5-ORDERED-FAN-VERIFICATION | R1 retains the exact +72/+425 patch and seven tests. The 147-case slice keeps all 140 original predictions. |
| 8a | COMPLETE: M6-CP3-CB-297-P13-A5-ORDERED-FAN-VERIFICATION | Exact patch; GMP/PRE_TEST package 16592562496; 147 static bodies; 140 inherited predictions; no runtime. |
| 8b | COMPLETE: M6-CP3-TB-EXEC-256 | 147/147 PASS; 140 original normalized matches; seven new PASS; 442 complete checksums. |
| 8c | COMPLETE: M6-CP3-TB-REV-256 and M6-CP3-TB-REV-256-R1 | 147/147, 140 actual inherited matches, 887 primary checksums; ordered fan accepted on frozen scope only. |
| 9 | COMPLETE: M6-CP3-DEFN-P13-A5-WEDGE-SEAM-INVENTORY | Exact two-file patch, nine tests, 156-row selector and 147 actual output expectations; subsequently executed and reviewed. |
| 9a | COMPLETE: M6-CP3-CB-298-P13-A5-WEDGE-SEAM-INVENTORY | Exact patch and postimages; three-target GMP/GMPXX PRE_TEST compile; immutable package; no runtime. |
| 9b | COMPLETE: M6-CP3-TB-EXEC-257 | 156/156 PASS; 147 actual normalized matches (75 raw); nine new PASS; 934 primary checksums. |
| 9c | COMPLETE: M6-CP3-TB-REV-257 and M6-CP3-TB-REV-257-R1 | 156 exact PASS, 147 original normalized matches (75 raw), 934 primary checksums; RA-8 corner-wedge scope only. |
| 10 | COMPLETE: M6-CP3-DEFN-P13-A5-SIDE-SPAN-CARRIER-VERIFICATION (BH-1a) | Exact +67/+623 patch; 12 tests; 168-row selector; all 156 actual predecessor outputs; exact harness template. Static evidence only. |
| 10a | COMPLETE: M6-CP3-CB-299-P13-A5-SIDE-SPAN-CARRIER-VERIFICATION | Exact two-file patch and postimages; three-target GMP/GMPXX PRE_TEST build; immutable package and bound harness; no runtime. |
| 10b | COMPLETE: M6-CP3-TB-EXEC-258 | 168/168 PASS; 156 actual normalized matches (57 raw); twelve new PASS; 992 primary checksums; equal immutable inventories. |
| 10c | COMPLETE: M6-CP3-TB-REV-258 and M6-CP3-TB-REV-258-R1 | BH-1a scoped acceptance retained; 168 exact PASS, 156 actual matches, 992 checksums, 2,830 immutable records. |
| 11 | COMPLETE: M6-CP3-DEFN-P13-BOUNDED-DISK-SIDE-ROUTE-WITNESS | R1 retains the exact +239/-0 test patch; two tests; 170 rows; all 168 actual inherited output records. |
| 11a | COMPLETE: M6-CP3-CB-300-P13-BOUNDED-DISK-SIDE-ROUTE-WITNESS | Exact +239/-0 patch and postimage; three GMP/GMPXX PRE_TEST targets; package 16701037265; 170 static bodies; 168 original predictions; no runtime. |
| 11b | COMPLETE: M6-CP3-TB-EXEC-259 | All 170 ran; 168 PASS, 2 semantic RED; 168 inherited normalized matches. |
| 11c | COMPLETE: M6-CP3-TB-REV-259 | Original evidence confirms BI-1; all 168 inherited PASS results remain. Both route failures stay RED. |
| 11d | COMPLETE: M6-CP3-DEFN-P13-BOUNDED-DISK-SIDE-CARRIERS | Exact two-file patch, two carrier tests, 172 rows, all 170 inherited outputs, and seven-binding harness. No compile/runtime. |
| 11e | **COMPLETE: M6-CP3-CB-301-P13-BOUNDED-DISK-SIDE-CARRIERS** | Exact patch, three-target GMP/GMPXX PRE_TEST package and seven-field harness binding verified. No runtime. |
| 11f | **COMPLETE (invalid attempt): M6-CP3-TB-EXEC-260** | Zero executed; stale raw row82 predecessor hash. |
| 11f-a | **COMPLETE: M6-CP3-CB-301R-ROW82-RECEIPT-AUTHORITY** | Exact harness-only correction; original failure reproduced, corrected offline preflight passed 172 rows and 170 inherited records. Immutable CB301 package unchanged. |
| 11f-b | **COMPLETE: M6-CP3-TB-EXEC-260R** | All 172 exact cases ran; 170 PASS and two unchanged RED; all 170 inherited comparisons match. |
| 11g | **COMPLETE: M6-CP3-TB-REV-260** | Carrier scope accepted; 170 PASS, two unchanged route RED, all 170 inherited matches; no green gate. |
| 11h | **COMPLETE: M6-CP3-DEFN-P13-BOUNDED-DISK-SIDE-ROUTES** | Exact two-file patch, three tests, 175-row selector, all 172 original baseline records and seven-field unbound harness. Static checks only. |
| 11h-a | **COMPLETE: M6-CP3-CB-302-P13-BOUNDED-DISK-SIDE-ROUTES** | Exact patch compiled; three-target GMP/GMPXX PRE_TEST package and 175 static bodies verified; seven fields bound; no Directional runtime or test discovery. |
| 11h-b | **COMPLETE: M6-CP3-TB-EXEC-261** | All 175 PASS, all 170 unchanged normalized outputs, both repaired route tests, three new PASS results and complete immutable evidence verified. |
| 11h-c | **COMPLETE: M6-CP3-TB-REV-261** | Bounded routes accepted on tested scope; 175 PASS, 170 unchanged outputs, both repairs, all checksums and immutable records. |
| 11i | **COMPLETE: M6-CP3-DEFN-P13-PERIODIC-CHART-SIDE-ROUTES** | Exact test-only witness first; two tests, 177 rows, 175 actual baseline records, seven-field harness. |
| 11i-a | **COMPLETE: M6-CP3-CB-303-P13-PERIODIC-CHART-SIDE-ROUTE-WITNESS** | Exact patch, three-target GMP/GMPXX PRE_TEST package, 177 compiled bodies and seven harness fields verified. No runtime. |
| 11i-b | **COMPLETE: M6-CP3-TB-EXEC-262** | All 177 ran; 175 unchanged PASS outputs, two semantic RED; 1,094 checksums and 2,913 immutable records verified. No repair. |
| 11i-c | **COMPLETE: M6-CP3-TB-REV-262** | Two reached periodic RED requirements confirmed; 175 old PASS outputs unchanged. BJ-1/BJ-2 static gaps recorded; no route acceptance. |
| 11i-d | **COMPLETE: M6-CP3-DEFN-P13-PERIODIC-CHART-SIDE-ROUTE-PUBLICATION** | Exact branch-only patch, independent tests, 179 rows, 177 actual baseline records and seven-field harness. |
| 11i-e | COMPLETE: M6-CP3-CB-304-P13-PERIODIC-SIDE-BRANCH-BINDING | Exact patch, three GMP/GMPXX PRE_TEST targets, 179 static bodies and seven harness fields verified. No runtime. |
| 11i-f | **COMPLETE: M6-CP3-TB-EXEC-263** | 179 executed; 177 PASS, two unchanged RED, all 177 prior outputs match, both new tests PASS. Valid execution, review required. |
| 11i-g | **COMPLETE: M6-CP3-TB-REV-263** | BJ-1 accepted on CB304/TB263 scope; 177 inherited outputs unchanged; both route failures retained. |
| 11i-h | **COMPLETE: M6-CP3-DEFN-P13-PERIODIC-CORNER-BRANCH-BINDING** | Exact four-file patch; three independent tests; 182 rows; 179 actual TB263 results and seven-field harness. No compile/runtime. |
| 11i-h-a | COMPLETE: M6-CP3-CB-305-P13-PERIODIC-CORNER-BRANCH-BINDING | Exact patch, immutable GMP/GMPXX PRE_TEST package and bound harness verified. No Directional runtime. |
| 11i-h-b | **COMPLETE: M6-CP3-TB-EXEC-264** | 182 executed; 180 PASS, two unchanged RED; all 179 predecessor results match; three new PASS. |
| 11i-h-c | **COMPLETE: M6-CP3-TB-REV-264** | BJ-2 accepted only for tested corner publication, gauge behavior, A4/A5 relations and reached branch refusal. |
| 11i-i | **COMPLETE: M6-CP3-DEFN-P13-PERIODIC-SIDE-CARRIERS** | Exact two-file patch, two independent carrier tests, 184-row slice and 182 actual TB264 baseline records. The former incident-face representation is not a defect by itself. |
| 11i-i-a | **COMPLETE: M6-CP3-CB-306-P13-PERIODIC-SIDE-CARRIERS and M6-CP3-CB-306R-P13-PERIODIC-SIDE-CARRIERS** | Exact patch, immutable GMP/GMPXX PRE_TEST package and 184 static bodies verified. Three executor binding types corrected and verified. No rebuild or runtime in CB306R. |
| 11i-i-b | **COMPLETE: M6-CP3-TB-EXEC-265** | 184 executed; 182 PASS, two unchanged RED; all 182 actual TB264 results match; both new carrier tests PASS. |
| 11i-i-c | **COMPLETE: M6-CP3-TB-REV-265** | Carrier geometry, face-gauge conversion and positive cut copies accepted on tested scope. BI-1 remains RED; reached cut refusal remains unproved. |
| 11i-j | **COMPLETE: M6-CP3-DEFN-P13-PERIODIC-LOCAL-SIDE-ROUTES** | Exact two-file patch; three new tests and one existing legacy selection; 188 rows; all 184 actual TB265 records, 182 unchanged PASS requirements and two required repairs. |
| 11i-j-a | **COMPLETE: M6-CP3-CB-307-P13-PERIODIC-LOCAL-SIDE-ROUTES** | Exact shared A4 writer patch and images; three GMP/GMPXX PRE_TEST targets; immutable package, 188 static bodies and seven typed bindings verified. No Directional runtime. |
| 11i-j-b | **NEXT: M6-CP3-TB-EXEC-266** | Require 188 PASS, 182 unchanged normalized outputs, two route repairs and complete immutable evidence. No rebuild or repair. |
| 11i-j-c | M6-CP3-TB-REV-266 | Review reached edge/fan routes, non-identity A1 transport, absolute effort, receiving metadata, embedded-barrier refusal and legacy error ownership. Decide this scope only. |
| 11i-k | M6-CP3-DEFN-P13-PERIODIC-SIDE-ROUTE-REFUSALS → own CB/TB/REV | Reached cut-occurrence mismatch and invalid-fan refusal with admitted controls. Positive cut paths and an ordinary barrier do not discharge this scope. |
| 11j | M6-CP3-DEFN-P13-TRACE-PATH-REVERSAL → own CB/TB/REV | First settle incoming/outgoing route, matching, effort and edge meanings. Then check the transform with non-identity transport and a reached caller. |
| 11k | M6-CP3-DEFN-P13-CLIPPED-PATH-ENTRY-METADATA → own CB/TB/REV | Define both trimmed endpoint rules. Preserve valid internal entries under the resolved field meanings. |
| 11l | M6-CP3-DEFN-P13-A5-SIDE-TRANSITION-INVENTORY → own CB/TB/REV (BH-1b) | Check exact per-span and aggregate direction, order, count, and source ownership after complete upstream authority. Include a reached route with multiple distinct events. |
| 12 | M6-CP3-DEFN-P13-A7-SOURCE-GEOMETRY-BINDING → own CB/TB/REV (BG-1a) | Actual V extent/values/arithmetic; V(0,3), translated/coherent-copy negatives and regenerated positives. |
| 13 | M6-CP3-DEFN-P13-A5-A4-CORNER-POINT-BINDING → own CB/TB/REV (BG-1b) | Actual A4 canonical point versus A5; same-entity displacement negative and equivalent source representations. |
| 14 | M6-CP3-DEFN-P13-A4-SIDE-PATH-GEOMETRY → own CB/TB/REV (BG-1c) | Actual path endpoints/corner coincidence, continuity and geometric changes or raw segment multiplicity within a typed run, under the adopted arithmetic. |
| 15 | M6-CP3-DEFN-P13-A7-LINEAGE-SET-PROJECTION → own CB/TB/REV (BE-3a) | Exact sorted unique member unions; omission/substitution/duplication negatives. |
| 16 | M6-CP3-DEFN-P13-A6-EQUIVALENCE-AUTHORITY → own CB/TB/REV (BE-3b) | Actual relation/wedge provenance, then separately checked A7 projection. |
| 17 | M6-CP3-DEFN-P13-A7-EQUIVALENCE-PROJECTION → own CB/TB/REV | Exact projection of independently checked A6 equivalences. |
| 18 | M6-CP3-DEFN-P13-PHASE-FRONT-VERTEX-IDENTITY-PUBLICATION → own CB/TB/REV | Checked cell/fan/side/lineage owners; row invariance; missing/wrong-origin/collision refusals. Full attachment also needs BG-1. |
| 19 | M6-CP3-DEFN-P13-PHASE-FRONT-QUAD-CYCLE-PUBLICATION → own CB/TB/REV | Rotations equivalent, reversal distinct; invalid/missing corners refused. |
| 20 | M6-CP3-DEFN-P13-SOURCE-GRID-PRODUCER-ELIGIBILITY → own CB/TB/REV (BE-5/BD-4) | Checked seam/occurrence/A3 consumption or conservative containment; real barrier/row controls; M7 degradation separate. |
| 21 | HF-2/CA-6b → own DEFN/CB/TB/REV | Actual interior-rail authority; wrong-owner/two-owner controls. |
| 22 | M6-CP3-DEFN-P13-ISOLATION-SHEET-REACHABLE-INPUT → own CB/TB/REV | Real multi-sheet reachability; inspect genus-zero/no-hard-feature cases independently of HF-2. |
| 23 | ISO-2 producer, occurrence/quotient consumer and verifier — separate cycles | Actual A0 seam inventory/consumption; omission/duplication/owner/cross-sheet negatives; labels/reciprocity alone insufficient. |

Only row 11i-j-a is current. Stop on a patch, source, package, executor, selector or evidence mismatch. Keep every functional assertion. Preserve all 182 prior PASS outputs; only rows 176 and 177 have explicit repair predictions. Rows 11i-e through 11l retain separate compile, execution, review and definition turns. Their order follows reached callers. The bounded writer publishes metadata after final orientation; no broad reversal claim follows. BF-2b-2, BF-2b-3, RA-8 and BH-1a retain their frozen scopes. Typed support, authenticated anchors, ordered fans, corner seams, and maximal span keys do not prove geometric point/path equality or complete side events. BG-1 after fan work and HF-2 before ISO reachability are scheduling choices. Preserve Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch. Route B/QR5, D11, resources/precision, integration and quality owners remain open.

TB-EXEC-243 execution: [report](.agents/Directional/Architecture_M6_CP3_TB243_Chain_Face_Cycle_Hash_Execution_Report_20261208.md); 62/62 PASS, 62/62 normalized log matches (58 carried and four new). Preflight/postflight PASS; result `16158925072`. S3a-2b-ii execution accepted by TB-REV-243. No new observed semantic regression in the frozen scope. Membership 1215; projected compiled API 1287, not registered. Stable 67/17/50; debt1/deferred81; CP2 491/491; TB220 strict 1127/1127; TB221 prospective only; TB213 RED retained; production `accepted=false`; route B open. No full gate, registration, promotion or production acceptance.

CB-284 compile complete: [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-244-folded-cb284-2026-12-08-utc); candidate `16155931880`, exact source `4ce15643286d40c20bad9bbe7a80471ab0032fb4`, three targets verified, no runtime. Membership 1215; projected API 1287, not registered.

TB-EXEC-238 execution: [report](.agents/Directional/Architecture_M6_CP3_TB238_Quad_Lineage_Gate_Invariants_Execution_Report_20261207.md); 53/53 PASS, 53/53 normalized log matches; PASS; result `16101434598`. No production acceptance, selector registration, full gate, or promotion. Stable 67/17/50; debt1/deferred81; membership 1215; projected compiled API 1261. TB220 strict 1127/1127; TB221 prospective only; CP2 491/491; TB213 RED retained; production `accepted=false`; route B open. Runtime reuse witness at PatchDescriptor.cpp:2898, CA-4b, S2/S3 remain open.

CB-282 compile complete: [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-242-folded-cb282-2026-12-08-utc); candidate `16131864508`, exact source `b8ad8a3c37945c9e0198778493e87ad9ccc22b5d`, three GNU multiple precision (GMP) targets verified, no runtime. TB-EXEC-241 execution: 50/50 PASS, 50/50 normalized matches; [report](.agents/Directional/Architecture_M6_CP3_TB241_Shared_Quad_Cycle_Encoding_Execution_Report_20261208.md); S3a-2a independently accepted. Membership 1215; projected API 1275, not registered. No promotion.

CB-281 compile complete: [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-241-folded-cb281-2026-12-08-utc); candidate `16122880209`, exact source `e2e35588458a92ec7f4797cd66d672e1d8d0ad2e`, three targets verified, no runtime.

CB-280 compile complete: [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-240-folded-cb280-2026-12-08-utc); candidate `16112373691`, exact source `a1d497b194e48fc7ce99352ef713dbddc0139c73`, three targets verified, no runtime.

CB-279 compile complete: [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-239-folded-cb279-2026-12-07-utc); candidate `16099306742`, source `81d05f860f41f20756c2e336fe9387b9079720c2`, all three targets verified, no runtime.

CB-278 compile complete: [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-238-folded-cb278-2026-12-07-utc); both targets verified, no runtime.

Quad lineage schema DEFN complete (S1, 2026-12-07): CB-278 diff, manifest and TSV frozen (rows 1-14 byte-equal plus 15-18); -fsyntax-only 0 errors; audit 0 errors.

Field-semantics DEFN complete (F3, 2026-12-07): 27 readers classified; obligations for the producer DEFN in F3a-F3d; static only, audit 0 errors.

Historical (superseded by AS-1 split): Turn sequence (TB-EXEC-240 execution recorded; TB-REV-240 next): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → **NEXT** TB-REV-240 → DEFN-P13-CHAIN-VERTEX-IDENTITY-AND-CYCLE-HASH (S3a-2) → CB/TB/REV → DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b, incl. P1) → CB/TB/REV → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by AT-5): Turn sequence (TB-REV-241 accepted S3a-2a): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → TB-REV-240 COMPLETE (AS) → DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (S3a-2a) COMPLETE (frozen, 8c49ec6fc) → CB-282 COMPLETE (compile only) → TB-EXEC-241 COMPLETE (execution only) → TB-REV-241 ACCEPTED → **NEXT** DEFN-P13-CHAIN-VERTEX-IDENTITY-AND-CYCLE-HASH (S3a-2b) → CB/TB/REV → DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b, incl. P1) → CB/TB/REV → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by DEFN-P13-CHAIN-VERTEX-IDENTITY): Turn sequence (TB-REV-241 accepted AT; S3a-2b-i next): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → TB-REV-240 COMPLETE (AS) → DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (S3a-2a) COMPLETE (frozen, 8c49ec6fc) → CB-282 COMPLETE (compile only) → TB-EXEC-241 COMPLETE (execution only) → TB-REV-241 ACCEPTED → **NEXT** DEFN-P13-CHAIN-VERTEX-IDENTITY (S3a-2b-i) → DEFN-P13-CHAIN-FACE-CYCLE-HASH (S3a-2b-ii) → CB/TB/REV → DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b, incl. P1) → CB/TB/REV → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by AU-6): Turn sequence (DEFN-P13-CHAIN-VERTEX-IDENTITY frozen; CB-283 compile complete; TB-EXEC-242 execution complete; TB-REV-242 accepted; face-cycle hash DEFN next): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → TB-REV-240 COMPLETE (AS) → DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (S3a-2a) COMPLETE (frozen, 8c49ec6fc) → CB-282 COMPLETE (compile only) → TB-EXEC-241 COMPLETE (execution only) → TB-REV-241 ACCEPTED → DEFN-P13-CHAIN-VERTEX-IDENTITY (S3a-2b-i) COMPLETE (frozen, bcd26ba25) → CB-283 COMPLETE (compile only) → TB-EXEC-242 COMPLETE (execution only) → TB-REV-242 ACCEPTED → **NEXT** DEFN-P13-CHAIN-FACE-CYCLE-HASH (S3a-2b-ii) → CB/TB/REV → DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b, incl. P1) → CB/TB/REV → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by DEFN-P13-CHAIN-FACE-CYCLE-HASH): Turn sequence (DEFN-P13-CHAIN-VERTEX-IDENTITY frozen; CB-283 compile complete; TB-EXEC-242 execution complete; TB-REV-242 accepted; face-cycle hash DEFN next; TB-REV-242 AU closed): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → TB-REV-240 COMPLETE (AS) → DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (S3a-2a) COMPLETE (frozen, 8c49ec6fc) → CB-282 COMPLETE (compile only) → TB-EXEC-241 COMPLETE (execution only) → TB-REV-241 ACCEPTED → DEFN-P13-CHAIN-VERTEX-IDENTITY (S3a-2b-i) COMPLETE (frozen, bcd26ba25) → CB-283 COMPLETE (compile only) → TB-EXEC-242 COMPLETE (execution only) → TB-REV-242 ACCEPTED (AU) → **NEXT** DEFN-P13-CHAIN-FACE-CYCLE-HASH (S3a-2b-ii) → CB-284 → TB-243 → CB/TB/REV → DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b, incl. P1) → CB/TB/REV → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by AV-5): Turn sequence (DEFN-P13-CHAIN-VERTEX-IDENTITY frozen; CB-283 compile complete; TB-EXEC-242 execution complete; TB-REV-242 accepted; face-cycle hash DEFN next; TB-REV-242 AU closed): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → TB-REV-240 COMPLETE (AS) → DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (S3a-2a) COMPLETE (frozen, 8c49ec6fc) → CB-282 COMPLETE (compile only) → TB-EXEC-241 COMPLETE (execution only) → TB-REV-241 ACCEPTED → DEFN-P13-CHAIN-VERTEX-IDENTITY (S3a-2b-i) COMPLETE (frozen, bcd26ba25) → CB-283 COMPLETE (compile only) → TB-EXEC-242 COMPLETE (execution only) → TB-REV-242 ACCEPTED (AU) → DEFN-P13-CHAIN-FACE-CYCLE-HASH (S3a-2b-ii) COMPLETE (frozen, a65d1f5c5) → CB-284 COMPLETE (compile only) → TB-EXEC-243 COMPLETE (execution only, 62/62) → TB-REV-243 ACCEPTED → **NEXT** DEFN-P13-QUAD-LINEAGE-COMPLETENESS-GATE (S3b, incl. P1) → CB/TB/REV → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by DEFN-P13-CERTIFIED-LINEAGE-HASH-GATE): Turn sequence (DEFN-P13-CHAIN-VERTEX-IDENTITY frozen; CB-283 compile complete; TB-EXEC-242 execution complete; TB-REV-242 accepted; face-cycle hash DEFN next; TB-REV-242 AU closed): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → TB-REV-240 COMPLETE (AS) → DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (S3a-2a) COMPLETE (frozen, 8c49ec6fc) → CB-282 COMPLETE (compile only) → TB-EXEC-241 COMPLETE (execution only) → TB-REV-241 ACCEPTED → DEFN-P13-CHAIN-VERTEX-IDENTITY (S3a-2b-i) COMPLETE (frozen, bcd26ba25) → CB-283 COMPLETE (compile only) → TB-EXEC-242 COMPLETE (execution only) → TB-REV-242 ACCEPTED (AU) → DEFN-P13-CHAIN-FACE-CYCLE-HASH (S3a-2b-ii) COMPLETE (frozen, a65d1f5c5) → CB-284 COMPLETE (compile only) → TB-EXEC-243 COMPLETE (execution only, 62/62) → TB-REV-243 ACCEPTED (AV) → **NEXT** DEFN-P13-CERTIFIED-LINEAGE-HASH-GATE (S3b-1) → CB-285 → TB-244 → CB/TB/REV → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by AX-4): Turn sequence (DEFN-P13-CHAIN-VERTEX-IDENTITY frozen; CB-283 compile complete; TB-EXEC-242 execution complete; TB-REV-242 accepted; face-cycle hash DEFN next; TB-REV-242 AU closed): … TB-REV-239 accepted (AQ) → DEFN-P13-CHAIN-VERTEX-TYPED-AUTHORITY (S3a-1) COMPLETE (frozen, 8928227ca) → CB-281 COMPLETE (compile only) → TB-EXEC-240 COMPLETE (execution only) → TB-REV-240 COMPLETE (AS) → DEFN-P13-SHARED-QUAD-CYCLE-ENCODING (S3a-2a) COMPLETE (frozen, 8c49ec6fc) → CB-282 COMPLETE (compile only) → TB-EXEC-241 COMPLETE (execution only) → TB-REV-241 ACCEPTED → DEFN-P13-CHAIN-VERTEX-IDENTITY (S3a-2b-i) COMPLETE (frozen, bcd26ba25) → CB-283 COMPLETE (compile only) → TB-EXEC-242 COMPLETE (execution only) → TB-REV-242 ACCEPTED (AU) → DEFN-P13-CHAIN-FACE-CYCLE-HASH (S3a-2b-ii) COMPLETE (frozen, a65d1f5c5) → CB-284 COMPLETE (compile only) → TB-EXEC-243 COMPLETE (execution only, 62/62) → TB-REV-243 ACCEPTED (AV) → DEFN-P13-CERTIFIED-LINEAGE-HASH-GATE (S3b-1) COMPLETE (frozen, c34ecdb06) → CB-285 COMPLETE (compile only) → TB-EXEC-244 COMPLETE (execution only, 72/72) → TB-REV-244 COMPLETE (S3b-1 pinned) → **NEXT** M6-CP3-DEFN-P13-DEFAULT-PATH-CYCLE-HASH → DEFN-P13-DEFAULT-PATH-CYCLE-HASH → CB/TB/REV → hard-feature scope (incl. CA-6b) → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by DEFN-P13-PATCH-CYCLE-HASH-VALIDITY): Turn sequence (TB-REV-244 AX closeout; from TB-REV-244): S3b-1 accepted → **NEXT** M6-CP3-DEFN-P13-PATCH-CYCLE-HASH-VALIDITY (AX-4) → CB-286/TB-245 → CA-6b → isolation-seam → degraded producers (AX-2) → Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by AZ-4): Turn sequence (DEFN-P13-PATCH-CYCLE-HASH-VALIDITY frozen, 18f1f49db): CB-286 COMPLETE (compile only) → TB-EXEC-245 execution verified → TB-REV-245 accepted → **NEXT** M6-CP3-DEFN-P13-HARD-FEATURE-SCOPE → isolation-seam → degraded producers (AX-2) → Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by DEFN-P13-CHAIN-HARD-FEATURE-DECLINE): Turn sequence (TB-REV-245 accepted; AZ): **NEXT** M6-CP3-DEFN-P13-CHAIN-HARD-FEATURE-DECLINE (HF-1) → CB-287/TB-246 → isolation-seam → degraded producers (AX-2) → HF-2 chain hard-feature authority (CA-6b) → Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by BB-4): Turn sequence (DEFN-P13-CHAIN-HARD-FEATURE-DECLINE frozen, 4906b030d; execution verified): CB-287 COMPLETE (compile only) → TB-246 reviewed → **NEXT** M6-CP3-DEFN-P13-ISOLATION-SEAM-SHEET-AUTHORITY → degraded producers (AX-2) → HF-2 chain hard-feature authority (CA-6b) → Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by DEFN-P13-CHAIN-ISOLATION-SHEET-REACHABILITY): Turn sequence (TB-REV-246 HF-1 accepted; BB): **NEXT** M6-CP3-DEFN-P13-CHAIN-ISOLATION-SHEET-REACHABILITY (BB-1) → ISO-2 if accepted → degraded producers (AX-2) → HF-2 (CA-6b) → Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by TB-REV-247-R1 bounded sequence): Turn sequence (DEFN-P13-CHAIN-ISOLATION-SHEET-REACHABILITY frozen, 2c36e4aec): CB-288 COMPLETE (compile only) → TB-EXEC-247 PASS → TB-REV-247 accepted → **NEXT** M6-CP3-DEFN-P13-DEGRADED-REGION-PRODUCER (AX-2) → HF-2 (CA-6b) → ISO-2 → Certified-vs-D1 → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by AQ-1 split): … TB-REV-238 adv. AP-4 → S2 writer DEFN COMPLETE (frozen, ff1f5950c) → CB-280 COMPLETE (compile only) → TB-EXEC-239 COMPLETE → TB-REV-239 → S3a identity DEFN → CB/TB/REV → S3b completeness-gate DEFN → CB/TB/REV → default-path cycle-hash DEFN → CB/TB/REV → hard-feature scope → … → 65D → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by TB-REV-238 adv. AP-4): … TB-REV-237 adv. AO-4 → DEFN-P13-QUAD-LINEAGE-GATE-INVARIANTS COMPLETE (frozen, be1e01899) → CB-279 COMPLETE (compile only) → TB-EXEC-238 execution recorded → TB-REV-238 accepted → DEFN-P13-CHAIN-QUAD-LINEAGE-WRITER (S2) → CB-280 → TB-EXEC-239 → TB-REV-239 → DEFN-P13-CHAIN-VERTEX-IDENTITY-PRODUCER (S3) → CB/TB/REV → hard-feature scope (incl. CA-6b) → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1,B4,B6,B7; B8/B9/B10 under owner delegation; CA-4b if aggregate gains product caller) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
Historical (superseded by TB-REV-237 adv. AO-4): … field-semantics DEFN (F3; AM review) → quad lineage schema DEFN (S1, frozen) → CB-278 (compile verified) → TB-EXEC-237 (execution recorded) → TB-REV-237 (accepted S1) → chain quad lineage writer DEFN (S2) → CB/TB/REV → chain vertex identity producer DEFN (S3) → CB/TB/REV → hard-feature scope → … → O41/switch.
Historical turn sequence (quad lineage schema DEFN next; AM review): … field-semantics DEFN (F3; AM review) → quad lineage schema DEFN (S1) → CB/TB/REV → chain quad lineage writer DEFN (S2) → CB/TB/REV → chain vertex identity producer DEFN (S3) → CB/TB/REV → hard-feature scope → … → O41/switch.
Historical turn sequence (B11 decided B+C; quad lineage producer DEFN was next): … field-semantics DEFN (B11 decided B+C, owner delegation 2026-12-07) → quad lineage producer DEFN → CB → TB-EXEC → TB-REV → hard-feature scope (incl. CA-6b) → isolation-seam → … → O41/switch.
Historical turn sequence (hard-feature scope DEFN was next; owner B11 pending): … field-semantics DEFN (BLOCKED: owner B11) → hard-feature scope DEFN (rerouted while B11 pends) → CB/TB/REV if frozen → [owner B11] quad producer DEFN → CB/TB/REV → isolation-seam → … → O41/switch.

Historical turn sequence (chain quad lineage field-semantics DEFN was next): … TB-REV-235 (AI, AJ) → vertex-lineage DEFN (frozen) → CB-277 (compile verified) → TB-EXEC-236 (execution verified) → TB-REV-236 (AK, AL; accepted) → `M6-CP3-DEFN-P13-CHAIN-QUAD-LINEAGE-FIELD-SEMANTICS` (B11 if owner decision) → quad producer DEFN (exact diff) → CB → TB-EXEC → TB-REV → hard-feature scope (incl. CA-6b) → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1, B4, B6, B7; owner B8/B9/B10; CA-4b if aggregate gains product caller) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.

Historical turn sequence (chain vertex-lineage producer DEFN): … TB-REV-234 (accepted; AG-1..AG-5) → S2 DEFN (static census, no CB; AH) → CHAIN-LINEAGE-GATE-WITNESS DEFN (frozen) → CB-276 (compile verified) → TB-EXEC-235 (execution verified) → TB-REV-235 (pinned witness accepted; AI-1..AI-4; AJ-1..AJ-5) → **NEXT** `M6-CP3-DEFN-P13-CHAIN-VERTEX-LINEAGE-PRODUCER` (vertex slice) → CB/TB/REV → DEFN chain quad-lineage producer → CB/TB/REV → hard-feature scope (incl. CA-6b) → isolation-seam → degraded producers → Certified-vs-D1 → 65D (B1,B4,B6,B7; needs owner B8/B9/B10; CA-4b DEFERRED, re-enter only if aggregate gains a product caller) → YY5 → O53/HH1 → GG3 → Vase → O50 → O41/switch.
```text
NEXT_TURN (superseded 2026-12-04 by the map-scaling census DEFN): M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS
Owner: definition author; runtime-free; no product change.
Authority: Architecture_M6_CP3_TB_REV_221_Adversarial_Review_20261204.md (AR1-AR6); TB-REV-221 independent review (row 1134 adjudication); TB-REV-214 adversarial BG1; TB221 result 15834833236.
Do: define a census of the exact square-map solve (map_region_to_unit_square: dense n x n exact elimination; work per rational operation, limit 2^30; solution bits untracked) on a synthetic disc family calling the map directly with growing free-vertex count n (sphere regions have <=21; no other fixture reaches the map). Derive the exact work charge in n and the refusing n; register per-n predictions for work units and solution numerator/denominator bits, a per-row cost cap, and the TB-REV-222 decision rule for an exact-solve DEFN before DEFN-P13-QUAD-LINEAGE. Freeze the CB-263 diff (test-only; any product receipt hook justified and digest-neutral), a narrow TB-EXEC-222-MAP-SCALING-SLICE TSV (census rows + TB221 rows 1128-1134; full row 1134 log vs TB221 under N1/N2) and an exact manifest.
STOP: product solver change needed; ambiguous resource owner; predictions not derivable before runtime; any weakening of map certificate, work limit, admission, gate or validators; suppressed or reordered diagnostics.
Then: M6-CP3-CB-263-P13-REGION-MAP-SCALING-CENSUS (compile only) -> M6-CP3-TB-EXEC-222-MAP-SCALING-SLICE (full gate only if CB-263 changes product code) -> M6-CP3-TB-REV-222 (decision rule; exact-solve DEFN if required) -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (incl. TR5, production region sizes) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate D11) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch. Owner route-B decision pending in parallel.
Do not: run anything; re-census the separation charge (pinned by rows 1131/1133); include TR5; change map, weights, work limit, admission, construction, optimizer, validators, thresholds or A8; decide route B, QR5 or Certified-vs-D1; start 65D; promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-04 by the TB-REV-221 adversarial review): M6-CP3-DEFN-P13-REGION-MAP-SCALING-CENSUS
Owner: definition author; runtime-free, no product/test/fixture/harness changes.
Authority: Architecture_M6_CP3_TB_REV_221_Region_Pair_Intersection_Independent_Review_20261204.md; region-pair DEFN D11/BG1 and TB221 immutable result 15834833236, TB220 last strict accepted gate 15811638805.
Do: define the bounded region-map scaling census and exact independent measurements/falsifiers (region sizes, map work and scratch, separation charge n(n+1)/2, chart authority cost TR5, budget/refusal boundaries); freeze exact later CB-263 diff and TB-EXEC-222 gate. Preserve every existing identity and the 1127 accepted prefix. Prospectively require row 1134's complete ordered TB221 log under N1/N2 only, including its 334 existing fixture diagnostic lines; freeze this before any new execution. Keep row 1134's typed assertions and C1 unchanged. Retain TB221 as candidate/reference, not retroactive literal acceptance; carry D11, chain-level QuadsIntersect, A8, R5 and general input scope.
STOP: missing independent cost witness or ambiguous resource owner; any weakened predicate, budget, gate, validator, threshold or test; any proposed removal/reordering of row 1134 diagnostics; any inherited comparison outside N1/N2. No rerun of TB221.
Then: CB-263 -> TB-EXEC-222 -> TB-REV-222 -> later sequence only after independent review. Owner route B remains parallel and pending.
Do not: decide owner route B/QR5/Certified-vs-D1; implement or execute; promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-04 by the region-pair-intersection DEFN): M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION
Owner: definition author; runtime-free; no product, test, fixture, selector, harness or threshold change.
Authority: Architecture_M6_CP3_TB_REV_220_Four_Sided_Disc_Balanced_Embedding_Independent_Review_20261204.md (Recommendation pair-definition scope and STOP; Review continuation — sequencing); Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Balanced_Embedding_20261204.md (D1-D11); TB220 result 15811638805 (rows 1083, 1085, 1086, 1116), CB-261 source 104ea1ced84912d345d8c091f9342b336b1fde25.
Why now: emitted-geometry validity is required under every route-B option; the owner route-B decision stays pending in parallel and does not gate this definition.
Do: define the owner of non-adjacent intra-region emitted-geometry pair contact, allowed contact, typed refusal, exact predicates, bounded work, and independent positive and reaching negative witnesses; prove or refute equivalence of the emitted representation that the predicates read; freeze exact CB-262 diff(s) in independently testable slices, TB-EXEC-221 case TSV(s) and an exact manifest; name CB-262 as successor.
STOP: ambiguous contact or ownership; unproved emitted-representation equivalence; vacuous negative witnesses; any weakening of A8 cross-region authority; any need to change thresholds, the calibrated gate or quality limits.
Then: CB-262 -> TB-EXEC-221 -> TB-REV-221 -> owner route-B decision if still pending (option 1: residual-quality census DEFN; options 2/3 need DESIGN/policy or Certified-vs-D1 authority) -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-263 -> TB-EXEC-222 -> TB-REV-222 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate the D11 general-input regression) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: decide route B, QR5 or Certified-vs-D1; define a residual-quality investigation or quality-stage definition; change construction, map, optimizer, validators, tier or thresholds; start 65D; promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-04 by the TB-REV-220 sequencing continuation): UNKNOWN (owner route-B decision required; no canonical owner turn ID)
Owner: project owner; review packet Architecture_M6_CP3_TB_REV_220_Four_Sided_Disc_Balanced_Embedding_Independent_Review_20261204.md; no implementation or runtime authorized.
Authority: Architecture_M6_CP3_TB220_Four_Sided_Disc_Balanced_Embedding_Execution_Report_20261204.md; candidate 15806165605, source 104ea1ced84912d345d8c091f9342b336b1fde25, result 15811638805; TB218 result 15780961441; frozen DEFN D1–D11.
Do: owner chooses whether to retain the full calibrated pre-gate or explicitly authorize a different contract; see residual QR5 packet. Do not begin the conditional pair definition before that decision.
Then: after owner decision, DEFN-P13-REGION-PAIR-INTERSECTION -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-263 -> TB-EXEC-222 -> TB-REV-222 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (re-evaluate the D11 general-input regression) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: change frozen tests, inputs, thresholds, validators, optimizer, tier, map or geometry; rebuild or relink; claim production acceptance or promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-04 by the balanced-embedding DEFN): M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING
Owner: definition only; runtime-free (no build, run or probe; -fsyntax-only is not compile evidence).
Authority: Architecture_M6_CP3_TB_REV_218_Adversarial_Review_20261203.md (AR1-AR9); Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md; Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md (D6, field wording corrected by AR3); TB218 result 15780961441 (raw/1124.log, raw/1125.log); TR1-TR7.
Do:
(1) Define one shared spoke-parameter selection (x=g1, y=g4, g5) inside the certified pentagon-triangle family. Both the construction (FourSidedDiscQuadrangulation pentagon_triangle) and the resource admission (QuadAssemblyResourceAdmission pentagon_triangle_quads) consume it, so there is no second copy (AR4). Prove the rule picks inside the positivity intervals for every in-domain input, so the theorem domain is unchanged (AR5).
(2) Define the triangle geometry (glued-chord position, hub3 and hub5 placement) so that the 900-quad u-v block is no longer near-degenerate (AR2). Keep the A3 counts, the boundary positions and the exact strict-convexity certificate. Do not promise removal of the S-forced g5/hg bands; make them geometrically narrow instead (AR5).
(3) Give an exact table for all 8 sphere discs: (x,y,g5), hg/hu/hv, block dims, quads per disc and the sphere total.
(4) Freeze two exact diffs. Slice 1: product selection, construction and admission, plus disc and admission unit rows, including an exhaustive small-count in-domain sweep under the exact certificate. Slice 2: every inherited sphere chain and census expectation that depends on the parameter choice, found by exact search (7270 at SurfaceCellTracingDisplayTests.cpp:3795, the 1201/32 premises at :8825/:8866, the rows 1124/1125 layout logic; retire or rewrite the row 1125 TB217 local join as a block-level census, keeping square and lifted metrics side by side), each with an exact derivation (AR6).
(5) Freeze the narrow slice TSV (disc and admission rows only), the full-gate TSV and the manifest.
(6) Pre-register predictions: per-block square minimum angle P5, maximum angle, aspect and the hub-quad angle; the direction of lifted rows 1119-1123, with a numeric bound where derivable; and the H-field-construction falsifier on the row 1121 interior field median (AR3). accepted=false may persist and is recorded, not a STOP (AR9).
Then: CB-260-P13-FOUR-SIDED-DISC-BALANCED-PARAMETERS (slice 1, compile-only) -> TB-EXEC-219-DISC-SLICE (registered disc/admission rows only; STOP on certificate, count or domain mismatch; no review turn on PASS) -> CB-261-P13-SPHERE-CHAIN-BALANCED-ROW-REGISTRATION (slice 2, compile-only) -> TB-EXEC-220 (full gate) -> TB-REV-220 (re-attribute the residual incl. the ~4.7 deg lift P5 cost; rebuild the owner QR5 packet only for the residual) -> owner route-B decision if a residual remains -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-263 -> TB-EXEC-222 -> TB-REV-222 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; TR5 chart-authority cost) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: implement or execute; leave the pentagon-triangle family or add irregular vertices; change thresholds, validators, optimizer, tier, map, A3 counts or boundary positions; claim field attribution from square-space data; edit inherited expectations without an exact derivation; choose a QR5 option; start 65D or a quality-stage DEFN; promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-03 by the TB-REV-218 adversarial review): M6-CP3-DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING
Owner: definition only; runtime-free.
Authority: Architecture_M6_CP3_TB_REV_218_Four_Sided_Disc_Embedding_Shape_Census_Independent_Review_20261203.md; Architecture_M6_CP3_DEFN_P13_Four_Sided_Disc_Embedding_Shape_Census_20261203.md (D6); TB218 result 15780961441; TR1–TR7.
Do: define the balanced embedding correction within the certified pentagon-triangle family. Retain theorem domain, A3 counts, boundary positions, exact strict-convexity certificate and resource bound. Register every changed inherited UC4/chain row; re-measure 1119–1123 and shape census, preserve other rows. Re-attribute residual after TB219; assemble QR5 owner packet only for residual.
Then: CB-260 -> TB-EXEC-219 -> TB-REV-219 (re-attribute the residual; re-assemble the owner QR5 packet only for the residual) -> owner route-B decision if a residual remains -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-261 -> TB-EXEC-220 -> TB-REV-220 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; TR5 chart-authority cost) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: implement or execute; change thresholds, optimizer, tier or unrelated architecture; choose owner QR5 option, start 65D or a quality-stage definition, promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-03 by the FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS DEFN): M6-CP3-DEFN-P13-FOUR-SIDED-DISC-EMBEDDING-SHAPE-CENSUS
Owner: definition only, runtime-free; freeze an exact test-only diff, gate TSV and manifest; no product change.
Authority: Architecture_M6_CP3_TB_REV_217_Adversarial_Review_20261203.md (TR1-TR7); TB217 result 15758614626 raw/1121-1123.log; Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md; TB-REV-195/196/197 (DD5, UC4); DESIGN §4.9.
Do: define receipt-only rows that measure the unit-square embedding (embed_four_sided_disc_in_unit_square / the chain's disc stage, product functions only, no re-implementation). Use the side counts of all eight pinned sphere regions (six pentagon-triangle discs and the two grid-class controls). Record per disc: counts, rotation, class, and spoke parameters g1-g5, hg, hu, hv. Record per block: dimensions and square-space edge-length ratio to the uniform 1/count spacing, minimum angle and aspect. Record square-space distributions per disc. For each TB217 worst-list local quad (0, 1, 29-33, 211, 213, 241, 244, 271, 302): its block, its distance in rings from hub3 and hub5, and its square-space minimum angle, aspect and longest edge. Assert as premises that the chain's local quad order and square positions equal the disc-stage output, with 8 regions and 1201/32 quads; otherwise derivation STOP. Preregister: P1, the TB217 aspect and size worst quads lie in one-quad-thick spoke blocks with square-space aspect >= 10; P2, the minimum-angle and warpage worst quads lie within two rings of a hub or in blocks with square-space minimum angle < 30 degrees; P3, the bulk blocks' square-space minimum-angle P5 is < 35 degrees. Routing: if P1 and P2 hold, the next step is the construction-fix DEFN. If the worst quads are well shaped in square space, the defect is in the lift, and a lift-attribution DEFN replaces the fix. P3 decides whether the interior angle and field failure is construction or lift. Values are recorded, not judged.
Then: CB-259 -> TB-EXEC-218 -> TB-REV-218 -> DEFN-P13-FOUR-SIDED-DISC-BALANCED-EMBEDDING (fix within the certified pentagon-triangle family; keep the theorem domain, A3 counts, boundary positions, the exact strict-convexity certificate and the resource bound; register every changed inherited UC4/chain row; re-measure gate rows 1119-1123) -> CB-260 -> TB-EXEC-219 -> TB-REV-219 (re-attribute the residual; re-assemble the owner QR5 packet only for the residual) -> owner route-B decision if a residual remains -> DEFN-P13-REGION-PAIR-INTERSECTION -> CB-261 -> TB-EXEC-220 -> TB-REV-220 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-262 -> TB-EXEC-221 -> TB-REV-221 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; TR5 chart-authority cost) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: build or execute; change product code, validators, optimizer, thresholds, map or tier; edit frozen rows; assert quality outcomes; choose a QR5 option; start 65D or a quality-stage DEFN; put plan IDs in code; promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-03 by the TB-REV-217 adversarial review): M6-CP3-DEFN-P13-REGION-PAIR-INTERSECTION
Owner: definition only, runtime-free; slice 2 intra-region pairs only.
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_217_Sphere_Chain_Quality_Attribution_Independent_Review_20261203.md; Architecture_M6_CP3_TB_REV_216_Sphere_Chain_Production_Gate_Census_Independent_Review_20261203.md (CH1-CH5); Architecture_M6_CP3_TB_REV_214_Adversarial_Review_20261203.md (BG1-BG6); DESIGN §4.9, §6.5, §9.
Do: define non-adjacent intra-region emitted-geometry pair checks, permitted contact, exact predicates or proof that rounding preserves them, independent of A8 validator procedures. Define one owning producer, typed local pair refusal, classifier, work/resource bound, positive sphere and independent reaching negative uniform-map pair witnesses (regions 1/7), exact frozen diff/TSV/manifest and all inherited changes. STOP on uncertain contact or authority, vacuous or unreachable negative, unproved emitted-representation validity or work bound, unregistered inherited change, or need for validator/optimizer/DESIGN/tier change. A8 owns cross-region pairs. Owner QR5 decision pending; does not block validity slices.
Then: CB-259 -> TB-EXEC-218 -> TB-REV-218 -> DEFN-P13-REGION-MAP-SCALING-CENSUS -> CB-260 -> TB-EXEC-219 -> TB-REV-219 -> DEFN-P13-QUAD-LINEAGE (R5d) -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e; reuse census constraint choices or re-run census) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 and route-B decision -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: build or execute, alter production, validator, optimizer, thresholds or tier, choose QR5 option, start quality-stage DEFN or 65D without owner decision, promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-03 by the REGION-LIFT-CERTIFICATE DEFN): M6-CP3-DEFN-P13-REGION-LIFT-CERTIFICATE
Owner: definition only, runtime-free; slice 1 only (per-quad lifted predicates owned by one region).
Authority: Architecture_M6_CP3_TB_REV_214_Adversarial_Review_20261203.md (BG1-BG6); Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md; Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md (AF3); DESIGN §4.9, §6.5, §9.
Do: define the per-quad lifted certificate: (a) quad orientation against its source support normal (opposed-normal/flip family), (b) per-quad self-intersection; evaluated on the emitted double positions (BG3) or with a proof that rounding preserves each predicate; implemented independently of the A8 validator decision procedures (BG4). Choose the single-writer stage that owns lifted geometry; define a typed Rejected reason naming region and local quad, its classifier mapping (Rejected), and O(quads) work charged within existing admission (no budget constant change). Freeze one exact diff (CB-256), compile-only gate and immutable TSV/manifest. Positive controls: sphere chain Produced; 1110/1112 PASS unchanged. Negative controls: the test-side uniform maps (row 1085 helper) through public stages reject with the new reason at region 1 local quad 1166 (face 2367) and/or region 7 local quad 269 (face 6338), with exact first-failure pre-registered from frozen data; plus a synthetic flipped quad. Pre-register every inherited log change. Define, but do not freeze: slice 2 (intra-region non-adjacent pairs; witness = uniform-map pair hits in regions 1/7) and slice 3 ownership (cross-region pairs owned by A8; disposition in the caller DEFN).
STOP if the negative witness cannot reach the guard, the certificate would be inferred from parameter positivity, emitted-representation validity cannot be established, it would reuse validator decision procedures, an inherited change cannot be pre-registered, or it needs a validator/optimizer/DESIGN/tier/wiring change.
Do not: add the pair-intersection check, change map weights/precision, wire a caller, decide the tier, promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-03 by the TB-REV-214 adversarial review): M6-CP3-DEFN-P13-REGION-LIFT-CERTIFICATE
Owner: definition only, runtime-free; AF3, DESIGN §4.9 and §6.5.
Authority: Architecture_M6_CP3_TB_REV_214_Positive_Weight_Square_Map_Independent_Review_20261203.md; Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md (AF1–AF5); Architecture_M6_CP3_DEFN_P13_Region_Lift_Validity_20261203.md; frozen TB214 gate and package.
Do: define exactly which lifted-quad predicates a region producer can establish on authoritative source points before returning Produced. Census actual intra-quad and non-adjacent intersection/orientation predicates and cross-region obligations, separate parameter-domain positivity from lifted geometry and calibrated quality; define typed Rejected outcomes, scope, bounded work and ownership. Freeze one bounded code/build diff and immutable test gate only if the definition establishes non-vacuous positive and negative witnesses. The positive pinned sphere must remain Produced and pass 1110/1112; a deliberately invalid lift that still has a positive parameter map must reject at its responsible stage with the actual typed reason and offending authority, without relying on a later validator. Distinguish any global pair check not owned by one region; define its owner without assuming local certificates imply global validity.
STOP if the invalid-lift witness cannot reach the named guard, the proposed certificate is vacuous or inferred from parameter positivity, authority or bounded work cannot be established, a frozen inherited change lacks a pre-registered derivation, or a fix requires weakening the strict validator, optimizer rescue, tier choice or production wiring. No new CB until its exact diff and falsifiers are frozen by the DEFN.
Then: CB-256 / TB-EXEC-215 / TB-REV-215 only if the definition authorizes them; retain the subsequent quad-lineage, caller, hard-feature, isolation and degraded-producer sequence. No successor work in TB-REV-214.
Do not: rebuild, relink, run candidates, mutate product/tests/fixtures/TSV/harness, add caller/option field, decide tier, promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-03 by the REGION-LIFT-VALIDITY DEFN): M6-CP3-DEFN-P13-REGION-LIFT-VALIDITY
Owner: definition only, runtime-free; no code execution.
Authority: Architecture_M6_CP3_TB_REV_213_Adversarial_Review_20261203.md (AF1–AF5); TB-REV-205 QD1/QD2; TB-REV-213; DESIGN §4.9, §6.5, §9, §10.1.
Do: (1) Census every inherited gate row, receipt and fixture log that exercises build_region_square_map or downstream sphere-chain products (rows ~1045–1111). Pre-register exactly which logs/receipts change under a weight change and which must stay byte-equal. (2) Define the positive-weight square map: weights from source geometry, strictly positive, platform-deterministic (§10.1; no FMA/libm-dependent bits entering exact identity), existing parameter-domain certificate (ImageNotStrictlyPositive) retained, boundary/breakpoint authority unchanged, no shared decision recomputed. (3) Freeze exactly one bounded exact diff (CB-255) plus compile-only gate and an immutable TSV/manifest, with positive controls (sphere chain Produced; row 1083 census 0/0/0; row 1110 expected PASS on unchanged test bytes) and negative controls (a non-positive weight or degenerate source neighbourhood refused with a typed failure; determinism under source-face row permutation).
STOP if positivity or determinism cannot be established, an inherited change cannot be pre-registered exactly, the fix needs a validator, DESIGN or policy change, or it needs a tier decision. Define the obligation instead of freezing an unfrozen CB.
Do not: weaken row 1110, alter validators/optimizer, add the lifted-quad certificate (next DEFN), wire a caller, decide the tier, promote CP3/497/D0/H4/V5.
```
```text
NEXT_TURN (superseded 2026-12-03 by the TB-REV-213 adversarial review): M6-CP3-DEFN-P13-QUAD-LINEAGE
Owner: definition only, runtime-free; R5(d). Preserve TB213 semantic STOP, no gate PASS. Candidate `15646342211`, result `15653730204`, accepted reference `15588641665`, source/executor `633beb8078729bb04913b86a9c4c01f08e6d77c5`.
Authority: Architecture_M6_CP3_TB_REV_213_Sphere_Chain_Final_Validation_Independent_Review_20261203.md; Architecture_M6_CP3_DEFN_P13_Chain_Mesh_Provenance_20261202.md R1–R5; Architecture_M6_CP3_DEFN_P13_Sphere_Chain_Final_Validation_20261202.md V1–V5.
Do: inventory every downstream quad-lineage/per-quad-source-face consumer, cardinality and remap; decide if existing authority suffices or a producer-owned exact mapping is required. Preserve exact face identity and region/local-quad origin for the rejected faces; do not infer identity from proximity or index. If required, freeze one bounded CB diff and separately scoped immutable TB manifest with discriminating missing/duplicate/wrong-owner and remap controls; otherwise prove no missing authority. Retain the historical RED of 1110 and prior accepted selector; do not hide it in a new gate. STOP on unavailable or invented authority, non-discriminating mapping, production wiring or a gate that hides RED. Root cause and post-optimizer outcome remain unresolved; do not claim lineage repairs geometry.
Then: bounded CB/TB/REV if needed -> DEFN-P13-DISPATCH-COMPONENT-CALLER (R5 a-e, independent verifier and post-optimizer validation) -> hard-feature scope DEFN -> isolation-seam sheet authority -> DEFN-P13-DEGRADED-REGION-PRODUCER slices (hard pre-flip gate) -> owner Certified-vs-D1 -> 65D flip DEFN -> YY5 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: rebuild, relink, run candidate, change product/tests/fixtures/selectors, add a caller or option field, relax require* flags, change dispatch/veto/phi/budget/admission/validator, decide tier, promote CP3/497/D0/H4/V5. No N3, strip, reordering or count contract.
```
- **Turn sequence (superseded 2026-12-01 by the TB-REV-208 adversarial review; from the ORIENTATION reference correction):**
  1. CB-245 COMPLETE: compile PASS and documentation audit 0 errors / 0 warnings. [CB-245 build](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb245).
  2. CB-246 COMPLETE: serial-vs-parallel (XX2), compile PASS, no runtime. [CB-246 build](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb246). CB-247 COMPLETE: slack ≤ 10× assertions (XX3), compile PASS, no runtime. [CB-247 build](.agents/Directional/Architecture_M6_CP3_CB247_P13_Fill_Slack_Assertions_Code_Build_Record_20261201.md).
  3. TB-EXEC-208 COMPLETE: 1093/1093 PASS; CE4 FAIL. TB-REV-208 independently classifies four merged-stream differences; CE4 RED retained, UU3 open. `M6-CP3-DEFN-P13-STREAM-OUTPUT-EVIDENCE` NEXT after the final review beacon.
  4. Owner Certified-vs-D1 decision (any time).
  5. DEFN 65D (SA3/AC2 summed admissions; option-off, 27-row timing, flip after UU3).
  6. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-12-01 by the TB-REV-208 adversarial review): M6-CP3-DEFN-P13-STREAM-OUTPUT-EVIDENCE
Owner: Review/DEFN only; runtime-free, tier-neutral. Authority: Architecture_M6_CP3_TB_REV_208_Component_Output_Equality_Independent_Review_20261201.md, Recommendation; historical CE1–CE4 remain unchanged.
Do: freeze prospective separate stdout/stderr capture and strict independent per-stream comparison (N1/N2 only; exact predeclared baseline fragment-record removal; zero candidate fragment tokens). Define immutable baseline/candidate package evidence, required selector/ledger/receipt hashes, capture boundaries, independent negative controls and STOP conditions. No retrospective waiver or promotion of TB208. Both package identities must be verified; do not assume availability. Full semantic stage equality remains open; decide its remaining proof obligations separately, not by adding unrelated product changes to the capture experiment.
Then: only the bounded harness correction and immutable-artifact re-execution authorized by that definition; owner Certified-vs-D1 (any time); 65D remains conditional on UU3 disposition; O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch carried, not authorized now.
Do not: execute project binaries, rebuild, implement harness/product/test changes, change the frozen comparator or historical gate, decide the tier, wire admission, change phi weights/solver, change dispatch/veto, A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken validator/tests, promote CP3/497/D0/H4/V5, or grant gate credit without independent acceptance.
```
- **Turn sequence (superseded 2026-12-01 by the ORIENTATION reference correction; from the component output equality DEFN):**
  1. `M6-CP3-CB-245-P13-FRAGMENT-DIAGNOSTICS-GATE` (NEXT, closeout only): compile gate PASS; inherited documentation audit error unresolved. [CB-245 build](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb245).
  2. CB-246 (serial-vs-parallel equality, XX2) → CB-247 (slack ≤ 10×, XX3); each compile-only.
  3. TB-EXEC-208 (1093 rows; candidate N3 tolerance zero) → TB-REV-208 (closes UU3 if green).
  4. Owner Certified-vs-D1 decision (any time).
  5. DEFN 65D (SA3/AC2 summed admissions; option-off, 27-row timing, flip after UU3).
  6. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-12-01 by the ORIENTATION reference correction): M6-CP3-CB-245-P13-FRAGMENT-DIAGNOSTICS-GATE
Owner: CB-245 closeout only. Frozen source diff applied and eight GMP/GMPXX targets compiled; runtimeExecution=false. Candidate 15449199463, source eed5f559947bc631a89c36b5c8b336c7ba546770. Do not reapply or rebuild. Resolve inherited ORIENTATION documentation audit error (48955 bytes, budget 24000) with owner-authorized preservation-safe remediation or explicit disposition; do not start CB-246 until formal closeout.
Authority: Architecture_M6_CP3_DEFN_P13_Component_Output_Equality_20261201.md CE1-CE4; gates/Architecture_M6_CP3_CB245_CB246_CB247_TB208_Component_Output_Equality_Exact_Manifest.md.
  Diff Architecture_M6_CP3_CB245_P13_Fragment_Diagnostics_Gate_Exact.diff SHA-256 d7d6e7ffe1e3b4f71036d3c63c90b87998589247a6025d87c6f99cedcda7aa97 (4831 B, +87/-1; src/geometry/GlobalTopologyPlan.cpp aa99cabe->65cc7c25, tests/SurfaceCellsPhase10Tests.cpp 3511a7a6->4c872ad1). STOP on hash/path/patch/compile mismatch; do not adapt.
Then: CB-246 (diff e40a2a279e064020f9f6dcc0a21b5c910b4df5ab10262c929637e8f7ce041b0c on CB-245; Phase10 4c872ad1->f0daa986; compile only) -> CB-247 (diff 5f46aa7f9ae195705a7702c6d15099cf1a09759d30f8ba5f910aada2e6493c13; tests/SurfaceCellTracingDisplayTests.cpp f8319cbd->692d6db6; compile only) -> TB-EXEC-208 (1093 rows; 1-1091 N1/N2 = TB207 after stripping only complete region_support_projection records from the TB207 baseline; candidate N3 tolerance zero, any M3_CP4AB_FRAGMENT_DIAG text = STOP; receipts 1045/1050/1056/1067/1072/1083-1087 byte-identical; 1092-1093 PASS verbatim) -> TB-REV-208 (closes UU3 if green) -> owner Certified-vs-D1 (any time) -> DEFN 65D (SA3/AC2 summed admissions, option-off, 27-row timing, flip after UU3) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: run tests in CB, change other product code or diagnostics, raise the budget, decide the tier, wire admission into product, change phi weights/solver, change dispatch/veto, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator or any test, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-12-01 by the component output equality DEFN; from the TB-REV-207 adversarial review):**
  1. `M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY` (NEXT, definition only): freeze CB-245, CB-246, CB-247 and the TB-EXEC-208 gate, after the CB-245 consumer census.
  2. CB-245 (gate the ungated write, XX1) → CB-246 (row 1091, XX2) → CB-247 (ratio ≤ 10, XX3); each compile-only.
  3. TB-EXEC-208 → TB-REV-208 (closes UU3 if green).
  4. Owner Certified-vs-D1 decision (any time).
  5. DEFN 65D (SA3/AC2 summed admissions; option-off, 27-row timing, flip after UU3).
  6. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-12-01 by the component output equality DEFN): M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY
Owner: Review/DEFN only, runtime-free, tier-neutral. Freeze three exact diffs + one gate; no build/run; no product/test bytes on the branch.
Authority: Architecture_M6_CP3_TB_REV_207_Adversarial_Review_20261201.md XX1-XX3 (amends TB-REV-207 successor scope); TB-REV-207 UU3/WW3.
Define:
  CB-245 (product, one guard + test): gate GlobalTopologyPlan.cpp:1900 region_support_projection emission (called :2240-2241, literal true at :2589) behind the existing fragment diagnostics switch (:141-144/:2539) like siblings :1500/:1657/:1674/:1789/:1812/:1864; new test captures stderr around a component plan build with DIRECTIONAL_CP4AB_FRAGMENT_DIAGNOSTICS unset and asserts no M3_CP4AB_FRAGMENT_DIAG text. First census every consumer of that text (tests, harness, comparators, receipts); STOP if any gate row depends on it.
  CB-246 (tests only): row 1091 requires both serial and parallel runs produced; complete equality incl. bitwise doubles (signed zero) and lineage/stitch structs; negative-sensitivity witness (perturbed copy compares unequal).
  CB-247 (tests only): row 1087 asserts every printed demand/actual ratio <= 10.
  TB-EXEC-208 gate: rows 1-1091 retained + new rows; RR4 unique; baseline comparison strips only complete region_support_projection records from TB207; candidate N3 tolerance zero.
Then: CB-245 -> CB-246 -> CB-247 (compile only each) -> TB-EXEC-208 -> TB-REV-208 (closes UU3 if green) -> owner Certified-vs-D1 (any time) -> DEFN 65D (SA3/AC2 summed admissions, option-off, 27-row timing, flip after UU3) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: change other product code or diagnostics, raise the budget, decide the tier, wire admission into product, change phi weights/solver, change dispatch/veto, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator or any test, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-12-01 by the TB-REV-207 adversarial review; from the admission capacity DEFN):**
  1. `M6-CP3-CB-243-P13-STAGED-FILL-CAPACITY` (COMPLETE, compile only; [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-208-folded-cb243)): two-stage fill admission; tests updated and added.
  2. `M6-CP3-CB-244-P13-SERIAL-PARALLEL-COMPONENT-EQUALITY` (COMPLETE, compile only; [record](.agents/Directional/Architecture_M6_CP3_CB244_P13_Serial_Parallel_Component_Equality_Code_Build_Record_20261201.md)): tests only, UU3. TB-EXEC-207 COMPLETE (1091/1091 execution PASS; membership 1172); TB-REV-207 accepts the frozen gate; UU3 full equality remains open.
  3. `M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY` (NEXT, definition only); then its frozen CB/TB/REV. Owner Certified-vs-D1 decision (any time); Certified: φ positive weights + WW2 DEFN; D1: misses and WW2 named in 65D.
  4. DEFN 65D per-disc dispatch (carries AC2): three summed admissions against one budget; option-off, 27-row timing, flip after UU3 is closed.
  5. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-12-01 by the TB-REV-207 adversarial review): M6-CP3-DEFN-P13-COMPONENT-OUTPUT-EQUALITY
Owner: Review/DEFN only, runtime-free, tier-neutral; no successor work in TB-REV-207.
Authority: Architecture_M6_CP3_TB_REV_207_Fill_Capacity_Component_Order_Independent_Review_20261201.md, finding UU3/WW3; AC3 correction in Architecture_M6_CP3_DEFN_P13_Admission_Capacity_Component_Order_20261130.md.
Define: freeze a tests-only exact diff and independent artifact-only gate. Require both serial and parallel runs to produce nonempty meshes and both components to reach the required nonempty semantic stage products; assert requested/used worker counts 1/2, compare complete ordered output including stitch identity values and semantically consumed stage products, exclude timing/diagnostic emission, and publish exact reach/coverage receipts. Compare typed rejection fields separately on a valid negative witness if retained. Prove the comparison detects a changed omitted identity. No new producer code, no fixture-specific bypass, no removal of guards; stop if positive reach fails, a semantic difference occurs, a field remains unclassified or a receipt/selector identity differs. Preserve 1091-row gate prefix and RR4 uniqueness; freeze CB/TB-EXEC/TB-REV separately.
Then: owner Certified-vs-D1 (any time; Certified: positive φ weights + WW2 DEFN; D1: name misses and WW2 in 65D) -> DEFN 65D (AC2/SA3/UU1/HH2: admit three stages against one budget before dependent allocations, account for admission scratch, option-off, 27-row timing, flip only after UU3 independently closes) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: decide tier, wire admission, raise budget, change product/fixture/selector/harness/workflow bytes, alter φ weights/solver, dispatch/veto, A3 counts/breakpoints, corner ownership, slivers, B1/fallback or validators, or promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by the admission capacity DEFN; from the TB-REV-206 successor determination):**
  1. `M6-CP3-DEFN-P13-ADMISSION-CAPACITY-COMPONENT-ORDER` (NEXT): narrow exact-diff CBs: (a) WW1 staged fill demand; (b) WW3/UU3 tests-only serial-vs-parallel output equality; TB-EXEC-207 (RR4); TB-REV-207.
  2. Owner Certified-vs-D1 decision (any time). Certified: DEFN for φ positive weights + WW2. D1: misses and WW2 named in 65D.
  3. DEFN 65D per-disc dispatch (carries SA3): option-off, 27-row timing, flip after UU3 is closed.
  4. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by the admission capacity DEFN): M6-CP3-DEFN-P13-ADMISSION-CAPACITY-COMPONENT-ORDER
Owner: Review/DEFN only, runtime-free. Freeze narrow exact diffs and one TB-EXEC-207 manifest; no build/run, no product/test/selector byte change on the branch.
Authority: Architecture_M6_CP3_TB_REV_206_Successor_Determination_20261130.md WW1-WW3; Architecture_M6_CP3_DEFN_P13_Staged_Resource_Admission_20261130.md SA1-SA3.
Define: (a) WW1 staged fill demand: fragment stage from F/P; triangulation stage from the built fragments' actual ring sizes + B before triangulation allocates; every coefficient file:line-justified; stated slack target; demand/actual receipts on sphere and Vase; typed-refusal witnesses; no budget change. (b) WW3/UU3 tests-only: product outputs identical under serial vs parallel component execution on the row-164/176 fixture (diagnostic stderr excluded). TB-EXEC-207 manifest asserts RR4 uniqueness.
Then: CBs -> TB-EXEC-207 -> TB-REV-207 -> owner Certified-vs-D1 (any time; Certified: DEFN φ positive weights + WW2 | D1: misses + WW2 named in 65D) -> DEFN 65D (SA3 summed admissions, option-off, 27-row timing, flip after UU3 closed) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: decide the tier, change φ weights or solver, raise the budget, wire admission into product, change dispatch/veto, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by the TB-REV-206 successor determination; from the staged resource admission DEFN):**
  1. `M6-CP3-CB-242-P13-STAGED-RESOURCE-ADMISSION` (COMPLETE, compile only; formal closeout via STATUS): admission function and three witnesses, unwired. [Build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-207-folded-cb242); candidate `15403395363`.
  2. `M6-CP3-TB-EXEC-206` (execution PASS, 1089/1089; formal closeout via STATUS) → `M6-CP3-TB-REV-206` (accepted, runtime-free).
  3. Owner Certified-vs-D1 decision (any time). Certified: DEFN for φ positive weights. D1: misses named in 65D.
  4. DEFN 65D per-disc dispatch (carries SA3): option-off, 27-row timing, REV, flip after UU3.
  5. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by the TB-REV-206 successor determination): UNKNOWN
Owner: project owner. Owner decision required: Certified (D0) before production activation, or permission to evaluate QualityRelaxed (D1) only after independent verification of DESIGN §2.1 items 1–9 and measurement of each item-10 miss. No canonical successor ID is frozen until the owner decides. Certified: freeze a product positive mean-value weight DEFN under the exact certificate; D1: name the 11 measured misses in 65D. Then 65D carries SA3/UU1/HH2 (fill admission before fragments, aggregate before disc, sum both against one global budget, typed refusals); option-off, 27-row timing, independent review, flip after UU3. O53/HH1 → GG3 → Vase → O50 → O41/switch. Do not start successor work.
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_206_Staged_Fill_Resource_Admission_Independent_Review_20261130.md; staged resource admission DEFN SA1–SA3; TB-REV-205 QD1–QD3.
Do not: change product/test/fixture/selector/harness/workflow, wire admission, raise budget, decide tier, change φ weights, dispatch/veto, A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken validator, or promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by the staged resource admission DEFN; from the TB-REV-205 successor determination):**
  1. `M6-CP3-DEFN-P13-STAGED-RESOURCE-ADMISSION` (NEXT, tier-neutral): its CBs (admission function and witnesses, unwired; then pipeline wiring; then the `embeds` flag), then TB-EXEC-206, then TB-REV-206.
  2. Owner Certified-vs-D1 decision (any time before step 3). Certified: DEFN for the φ positive-weight mechanism → CB → TB → REV. D1: the 11 misses are named in 65D.
  3. DEFN 65D per-disc dispatch: option-off, 27-row timing, REV, flip; UU3 resolved before the flip.
  4. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by the staged resource admission DEFN): M6-CP3-DEFN-P13-STAGED-RESOURCE-ADMISSION
Owner: Review/DEFN only, runtime-free. Freeze exact diffs and one TB-EXEC-206 manifest; no build/run, no product/test/selector byte change on the branch.
Authority: Architecture_M6_CP3_TB_REV_205_Successor_Determination_20261130.md; Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md UU1; TB-REV-205 carried UU1/HH2 + embeds.
Define: (a) fill-stage admission from plan/A3 data before fill-fragment/triangulation allocation; (b) aggregate admission after triangulation, before disc/map/support/assembly; (c) actual embeds flag (QuadAssemblyResourceAdmission.cpp:167 vs FourSidedDiscQuadrangulation.cpp:351) or documented upper bound; (d) typed-refusal witness per stage; (e) admitted demand == exact size on sphere. Split into narrow exact-diff CBs: admission function + witnesses (unwired) -> pipeline wiring -> embeds flag. TB-EXEC-206 manifest asserts RR4 uniqueness.
Then: CBs -> TB-EXEC-206 -> TB-REV-206 -> owner Certified-vs-D1 (Certified: DEFN product φ positive mean-value weights under exact certificate | D1: 11 misses named in 65D) -> DEFN 65D option-off, 27-row timing, flip after UU3 -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: decide the tier, change φ weights before the owner decides, change dispatch/veto, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by the TB-REV-205 successor determination; from the sphere quality diagnosis DEFN):**
  1. `M6-CP3-CB-240-P13-SPHERE-QUALITY-DIAGNOSIS` (COMPLETE, compile only; `f4dbd2e6…6431`; [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-205-folded-cb240)).
  2. `M6-CP3-CB-241-P13-POSITIVE-WEIGHT-COUNTERFACTUAL` (COMPLETE, compile only; `3cf879a2…3788`; [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-206-folded-cb241)).
  3. `M6-CP3-TB-EXEC-205` (execution PASS, 1086/1086; formal closeout via STATUS) → `M6-CP3-TB-REV-205` (independent test gate accepted; formal closeout via STATUS) → owner's Certified-vs-D1 decision.
  4. If Certified: quality-mechanism DEFN. If D1: name item-10 misses; verify items 1–9 in 65D.
  5. DEFN P13 staged resource admission (UU1/HH2) → CB → TB → REV.
  6. DEFN 65D per-disc dispatch: option-off, 27-row timing, REV, flip; UU3 resolved before the flip.
  7. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by the TB-REV-205 successor determination): UNKNOWN
Owner: project owner. Owner decision required: Certified (D0) before production activation, or permission to evaluate QualityRelaxed (D1) only after independent verification of DESIGN §2.1 items 1–9 and measurement of each item-10 miss. No canonical successor ID is frozen until the owner decides. If Certified: freeze a quality-mechanism DEFN under the exact certificate; if D1: name measured misses in 65D. Then UU1/HH2 staged admission, 65D option-off and flip (UU3 before flip), O53/HH1, GG3, Vase, O50 and O41/switch. Do not start successor work.
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_205_Sphere_Quality_Diagnosis_Independent_Review_20261130.md; QD1–QD3.
Do not: change product code, weaken the validator, decide the tier without owner, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by the sphere quality diagnosis DEFN; from the TB-REV-204 successor determination):**
  1. `M6-CP3-DEFN-P13-SPHERE-QUALITY-DIAGNOSIS` (NEXT, tier-neutral): freeze the tests-only diagnostic CB(s) and one TB-EXEC-205 manifest. Record: [successor determination](Architecture_M6_CP3_TB_REV_204_Successor_Determination_20261130.md).
  2. Diagnostic CB(s) → TB-EXEC-205 → TB-REV-205 → owner's Certified-vs-D1 decision with the evidence.
  3. If Certified: quality-mechanism DEFN under the exact certificate → CB → TB → REV. If D1: name each item-10 miss; verify items 1–9 inside 65D.
  4. DEFN P13 staged resource admission (UU1/HH2, tier-neutral) → CB → TB → REV.
  5. DEFN 65D per-disc dispatch: option-off, 27-row timing, REV, flip; UU3 determinism resolved before the flip.
  6. O53/HH1 → GG3 → Vase → O50 → O41/switch.

```text
NEXT_TURN (superseded 2026-11-30 by the sphere quality diagnosis DEFN): M6-CP3-DEFN-P13-SPHERE-QUALITY-DIAGNOSIS
Owner: Review/definition only, runtime-free. Freeze exact tests-only diffs + one TB-EXEC-205 manifest; no build/run. Tier-neutral: owner Certified-vs-D1 decision is PENDING and must not be pre-empted.
Authority: TB-REV-204 independent review (row 1083 census: quad hits 2367 r1, 6338 r7; pairs 2337/2397, 2338/2397 r1; 6154/6269, 6264/6269, 6266/6271, 6270/6271 r7; opposed normal 6338 r7); TB-REV-202 adv RR3; DEFN Sphere Quality Census QC1; DESIGN §2.1 item 10, §4.9.
Question to answer with evidence: are the 11 implicated faces caused by uniform-weight phi compression in regions 1 and 7?
Freeze: one tests-only diagnostic CB that, for each implicated face, prints its region-local quad(s) via origins, its phi (square-map) image quad signed area/min angle/area ratio to region median, its 3D quad area/edge lengths/non-planarity, and per-region phi image area-ratio distribution for all 8 regions; assert only non-vacuity (all 11 faces bound to region-local quads). Falsifier stated in advance: if implicated faces are not in their region's compression tail, the uniform-weight hypothesis is rejected. Determine statically whether a positive-weight (e.g. mean-value) phi counterfactual is reachable test-only without product change; if reachable, freeze it as a separate tests-only CB with census receipt; if not, record why and do not change product code.
Gate: extend 1084-row TSV 3c9d18ef...43cc by appended rows only; assert identity uniqueness (RR4).
Do not: change product code, weaken the validator, decide the tier, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by the successor determination; from the sphere quality census DEFN):**
  1. `M6-CP3-CB-238-P13-SPHERE-QUALITY-CENSUS` (compile verified; [CB-238 build](.agents/Directional/Architecture_M6_CP3_CB238_P13_Sphere_Quality_Census_Code_Build_Record_20261130.md)).
  2. `M6-CP3-CB-239-P13-REGION-DRAFT-DETERMINISM` (compile verified; [CB-239 build](.agents/Directional/Architecture_M6_CP3_CB239_P13_Region_Draft_Determinism_Code_Build_Record_20261130.md); `f2ba0c6f…8c3`).
  3. TB-EXEC-204 (execution PASS, 1084 rows; prior rows equal; receipts recorded) → TB-REV-204 (independent test gate accepted; no production/tier decision).
  4. Owner's Certified-vs-D1 question with the exhaustive census; optional quality-mechanism DEFN under the exact certificate only if required (RR3).
  5. DEFN 65D per-disc dispatch: UU1 staged admission and `embeds`; 27-row timing; option-off, then flip.
  6. O53/HH1 → GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by the successor determination): UNKNOWN — STOP
Owner: project owner decides Certified-before-activation versus permission to evaluate QualityRelaxed under DESIGN §2.1 items 1–9. TB-REV-205 accepted the frozen 1086-row test gate only. No new turn before the owner decision and a canonical successor are recorded.
Then: owner Certified-vs-D1 decision -> (optional quality-mechanism DEFN) -> DEFN 65D (UU1/HH2 staged admission + embeds flag, 27-row timing; option-off then flip) -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: rebuild, run project binaries, change product/test/fixture/selector/harness/workflow, weaken the validator, decide the tier, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by the sphere quality census DEFN; from TB-REV-203R adv.):**
  1. `M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS` (NEXT, definition only): freeze CB-238 (exhaustive census, UU2), CB-239 (region-draft determinism, UU3) and one TB-EXEC-204 manifest (RR4).
  2. CB-238 → CB-239 → TB-EXEC-204 → TB-REV-204 → owner's Certified-vs-D1 question with the exhaustive census.
  3. Optional quality-mechanism DEFN under the exact certificate, only if the owner's answer requires it (RR3).
  4. DEFN 65D per-disc dispatch: staged fill-stage admission from plan data, then aggregate before downstream allocation, with the `embeds` flag (UU1); option-off, then flip; 27-row timing.
  5. DEFN four-sided domain completion (O53, HH1) → CB → TB → REV.
  6. GG3 → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by the sphere quality census DEFN): M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS
Owner: Review/definition only, runtime-free. Freeze exact diffs; no build/run.
Authority: TB-REV-203R independent review + adversarial review UU1-UU3 (Architecture_M6_CP3_TB_REV_203R_Adversarial_Review_20261130.md); TB-REV-202 adv RR3; DESIGN §2.1 items 8 and 10.
Freeze:
  CB-238 exhaustive sphere quality census (tests-only): all non-adjacent face pairs via validator triangles_intersect3 + every face via quad_self_intersects at validator tolerance; print every offending face/pair, reporting predicate, regions via complex.vertices[id].origins; opposing-normal faces with regions. Receipt only, no tier assertion; non-vacuity: census must reproduce the validator's own findings face-for-face. No validator/product change.
  CB-239 region-draft determinism diagnostic (tests-only): one of rows 164/172/174/176/179 (producer_tests feature-rail); documented input-order permutation; assert identical region ids and boundaries; failure = product defect, recorded not adapted.
  One TB-EXEC-204 manifest; assert all gate identities unique (RR4).
Then: CB-238 -> CB-239 -> TB-EXEC-204 -> TB-REV-204 -> owner Certified-vs-D1 question with exhaustive census -> (optional quality-mechanism DEFN) -> DEFN 65D per-disc dispatch incl. UU1 staged admission (fill-stage admission from plan data, aggregate before downstream allocation, embeds flag) + 27-row timing; option-off then flip -> O53/HH1 -> GG3 -> Vase -> O50 -> O41/switch.
Do not: change product code, weaken the validator, decide the tier, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by TB-REV-203R adv.; from TB-REV-203 adv.):**
  1. `M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS` (COMPLETE, compile only): [build record](.agents/Directional/Architecture_M6_CP3_CB237_P13_Resource_Overflow_Witness_Code_Build_Record_20261130.md); exact patch and eight targets verified, no runtime.
  2. TB-EXEC-203R (COMPLETE, 1082/1082; 1081 unchanged and five receipts equal; row1080 PASS) → TB-REV-203R (COMPLETE, independent 1082-row gate acceptance; SS1 discharged).
  3. `M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS` (NEXT): diagnostic CB; owner's Certified-vs-D1 question.
  4. DEFN 65D per-disc dispatch: option-off, then flip; aggregate admission before any dependent allocation; per-row timing on the 27 sphere rows.
  5. DEFN four-sided domain completion (O53, HH1) → CB → TB → REV.
  6. GG3 rail/cut corners, chained seams and spans → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by TB-REV-203R adv.): M6-CP3-DEFN-P13-SPHERE-QUALITY-CENSUS
Owner: Definition only, no build or runtime. OO4/RR3 sphere quality census.
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_203R_Resource_Overflow_Witness_Independent_Review_20261130.md; .agents/Directional/Architecture_M6_CP3_TB_REV_203_Adversarial_Review_20261130.md (turn sequence step 3); DESIGN.md §2.1 item 10; pinned TB203R result 15352096042, row 1072 and the TB202R assembly authority.
Define a bounded diagnostic CB/TB/REV census: identify the offending face pairs and regions and whether the intra-face or inter-face predicate reported them. Classify each issue under DESIGN §2.1 item 10. Preserve the exact pinned sphere topology and provenance. STOP if evidence cannot bind an issue to an exact face/pair and region, a classification would require changing a predicate, or the owner decision is needed. Ask the owner the Certified-vs-D1 question after the census; do not decide it by inference.
Then: DEFN 65D per-disc dispatch (option-off, then flip; aggregate admission before any dependent allocation; per-row timing on 27 sphere rows) -> DEFN four-sided domain completion (O53/HH1) -> GG3 rail/cut corners + chained seams/spans -> Vase -> O50 -> O41/switch.
Do not: change product/test/fixture/selector/harness/workflow during DEFN, wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken validator, change dispatch/veto, or promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-30 by TB-REV-203 adv.; from the A4 production readiness hardening DEFN):**
  1. `M6-CP3-CB-234-P13-EXACTLY-ONCE-CONSUMPTION` (COMPLETE, compile-only): exact diff `2bba6da2…7106`, eight GMP/GMPXX targets, source `c66c5e0e07a4ef8855a15c18843e18cede6fa3af`, candidate `15332649954`. [Build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-203-folded-cb234). TB203 guards 1073–1077 PASS; TB-REV-203 confirms pinned witness credit. Exact span binding and GG3 remain carried.
  2. `M6-CP3-CB-235-P13-SOURCE-ROW-PERMUTATION-DETERMINISM` (COMPLETE, tests-only compile): source `15c61a277f21d3aa881f3125f887a7536bf7f220`, candidate `15334186732`. [Build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-203-folded-cb235). TB203 row 1078 PASS; TB-REV-203 confirms the pinned permutation only.
  3. `M6-CP3-CB-236-P13-AGGREGATE-RESOURCE-ADMISSION` (COMPLETE, compile-only): source `e52f327cff10df2b1d5f58705e6fc556259ab375`, candidate `15335445782`. [Build record](.agents/Directional/Architecture_M6_CP3_CB236_P13_Aggregate_Resource_Admission_Code_Build_Record_20261129.md). TB203 rows 1079–1082 PASS; TB-REV-203 withholds HR3/HH2 and expanded gate credit because row 1080 does not reach the product guard.
  4. TB-EXEC-203 (COMPLETE, 1082/1082 PASS; 1072 inherited and five receipts unchanged; row 1078 PASS) → `M6-CP3-TB-REV-203` (SS1, expanded credit withheld).
  4a. `M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS` (NEXT after review closes; tests-only compile, corrected gate and independent review).
  5. Sphere quality census (OO4/RR3): diagnostic CB; owner's Certified-vs-D1 question.
  6. DEFN 65D per-disc dispatch: option-off CB → TB → REV → flip.
  7. DEFN four-sided domain completion (O53, HH1) → CB → TB → REV.
  8. GG3 rail/cut corners, chained seams and chained-span consumption.
  9. Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-30 by TB-REV-203 adv.): M6-CP3-CB-237-P13-RESOURCE-OVERFLOW-WITNESS
Conditional on TB-REV-203 COMPLETE. See .agents/Directional/Architecture_M6_CP3_TB_REV_203_Production_Readiness_Independent_Review_20261130.md for exact scope and falsifiers. Correct row1080 witness only; no product, selector or other test edits. Compile/package only. Then corrected artifact-only 1082-row gate and independent review before OO4 census. Preserve prior production restrictions.
```
- **Turn sequence (superseded 2026-11-29 by the A4 production readiness hardening DEFN; from TB-REV-202 adv.):**
  1. `M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING` (NEXT, narrowed by RR1–RR2): freeze CB-234 (exactly-once consumption), CB-235 (determinism witness), CB-236 (aggregate admission) and the TB-EXEC-203 manifest.
  2. CB-234 → CB-235 → CB-236 → TB-EXEC-203 → TB-REV-203.
  3. DEFN sphere quality census (OO4/RR3) → diagnostic CB → TB → REV.
  4. DEFN 65D per-disc dispatch → option-off CB → TB → REV → flip.
  5. DEFN four-sided domain completion (O53, HH1) → CB → TB → REV.
  6. Rail/cut corners and chained seams (GG3) → Vase → O50 → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by the A4 production readiness hardening DEFN): M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence. Sphere-pinned witnesses; no production caller.
Authority: TB-REV-202 independent review + TB-REV-202 adversarial review RR1-RR4; DEFN A4 sphere assembly SA1-SA4; DEFN reciprocal trace intervals RT1-RT3; TB-REV-201 PP1; DESIGN §2.1 items 5, 8, 9; §5.1.
Freeze three narrow compile-only CBs + one shared TB (gate identities asserted unique):
  CB-234 exactly-once consumption (§2.1 item 5): PP1 seam inventory derived independently from A2b region walks (witnesses: omitted-both schedules, wrong owner, under-consumption); exact-once origin inventory in the assembly (each region-local vertex in exactly one global class; witness: duplicate+omission with equal totals); InconsistentOrientation refusal witness.
  CB-235 determinism (§2.1 item 8; RR1), test-only: re-run the sphere path on a permuted source-face row order; require the assembled complex identical up to canonical identity (exact vertex points, quad set, seam classes). A failure is a product defect: record, do not adapt.
  CB-236 resource admission (§2.1 item 9; HH2): one checked aggregate size/memory admission before allocation across quadrangulation, embedding, square map, quad support and assembly; typed refusal; WorkLimitExceeded witnesses mid-run incl. mid-assembly.
STOP on: missing independent authority, a certificate that could accept an omitted/duplicate/wrong occurrence, an unadmitted loop or allocation, or a non-discriminating witness.
Then: CB-234 -> CB-235 -> CB-236 -> TB-EXEC-203 -> TB-REV-203 -> DEFN sphere quality census (OO4/RR3; diagnostic CB; owner Certified-vs-D1 question) -> DEFN 65D per-disc dispatch (option-off, then flip) -> DEFN four-sided domain completion (O53/HH1) -> rail/cut corners + chained seams (GG3) -> Vase -> O50 -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken the validator, change dispatch/veto, promote CP3/497/D0/H4/V5.
```
- **Turn sequence (superseded 2026-11-29 by TB-REV-202 adv.; from the TB-REV-202 independent review):**
  1. `M6-CP3-CB-232-P13-EXACT-SPHERE-ASSEMBLY` (COMPLETE, compile only): exact diff and eight GMP/GMPXX targets verified; [CB-232 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb202-folded-cb232).
  2. `M6-CP3-CB-233-P13-SPHERE-GEOMETRY-AND-VALIDATION` (COMPLETE, compile only): [CB-233 record](.agents/Directional/Architecture_M6_CP3_CB233_P13_Sphere_Geometry_And_Validation_Code_Build_Record_20261129.md). TB-EXEC-202 INVALID (duplicate identities); `M6-CP3-CB-233R-TB202-GATE-IDENTITIES` identity correction verified ([M6-CP3-CB-233R-TB202-GATE-IDENTITIES record](.agents/Directional/Architecture_M6_CP3_CB233R_TB202_Gate_Identity_Correction_Record_20261129.md)); `M6-CP3-TB-EXEC-202R` (1072/1072 PASS, OO3 row 1063 passes; [report](.agents/Directional/Architecture_M6_CP3_TB202R_Sphere_Assembly_Execution_Report_20261129.md)); `M6-CP3-TB-REV-202` (accepted pinned gate; [TB-REV-202](.agents/Directional/Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md)). OO4 geometry observations remain open.
  3. `M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING` (NEXT; HH2; PP1; assembly witnesses) → CB → TB → REV.
  4. Sphere quality census (OO4).
  5. DEFN 65D per-disc dispatch (QQ4): staged option-off CB → TB → REV → flip DEFN → CB → TB → REV.
  6. DEFN four-sided domain completion (O53, HH1) → CB → TB → REV.
  7. Rail/cut corners and chained seams (GG3).
  8. Vase → O50 duplicate retirement → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by TB-REV-202 adv.): M6-CP3-DEFN-P13-A4-PRODUCTION-READINESS-HARDENING
Owner: Definition only, runtime-free. Freeze checked aggregate size/work/memory admission across all four stages (HH2), independent expected region/walk/span/orientation inventory and exact side consumption (PP1), exact-once origin inventory, and discriminating assembly refusal witnesses for `WorkLimitExceeded` and `InconsistentOrientation`. STOP if independent expected authority is unavailable, an omitted/wrong/duplicate occurrence could receive a certificate, any loop/allocation lacks checked global admission, or a refusal witness cannot discriminate its named failure. Preserve all accepted and deferred identities. No implementation, build or runtime in this definition turn.
Authority: Architecture_M6_CP3_TB_REV_202_Sphere_Assembly_Independent_Review_20261129.md; TB-REV-201 adv. QQ1–QQ4; HH2/PP1; DESIGN §2.1 and A5–A8; candidate 15320109925, source a5f9312bd34449958a3bc7002683d94eca65e8bd, executor 38599f5938a1469f68dfb6952c2daafb530d844d; corrected gate bf77e4e0a1229c6811eea69cb63cedab1488ab2c90152c77b52ea48d4ef8cce7. OO3 accepted on pinned sphere; OO4 open.
Then: separate CB → TB → REV of readiness hardening → sphere quality census (OO4) → DEFN 65D per-disc dispatch (option-off, then separate flip) → DEFN four-sided domain completion (O53/HH1) → rail/cut corners + chained seams (GG3) → Vase → O50 → O41/switch.
Do not: change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, weaken validators, change dispatch/veto, promote V5/CP3/497/D0/H4.
```

- **Turn sequence (superseded 2026-11-29 by the A4 sphere assembly DEFN; from TB-REV-201 adv.):**
  1. `M6-CP3-DEFN-P13-A4-SPHERE-ASSEMBLY` (NEXT, re-ordered, QQ1–QQ4): freeze CB-232 (exact sphere assembly with OO3 falsifiers) and CB-233 (A7/A8, inversion as a receipt), plus one TB-EXEC-202 manifest. Pure, sphere only.
  2. CB-232 → CB-233 → TB-EXEC-202 → TB-REV-202.
  3. DEFN production-readiness hardening (HH2 aggregate budget; PP1 seam inventory) → CB → TB → REV.
  4. Sphere quality census (OO4).
  5. DEFN 65D per-disc dispatch (QQ4): staged option-off CB → TB → REV → flip DEFN → CB → TB → REV.
  6. DEFN four-sided domain completion (O53, HH1) → CB → TB → REV.
  7. Rail/cut corners and chained seams (GG3) → Vase → O50 retirement → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by the A4 sphere assembly DEFN): M6-CP3-DEFN-P13-A4-SPHERE-ASSEMBLY (re-ordered by TB-REV-201 adv. QQ1-QQ4)
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence. Sphere only; pure functions; no dispatch/pipeline change.
Authority: TB-REV-201 independent review (PP1) + TB-REV-201 adversarial review QQ1-QQ4; DEFN reciprocal trace intervals RT1-RT3 (CB-230); DEFN A4 region composition RC1-RC4 (CB-229); TB-REV-200 adv. OO3/OO4; DESIGN §2.1, §3 (A5-A8), §8.
Freeze two compile-only CBs + one shared TB:
  CB-232 exact sphere assembly: RegionQuadSupport (8 regions) + CertifiedSeam + plan walk nodes -> one closed quad complex (global vertices with exact support + provenance, consistently oriented quads). Merge ONLY by certified seam pairing (span, j <-> n-j) or walk-node identity at span ends/corners; each identified class must share one canonical ExactSourcePoint (else IdentifiedPointsDiffer); never merge by point equality alone. Typed refusals incl. OpenOrNonManifoldEdge. Tests assert OO3 exactly via independent test-side counters: F=7270, E=14540, V=7272, valence-3=14, valence-5=6, others 4, chi=2, one component; negative witnesses: dropped seam pair -> open edge; tampered seam point -> IdentifiedPointsDiffer; equal-point-only offer not merged.
  CB-233 A7/A8 on the assembled sphere: new ExactSourcePoint -> 3D evaluator (exact dyadic barycentric combination, one rounding, deterministic); run existing validate_pure_quad_completion; assert pure quad / manifold / Euler; RECEIPT (not assertion) for invertedElements and basic geometric measures, classified later by the OO4 census.
STOP on: missing authority, an unmet premise, or an owner decision.
Then: CB-232 -> CB-233 -> TB-EXEC-202 -> TB-REV-202 -> DEFN production-readiness hardening (HH2 aggregate budget; PP1 independent seam inventory) -> sphere quality census (OO4) -> DEFN 65D per-disc dispatch (staged option-off, then flip) -> DEFN four-sided domain completion (O53/HH1) -> rail/cut corners + chained seams (GG3) -> Vase -> O50 -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

- **Turn sequence (superseded by TB-REV-201 adv.; from the reciprocal trace intervals DEFN):**
  1. `M6-CP3-CB-230-P13-SEAM-RECIPROCITY-CERTIFICATE` (COMPLETE, compile only): seam reciprocity certificate, no A2b write (RT1).
  2. `M6-CP3-CB-231-P13-QUAD-SUPPORT-HARDENING` (COMPLETE, compile only): NN3a and NN4a on RegionQuadSupport (RT2).
  3. TB-EXEC-201 (COMPLETE, 1061/1061 PASS; receipt 1056 recorded) → TB-REV-201 (pinned gate accepted).
  4. `M6-CP3-DEFN-P13-A4-FOUR-SIDED-DOMAIN-COMPLETION` (NEXT after formal closeout; O53, HH1, HH2) → CB → TB → REV.
  5. DEFN sphere region construction with OO3 falsifiers (V7272, E14540, F7270; valence 3×14, 5×6; χ = 2) → CB → TB → REV.
  6. Sphere quality census (OO4).
  7. Rail/cut corners incl. chained seams (GG3) → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by TB-REV-201 adv.): M6-CP3-DEFN-P13-A4-FOUR-SIDED-DOMAIN-COMPLETION
Owner: Definition review only, runtime-free; four-sided disc domain completion (O53, HH1, HH2). Freeze the exact admissible count domain, independent per-tuple oracle, checked arithmetic and total work/memory budget; split later implementation and immutable runtime review into separate turns.
Authority: Architecture_M6_CP3_TB_REV_201_Seam_Reciprocity_Independent_Review_20261129.md; UC1–UC5; O53/HH1/HH2; DESIGN; accepted TB201 1061/1061.
Falsifiers: any even tuple wrongly accepted or refused; incorrect count, boundary occurrence, valence/index, orientation or disc proof; overflow or unbounded allocation instead of typed resource refusal. STOP before CB if a general proof, independent oracle, or checked resource contract is missing.
Then: separate CB/TB/REV; close PP1 and remaining HH2 composition limits before any production caller; sphere region construction (OO3 V7272 E14540 F7270, val3=14 val5=6, chi=2), OO4 quality census, GG3 rail/cut corners and chained seams, Vase, 65D, O41/switch.
Do not: change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, wire production, promote V5/CP3/497/D0/H4. Do not start this successor within TB-REV-201.
```

- **Turn sequence (superseded by the reciprocal trace intervals DEFN; from TB-REV-200 adv.):**
  1. `M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS` (NEXT, re-scoped OO1–OO2): freeze CB-230 (seam reciprocity certificate) and CB-231 (NN3a/NN4a quad support hardening), plus one TB-EXEC-201 manifest. Sphere only.
  2. CB-230 → CB-231 → TB-EXEC-201 → TB-REV-201.
  3. DEFN four-sided domain completion (O53, HH1, HH2) → CB → TB → REV.
  4. DEFN sphere region construction (first production caller) with OO3 falsifiers (V7272, E14540, F7270; valence 3×14, 5×6; χ = 2) → CB → TB → REV.
  5. Sphere quality census (OO4).
  6. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by the reciprocal trace intervals DEFN): M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS (re-scoped by TB-REV-200 adv. OO1-OO2)
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence. Sphere only.
Authority: TB-REV-200 independent review (NN3a/NN4a) + TB-REV-200 adversarial review OO1-OO4; DEFN A4 region composition RC1-RC4; DEFN-65C A4D3; DESIGN §3, §7.4 (D7b), §8 reciprocal relations.
Freeze two compile-only CBs + one shared TB:
  CB-230 seam reciprocity certificate (pure function over A2b plan + A3 RegionBoundarySchedule + CB-229 RegionQuadSupport; no A2b write): for every span shared by two regions, exactly two occurrences, opposite orientation, equal count, CB-229 boundary source points identical in reversed order incl. endpoints, each span consumed exactly per its incidences. Typed refusals MissingReciprocalOccurrence, DuplicateOccurrence, OrientationNotOpposite, CountMismatch, SeamPointMismatch(span, ordinal). Negative witnesses (dropped occurrence, flipped orientation, moved seam point) each show old checks pass and only the new one refuses for its reason.
  CB-231 quad support hardening (RegionQuadSupport only): NN3a typed refusal for >=2 strict-interior hosts even with identical points (shared edge/vertex still valid; witness = duplicated positive triangle); NN4a validate spanCount/ordinal range before enumeration and charge every enumeration/search step (witnesses: inflated spanCount refused; mid-location budget exhaustion refused, not limit-1 early).
STOP on: missing authority, an unmet premise, or an owner decision.
Then: CB-230 -> CB-231 -> TB-EXEC-201 -> TB-REV-201 -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction (OO3: V7272 E14540 F7270, val3=14 val5=6, chi=2) -> sphere quality census (OO4) -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

- **Turn sequence (superseded by TB-REV-200 adv.; from the composition DEFN):**
  1. `M6-CP3-CB-228-P13-REGION-SQUARE-MAP` (COMPLETE, compile only): region square map φ with the NN1 certificate (RC1).
  2. `M6-CP3-CB-229-P13-QUAD-VERTEX-SUPPORT` (COMPLETE, compile only): quad vertex support with NN2/NN3 checks (RC2).
  3. TB-EXEC-200 (execution PASS, 1051/1051; receipts 1045/1050 recorded) → TB-REV-200 (COMPLETE, pinned gate only).
  4. DEFN 65B → CB → TB → REV (II5).
  5. DEFN four-sided domain completion → CB → TB → REV (O53, HH1, HH2).
  6. DEFN sphere region construction (first production caller, from CB-229 output).
  7. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by TB-REV-200 adv.): M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS
Owner: Definition Review only, runtime-free (65B/II5/D9). Define exact reciprocal trace-interval identities across regions, preserving the existing A3 counts and breakpoint source points. Freeze a bounded implementation and independent positive/tamper witnesses; do not implement or execute here.
Authority: DESIGN §3, §4.9, §5.1, §5.2; TODO 65B D9; TB-REV-196 adv. II5; Architecture_M6_CP3_TB_REV_200_Region_Composition_Independent_Review_20261129.md.
Falsifiers: missing reciprocal trace occurrence; a pair with unequal exact interval endpoints or count; incorrect reversal/ordering; acceptance of a mismatched/tampered identity; any changed A3 count or breakpoint or corner ownership. Stop on missing authority or unresolved owner decision. No production wiring or dispatch changes.
Then: CB -> TB -> REV for 65B; domain completion (O53/HH1/HH2, NN3a/NN4a before production) -> sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

- **Turn sequence (superseded by the composition DEFN; from TB-REV-199R adv.):**
  1. `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION` (NEXT, narrowed by NN1–NN5): freeze CB-228 (region map φ) and CB-229 (quad vertex support) as exact diffs, plus the TB-EXEC-200 manifest. Sphere only.
  2. CB-228 → CB-229 → TB-EXEC-200 → TB-REV-200.
  3. DEFN 65B → CB → TB → REV (II5).
  4. DEFN four-sided domain completion → CB → TB → REV (O53, HH1, HH2).
  5. DEFN sphere region construction (first production caller, from CB-229 output).
  6. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by the composition DEFN): M6-CP3-DEFN-P13-A4-REGION-COMPOSITION (narrowed by TB-REV-199R adv. NN1-NN5)
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence. Sphere only (genus_two refused upstream, NoCornerSides).
Authority: TB-REV-199R independent review + TB-REV-199R adversarial review NN1-NN5; DEFN A4 disc embedding ED1-ED4 (CB-222); fill-domain FD1-FD4; fill triangulation TR1-TR3; TB-REV-197/198/199 adv. JJ4, LL3/LL4, MM3/MM4; DESIGN §3, §4.9, §5.1, §5.2.
Freeze two compile-only CBs + one shared TB:
  CB-228 region map phi: LL4 boundary square positions (corners -> square corners; breakpoint j of side k -> j/n_k; other boundary vertices evenly spaced strictly inside their breakpoint interval); exact rational uniform-weight solve for free vertices under an explicit work budget; NN1 certificate (every triangle image strictly CCW, boundary strictly ordered and homeomorphic); typed refusals BoundaryNotHomeomorphic, SingularSystem, ImageNotStrictlyPositive, WorkLimitExceeded; receipt per region (free vertices, min image orientation, denominator bits).
  CB-229 quad vertex support: locate every CB-222 quad vertex in phi's image -> canonical face-barycentric ExactSourcePoint (NN3: identical through every incident triangle; typed refusal for missing/ambiguous); NN2 every boundary/corner quad vertex == breakpoint_source_point(span, ordinal) / corner node point exactly; each vertex located once; determinism; work budget; receipt (quads, vertices, on-edge/on-vertex counts).
STOP on: missing authority, an unmet theorem premise, or an owner decision.
Then: CB-228 -> CB-229 -> TB-EXEC-200 -> TB-REV-200 -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

- **Turn sequence (superseded by TB-REV-199R adv.; from TB-REV-199 adv.):**
  1. `M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS` (COMPLETE, compile only): exact row-1033 correction (MM2); [CB-227 record](.agents/Directional/Architecture_M6_CP3_CB227_P13_Breakpoint_Fraction_Witness_Code_Build_Record_20261129.md).
  2. TB-EXEC-199R (execution COMPLETE, 1041/1041) → TB-REV-199R (independent gate accepted; formal closeout governed by STATUS).
  3. `M6-CP3-DEFN-P13-A4-REGION-COMPOSITION` (NEXT; sphere only, MM4): LL4 boundary positions; exact uniform solve under a budget (JJ4, MM3) → CB → TB → REV.
  4. DEFN 65B → CB → TB → REV.
  5. DEFN four-sided domain completion (O53, HH1, HH2) → CB → TB → REV.
  6. DEFN sphere region construction (first production caller).
  7. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by TB-REV-199R adv.): M6-CP3-DEFN-P13-A4-REGION-COMPOSITION
Owner: Definition/review only; no implementation or runtime. Freeze the exact sphere-only region composition contract and its later CB/TB/REV boundaries. LL4: boundary square corners, j/n_k breakpoints, evenly spaced other boundary vertices within each interval. JJ4/MM3: exact uniform rational solve per region under an explicit work budget. Exact point location must give face-barycentric support for every quad vertex; check orientation of each image triangle and quad. Falsifiers: missing or non-homeomorphic square boundary, dividing edge mapped into boundary, singular or over-budget solve, missing/ambiguous point location (except certified shared support equivalence), nonpositive orientation, or failure on any of the eight pinned sphere regions. Stop on a falsifier. Genus_two is refused upstream; no wider claim (MM4).
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_199R_Breakpoint_Fraction_Witness_Independent_Review_20261129.md; Architecture_M6_CP3_TB_REV_199_Adversarial_Review_20261129.md MM3–MM4; Architecture_M6_CP3_TB_REV_198_Adversarial_Review_20261128.md LL4; Architecture_M6_CP3_TB_REV_197_Adversarial_Review_20261128.md JJ4; DESIGN.md.
Then: separately authorized CB → TB → REV of the composition contract; DEFN 65B → DEFN four-sided domain completion (O53/HH1/HH2) → DEFN sphere region construction → rail/cut corners → Vase → 65D → O41/switch.
Do not: rebuild, edit product/test/fixture/selector/harness/workflow, wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

- **Turn sequence (superseded by TB-REV-199 adv.; from the fill-triangulation DEFN):**
  1. `M6-CP3-CB-225-P13-FILL-DOMAIN-PARTITION-ORACLES` (COMPLETE, compile only; [record](.agents/Directional/Architecture_M6_CP3_CB225_P13_Fill_Domain_Partition_Oracles_Code_Build_Record_20261129.md)): test-only KK1–KK3 oracles and negative witnesses (TR1).
  2. `M6-CP3-CB-226-P13-REGION-FILL-TRIANGULATION` (COMPLETE, compile only; [record](.agents/Directional/Architecture_M6_CP3_CB226_P13_Region_Fill_Triangulation_Code_Build_Record_20261129.md)): exact triangulation and side binding, receipt, typed refusals (TR2).
  3. `M6-CP3-TB-EXEC-199` (execution COMPLETE, valid RED 1040/1041; row1033 reach failure) → `M6-CP3-TB-REV-199` (review adjudicated) → `M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS` (NEXT after closeout). Later steps conditional on corrected gate acceptance.
  4. DEFN region composition (boundary positions LL4; exact uniform solve under a budget, JJ4) → CB → TB → REV.
  5. DEFN 65B → CB → TB → REV.
  6. DEFN four-sided domain completion (O53, HH1, HH2) → CB → TB → REV.
  7. DEFN sphere region construction (first production caller).
  8. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-29 by TB-REV-199 adv.): M6-CP3-CB-227-P13-BREAKPOINT-FRACTION-WITNESS
Owner: Code + Build only, test-only row1033; no runtime. TB199 remains RED. Last accepted TB-REV-198 1030/1030.
Authority: Architecture_M6_CP3_TB_REV_199_Region_Fill_Triangulation_Independent_Review_20261129.md, Recommendation; TR1 correction; immutable TB199 source 2e84ecedd6e23612be1da9af726fbae459522881.
  Preserve exact sphere fraction and interior non-midpoint witness; independently verify topology-to-schedule carrier/ordinal coverage per fixture. Genus edge-only premise must be independently verified, with nonempty edge reach and exact fraction checks. Fail on missing/changed support or unexpected carrier, ordinal or coordinate mismatch. Print fixture, span, carrier, piece, ordinal and fraction. Keep all other tests, fixture, gate/selector/harness, product and build system unchanged. Compile same eight GMP/GMPXX targets only. Stop if premise cannot be proved; no adaptation.
Then: separately authorized artifact-only full 1041 gate, compare inherited rows with TB198 and every other row with TB199 under N1–N3; independent review before composition.
Do not: execute runtime in CB, wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

- **Turn sequence (superseded by the fill-triangulation DEFN; from TB-REV-198 adv.):**
  1. `M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION` (NEXT, narrowed, LL2–LL4): freeze CB-225 (test-only KK1–KK3 oracles and negative witnesses) and CB-226 (exact triangulation and side binding, receipt, typed refusals), plus one TB-EXEC-199 manifest.
  2. CB-225 → CB-226 → TB-EXEC-199 → TB-REV-199.
  3. DEFN region composition (boundary positions LL4; exact uniform solve under a budget, JJ4) → CB → TB → REV.
  4. DEFN 65B → CB → TB → REV.
  5. DEFN four-sided domain completion (O53, HH1, HH2) → CB → TB → REV.
  6. DEFN sphere region construction (first production caller).
  7. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-28 by the fill-triangulation DEFN): M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION (narrowed by TB-REV-198 adv. LL2-LL4)
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence.
Authority: TB-REV-198 independent review (KK1-KK3) + TB-REV-198 adversarial review LL1-LL5; fill-domain DEFN FD1-FD4; DEFN-65C A4D2/A4D3; DEFN A4 disc embedding ED1-ED4; DESIGN §3, §4.9, §5.1, §7.4.
Freeze two compile-only CBs + one shared TB:
  CB-225 (tests only, no product change, existing rows kept): KK1 exact oriented incidence (each interior piece/edge interval once per direction, each face-triangle edge covered once, no ring crossing/overlap); KK2 face-piece fraction = scheduled numerator/denominator incl. a non-midpoint interior ordinal; KK3 counted directed occurrences incl. edge pieces vs planned walk; negative witnesses (duplicate half-ring of equal area; symmetric monotone warp) fail for their intended reason.
  CB-226: exact region triangulation + side binding. Insert each A3 breakpoint once (CB-223 point, region side of its piece); bind each boundary vertex to its logical side and cyclic order (RegionCornerSides), corners to corners; exact ear clipping (fragments simple, not assumed convex); split every interior edge with both ends on one logical side at its exact midpoint; typed refusals incl. DividingEdgeOnOneSide, NoCornerSides, work limit; receipt (both-ends-on-boundary edges same/different side, splits, triangles, free interior vertices per region). No square positions, no map, no production caller.
STOP on: missing authority, an unprovable partition/disc premise, or an owner decision.
Then: CB-225 -> CB-226 -> TB-EXEC-199 -> TB-REV-199 -> DEFN region composition (boundary positions LL4; exact uniform solve, work budget JJ4) -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

  9. Rail/cut corners → Vase → 65D (O50) → O41 and the switch.

```text
NEXT_TURN (superseded 2026-11-28 by TB-REV-198 adv.): M6-CP3-DEFN-P13-A4-DISC-FILL-TRIANGULATION
Owner: Definition only, runtime-free. A4D2 part 3 and A4D3 source-domain triangulation and boundary binding; no composition, production wiring or build.
Authority: Architecture_M6_CP3_TB_REV_198_Region_Fill_Domain_Independent_Review_20261128.md; fill-domain DEFN FD1–FD4; A4D1–A4D5; DESIGN §3, §4.8, §4.9, §5.1, §6.3, §7.4; JJ2–JJ5.
Freeze a bounded CB and independent falsifiers: KK1 exact per-face partition (no overlap, holes or duplicate rings; exact oriented segment incidence and outer triangle coverage); KK2 evaluate each exact face-piece fraction against the scheduled numerator/denominator, including an interior non-midpoint; KK3 compare directed occurrences with multiplicity, bind all edge pieces (slides/rails/cuts) and every A3 breakpoint once, preserve reciprocal order and ownership. Retain orientation, source component/sheet, disk certificate, positive triangles and no triangle with all three vertices on one logical square side (JJ2). Define a typed refusal and checked resource limit. Negative witnesses must fail for the intended reason, including duplicate half-face with equal total area and symmetric monotone wrong interpolation.
STOP on missing source authority, unproved partition/identity/disk premise, missing owner decision, changed A3 count or breakpoint, lost or duplicate occurrence, wrong orientation/sheet or unbounded work. Do not adapt tests to invalid output.
Later only: region composition (exact uniform solve and work budget, JJ4) -> 65B (II5) -> four-sided domain completion (O53/HH1/HH2) -> sphere region construction -> rail/cut corners -> Vase -> 65D (O50) -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```


```text
NEXT_TURN (superseded 2026-11-28 by the fill-domain DEFN): M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN (narrowed by TB-REV-197 adv. JJ2-JJ5)
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence.
Authority: TB-REV-197 independent review + TB-REV-197 adversarial review JJ1-JJ5; DEFN-65C A4D2/A4D3; DEFN A4 disc embedding ED1-ED6; DESIGN §3, §4.8, §4.9, §5.1, §6.3, §7.4 (D7b).
Freeze two compile-only CBs + one shared TB:
  CB-223: one A3-module function ConformityBreakpointLocation -> ExactSourcePoint (face piece: exact barycentric interpolation; edge piece: edge parameter). Falsifiers: ordinals 0/n = span ends; reversal j -> n-j same point (D7b); on-piece; strictly ordered; equals edge_arc_schedule on edge pieces.
  CB-224: exact region fragment polygons from A2a' orbits (ordered exact face-barycentric vertices per (face, orbit)), plus the per-face exact coverage oracle (sum of fragment barycentric areas = face, each > 0) and sphere/genus_two receipts (fragments per region, zero-area/collinear fragments, slide pieces). No triangulation, no map, no production caller.
STOP on: missing authority, an A2a'/A2b product that cannot yield exact fragment vertices, or an owner decision.
Then: CB-223 -> CB-224 -> TB-EXEC-198 -> TB-REV-198 -> DEFN fill-domain triangulation + boundary binding (no single-side triangle) -> DEFN region composition (exact uniform solve, work budget, JJ4) -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4.
```

```text
NEXT_TURN (superseded 2026-11-28 by TB-REV-197 adv.): M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN
Owner: Definition only, runtime-free. A4D2 part 3 (fill domain), not region-to-square composition or production wiring.
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md; Architecture_M6_CP3_DEFN_P13_A4_Disc_Domain_Construction_20261127.md A4D1–A4D5; Architecture_M6_CP3_DEFN_P13_A4_Disc_Embedding_20261128.md ED1–ED4; DESIGN §3, §4.9, §5, §7.4.
Define the region's exact source-attached fragment polygons from the certified A2b disc and A2a′ fragment ownership. Bind every boundary occurrence to the existing A3 breakpoint locations and counts without duplication or recomputation. Define deterministic identity, orientation, complete reciprocal incidence, source component/sheet, exact polygon coverage, disk certificate and typed refusal. Check existing producer and consumer coverage first. Freeze one bounded Code + Build successor and its per-input independent falsifiers, only after the premises and owner are established.
Falsifiers: a missing/duplicate fragment or boundary occurrence, wrong source chart or sheet, changed A3 count/breakpoint, lost hard boundary, incompatible reciprocal incidence, disconnected/non-disk domain, unproved orientation/coverage or unsupported arithmetic. STOP on any missing authority or unresolved normative/owner decision. No local solve or composition decision in this slice; ED4 topology premise, O53/HH1/HH2, ED2 composition and 65B obligations remain carried.
Then only after separate CB/TB/REV: DEFN region composition -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

```text
NEXT_TURN (superseded 2026-11-28 by the A4 embedding DEFN): M6-CP3-DEFN-P13-A4-DISC-EMBEDDING (narrowed by TB-REV-196 adv. II2-II4)
Owner: Definition only, runtime-free. No build/test/runtime; -fsyntax-only is not compile evidence.
Authority: TB-REV-196 independent review (HH1/HH2) + TB-REV-196 adversarial review II1-II5; DESIGN §3 stage table, §4.9, §5.2/§5.3, §16.2; DEFN-65C A4D2; unequal-side DEFN UC1-UC5.
Decide: (II3) which product carries interior vertex source support (A4 RegionCellComplex vs A7), with no second writer; (II4) the embedding theorem (Floater 2003 / Gortler-Gotsman-Thurston 2006), the target polygon, the premise checks (strictly convex corners, strict convex combinations, no same-side chord) and the arithmetic policy (exact solve vs float solve + exact orientation verification + typed refusal).
Freeze ONLY slice 1: a pure function embedding an accepted FourSidedDiscQuadrangulation into a caller-given convex polygon, with exact injectivity verification and typed refusal. No surface, no production caller. Exact diff + CB-222/TB-EXEC-197 manifest + falsifiers.
STOP on: missing DESIGN authority, an unmet theorem premise, or a choice needing owner approval.
Then: CB-222 -> TB-EXEC-197 -> TB-REV-197 -> DEFN fill domain (A4D2 part 3) -> DEFN region composition -> DEFN 65B -> DEFN four-sided domain completion (O53/HH1/HH2) -> DEFN sphere region construction -> rail/cut corners -> Vase -> 65D -> O41/switch.
Do not: wire into production, change A3 counts/breakpoints or corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4.
```

- **Turn sequence (superseded by TB-REV-196 adv.; history):**
  1. `M6-CP3-CB-217-P13-UNIQUE-ARRIVAL-CLASSIFICATION` (COMPLETE, compile only).
  2. `M6-CP3-CB-218-P13-CLAIMED-COTRACE-DELETION` (COMPLETE, compile only).
  3. `M6-CP3-TB-EXEC-193` (COMPLETE, 1013/1013 PASS).
  4. `M6-CP3-TB-REV-193` (COMPLETE, test gate accepted only).
  5. `M6-CP3-DEFN-P13-A2A-COTRACE-DELETION-SWITCH` (COMPLETE; CB-219 frozen).
  6. `M6-CP3-CB-219-P13-COTRACE-DELETION-SWITCH` (COMPLETE, compile only) → `M6-CP3-TB-EXEC-194` (COMPLETE, prediction STOP) → `M6-CP3-TB-REV-194` (COMPLETE, test gate and pinned O51 accepted; D7 exact numeric evidence carried).
  7. `M6-CP3-DEFN-P13-A4-DISC-CORNERS` (COMPLETE; CB-220 frozen).
  8. `M6-CP3-CB-220-P13-REGION-CORNER-SIDES` (COMPLETE, compile only) → 9. TB-EXEC-195 (COMPLETE) → 10. TB-REV-195 (COMPLETE, +adv. GG1–GG4).
  11. `M6-CP3-DEFN-P13-A4-UNEQUAL-SIDE-CONSTRUCTION` (COMPLETE; CB-221 frozen, UC1–UC5).
  12. `M6-CP3-CB-221-P13-FOUR-SIDED-DISC-QUADRANGULATION` (COMPLETE, compile only) → 13. TB-EXEC-196 (COMPLETE, execution PASS) → 14. TB-REV-196 (COMPLETE, test gate and isolated UC4 accepted) → 15. `M6-CP3-DEFN-P13-A4-DISC-EMBEDDING` (NEXT) → 16. `M6-CP3-DEFN-P13-A4-SPHERE-REGION-CONSTRUCTION` → 17. `M6-CP3-DEFN-P13-A4-RAIL-AND-CUT-CORNERS` → Vase row → 65B → 65D (O50, Amendment-19) → O41/switch.

```text
NEXT_TURN (superseded 2026-11-28 by TB-REV-196 adv.): M6-CP3-DEFN-P13-A4-DISC-EMBEDDING
Owner: DEFN only; no implementation, compile, runtime or production wiring.
Authority: [TB-REV-196](.agents/Directional/Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md); DESIGN §4.9 and A4D2; UC1–UC5. 1019/1019 independently accepted for the isolated test gate; source eb55a07a728037b3942dbe20871c37233e0364d2, candidate 15263941488, result 15265246492. DD5 combinatorial slice accepted within UC4; DD5 remains open for embedding and integration.
Require: define an injective local embedding of the accepted combinatorial disc into its certified region, binding the exact A3 boundary occurrences and counts; identify theorem premises and how to check them, source support and orientation, failure states, determinism and resource bounds. Freeze one bounded code/build successor only after these premises and falsifiers are explicit. Preserve UC2 owner override and carry HH1 per-input oracle and HH2 checked construction budget; address HH2 before any unbounded or production caller. STOP on absent authority, unmet embedding premises, a change to the boundary schedule or corner identity, invalid topology/index/orientation, cross-sheet placement, or an unresolved policy decision.
Then: separate CB/TB/review, then sphere region construction, rail/cut corners, Vase row. Do not execute any of those in this DEFN.
Do not: change A3 counts/corner ownership, delete slivers, repair B1/fallback, change dispatch/veto, promote CP3/497/D0/H4/V5.
```

## CURRENT — per-disc A4 route: TB-REV-197 accepted; fill domain definition next (2026-11-28 UTC)

- [x] **REVIEWED** `M6-CP3-TB-REV-196` — [TB-REV-196](.agents/Directional/Architecture_M6_CP3_TB_REV_196_Four_Sided_Disc_Independent_Review_20261128.md); 1019/1019 and isolated UC4 construction accepted. No production claim.
- [x] **REVIEWED** `M6-CP3-TB-REV-197` — [review](.agents/Directional/Architecture_M6_CP3_TB_REV_197_Four_Sided_Disc_Planar_Embedding_Independent_Review_20261128.md); isolated unit-square embedding and 1023-row gate accepted, not production.
- [ ] **NEXT (DEFN only)** `M6-CP3-DEFN-P13-A4-DISC-FILL-DOMAIN` — exact source-attached fragment polygons, A3 breakpoint binding and certified disk. See the bounded NEXT_TURN above.
- [ ] **ED4 premise / ED2 composition:** preserve the certified oriented disc and exact source-support owner. The geometric verifier alone is not a topology certificate. No production caller until composition, 65B, HH1/HH2 and O53 pass.
- [ ] **HH1 (test-oracle debt, before production):** compare every small-box tuple against an independently enumerated positive-block domain, not only the total number filled; keep structural checks. Falsifier: a valid tuple is refused, or an outside tuple accepted, even if aggregate counts match. Owner: domain-completion DEFN and its separate CB/TB/REV (step 6).
- [ ] **HH2 (resource safety, before any unbounded/production caller):** check arithmetic and total quad/vertex/storage budget before allocation; type the over-budget refusal or explicitly constrain supported platforms. Falsifier: overflow, unbounded allocation or process termination on a rejected resource request. Owner: domain-completion DEFN and its separate CB/TB/REV (step 6), before any unbounded caller. Do not reduce valid A3 boundary counts to fit the budget.

- [x] **COMPLETE** `M6-CP3-CB-206-P13-SLIDE-ENTRY-ACTIVATION` (compile only; [record](.agents/Directional/Architecture_M6_CP3_CB206_P13_Slide_Entry_Activation_Code_Build_Record_20261126.md)).
- [x] **COMPLETE** `M6-CP3-TB-EXEC-186T` — [report](.agents/Directional/Architecture_M6_CP3_TB186T_P13_Activated_Sphere_Termination_Execution_Report_20261126.md), six finish, 5 PASS / row858 RED.
- [x] **COMPLETE (adjudication)** `M6-CP3-TB-REV-186T` — [review](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb_rev_186t_activated_sphere_termination_independent_review_20261126md); no measured cap. Root STATUS governs final closeout.
- [x] **COMPLETE** TB-REV-186T adversarial — [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb_rev_186t_adversarial_review_20261126md): CB-208 diff withdrawn (does not compile); CB-208R adds detail receipt; row972 predicted PASS.
- [x] **COMPLETE** `M6-CP3-CB-208R-P13-DISPLAY-STOP-LOCATION-DETAIL-RECEIPT` — [compile record](.agents/Directional/Architecture_M6_CP3_CB208R_P13_Display_Stop_Location_Detail_Receipt_Code_Build_Record_20261126.md), one exact test-only diff, eight GMP/GMPXX targets; no runtime.
- [x] **COMPLETE (semantic RED)** `M6-CP3-TB-EXEC-186` — [report](.agents/Directional/Architecture_M6_CP3_TB186_P13_Activated_Sphere_Full_Gate_Execution_Report_20261126.md), 1005/1006, row971 RED; V5 not authorized. Row858 exact receipt/prefix/detail and row972 PASS.
- [x] **Adjudication** `M6-CP3-TB-REV-186` — [review](.agents/Directional/Architecture_M6_CP3_TB_REV_186_P13_Activated_Sphere_Full_Gate_Independent_Review_20261126.md); root STATUS controls closeout.
- [x] **COMPLETE** TB-REV-186 adversarial — [record](.agents/Directional/Architecture_M6_CP3_TB_REV_186_Adversarial_Review_20261126.md): CB-209 upheld (syntax-clean); CB-210 completion-failure receipt moved before the single gate.
- [x] **1 COMPLETE (compile only)** `M6-CP3-CB-209-P13-SLIDE-ARC-RAY-ORACLE` — [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb209_p13_slide_arc_ray_oracle_code_build_record_20261127md); exact test-only patch, eight GMP/GMPXX targets, no runtime.
- [x] **2 COMPLETE (compile only)** `M6-CP3-CB-210-P13-SPHERE-COMPLETION-FAILURE-RECEIPT` — [record](.agents/Directional/Architecture_M6_CP3_CB210_P13_Sphere_Completion_Failure_Receipt_Code_Build_Record_20261127.md); exact two-line receipt, eight GMP/GMPXX targets, no runtime.
- [x] **3 COMPLETE (execution)** `M6-CP3-TB-EXEC-188` — [report](https://github.com/akashskypatel/Directional/blob/agent/surface_cell_quad/p5-recover-bridge-healing/.agents/Directional/Architecture_M6_CP3_TB188_Completion_Receipt_Activated_Full_Gate_Execution_Report_20261127.md), 1006/1006 PASS; V5 PASS1/RED1/ABNORMAL1; independent disposition pending.
- [x] **4 REVIEWED** `M6-CP3-TB-REV-188` — [independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_188_Completion_Receipt_Activated_Full_Gate_Independent_Review_20261127.md); 1006/1006 gate accepted, V5 timeout candidate, row858 input-boundary contract mismatch.
- [x] **COMPLETE** TB-REV-188 adversarial — [record](.agents/Directional/Architecture_M6_CP3_TB_REV_188_Adversarial_Review_20261127.md): sphere on the legacy fallback (BB1); repairing B1 is off the trajectory under DESIGN §2.1 item 7 and §5.2 (BB2); B1 audit covers every cell; BB3 disk prediction subsequently falsified by TB189; prose CB-211 withdrawn and replaced by exact CB-211R and CB-212 (BB4). Corrects TB-REV-185 adv. X1 and TB-REV-186 adv. AA3.
- [x] **5 COMPLETE (compile only)** `M6-CP3-CB-211R-P13-SPHERE-ROUTE-PLAN-WITNESS` — [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb191-folded-cb211r); exact test-only diff `288e99bf…0486`, eight GMP/GMPXX targets, no runtime.
- [x] **6 COMPLETE (compile only)** `M6-CP3-CB-212-P13-SPHERE-COMPLETION-INPUT-CENSUS` — [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb191-folded-cb212); exact diff `2483d16a…545b`, eight GMP/GMPXX targets, no runtime.
- [x] **7 COMPLETE (execution)** `M6-CP3-TB-EXEC-189` — 1006/1006 PASS; only authorized 45 row858 lines differ. NotApplicable, non-disk cell164 bridge excursion; no V5. [Execution report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb191-folded-tbexec189).
- [x] **8 REVIEWED** `M6-CP3-TB-REV-189` — [review](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb191-folded-tbrev189); test gate accepted, BB3 falsified.
- [x] **COMPLETE** TB-REV-189 adversarial — [record](.agents/Directional/Architecture_M6_CP3_TB_REV_189_Adversarial_Review_20261127.md). Findings:
  - CC1: CB-213's result is code-determined. There is one closed source-topology region (χ=2), and all three producers decline at the source-global singularity guard.
  - CC2: CB-213 repeats CB102, which RA-213 withdrew, and breaks RA-214 §1.3. It is withdrawn; its mechanics verified clean.
  - CC3: A4 builds per A2b disc (DESIGN §5, §5.1, §5.2, §2.1.7; RA-213), so the ownership DEFN is struck.
  - CC4: the sphere's discs are 368 fragments on 192 faces, and no A4 code builds a fragment disc.
  - CC5: the 65A–65D route has never been opened.
  - It also corrects step 4 of TB-REV-188 adv. and its diagnostic-only CB-211R/212.
- [-] **9 WITHDRAWN** `M6-CP3-CB-213-P13-A4-REGION-DECLINE-RECEIPT` and conditional TB-EXEC-190 / TB-REV-190 — [manifest](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#cb-213-exact-manifest-withdrawn-historical) (WITHDRAWN header). Do not apply.
- [x] **10 COMPLETE** `M6-CP3-DEFN-P13-A4-DISC-DOMAIN-CONSTRUCTION` — [record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A4_Disc_Domain_Construction_20261127.md).
  - 65A–65D reconciled: 65A is not on the sphere's path, 65B gates acceptance, 65C is this turn and 65D is dispatch.
  - A4D1–A4D5 frozen.
  - The withdrawn CB-211 plan and CB-213 manifest are folded into Vol D3.
- [x] **11 COMPLETE (compile only)** `M6-CP3-CB-214-P13-REGION-BOUNDARY-SCHEDULE` — [record](.agents/Directional/Architecture_M6_CP3_CB214_P13_Region_Boundary_Schedule_Code_Build_Record_20261127.md); exact diff `0fc97ddc…b02b`, four paths, eight GMP/GMPXX targets, no runtime:
  - `build_region_boundary_schedules` with its typed failure;
  - unit rows 1007/1008;
  - 16 receipt lines in row858.
- [x] **12 COMPLETE (execution)** `M6-CP3-TB-EXEC-191` — [report](.agents/Directional/Architecture_M6_CP3_TB191_Region_Boundary_Schedule_Execution_Report_20261127.md); 1008/1008 PASS; all predicted records match; no V5. Independent review accepted below.
- [x] **13 REVIEWED** `M6-CP3-TB-REV-191` — [review](.agents/Directional/Architecture_M6_CP3_TB_REV_191_Region_Boundary_Schedule_Independent_Review_20261127.md); 1008-row test gate accepted only; all frozen predictions met.
- [x] **COMPLETE** TB-REV-191 adversarial — [record](.agents/Directional/Architecture_M6_CP3_TB_REV_191_Adversarial_Review_20261127.md). Findings:
  - DD1: singular nodes are 0–7. The 34 incidences decompose into 24 ports, 6 T-junctions, 4 mutual stops and 10 arrivals.
  - DD2: arrivals claim no port (`SurfaceCellTracing.cpp:3617–3633`), so slivers 2, 4, 5 and 10 trace one connection twice. The wedges need a cusp. A2a owns this under invariants 1 and 8.
  - DD3: the `interiorSingularityFree` validator is sound.
  - DD4: the corners DEFN is resequenced.
  - DD5: unequal opposite sides are the common case (regions 0, 3, 6, 8, 9 and 11).
- [-] **RESEQUENCED** `M6-CP3-DEFN-P13-A4-DISC-CORNERS`, frozen by TB-REV-191, moves to item 19 (DD4).
- [x] **14 COMPLETE** `M6-CP3-DEFN-P13-A2A-SINGULARITY-ARRIVAL-PORT-OWNERSHIP` — [record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A2a_Singularity_Arrival_Port_Ownership_20261127.md):
  - (a) the lifecycle is confirmed;
  - (b) ownership is D13 = A;
  - (c) one slice is frozen as two stacked diffs (A1 rays, A2a classifier). The [manifest](.agents/Directional/gates/Architecture_M6_CP3_CB215_CB216_TB192_Singularity_Arrival_Exact_Manifest.md) has the hashes and predictions.
- [x] **15 COMPLETE (compile only)** `M6-CP3-CB-215-P13-SINGULARITY-RAY-CLASSES`: [record](.agents/Directional/Architecture_M6_CP3_CB215_P13_Singularity_Ray_Classes_Code_Build_Record_20261127.md); exact diff, eight GMP/GMPXX targets, candidate `15186681282`, 28/28 checks, row 1009 not executed.
- [x] **16 COMPLETE (compile only)** `M6-CP3-CB-216-P13-SINGULARITY-ARRIVAL-CLASSIFICATION`: [record](.agents/Directional/Architecture_M6_CP3_CB216_P13_Singularity_Arrival_Classification_Code_Build_Record_20261127.md); exact diff, source `c76e74b35ffa5ba6aa1f3f8662f592e077c63033`, eight GMP/GMPXX targets, candidate `15192246171`, 28/28 checks; row 1010 and row858 additions not executed.
- [x] **17 COMPLETE (execution)** `M6-CP3-TB-EXEC-192`: [execution report](.agents/Directional/Architecture_M6_CP3_TB192_Singularity_Arrival_Execution_Report_20261127.md); 1010/1010 PASS, membership 1091, row858 predictions match, rows1009/1010 PASS.
- [x] **17a REVIEWED** `M6-CP3-TB-REV-192`: [TB-REV-192](.agents/Directional/Architecture_M6_CP3_TB_REV_192_Singularity_Arrival_Independent_Review_20261127.md); 1010/1010 test gate accepted only, no runtime or build. Root STATUS governs formal closeout.
- [x] **18 COMPLETE (historical entry; AP4 adopted A0, not original option A)** `M6-CP3-DEFN-P13-A2A-PARTIAL-COTRACE-REMOVAL` — behaviour DEFN (AP4): how a partially co-traced port trace is removed. Option A, suppress and re-trace to a fixed point, is recommended. It needs new §7.2 step-7 text, so the DEFN STOPs for a user decision. Then CB → TB → TB-REV.
- [ ] **19+ (historical proposed order; superseded by current sequence above)** One DEFN → CB → TB each, in order:
  1. corners (A4D2 part 2) on the corrected plan;
  2. a gated Vase witness row;
  3. A4 unequal-side construction (DD5; O40 class);
  4. fill domain (A2a′ fragments);
  5. 65B reciprocal trace intervals;
  6. 65D per-disc dispatch with typed declines, which retires O50 and fixes the Amendment-19 flags at `RemeshPipeline.cpp:13310–13312`;
  7. O41 and the switch exit.

  The source-region producers and the singularity veto stay until per-disc dispatch exists (RA-213).
- [ ] **CARRIED:** B2, the BunnyRandom regression lead on a shared stage: the previous RED was `RotationSystemInconsistent` at A2b, and the run now times out at 600 s. The observation mechanism is frozen in a separate Review item. No acceptance or timeout increase.
- [ ] **HELD:** B1 fallback repair (off-trajectory; the fallback cannot be certified, DESIGN §5.2); row858 legacy diagnostic lines (CB-210/211R/212) stay until the per-disc route supersedes them; CB-207D (no cap); CB-207C (size receipt only if needed); close_sheets fine-resolution measurement; parameter deletion → V3b → R1 → O48; CB-190, J6, E5. No unrelated work.

```text
NEXT_TURN (superseded 2026-11-27): M6-CP3-DEFN-P13-A2A-PARTIAL-COTRACE-REMOVAL
Owner: runtime-free definition/review for AP4 only, after TB-REV-192 formal closeout. STOP for a user decision before new normative text for DESIGN §7.2 step 7 is frozen.
Authority: A2a arrival DEFN AP1–AP5, TB-REV-192 independent review, DESIGN §7.2 and D13 Rule 3. Ten sphere partial co-traces; four mechanical exact retraces. D13=A exact remap does not justify partial removal.
Compare option A (suppress claimed port and re-trace to a fixed point) with the excluded B (head-on stop) and C (keep both). Prove ownership, monotonic termination, retained trace/contact consistency and invariance; stop on conflicting claims, lost required port, nonmonotonic or ambiguous removal, or insufficient evidence. Do not choose the new rule without user authorization.
Then, only after the decision and a separately frozen CB/TB/REV: corners DEFN. No runtime, build, production change, V5, fallback repair, dispatch/veto change, CP3/497/D0/H4 promotion, CB-207D or J6/E5/CB-190.
```

## HISTORY — TB-REV-187Q independent: QF1 A/B preserve behaviour; CB-206 next (2026-11-26 UTC)

- [x] **COMPLETE** `M6-CP3-TB-REV-185` independent + [adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_185_Adversarial_Review_20261125.md): sphere cut failure returns before quotient production (`RemeshPipeline.cpp:12936–12954` vs `:13316`); activation unlocks it in rows 648/843/844/858/1006 (X1); row858 asserts sphere still fails somewhere, unclassified (X2); row648 prediction grounded (X3); CB-206 syntax-clean (X4).
- [x] **1 COMPLETE** `M6-CP3-CB-207A-QF1-QUOTIENT-FOREST-ADJACENCY-ONCE-PER-OWNER` (exact, compile only; [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb207a_qf1_quotient_forest_adjacency_once_per_owner_code_build_record_20261125md)).
- [x] **2 COMPLETE** `M6-CP3-CB-207B-QF1-VERIFIER-FOREST-EDGES-BY-CLASS` (exact, compile only; [record](.agents/Directional/Architecture_M6_CP3_CB207B_QF1_Verifier_Forest_Edges_By_Class_Code_Build_Record_20261126.md)).
- [x] **3 COMPLETE** `M6-CP3-TB-EXEC-187Q` 1006/1006, all rows N1–N3-equal to TB185V. [Report](.agents/Directional/Architecture_M6_CP3_TB187Q_QF1_Behaviour_Preservation_Full_Gate_Execution_Report_20261126.md).
- [x] **4 COMPLETE** `M6-CP3-TB-REV-187Q` — [independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_187Q_QF1_Behaviour_Preservation_Independent_Review_20261126.md), preactivation acceptance only.

## HISTORY — TB-REV-185 independent: CB-206 frozen; sequence reordered by adversarial X1 (2026-11-25 UTC)

- [x] **COMPLETE** TB185T (bounded diagnostic) → `M6-CP3-TB-REV-185T` independent + [adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_185T_Adversarial_Review_20261125.md): only the sphere changes under staging, sphere stays polyline-eligible (W1); close_sheets stall is outside reader scope → CB-205V (W2); prose CB-205U withdrawn, it missed the verifier K×F loop (W3); exact CB-207A/B frozen (W4); syntax-clean (W5).
- [x] **COMPLETE** `M6-CP3-CB-205V-P13-REACH-RECEIPT-READER-SELECTION-SCOPE` — exact one-file test change; eight targets compiled; [record](.agents/Directional/Architecture_M6_CP3_CB205V_P13_Reach_Receipt_Reader_Selection_Scope_Code_Build_Record_20261125.md).
- [x] **COMPLETE** `M6-CP3-TB-EXEC-185V` — 1006/1006; comparison and 10-receipt prediction PASS. [Report](.agents/Directional/Architecture_M6_CP3_TB185V_Reach_Receipt_Reader_Selection_Scope_Full_Gate_Execution_Report_20261125.md).
- [x] **COMPLETE (adjudication)** `M6-CP3-TB-REV-185` — [independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_185_Slide_Entry_Activation_Reach_Independent_Review_20261125.md); exact activation plan frozen.
- [x] **4A historical activation compile (complete)** `M6-CP3-CB-206-P13-SLIDE-ENTRY-ACTIVATION` ([exact manifest](.agents/Directional/gates/Architecture_M6_CP3_CB206_P13_Slide_Entry_Activation_Exact_Manifest.md)) → TB-EXEC-186 (full compare vs TB185V complete, RED; V5 BunnyRandom held by STOP-on-RED) → TB-REV-186 (pending; one correction CB per proved RED family).
- [ ] **4B** QF1: CB-207A → CB-207B (exact, [manifest](.agents/Directional/gates/Architecture_M6_CP3_CB207_QF1_Quotient_Forest_Cost_Exact_Manifest.md)) → CB-207C (close_sheets termination + N/K/R/F/max-class receipt) → TB-EXEC-187 → TB-REV-187.
- [ ] **5** parameter-deletion CB → V3b → R1 → O48. **HELD:** CB-190, J6, E5.

```text
HISTORICAL_NEXT_TURN: M6-CP3-CB-206-P13-SLIDE-ENTRY-ACTIVATION
Owner: Code + Build only; apply exact two-path diff after verifying source hashes; compile eight GMP/GMPXX targets, runtimeExecution=false. Do not run tests or benchmarks.
Authority: .agents/Directional/gates/Architecture_M6_CP3_CB206_P13_Slide_Entry_Activation_Exact_Manifest.md; .agents/Directional/Architecture_M6_CP3_TB_REV_185_Slide_Entry_Activation_Reach_Independent_Review_20261125.md; .agents/Directional/Architecture_M6_CP3_CB206_P13_Slide_Entry_Activation_Exact.diff.
  Accepted preactivation baseline TB185V source eee220e7e37f409eb5150f436e80e51a534c037a, package 15064166049, result 15066180913, 1006/1006, 1087 members, 81 deferred. Gate and receipts independently verified.
  Exact default flip, rows 648/978/979 and row979 label. Preserve row1006 source; exact prospective receipt lines frozen in manifest. STOP on hash, path or compile mismatch.
Then: TB-EXEC-186 (V5; full compare vs TB185V; STOP-on-RED) -> TB-REV-186 -> QF1 CB-207A/B/C -> TB-EXEC-187 -> TB-REV-187.
Do not: run successor TB during CB, repair unrelated REDs, promote CP3/497/D0/H4 or repair J6/E5/CB-190.
```

## HISTORY — TB-REV-185T independent causal review; CB-205U withdrawn by adversarial W3 (2026-11-25 UTC)

- [x] **COMPLETE** `M6-CP3-TB-REV-184` independent + [adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_184_Adversarial_Review_20261125.md): CB-205 upheld, syntax-clean (U1); activation reaches ~239 gated tests, not 14 readers (U2, corrects TB-REV-182 R5 / TB-REV-183 S4); receipt diagnostic only, no CB-205B (U3); CB-206 freezes row1006 transcript (U4).
- [x] **COMPLETE** `M6-CP3-CB-205-P13-SLIDE-ENTRY-ACTIVATION-REACH` — exact test append row1006; eight targets compiled; [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb205_p13_slide_entry_activation_reach_code_build_record_20261125md).
- [x] **COMPLETE (invalid attempt)** `M6-CP3-TB-EXEC-185` — timeout, row1006 INVALID; preserve evidence, no semantic acceptance.
- [x] **COMPLETE** `M6-CP3-CB-205R-HARNESS-TIMEOUT` — full-gate wait has no cutoff; bounded census unchanged; runtime-free; no rebuild. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb205r_harness_timeout_correction_record_20261125md).
- [x] **COMPLETE (invalid attempt)** `M6-CP3-TB-EXEC-185R` — 1005 PASS, row1006 interrupted after approximately 5 h 42 min, no semantic authority. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb185r_p13_slide_entry_activation_reach_full_gate_execution_report_20261125md).
- [x] **COMPLETE** `M6-CP3-CB-205S-REACH-TERMINATION-DIAGNOSTIC` — close_sheets construction is next; exact nested call unmeasured; [diagnostic preparation](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb205s_reach_termination_diagnostic_preparation_record_20261125md). No runtime or rebuild.
- [x] **COMPLETE (invalid attempt)** `M6-CP3-TB-EXEC-185S-REACH-TERMINATION-DIAGNOSTIC` — GDB unavailable, no test process launched; [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb185s_reach_termination_diagnostic_execution_report_20261125md).
- [x] **COMPLETE** `M6-CP3-CB-205T-DEBUGGER-PROVISIONING` — hosted debugger control verified; [record](.agents/Directional/Architecture_M6_CP3_CB205T_Debugger_Provisioning_Record_20261125.md); no Directional runtime or rebuild.
- [x] **COMPLETE (diagnostic execution)** `M6-CP3-TB-EXEC-185T-REACH-TERMINATION-DIAGNOSTIC` — Valid bounded observation: 19/19 samples; all 17 after receipt 11 in `quotient_forest_path`; exit124; no gate credit. Repeated whole-forest adjacency reconstruction is a cost candidate, not a proven infinite loop. [Report](.agents/Directional/Architecture_M6_CP3_TB185T_Reach_Termination_Diagnostic_Execution_Report_20261125.md)
- [x] **COMPLETE (diagnostic review)** `M6-CP3-TB-REV-185T-REACH-TERMINATION-DIAGNOSTIC` — [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_185T_Reach_Termination_Diagnostic_Independent_Review_20261125.md); QF1, no gate credit.
- [x] **WITHDRAWN (historical)** `M6-CP3-CB-205U-QUOTIENT-FOREST-PATH-REUSE` — private adjacency index reuse, compile only, frozen source and falsifiers in Review.
- [x] **SUPERSEDED (historical)** `M6-CP3-TB-EXEC-185U` — full immutable 1006-case execution only after valid compile; original acceptance requirements.
- [ ] **3** `M6-CP3-TB-REV-185` — classify 13 recipes and their readers (S4 list + 380/388/688/689/691/695/698–700/702); plane, multi_face_seam and synthetic builders UNMEASURED; freeze CB-206 (flip `SurfaceCellTracing.cpp:5336`, rows 648/978/979, row979 label, row1006 transcript).
- [ ] **4** CB-206 → TB-EXEC-186 (V5 BunnyRandom; full compare vs TB185; STOP-on-RED) → TB-REV-186 (one correction CB per RED family).
- [ ] **5** parameter-deletion CB → V3b → R1 → O48, each separate. **HELD:** CB-190, J6, E5. No CP3/497/D0/H4 promotion.

```text
HISTORICAL_WITHDRAWN_TURN: M6-CP3-CB-205U-QUOTIENT-FOREST-PATH-REUSE
Owner: Code + Build only; eight existing GMP/GMPXX targets; runtimeExecution=false.
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_185T_Reach_Termination_Diagnostic_Independent_Review_20261125.md; candidate source 21087c8285a5dd367cc16f610386accc061bd194 and current exact snapshot; QF1.
  Change only private forest adjacency construction in src/pipeline/RemeshPipeline.cpp. Index once per producer/publication/verifier lifetime; preserve joining order, traversal, full path/transport/certificates, typed failures and independent validation. All five callers. Static falsifiers and separate immutable gate in Review.
Then: valid compile -> separate TB-EXEC-185U full 1006-case immutable gate -> TB-REV-185 -> conditional CB-206.
Do not: change tests, selectors, harness, certificate identity, unrelated costs, activate Branch A, promote CP3/497/D0/H4 or repair J6/E5/CB-190.
```

## HISTORY — TB-REV-184 independent: CB-205 frozen; sequence amended by adversarial U2–U4 (2026-11-25 UTC)

- [x] **COMPLETE** TB-REV-182 → CB-203 → TB-EXEC-183 (1005/1005) → `M6-CP3-TB-REV-183` ([independent](.agents/Directional/Architecture_M6_CP3_TB_REV_183_Display_Stop_Locus_Contract_Independent_Review_20261125.md) + [adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_183_Adversarial_Review_20261125.md)).
- [x] **COMPLETE** `M6-CP3-CB-204-P13-SLIDE-ENTRY-PRE-STAGING` — [Code + Build record](.agents/Directional/Architecture_M6_CP3_CB204_P13_Slide_Entry_Pre_Staging_Code_Build_Record_20261125.md); eight targets compiled, no runtime.
- [x] **COMPLETE** `M6-CP3-TB-EXEC-184` — 1005/1005 PASS, comparison PASS. [Execution report](.agents/Directional/Architecture_M6_CP3_TB184_P13_Slide_Entry_Pre_Staging_Full_Gate_Execution_Report_20261125.md).
- [x] **COMPLETE** `M6-CP3-TB-REV-184` — independently accepted TB184 1005/1005; [review](.agents/Directional/Architecture_M6_CP3_TB_REV_184_Slide_Entry_Pre_Staging_Independent_Review_20261125.md).
- [ ] **1 NEXT** `M6-CP3-CB-205-P13-SLIDE-ENTRY-ACTIVATION-REACH` — [exact manifest](.agents/Directional/gates/Architecture_M6_CP3_CB205_P13_Slide_Entry_Activation_Reach_Exact_Manifest.md); compile-only test append row1006, no runtime.
- [ ] **3** TB-EXEC-185 → TB-REV-185 — per-recipe production/staged digests and counts; classify readers 394/396/397/644/645/693/694/843/963/971; freeze CB-206 only from evidence.
- [ ] **4** CB-206 activation (signature-default flip `SurfaceCellTracing.cpp:5336`; rows 648/978/979 exact; 393/669/844/968/972 unedited) → TB-EXEC-186 (V5 BunnyRandom; STOP-on-RED) → TB-REV-186.
- [ ] **5** parameter-deletion CB → V3b → R1 → O48, each separate. **HELD:** CB-190 (off path; `<iterator>` gap at SourceChartTransitions.h:529), J6, E5. No CP3/497/D0/H4 promotion.

(Superseded NEXT_TURN text removed; see CURRENT.)

## HISTORY — TB183 independently accepted; superseded pre-staging plan (2026-11-25 UTC)

Historical record only. The current section above supersedes its turn sequence and activation predictions.

- [x] **COMPLETE** `M6-CP3-TB-REV-182` — [independent](.agents/Directional/Architecture_M6_CP3_TB_REV_182_Region_Corner_Singularity_Reach_Independent_Review_20261125.md) (TB182 accepted, STOP A1) + [adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_182_Adversarial_Review_20261125.md) (A1 resolved).
- [x] **COMPLETE** `M6-CP3-CB-203-P13-DISPLAY-STOP-LOCUS-CONTRACT` — [Code + Build record](.agents/Directional/Architecture_M6_CP3_CB203_P13_Display_Stop_Locus_Contract_Code_Build_Record_20261125.md), exact test-only diff, eight targets, no runtime.
- [x] **COMPLETE** `M6-CP3-TB-EXEC-183-P13-DISPLAY-STOP-LOCUS-CONTRACT-FULL-GATE` — [execution report](.agents/Directional/Architecture_M6_CP3_TB183_P13_Display_Stop_Locus_Contract_Full_Gate_Execution_Report_20261125.md); 1005/1005 PASS, 1086 members, 636 exact + 363 N1/N2 + 4 N3 (164, 172, 176, 179), one authorized row858 receipt; row1005 new guard PASS.
- [x] **COMPLETE** `M6-CP3-TB-REV-183` — [review](.agents/Directional/Architecture_M6_CP3_TB_REV_183_Display_Stop_Locus_Contract_Independent_Review_20261125.md); TB183 accepted, CB-204 frozen.
- [ ] **1 NEXT** `M6-CP3-CB-204-P13-SLIDE-ENTRY-PRE-STAGING` — [exact manifest](.agents/Directional/gates/Architecture_M6_CP3_CB204_P13_Slide_Entry_Pre_Staging_Exact_Manifest.md); compile only, no runtime or activation.
- [ ] **4** TB-EXEC-184 → TB-REV-184 — freeze CB-205 from receipts (row393 eight carrier ends, row648 built-plan certificate).
- [ ] **5** CB-205 activation (single-source `stopAtLaterSlideEntry` default flip + certain-flip rows 393/648/858/978/979 only) → TB-EXEC-185 (V5 BunnyRandom census; STOP-on-RED for 394/396/397/644/645/693/694/843/844/963/968/971/972) → TB-REV-185.
- [ ] **6** parameter-deletion CB → V3b → R1 → O48, each separate. **HELD:** CB-190 (off path; add `<iterator>` gap at SourceChartTransitions.h:529), J6, E5. No CP3/497/D0/H4 promotion.

```text
NEXT_TURN: M6-CP3-CB-204-P13-SLIDE-ENTRY-PRE-STAGING
Owner: Code + Build only; apply exact one-file test-only pre-staging diff; compile eight GMP/GMPXX targets, no runtime
Authority: Architecture_M6_CP3_TB_REV_183_Display_Stop_Locus_Contract_Independent_Review_20261125.md; gates/Architecture_M6_CP3_CB204_P13_Slide_Entry_Pre_Staging_Exact_Manifest.md; Architecture_M6_CP3_CB204_P13_Slide_Entry_Pre_Staging_Exact.diff
  exact semantic preimage 58baa583770dba7c4c2f88537ba4c7c317f47573; accepted TB183 result 14986349003, package 14984948549; 1005/1005, membership 1086
  verify exact patch and pre/postimage; explicit false in row978; row979 explicit unstaged negative and production equality; retain staged witnesses
  do not activate stopAtLaterSlideEntry; STOP on any mismatch or compile failure
Then: TB-EXEC-184 -> TB-REV-184 (freeze CB-205 activation) -> CB-205 -> TB-EXEC-185 (+V5 BunnyRandom; STOP-on-RED for R5 static-unknown readers) -> TB-REV-185
Do not: run tests in CB, activate Branch A, promote CP3/497/D0/H4 or repair J6/E5/CB-190
```

## HISTORY — TB-REV-182 activation authorization stop (2026-11-25 UTC)

- [x] **COMPLETE** TB-REV-181 [adversarial continuation](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb_rev_181_adversarial_review_20261124md): exact CB-202 upheld, D-U bounded reject-only debt and strict comparison rule retained.
- [x] **COMPLETE** `M6-CP3-CB-202-P13-REGION-CORNER-SINGULARITY-REACH` — [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb202_p13_region_corner_singularity_reach_code_build_record_20261124md); exact [manifest](.agents/Directional/gates/Architecture_M6_CP3_CB202_P13_Region_Corner_Singularity_Reach_Exact_Manifest.md), compile only.
- [x] **COMPLETE** `M6-CP3-TB-EXEC-182-P13-REGION-CORNER-SINGULARITY-REACH-FULL-GATE` — [execution report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb182_p13_region_corner_singularity_reach_full_gate_execution_report_20261125md); 1004/1004 PASS, only authorized changes.
- [x] **COMPLETE — A1 resolved in adversarial continuation** `M6-CP3-TB-REV-182` — gate and P1/D-U adjudication complete; row979 premise amendment authorized, row858 contract and independent witness frozen; activation held pending pre-staging. [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_182_Region_Corner_Singularity_Reach_Independent_Review_20261125.md).
- [ ] **2 HELD** Branch A (only after independent authorization), CB-190; J6, E5. No CP3/497/D0/H4 promotion.

```text
NEXT_TURN: M6-CP3-TB-REV-182 (same canonical review, held)
Owner: independent Review, no runtime or implementation
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_182_Region_Corner_Singularity_Reach_Independent_Review_20261125.md
Evidence: result 14979452472, 1004/1004 accepted; row979 plan built; P1 supported, D-U retained
STOP A1: row979 is excluded from frozen activation premise scope but asserts production cut failure. Resolve exact scope amendment and row858 unmeasured stop/display evidence. No successor frozen.
Do not: activate Branch A, promote CP3/497/D0/H4 or repair J6/E5/CB-190
```

## HISTORY — TB-REV-180 adjudicated; CB-201 frozen (2026-11-24 UTC)

- [x] **COMPLETE** CB-199B → TB-EXEC-179 (1002/1003; six controls recovered, row1003 PASS, no green loss) → TB-REV-179 [independent](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-180-folded-records--2026-11-24-utc) + [adversarial](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-180-folded-records--2026-11-24-utc): L2 upheld against ordinal 407 (M1); prose plan and C4 withdrawn (M2); exact oracle diff compiles (0 errors / 9 warnings).
- [x] **COMPLETE (compile only)** `M6-CP3-CB-200-P13-CROSS-PARTITION-ARC-CENSUS-TEST` — [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-181-folded-records--2026-11-24-utc), package `14901170173`, eight targets, 28/28 checks, no runtime.
- [x] **COMPLETE (execution)** `M6-CP3-TB-EXEC-180-P13-CROSS-PARTITION-ARC-CENSUS-FULL-GATE`: 1003/1003 PASS, only row786 changes, six named corruption rejections. [Report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-181-folded-records--2026-11-24-utc).
- [x] **COMPLETE (independent Review)** `M6-CP3-TB-REV-180`: [review](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-181-folded-records--2026-11-24-utc); accepted TB180 1003/1003, all seven controls, closed recurrence; historical counts unchanged.
- [x] **COMPLETE (compile only)** `M6-CP3-CB-201-P13-EXACT-TRACE-SEGMENT-NAMESPACE` — [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb201_p13_exact_trace_segment_namespace_code_build_record_20261124md); K6 was closed by TB-REV-181.
- [ ] **5 HELD** Row979, Branch A, CB-190; J6 production struck-reference witness debt; E5.

Historical CB-201 plan executed without amendment; see [exact manifest](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb201_p13_exact_trace_segment_namespace_exact_manifestmd) and [build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb201_p13_exact_trace_segment_namespace_code_build_record_20261124md).

## HISTORY — TB-REV-179 independent: prose CB-200 plan (withdrawn by adversarial M2) (2026-11-24 UTC)

- [x] **COMPLETE** TB-EXEC-178 (995/1002; seven unchanged RED) and TB-REV-178 independent + [adversarial](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-179-folded-records--2026-11-24-utc): CB-199B pre/postimages match and both patched TUs syntax-compile (K1); J4/J5 met (K2); CB-200 reader premise unproven (K5).
- [x] **COMPLETE (compile only)** `M6-CP3-CB-199B-P13-RETRACED-TRACE-SELECTION` — [build record](.agents/Directional/Architecture_M6_CP3_CB199B_P13_Retraced_Trace_Selection_Code_Build_Record_20261124.md), package `14893165901`, eight targets, 28/28 checks, no runtime.
- [x] **COMPLETE / REJECTED** `M6-CP3-TB-EXEC-179-P13-RETRACED-TRACE-SELECTION-FULL-GATE`: 1,003 cases + 81 deferred. Row1003 PASS, no green-to-red, 21 changed inherited rows itemized; no committedSlide changes. [Report](.agents/Directional/Architecture_M6_CP3_TB179_P13_Retraced_Trace_Selection_Full_Gate_Execution_Report_20261124.md).
- [x] **COMPLETE** `M6-CP3-TB-REV-179`: [Review](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-180-folded-records--2026-11-24-utc); independent comparison, two anchored regions, row786 stale cross-partition premise, J6 unexercised.
- [ ] **SUPERSEDED (M2)** `M6-CP3-CB-200-P13-CROSS-PARTITION-ARC-CENSUS-TEST`: [frozen test-only compile plan](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-181-folded-records--2026-11-24-utc); exact membership oracle and every-region-owns-a-face assertion. Separate full TB and Review follow.
- [x] **3A COMPLETE** Digest-neutral rename of exact piece helpers out of `embedded_graph_topology_detail` (K6), accepted TB181 gate.
- [ ] **4 HELD** Row979, Branch A, CB-190; deferred CollinearOverlap/EndpointTouch (E5).

## HISTORY — TB-REV-177 independent: original CB-199A (amended by the adversarial continuation) (2026-11-24 UTC)

- [x] **COMPLETE** TB-REV-176 adversarial continuation (H1–H4): prose CB-198 withdrawn (RA-261); exact failure-branch receipt frozen (`…CB198…Receipt_Exact.diff` `c30811fc…391b`); H2 arrival check (`keptArrival = removedSingularity`) for the D13 = A `Y.port` rule; TB-EXEC-177 rules frozen (TB176 manifest unchanged).
- [x] **COMPLETE** CB-198 exact test-only receipt: [run 45280023495](https://github.com/akashskypatel/Directional/actions/runs/45280023495), package `14868834752` (28/28), `runtimeExecution=false`; [CB-198 Code + Build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#tb-rev-178-folded-records--2026-11-24-utc).
- [x] **COMPLETE / REJECTED** TB-EXEC-177: [run 45283342400](https://github.com/akashskypatel/Directional/actions/runs/45283342400), artifact `14871900641`, 994/1001 and same seven RED, two receipts; strict H4 comparison STOP (five +108 test-line shifts; row172 independently conforms to N3).
- [x] **COMPLETE** `M6-CP3-TB-REV-177`: independent artifact adjudication; exact CB-199A frozen. [Independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_177_Mechanical_Retrace_Selection_Independent_Review_20261124.md)
- [ ] **1 NEXT ONLY** `M6-CP3-CB-199A-P13-RETRACED-TRACE-REFERENCE-REMAP` — apply the exact [diff](.agents/Directional/Architecture_M6_CP3_CB199A_P13_Retraced_Trace_Reference_Remap_Exact.diff) `4f458361453186fdc9c7e0073b039fc3329f084d4b01b0eb6c2e193071d22bf7`, compile only, no production wiring. Separate TB and Review follow.
- [ ] **4** CB-199B selection switch in `canonical_field_aligned_candidate`, fail closed on a missing path → TB.
- [ ] **5 HISTORICAL — superseded by TB-REV-179** CB-200 port-set readers + every-region-owns-a-face assertion → TB; mechanical controls green, row652 two regions.
- [ ] **6** Row979, Branch A, CB-190; deferred CollinearOverlap/EndpointTouch (E5).

```text
SUPERSEDED (J4) — NEXT_TURN: M6-CP3-CB-199A-P13-RETRACED-TRACE-REFERENCE-REMAP
Owner: Code + Build, compile only, eight GMP/GMPXX targets, runtimeExecution=false.
Exact diff: .agents/Directional/Architecture_M6_CP3_CB199A_P13_Retraced_Trace_Reference_Remap_Exact.diff
SHA-256: 4f458361453186fdc9c7e0073b039fc3329f084d4b01b0eb6c2e193071d22bf7
Semantic source: 6cdd23a10ac6f6fbc6c741fb1e18ccff2038871c; exact intended-path preimage required.
Scope: pure unwired reference helper and one appended guard. No production caller, reader, selector, manifest, fixture or acceptance change. Separate artifact-only TB and Review follow.
STOP: any mismatch, compilation failure, production wiring, validation weakening, unexpected path or output; no successor work in Review.
```


## HISTORY — TB-REV-176 independently rejected; prose CB-198 (withdrawn by the adversarial continuation) (2026-11-23 UTC)

- [x] CB-197A/CB-197B completed as separate GMP/GMPXX compile-only turns; immutable CB-197B source `8d2dd3d42ecb6b2f36d6934f72e43bdf8bb6efe3`, package `14859356205` SHA-256 `e6111ff21530f107ab8b1db724155aa2c4fbbe4a2765342fbfabbd4a9c4fc664` (28/28 hashes).
- [x] **COMPLETE / REJECTED** `M6-CP3-TB-EXEC-176-P13-PIECE-BUILDER-AND-ORDERED-RETRACE-FULL-GATE` — [run 45263429563](https://github.com/akashskypatel/Directional/actions/runs/45263429563), result `14861444963` ZIP SHA-256 `202cb81282d9e8a0bb6b711020af80450e407feb12b71de613b1be8cca110453`, **994/1001 PASS, seven known RED**, 2010/2010 result checksums, membership 1001 gated +81 deferred, no rebuild. First 1000 TB175 rows unchanged (778 exact logs, 222 permitted N1/N2-only, no N3 or unexpected differences). New row 1001 PASS. [Execution report](.agents/Directional/Architecture_M6_CP3_TB176_P13_Piece_Builder_And_Ordered_Retrace_Full_Gate_Execution_Report_20261123.md).
- [x] **COMPLETE** `M6-CP3-TB-REV-176` — independently verified TB176/TB175 archives, 1,000 inherited records, row1001 negative, same seven RED and no production acceptance. [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_176_P13_Piece_Builder_And_Ordered_Retrace_Independent_Review_20261123.md).
- [ ] **NEXT** `M6-CP3-CB-198-P13-MECHANICAL-RETRACE-SELECTION-RECEIPT` — test-only exact per-fixture selection and nonvacuity receipt; no A2a production mutation. TB-EXEC-177 follows in a separate turn.
- [ ] CB-199 production selection + reference remap + arrival owns `Y.port` (fail closed) → TB.
- [ ] HISTORICAL — superseded by TB-REV-179: CB-200 port-set readers + every-region-owns-a-face assertion → TB; row652 predicts two regions only after mechanical repair and independent review.
- [ ] Row979, Branch A, CB-190; deferred CollinearOverlap/EndpointTouch and per-grazing-edge receipt.

```text
SUPERSEDED (H1) — NEXT_TURN: M6-CP3-CB-198-P13-MECHANICAL-RETRACE-SELECTION-RECEIPT
Owner: separate Code + Build, test-only exact per-fixture selection proof.
Authority: M6-CP3-TB-REV-176 independent review and TB-REV-175 adversarial G1–G4.
Use CB-197B source: 8d2dd3d42ecb6b2f36d6934f72e43bdf8bb6efe3; prior gate TB176 994/1001 RED.
Prove every path source-piece identity and positive reverse-overlap before removing a pair; row652 four removals predicted only, missing paths fail closed.
STOP: product mutation, unproved path, selector/fixture edits or acceptance promotion; no runtime in this Code + Build turn. Complete compile-only GMP/GMPXX; separate TB-EXEC-177 follows.
```

## HISTORY — M6-CP3-TB-REV-175 rejected TB175; one extract-only CB successor (2026-11-23 UTC)

- [x] Independent verification: 1000 executed, 993 PASS, seven known RED; 2008/2008 TB175 and 2004/2004 TB174 checks; 998 prior cases stable under N1–N3; helper cases 999/1000 PASS but unwired. [M6-CP3-TB-REV-175 review](.agents/Directional/Architecture_M6_CP3_TB_REV_175_Retraced_Trace_Selection_Independent_Review_20261123.md).
- [ ] **NEXT ONLY** `M6-CP3-CB-197A-P13-EXACT-TRACE-PIECE-BUILDER-EXTRACTION` — extract piece-accurate path builder to A2a-accessible lower layer, compile only, no tests. Review record states exact falsifiers.
- [ ] Later separate artifact-only TB must show no semantic drift; per-fixture selection receipt and exact path simplicity proof before CB-197b selection/remap.
- [ ] CB-197b / CB-198, row979, CB-190 remain held; no CP3/497/D0/H4 promotion. Accepted TB169 993/993, CP2 491/491. Stable 67/17/50; debt1/deferred81.

```text
(superseded prose) NEXT_TURN: M6-CP3-CB-197A-P13-EXACT-TRACE-PIECE-BUILDER-EXTRACTION
Owner: Code + Build, extract-only, compile eight GMP/GMPXX targets; runtimeExecution=false
Source authority: f4acd5d1f29d55f36c427e88fed8f5ca09ae7ee5; review at .agents/Directional/Architecture_M6_CP3_TB_REV_175_Retraced_Trace_Selection_Independent_Review_20261123.md
Required: preserve exact_trace_segment_pieces face/slide behavior, no product mutation; separate TB verifies original 1000 cases
STOP: missing exact path, changed pieces, changed product/selectors/tests or cross-layer dependency; no CB-197b work
```

## HISTORY — TB-EXEC-175 full gate rejected; TB-REV-175 next (2026-11-23 UTC)

- [x] TB-REV-174 [adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_174_Adversarial_Review_20261123.md): TB174 rejection upheld; prose CB-196 receipt withdrawn (arrival port = removed trace's own port); reference remap (F3) and piece-accurate path (F4) scoped.
- [x] `M6-CP3-CB-196-P13-EXACT-SOURCE-RETRACED-TRACE-SELECTION` — exact +82/−0 source/test diff `d95f4144…1499` applied; GMP/GMPXX compile run `45225040406`, eight targets, package `14845101702`, 28/28 checksums, `runtimeExecution=false`. [Record](.agents/Directional/Architecture_M6_CP3_CB196_P13_Exact_Source_Retraced_Trace_Selection_Code_Build_Record_20261123.md).
- [x] `M6-CP3-TB-EXEC-175-P13-RETRACED-TRACE-SELECTION-FULL-GATE` — [run 45233825958](https://github.com/akashskypatel/Directional/actions/runs/45233825958), 993/1000 PASS, 7 known RED, 2008/2008 checksums; new rows 999/1000 PASS, 998/998 inherited cases unchanged under N1–N3. [Report](.agents/Directional/Architecture_M6_CP3_TB175_P13_Retraced_Trace_Selection_Full_Gate_Execution_Report_20261123.md).
- [ ] **NEXT 1** `M6-CP3-TB-REV-175` — independently review the rejected immutable gate and decide CB-197a. Do not begin CB-197a in this TB turn.
- [ ] 3 TB-REV-175 → CB-197a path-builder extract (product-neutral) → TB.
- [ ] 4 TB-REV → CB-197b selection + reference remap + arrival owns `Y.port` (fail closed on missing path) → TB.
- [ ] 5 CB-198 port-set readers + every-region-owns-a-face assertion → TB (mechanical controls green, row652 2 regions).
- [ ] 6 Row979, Branch A, CB-190. Obligation: dropped CollinearOverlap/EndpointTouch + per-grazing-edge count (TB-REV-173 E5).

```text
NEXT_TURN: M6-CP3-TB-REV-175
Owner: independent Test + Benchmark Review; runtime-free, no source changes
Current: TB-EXEC-175 993/1000 PASS, seven known RED (445/652/653/656/658/660/786)
Result: run 45233825958; artifact 14849271506 ZIP sha256 be7a0f783d0afb025ccee2353921a765c340766340553f2d70b4b5c32992b347
Evidence: 2008/2008 file checksums; 998/998 prior ledger and logs preserved under N1-N3 (757 identical, 240 N1/N2, one N3 row179)
Review: re-derive evidence, new helper non-vacuity, seven mechanical regressions and A2a ownership before deciding CB-197a
STOP: no CP3/497/D0/H4 promotion or source/test/selector changes in this TB
```

## HISTORY — TB-REV-174 rejects TB174; CB-196 diagnostic receipt next (2026-11-23 UTC)

- [x] `M6-CP3-TB-REV-174-P13-RETRACE-ORACLE-FULL-GATE` independent artifact review: TB174 991/998, same seven RED, no unauthorized inherited drift; 2004/2004 + 2000/2000 archive checksum entries, 996 inherited verdicts stable. [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_174_Retrace_Oracle_Independent_Review_20261123.md). D13=A by DESIGN.
- [ ] **ONE NEXT:** `M6-CP3-CB-196-P13-ARRIVAL-PORT-OWNERSHIP-RECEIPT` — read-only terminal arrival-port identity receipt in A2a, compile only with GMP/GMPXX, no test/selector, no behavior changes. See frozen falsifiers in Review.
- [ ] **SEPARATE LATER:** TB-EXEC-175 → TB-REV-175; then conditional CB-197 step-7 ownership repair. Row979 staged-only, CP3/497/D0/H4, production acceptance and activation held. Stable 67/17/50, debt1/deferred81.

## HISTORY — TB-EXEC-174 rejected; TB-REV-174 review completed (2026-11-23 UTC)

- [x] CB-195 source `29415df1ca8d76825a531092f65ff85e4ecd3b9d` compiled GMP/GMPXX, artifact `14832291155`; no CB runtime.
- [x] `M6-CP3-TB-EXEC-174-P13-RETRACE-ORACLE-FULL-GATE` — artifact-only [run 45206305297](https://github.com/akashskypatel/Directional/actions/runs/45206305297), result `14833644440` SHA-256 `f77730c1896c346b15de704c90326a5a6543816a3e8ab553d4d8a70b9e11d5a3`; **991/998 PASS, same seven mechanical RED**, 1079 membership, 2004/2004 checksums. Rows 997/998 PASS; 996/996 inherited rows agree with TB173 under N1–N3 (row179 record reorder proven). Rejected, not production acceptance. [Report](.agents/Directional/Architecture_M6_CP3_TB174_P13_Retrace_Oracle_Full_Gate_Execution_Report_20261123.md).
- [x] **DONE 1** `M6-CP3-TB-REV-174-P13-RETRACE-ORACLE-FULL-GATE` — independent review of immutable result/previous archives and owner decisions; **do not start during TB174**.
- [ ] 2 CB-196 arrival-port receipt (only if frozen by TB-REV-174) → TB-EXEC-175 → TB-REV-175.
- [ ] 3 CB-197 A2a step-7 selection + port-set readers + region-owns-face assertion → TB-EXEC-176 (after authorized Review).
- [ ] 4 Row979 staged `RegionContainsInteriorSingularity` vertex8, Branch A activation, CB-190; E5 dropped overlap/touch and per-grazing-edge count remain deferred.

```text
(superseded) NEXT_TURN: M6-CP3-TB-REV-174-P13-RETRACE-ORACLE-FULL-GATE
Owner: independent Test + Benchmark Review; do not mutate source, tests, fixtures, selectors or manifests
TB174 execution: 45206305297; result 14833644440, ZIP SHA-256 f77730c1896c346b15de704c90326a5a6543816a3e8ab553d4d8a70b9e11d5a3
Exact source: 29415df1ca8d76825a531092f65ff85e4ecd3b9d; package 14832291155; GMP/GMPXX, runtimeExecution=false in CB195
Full gate: 998 executed, 991 PASS, 7 RED rows 445/652/653/656/658/660/786; membership 1079; internal hashes 2004/2004
Comparison: TB173 artifact 14821438542, 996 identical ledger identities/verdicts; raw 741 identical, 254 N1/N2, row179 N3 24 exact record reorder; rows 997/998 PASS
Accepted authority: TB169 993/993, CP2 491/491; TB174 CP2 candidate 490/491; stable 67/17/50 debt1 deferred81
Review: reject promotion; independently verify N3 and unchanged RED; freeze or refuse CB-196 arrival-port receipt; do not run CB196 in Review
No production census, CB/patch, or CP3/497/D0/H4 promotion.
```

## HISTORY — TB-REV-173 independent review; D13 then marked user-pending (2026-11-23 UTC)

- [x] `M6-CP3-CB-194-P13-EXACT-SOURCE-PATH-SHARED-EDGE-ORACLE` — GMP/GMPXX compiled source `fae9eb71bb5806d71901cc2ccb8c925201be0c0a`, package `14820355596`, `runtimeExecution=false`.
- [x] `M6-CP3-TB-EXEC-173-P13-SHARED-EDGE-ORACLE-FULL-GATE` — immutable 996-case [run 45180338549](https://github.com/akashskypatel/Directional/actions/runs/45180338549), artifact `14821438542`, **989/996 PASS, seven mechanical RED**, membership 1077, new oracle rows 995/996 PASS, TB172 shared 994-row logs/results unchanged under N1–N2. **Rejected**, not production acceptance. [Execution report](.agents/Directional/Architecture_M6_CP3_TB173_P13_Shared_Edge_Oracle_Full_Gate_Execution_Report_20261123.md).
- [x] **Independent review:** `M6-CP3-TB-REV-173-P13-SHARED-EDGE-ORACLE-FULL-GATE` — 996-case rejected gate, exact 491/994 selector-prefix hashes and 994 normalized transcript identities independently verified; source-path oracle passes isolated non-vacuity but is not wired in production. [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_173_Shared_Edge_Oracle_Independent_Review_20261123.md).
- [ ] **OWNER D13 DECISION REQUIRED:** when a trace arrives on its singularity port, choose the arrival-ownership rule; option A recommended, not approved. Do not start CB-195/CB-196 or activate. Conditional CB-195 arrival-port receipt and shared-edge producer proof has falsifiers in the review.
- [ ] **D13 PENDING (user):** review must re-ask trace arrival along its singularity port before A2a change authorization.
- [ ] **HELD:** CB-195/CB-196, row979, Branch A activation, CB-190, CP3/497/D0/H4.
- Baseline TB169 accepted **993/993**, CP2 accepted **491/491**; stable **67/17/50**, debt1, deferred81 unchanged.

(Superseded by the D13 resolution above.)

## HISTORY — TB-REV-172 independent and adversarial rejection; CB-194 all-piece interval receipt next (2026-11-23 UTC)

- [x] CB-193 applied the exact test-only along-edge visit receipt; GMP/GMPXX compiled artifact `14805640405`, source `587b8ba7b1a52409d2fd95cff99dbb9d1da8f881`.
- [x] TB-EXEC-172 — immutable artifact-only 994-case [run 45149928894](https://github.com/akashskypatel/Directional/actions/runs/45149928894), result `14805479282`; **987/994**, 7 mechanical RED, CP2 490/491, membership 1075; row652 exact receipt and independent comparison in [execution report](.agents/Directional/Architecture_M6_CP3_TB172_P13_Along_Edge_Visit_Region_Receipt_Full_Gate_Execution_Report_20261123.md). Semantic gate remains rejected. No production acceptance.
- [x] TB-REV-172 independently verified TB171/TB172 ZIP/member hashes, N1–N3 (5 nonallowed assertion-location shifts), seven RED, and 58 edge visits. Four lens pairs share exact reversed **opening-piece edge IDs** with face/opposite-face swaps; each visit can have a second piece not printed. No complete path, exact intervals or positive/zero-area proof. [Adversarial](.agents/Directional/Architecture_M6_CP3_TB_REV_172_Adversarial_Review_20261123.md). [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_172_Along_Edge_Visit_Region_Receipt_Independent_Review_20261123.md).
- [ ] **1 NEXT** `M6-CP3-CB-194-P13-CO-CARRIER-INTERVAL-IDENTITY-RECEIPT` — compile-only, test-receipt-only full one/two-piece counts, all exact endpoint parameters, interval orientation, sheet/unique edge checks and trace pairing for the four H-lens carriers. No code repair, runtime, test assertion, selector, or opposite-face credit change. STOP on unavailable exact source values; independent TB/Review follows.
- [ ] **2 HELD** row979 staged `RegionContainsInteriorSingularity`; production sphere, CP3/497/D0/H4 activation, CB-190 and further source work require a separate authorized turn.

Historical accepted TB169 993/993, CP2 491/491; stable **67/17/50**, debt1, deferred81. No new accepted event.

NEXT_TURN: M6-CP3-CB-194-P13-CO-CARRIER-INTERVAL-IDENTITY-RECEIPT

## HISTORY — TB-REV-171 independently REJECTED; narrow CB-193 receipt next (2026-11-23 UTC)

- [x] `M6-CP3-TB-REV-171-P13-ALONG-EDGE-FACE-PIECE-FULL-GATE`: independent immutable TB169/TB171 archive checks and N1–N3 comparison confirm **987/994**, 7 mechanical RED, 21 off-row changes, 300 absent diagnostic records, CP2 candidate 490/491, row994 PASS, row979 staged-only. [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_171_Along_Edge_Face_Piece_Independent_Review_20261123.md). TB169 remains accepted **993/993**, CP2 **491/491**; stable **67/17/50**, debt1, deferred81. No production acceptance.
- [ ] **ONLY NEXT:** `M6-CP3-CB-193-P13-EMPTY-REGION-DRAFT-OWNERSHIP-RECEIPT` — Code + Build, measurement-only exact empty-elected-region draft index/orbit, face-fragment ownership and non-exterior selection; compile only with GMP/GMPXX; independent TB and Review required before any correction or promotion. No tests in CB. No broad cleanup, new selector or activation.
- [ ] Held: CB190 diagnostic-only debt, CP3/497/D0/H4, sphere production, V3b/Y7, activation, and M7/M8. The seven mechanical controls remain RED until a separately justified source repair passes a new full gate.

(superseded) NEXT_TURN: M6-CP3-CB-193-P13-EMPTY-REGION-DRAFT-OWNERSHIP-RECEIPT

## HISTORY — TB-EXEC-171 RED; independent TB-REV-171 next (2026-11-23 UTC)

- [x] `M6-CP3-CB-192-P13-ALONG-EDGE-FACE-PIECE-CLASSIFIER`: exact reviewed classifier and falsifier compiled under GMP/GMPXX, source `462010254fa90bf6c853768019bcfc9132b5c631`, artifact `14797941489`; compile-only, no prior runtime in CB.
- [x] `M6-CP3-TB-EXEC-171-P13-ALONG-EDGE-FACE-PIECE-FULL-GATE`: immutable artifact-only 994-case [run 45133081384](https://github.com/akashskypatel/Directional/actions/runs/45133081384), result `14799346720` (`b79b5cc2…43d0c`), **987/994 PASS, 7 RED**, CP2 **490/491**, membership **1075**, internal hashes **1996/1996**. Row994 PASS; seven mechanical controls 445/652/653/656/658/660/786 still RED. N1–N3 yields **21 unauthorized off-row differences**, **300 missing diagnostic records**. Row652 moves to `RegionElectedCutComponentEmpty` at `RegionConstruction`; row979 remains staged `RegionContainsInteriorSingularity`. No build, rerun, census, selector, fixture, source/test edit or promotion. [Execution report](.agents/Directional/Architecture_M6_CP3_TB171_P13_Along_Edge_Face_Piece_Full_Gate_Execution_Report_20261123.md).
- [ ] **1 NEXT:** `M6-CP3-TB-REV-171-P13-ALONG-EDGE-FACE-PIECE-FULL-GATE` — independent, runtime-free Review of both immutable TB169 and TB171 archives, seven mechanical REDs, 21 changed rows, 300 lost complete records, row994 and new typed row652 stop. Determine a single narrow reviewed correction or further evidence requirement. This rejected gate **does not** authorize activation or another TB execution.
- [ ] **2 CONDITIONAL, held:** only after review and a later successful corrective Code + Build / full Test + Benchmark gate, reconsider sphere staged plan; activation CB → production census TB → parameter deletion CB → V3b → R1 → O48 remain conditional, not authorized now. CB-190 diagnostics remain off the critical path.
- Historical stable **67 events / 17 categories / 50 recurrences**, produced-witness debt **1**, deferred **81**; same TB170 accepted-green mechanical regression remains unresolved, without a new stable count. Latest accepted gate TB169 **993/993**, CP2 **491/491**; CP3/497/D0/H4 and production sphere held.

NEXT_TURN: M6-CP3-TB-REV-171-P13-ALONG-EDGE-FACE-PIECE-FULL-GATE

## HISTORY — TB-REV-170 independent review: rejected gate (2026-11-23 UTC)

- [x] `M6-CP3-TB-REV-170-P13-CORNER-VISIT-READER-FULL-GATE`: independent artifacts and row comparison, full gate rejected at **986/993**, 7 RED incl accepted CP2 row445. Row 979 later-stage sphere receipt remains unpromoted. [Review](.agents/Directional/Architecture_M6_CP3_TB_REV_170_Corner_Visit_Reader_Independent_Review_20261123.md).
- [x] ~~**1 NEXT:** `M6-CP3-CB-191-P13-MECHANICAL-FACE-CUT-REASON-RECEIPT`~~ (withdrawn by adversarial A1) — Code + Build measurement-only exact partition reason and source face at `(1,4,139)` from frozen 1,708-byte [diff](.agents/Directional/Architecture_M6_CP3_CB191_P13_Mechanical_Face_Cut_Reason_Receipt_Exact.diff) SHA-256 `aa2ff1852292bdcda1d0fcd16088400e6c56f8f3faadc051b1794d2a36d0792f`; full piece lineage deferred if reason is insufficient; no source behavior change, test execution, selector, activation or unrelated diagnostics. Fix requires a later reviewed diff. Exact patch frozen; compile only in CB-191.
- [ ] **2 LATER:** artifact-only full 993-case TB, then independent Review to separate failure reason from repair. Maintain W5 Branch B and preserve TB169 993/993 as latest accepted full gate.
- [ ] **Held:** CB-190 S4/S6/S7 diagnostic comments, CP3/497/D0/H4, production sphere, V3b, Y7, activations. Counts **67/17/50**, debt1, deferred81; accepted CP2 selector still frozen at 491 identities, TB170 is nonaccepted 490/491.

(superseded) NEXT_TURN: M6-CP3-CB-191-P13-MECHANICAL-FACE-CUT-REASON-RECEIPT

## HISTORY — CB-189 exact corner reader compiled; TB-EXEC-170 NEXT (2026-11-23 UTC)

- [x] CB-189 applied the exact reviewed 19,255-byte diff `6e391678…e3b8` to the two `GlobalTopologyPlan` source files. Source `178f17dd59aa9c61c2e6462e2378e3a42b0ee4f7`. Eight-target GNU Multiple Precision (GMP/GMPXX) compile run `45113944225` passed with `runtimeExecution=false`, package `14790917101` (SHA-256 `0432359393d37cf00b9654339c832263f648733237005171ff3a8eb9cfa1ddfd`). [Record](.agents/Directional/Architecture_M6_CP3_CB189_P13_Corner_Visit_Reader_Code_Build_Record_20261123.md).
- [ ] **1 NEXT** `M6-CP3-TB-EXEC-170-P13-CORNER-VISIT-READER-FULL-GATE`: artifact-only 993-row test gate, no rebuild. All rows except 979 equal TB169 under N1–N3; row 652 PASS. Row 979 is a measurement of the corner-stage result. Compare strictly and report any new typed failure. No census.
- [ ] 2 `M6-CP3-TB-REV-170-P13-CORNER-VISIT-READER-FULL-GATE`: independent review and one exact later plan.
- [ ] 3 Branch A (staged plan built): activation CB then TB then separate parameter-deletion CB, V3b, R1, O48; or Branch B (next typed stage): independent receipt or narrow repair. Neither branch starts in CB-189.
- [ ] 4 CB-190 S4/S6/S7 diagnostic conformity, off critical path.
- Held: CP3/497/D0/H4; production sphere `CutSearchExhaustedBeforeCellularity`. Latest accepted test TB169 993/993, CP2 491/491, membership 1074; stable 66/17/49, debt1, deferred81.

```
NEXT_TURN: M6-CP3-TB-EXEC-170-P13-CORNER-VISIT-READER-FULL-GATE
Owner: Test + Benchmark agent, artifact-only full gate; do not rebuild
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_169_Adversarial_Review_20261123.md W1-W6 and the frozen TB168 993-row manifest
Source: 178f17dd59aa9c61c2e6462e2378e3a42b0ee4f7
Compile: 45113944225; package 14790917101; SHA-256 0432359393d37cf00b9654339c832263f648733237005171ff3a8eb9cfa1ddfd; runtimeExecution=false
Test comparator: TB169 run 45104059492, artifact 14787082075; 993/993 PASS, CP2 491/491, membership 1074; N1-N3 equivalence for all rows other than 979; row 652 PASS
Row 979: measure actual typed result; W2 prediction is not an accepted fact; report a new-code outcome; other differences STOP to Review; no census
Then: M6-CP3-TB-REV-170-P13-CORNER-VISIT-READER-FULL-GATE (separate turn)
Do not: run CB-189 successor in this turn, modify test source or selectors, activate or promote CP3/497/D0/H4
```

## HISTORY — TB-REV-169 independent review complete; CB-189 was next (2026-11-23 UTC)

- [x] `M6-CP3-CB-188-P13-REGION-VISIT-READER`: exact 5171-byte diff `5f06c14b…5944`, only `src/geometry/GlobalTopologyPlan.cpp`. Source `b2e976f204fa5b2988a9cbe5a77defd106a96aad`. Eight-target GMP/GMPXX [compile run 45101939539](https://github.com/akashskypatel/Directional/actions/runs/45101939539) PASS; package `14786260085`, ZIP SHA-256 `d877a0ea4c05cfe93275506823652abb6b0e012dd3a5925103606e28e69625a5`, `runtimeExecution=false`. See [CB-188 record](.agents/Directional/Architecture_M6_CP3_CB188_P13_Region_Visit_Reader_Code_Build_Record_20261123.md). No tests or benchmarks executed.
- [x] `M6-CP3-TB-EXEC-169-P13-REGION-VISIT-READER-FULL-GATE`: immutable package `14786260085`, [run 45104059492](https://github.com/akashskypatel/Directional/actions/runs/45104059492), result `14787082075` (`dc15a8df…04e5`), **993/993 PASS**, CP2 **491/491**, membership **1074**, 1994/1994 internal hashes. All 993 rows identical to TB168 under N1–N3 with only four approved row979 face-count changes (4 chords, 5 fragments, 5 owners, 0 deficit); staged `SourceFaceCarriesMultipleTraceCuts` remains. No census, source/test/selector mutation or rebuild. [Report](.agents/Directional/Architecture_M6_CP3_TB169_P13_Region_Visit_Reader_Full_Gate_Execution_Report_20261123.md).
- [x] `M6-CP3-TB-REV-169-P13-REGION-VISIT-READER-FULL-GATE`: [independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_169_Region_Visit_Reader_Independent_Review_20261123.md) accepts the exact TB169 narrow count correction after full immutable 993-row N1–N3 check. No product or CP3 promotion.
- [ ] **1 NEXT** `M6-CP3-CB-189-P13-CORNER-VISIT-READER`: one separate Code + Build turn; amended frozen diff `6e391678…e3b8` on exact CB-188 postimage, six enum guards, compile only, no runtime.
- [ ] 4 TB-EXEC-170 → TB-REV-170. Row 979 must build the staged plan or reach the next typed stage; row 652 remains PASS. C1/C2 count as witnessed only when printed.
- [ ] 5 CB-190 diagnostics S4/S6/S7, off critical path.
- [ ] 6 Activation (V3/V4/V5/V10/V11) → TB → V3b → R1 → O48, only after the staged plan builds.
- Held: CP3/497/D0/H4; production sphere `CutSearchExhaustedBeforeCellularity`. Stable 66/17/49, debt1, deferred81; TB169 is the latest executed gate; no new regression candidate.

```
NEXT_TURN: M6-CP3-CB-189-P13-CORNER-VISIT-READER
Owner: Code + Build; apply only the frozen amended corner reader and compile, no test execution
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_169_Region_Visit_Reader_Independent_Review_20261123.md; TB-REV-168 Q1-Q7; exact diff .agents/Directional/Architecture_M6_CP3_CB189_P13_Corner_Visit_Reader_Exact.diff SHA-256 6e391678934f776d83b1bbae6652724e080763329d6171c7cdb1c5663259e3b8
Tested source: b2e976f204fa5b2988a9cbe5a77defd106a96aad
Immutable package: 14786260085, compile run 45101939539
Result: run 45104059492, artifact 14787082075, 993/993 PASS, CP2 491/491, membership 1074
Gate: 993 row-by-row N1-N3 predecessor matches; four row979 faces exactly 4 chords, 5 expected, 5 owned, 0 deficit
Typed stop: SourceFaceCarriesMultipleTraceCuts on 6-8-9; production sphere still CutSearchExhaustedBeforeCellularity
Regression: stable 66/17/49, debt1, deferred81; no new observed candidate; no census
Stop: preimage/hash mismatch or compile failure; no runtime. Do not edit tests/selectors, activate or promote CP3/497/D0/H4
```

## HISTORY — TB-EXEC-168 993/993 PASS; TB-REV-168 was next (2026-11-23 UTC)

- [x] TB-REV-167 adversarial continuation: [record](.agents/Directional/Architecture_M6_CP3_TB_REV_167_Adversarial_Review_20261123.md) (P1–P8).
  - Upheld: TB167 989/989 and the S1 coupling.
  - Withdrawn: the prose CB-187 plan, the v1–v5 candidates and the S5 STOP. The STOP fires on sphere faces `18-19-24` and `25-27-28`; the `k+1` ceiling is sound.
  - S4/S6/S7 are diagnostics only and move to CB-190.
- [x] `M6-CP3-CB-187-P13-ARC-FACE-VISIT-ADAPTER`: exact diff `806a64fe…96ac` (pure, unwired `arc_face_visits` and 4 tests) committed as `486704038a6bf659a253a2e2f99edde5d03c7ffe`; eight-target GMP/GMPXX compile run 45090657623, package `14781561211`; see [CB-187 record](.agents/Directional/Architecture_M6_CP3_CB187_P13_Arc_Face_Visit_Adapter_Code_Build_Record_20261123.md). No runtime.
- [x] `M6-CP3-TB-EXEC-168-P13-ARC-FACE-VISIT-ADAPTER-FULL-GATE`: 993/993 PASS, CP2 491/491, membership 1074; 989 predecessor rows unchanged under N1–N3, four new tests PASS; run 45092627119; [report](.agents/Directional/Architecture_M6_CP3_TB168_P13_Arc_Face_Visit_Adapter_Full_Gate_Execution_Report_20261123.md). No census.
- [ ] **1 NEXT** `M6-CP3-TB-REV-168-P13-ARC-FACE-VISIT-ADAPTER-FULL-GATE`: freeze exact CB-188 and CB-189 diffs from contracts R1–R4 and C1–C4.
- [ ] 2 CB-188 (region reader on visits) → TB-EXEC/REV-169: row 979's four slide faces show chords 4 and owners 5; every other row unchanged.
- [ ] 3 CB-189 (corner reader via `partition_face_corners`, every cut-side orbit keyed) → TB-EXEC/REV-170: staged plan built, or the next typed stage.
- [ ] 4 CB-190: S4/S6/S7 diagnostic conformity, off the critical path.
- [ ] 5 Activation (V3/V4/V5/V10/V11) → TB → V3b → R1 → O48.
- Held: CP3/497/D0/H4; production sphere `CutSearchExhaustedBeforeCellularity`. Stable 66/17/49, debt1, deferred81.

```
NEXT_TURN: M6-CP3-TB-REV-168-P13-ARC-FACE-VISIT-ADAPTER-FULL-GATE
Owner: independent Review agent; runtime-free re-derivation, freeze exact CB-188 and CB-189 diffs
Authority: .agents/Directional/Architecture_M6_CP3_TB168_P13_Arc_Face_Visit_Adapter_Full_Gate_Execution_Report_20261123.md and .agents/Directional/Architecture_M6_CP3_TB_REV_167_Adversarial_Review_20261123.md (R1–R4, C1–C4)
Evidence: source 486704038a6bf659a253a2e2f99edde5d03c7ffe; package 14781561211; execution run 45092627119; artifact 14781634158; ZIP SHA-256 db2f8f2981c7c2ac914f59598a1e40c553ea8b94b21a23e41b84e74dd1aafb09
Accepted gate: 993/993 PASS; CP2 491/491; membership 1074; TB167 prefix 989 rows unchanged under N1–N3, four new ArcFaceVisits PASS, no census
Then: CB-188 Code + Build only after TB-REV-168 exact-diff review; CB-189 remains a separate later turn
Do not: execute successor in this TB168 turn, rebuild, edit tests or selectors, activate or promote CP3/497/D0/H4
```

## HISTORY — TB-REV-167 independent review; prose CB-187 plan (withdrawn by the adversarial continuation) (2026-11-22 UTC)

- [x] CB-186 pure face-cut corner helper and five test cases compiled, source `b500c425063dbc5c09f13cd08b811cacba0e3afe`, package `14769469723`, GMP/GMPXX.
- [x] TB-EXEC-167: [TB167 report](.agents/Directional/Architecture_M6_CP3_TB167_P13_Face_Cut_Corner_Partition_Helper_Full_Gate_Execution_Report_20261122.md); 989/989 PASS, CP2 491/491, 1070 membership, TB166 rows 1–984 unchanged under N1–N3, last five PASS, no census or rebuild.
- [x] **REVIEW COMPLETE:** `M6-CP3-TB-REV-167-P13-FACE-CUT-CORNER-PARTITION-HELPER-FULL-GATE` independently accepted TB167 989/989, CP2 491/491, membership 1070, 984 N1–N3 predecessor comparisons and five new helper cases. Frozen exactly one [CB-187 Code + Build plan](.agents/Directional/Architecture_M6_CP3_CB187_P13_Exact_Face_Cut_Reader_Code_Build_Plan_20261122.md). No production, test, build or selector source change in Review; stable 66/17/49, debt1, deferred81. CB-187 source patch v5 is unapproved reference only.
- [ ] **Measured S1 follow-up (TB167 staged, unpromoted):** TB167 row979 independently confirms four affected faces: `6-8-9` (edge-only arc1), `16-20-21` (arc3), `32-33-34` (arc26), `40-45-46` (arc28). Every face has 4 face-interior piece visits plus 1 edge-only visit, while the original region diagnostic reports 5 trace chords and 6 expected/owned fragments. Raw log SHA-256 `9ba93a4f1d005b84d1d39f771f2c8764bc31d415a5e1c9e94e65d8b421f0b471`. This is a measured staged discrepancy, not a new accepted-green failure. The old owner labels are measured; the true count of planar source-face fragments remains unproved without the independent exact contact graph. Do not treat an equal erroneous fragment count and owner count as evidence of a correct partition.
- [ ] **S6 vertex-end regression test still required:** The CB-187 requirements assign forward/left edge j and reverse/right edge (j+2) at a true directed source-vertex exit. The code remains uncompiled and unexecuted. Add a real edge-to-vertex path with both traversal directions and face orientations; prove the exact two incident edge owners or report a typed STOP. No stable regression has been observed.
- [ ] **CB-187 exact negative tests — Code + Build scope:** Reuse exact published `GlobalTopologyArc.sourcePath` and its grouping. Derive the independent local graph fragment count `F=1+E-V+C0`. Require exact node/crossing/overlap validation. Extend fragment reconciliation to detect deficits as well as excess owners after the correct expected count is independently proved. Verify the reversed vertex-exit edge assignment (forward→edge j, reverse→edge j+2), including reversed travel and source face orientation. TB167 `exit=-` is not proof of a face-interior endpoint: inspect canonical `sourcePath`. The existing source-contact producer test is not a plan oracle. Preserved independent source reasoning `/Directional/Recovery/TB_REV_167_S5_S6_Exact_Interior_Graph_And_Vertex_Sides_Review_20261122.md`, SHA-256 `2ed4551c94713d80e7932c1a93431c46635229231e1ab37ea81b3705692c0e8c`. Freeze CB-187 only after a verified exact implementation and strict falsifiers, including full staged-sphere disc certification. A typed unsupported interior graph must remain RED in that gate. No changes to accepted 989 selector rows, stable 66/17/49, debt1, deferred81.
- [ ] ~~NEXT~~ WITHDRAWN (P2–P7) `M6-CP3-CB-187-P13-EXACT-FACE-CUT-READER`. Implement S1–S7 from the [frozen plan](.agents/Directional/Architecture_M6_CP3_CB187_P13_Exact_Face_Cut_Reader_Code_Build_Plan_20261122.md). Preserve TB167 accepted header plus 989 rows byte-identically (SHA-256 `5c0841993d9b9c5537a3b78a3f7df39e61ee82e09b1ce9b4be3f4510ff088c50`); keep strict staged-sphere row990, add non-vacuous negative rows for interior-node STOP, source-vertex exit, later-pair conflict, and clipped-edge mismatch replay. Build/link with GMP/GMPXX through GitHub compile workflow ONLY (`runtimeExecution=false`), then package. No test runtime in CB. Candidate v5 recovery ZIP SHA-256 `23fad7c70ac0e815e1011de0ff4930f9736af93a3617dc199d372542dda82194` is uncompiled reference and must be corrected before any claimed success.
- [ ] **After CB-187 COMPLETE only:** TB-EXEC-168 artifact-only full gate → independent TB-REV-168. Conditional CB-188 activation / TB169 / CB-189 V3b / R1 / O48 remain future, not authorized to start now.
- Held: G2/G3 and RA-275 S4a, `SourceFaceCarriesMultipleTraceCuts` at `6-8-9`, sphere production `CutSearchExhaustedBeforeCellularity`, CP3/497/D0/H4. Stable 66/17/49, debt1, deferred81.

```
SUPERSEDED (P2–P7) — CURRENT_TURN: M6-CP3-CB-187-P13-EXACT-FACE-CUT-READER
Owner: Code + Build
Authority: .agents/Directional/Architecture_M6_CP3_CB187_P13_Exact_Face_Cut_Reader_Code_Build_Plan_20261122.md
Run: 45063416334; result artifact 14770748728; source b500c425063dbc5c09f13cd08b811cacba0e3afe
Rules accepted: 989/989, CP2 491/491, 1070 membership, N1–N3 predecessor equality, five helper cases PASS
Scope: review exact evidence; freeze CB-187 only after independent validation. No source edit, build or runtime in Review.
```

## HISTORY — TB-REV-166 independent review; prose CB-186 (withdrawn by the adversarial continuation) (2026-11-22 UTC)

- [x] `M6-CP3-CB-185-P13-STAGED-MULTI-CUT-FACE-RECEIPT`: test-only receipt compiled at `2c1ec9ab370ed0e9d533d7694e03b486916b9b1a`, GMP/GMPXX package `14765117630` ([record](.agents/Directional/Architecture_M6_CP3_CB185_P13_Staged_Multi_Cut_Face_Receipt_Code_Build_Record_20261122.md)).
- [x] `M6-CP3-TB-EXEC-166-P13-STAGED-MULTI-CUT-FACE-RECEIPT-FULL-GATE`: [run 45052316075](https://github.com/akashskypatel/Directional/actions/runs/45052316075), result `14765434765` ZIP SHA-256 `9826a9219fc73b691048cff02913ebd500dc842df73700aa39eaf3126316f044`. **984/984 PASS; CP2 491/491; 1065 membership; 983/983 unchanged rows N1–N3; row979 179 new verbatim lines; all six frozen rules PASS**. No census, rebuild or product edit. [Report](.agents/Directional/Architecture_M6_CP3_TB166_P13_Staged_Multi_Cut_Face_Receipt_Full_Gate_Execution_Report_20261122.md) and [raw evidence](.agents/Directional/evidence/Architecture_M6_CP3_TB166_P13_Staged_Multi_Cut_Face_Receipt_Raw_20261122.txt).
- [x] `M6-CP3-TB-REV-166-P13-STAGED-MULTI-CUT-FACE-RECEIPT-FULL-GATE`: [Architecture_M6_CP3_TB_REV_166_Staged_Multi_Cut_Face_Receipt_Independent_Review_20261122.md](.agents/Directional/Architecture_M6_CP3_TB_REV_166_Staged_Multi_Cut_Face_Receipt_Independent_Review_20261122.md) independently verified 984/984, 179 receipt lines and K5. No departing port is edge-supported; 10 arrivals terminate at singular nodes. No source/runtime edit.
- [ ] ~~NEXT~~ WITHDRAWN (L2–L7) `M6-CP3-CB-186-P13-EXACT-BOUNDARY-WALK-CORNER-PARTITION-HELPER`: pure exact boundary-walk helper with 6-8-9, nested-chord and strict invalid-negative cases; GMP compile-only. Separate `M6-CP3-CB-187-P13-STAGED-MULTI-CUT-CORNER-READER-SWITCH` is prospective, not part of this turn.
- [ ] Prospective only: CB-187 → TB-EXEC/REV-167 → CB-188 activation → TB-EXEC/REV-168 → CB-189 V3b → R1 → O48.

Sphere staged plan remains `SourceFaceCarriesMultipleTraceCuts` on face `6-8-9`; production sphere still fails `CutSearchExhaustedBeforeCellularity`. K5 edge-supported overlap discharged for the current witness; carried G2/G3, RA-274/RA-275 S4a, Y7, Z5, X4/H5, TB-REV-159-U3/V3–V11, W3/W4/W6/W7, RA-281 F1–F3, Amendment 14, O47/C5/O48/O49 and sphere χ+4. Stable **66/17/49**, debt **1**, deferred **81**. CP3/497/D0/H4 remain unpromoted.

## HISTORY — TB-REV-165 review record: seed switch accepted; CB-185 v1 (withdrawn by the adversarial continuation) (2026-11-22 UTC)

[TB-REV-165 review](.agents/Directional/Architecture_M6_CP3_TB_REV_165_Nearest_Chord_Seed_Full_Gate_Review_20261122.md), G1–G5:
- **F1 fault:** the TB165 STOP comes from my TB-REV-164 rule 3, not the product. Established is encoded as 0, not 2 (`SurfaceCutGraph.h:84`). The 21 extra lines are nearest-chord seeds that agree with components 0, 2, 3 and 4, which were already established.
- **Seed switch accepted:** components 1 and 5 got orbit 6/12; 192/192 established; `sourceFaceCellularity=1`; all other rows and the census unchanged.
- **G1:** Z6 is closed. The 8 singularities each start 3 traces, and none touches the vertex-12/37 stars.
- **G2/G3:** the next stop is the plan's one-cut-per-face corner reader (`GlobalTopologyPlan.cpp:531`) at `6-8-9`. That face holds a singular corner with rays, slide arrivals, and a segment split by a node. The reader takes carriers from whole segments, not each arc's own pieces (an RA-275 S4a site).
- **G4/G5:** measure every multi-cut face before defining the rule; activation waits until the staged plan builds.

```
SUPERSEDED (K4) — M6-CP3-CB-185 v1
Owner: implementation agent (Code + Build, compile only)
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_165_Nearest_Chord_Seed_Full_Gate_Review_20261122.md (G1–G5)
Apply exactly: .agents/Directional/Architecture_M6_CP3_CB185_P13_Staged_Multi_Cut_Face_Receipt_Exact.diff
  SHA-256 77e025a862f82348765765d64c8af89a0c5d42c99e4375a2b1b1d6ea8ba7159d (test-only, +81/−0)
  tests/FieldAlignedCurveNetworkTests.cpp: fea486ed…68e27 -> d417d635e1bcd887d4f3eefce27513464ff6e316c38525e26ed41e76ad960e0d
Build: dispatcher compile, GMP/GMPXX targets, runtimeExecution=false
Then: M6-CP3-TB-EXEC-166-P13-STAGED-MULTI-CUT-FACE-RECEIPT-FULL-GATE (manifest 8d56ee1d…1e69, 984 rows; no census; rules 1–6)
  -> M6-CP3-CB-186-P13-EXACT-BOUNDARY-WALK-CORNER-PARTITION-HELPER (exact face-boundary partition; no face-type classifier)
On failure/blocker: hash mismatch or compile failure -> STATUS BLOCKED; return to Review
Do not: edit beyond the diff; change product source; run tests; change selectors or manifests; activate; promote CP3/497/D0/H4
```

Turn sequence:
- [x] CB-183 → CB-184 → TB-EXEC-165 (STOP) → TB-REV-165 (seed switch accepted)
- [ ] **NEXT** CB-185: test-only multi-cut face receipt, compile only
- [ ] TB-EXEC-166: 984 rows, row-979 receipt, no census
- [x] TB-REV-166: freezes CB-186 pure exact boundary partition and later CB-187 arc-piece reader; K5 edge-supported co-trace absent on current witness.
- [ ] CB-186 → CB-187 → TB-EXEC/REV-167 (staged plan built, or next stage)
- [ ] CB-188 activation (V3–V5, V10, V11) → TB-EXEC/REV-168 → CB-189 V3b → R1 → O48

Carried: Y7 (narrowed by Z3), Z5 (disc fixtures), X4/H5, TB-REV-159-U3/V3–V11, W3/W4/W6/W7, RA-281 F1–F3, Amendment 14, O47/C5/O48/O49, sphere χ+4. No selector or production promotion.

## HISTORY — TB165 acceptance STOP; Review required (2026-11-22 UTC)

Canonical `M6-CP3-TB-EXEC-165-P13-NEAREST-CHORD-SEED-FULL-GATE` executed existing immutable package without rebuild. Full gate **984/984 PASS** (CP2 491/491), other 981 predecessor rows unchanged; census **3/3** unchanged. Frozen acceptance **rule 3 fails**: 37 `SphereStagedNearestChordSeed` lines, all `status=0`; frozen prediction requires 16, `status=2`. The target 16 edges have orbit 6/12, but components 0/2/3/4 supply 21 more. Owners 192 established, sourceFaceCellularity=1; staged plan now fails `SourceFaceCarriesMultipleTraceCuts` at `6-8-9`. [Exact report](.agents/Directional/Architecture_M6_CP3_TB165_P13_Nearest_Chord_Seed_Full_Gate_Execution_Report_20261122.md). **TB165-F1** is a non-stable acceptance-falsifier; stable 66/17/49, debt1, deferred81 unchanged. No CP3/497/D0/H4 or production promotion.

Required route: **STOP and independent `M6-CP3-TB-REV-165-P13-NEAREST-CHORD-SEED-FULL-GATE`**, adjudicate frozen predictions versus actual 37 statuses, source scope Z2/Z3/Z5, singularity risk Z6 and new plan locus. Do not start review or CB-185 in the TB165 execution turn; only Review can freeze any corrective plan.

## HISTORY — CB-184 compiled; TB-EXEC-165 was next (2026-11-22 UTC)

[Adversarial record](.agents/Directional/Architecture_M6_CP3_TB_REV_164_Adversarial_Review_20261122.md), Z1–Z6. TB164 PASS and Y1–Y5 are upheld.
- Z1: the prose site-C seed contract is withdrawn.
- Z2: my CB-182 collection dropped uncertified chords. Fixed by collecting every chord and requiring the selected orbit to be recorded (certified).
- Z3: a face with site-D, turn-back or no-incoming-carrier segments must not seed, so Y7 becomes an exclusion.
- Z4: the cut search reads no owners (`SurfaceCutGraph.cpp:1120`, `:1161`); only `GlobalTopologyPlan` moves. Rows 662 and 788 do not require failure.
- Z5: the singleton `EdgeSideOwner` uncertified-outer hazard is carried.
- Z6: whether vertices 12 and 37 are singularities stays open.

```
NEXT_TURN: M6-CP3-TB-EXEC-165-P13-NEAREST-CHORD-SEED-FULL-GATE
Owner: independent Test + Benchmark execution agent (immutable compiled package; no rebuild)
Authority: .agents/Directional/Architecture_M6_CP3_TB_REV_164_Adversarial_Review_20261122.md (Z1–Z6)
CB-183 compiled: .agents/Directional/Architecture_M6_CP3_CB183_P13_Nearest_Chord_Seed_Decision_Helper_Code_Build_Record_20261122.md
CB184 applied: .agents/Directional/Architecture_M6_CP3_CB184_P13_Nearest_Chord_Seed_Switch_Exact.diff
  SHA-256 fe9576d84e79d125712b847cd345bfe4308ba26a0c88b9ff48e9291c1a6f758a (stacked CB-184; compile only)
  changed paths: include/directional/geometry/SurfaceCutGraph.h; src/geometry/SurfaceCutGraph.cpp; tests/FieldAlignedCurveNetworkTests.cpp
Build: COMPLETE, source 5b5cdf15a670236635d74a15f3791422b182ffe0; run 45039218665, package 14760674864, ZIP e1717c5959346978cff3fee531fb387c26a296572cdee6698c2017e973b9bec3; eight GMP/GMPXX targets; runtimeExecution=false
Then: M6-CP3-TB-EXEC-165-P13-NEAREST-CHORD-SEED-FULL-GATE (manifest 8d56ee1d…1e69, 984 rows + 3-case census; rules 1–5)
  -> M6-CP3-TB-REV-165-P13-NEAREST-CHORD-SEED-FULL-GATE (decision map; Z5/Z6; freeze activation CB-185)
On TB165 RED: follow the frozen independent Review gate; never promote acceptance from this compile-only turn
TB165 boundary: artifact-only; no recompilation, source edits, recovery, selector or manifest edits, or CP3/497/D0/H4 promotion
```

Turn sequence:
- [x] CB-181 → CB-182 → TB-EXEC-164 → TB-REV-164 (independent + adversarial)
- [x] CB-183: pure seed-decision helper + 2 tests, [compiled](.agents/Directional/Architecture_M6_CP3_CB183_P13_Nearest_Chord_Seed_Decision_Helper_Code_Build_Record_20261122.md) at source `639f665942906d02f0dbc4b826ef4d56e3829d5a`
- [x] CB-184: stacked seed switch + row-979 `SphereStagedNearestChordSeed` witness, [compiled](.agents/Directional/Architecture_M6_CP3_CB184_P13_Nearest_Chord_Seed_Switch_Code_Build_Record_20261122.md) at source `5b5cdf15a670236635d74a15f3791422b182ffe0`, eight targets; no runtime
- [ ] **NEXT** TB-EXEC-165: 984 rows + census (artifact-only)
  - predicted: 16 seeds with orbit 6/12 and `status=2`; `established=192`; `sourceFaceCellularity=1`
  - measured, not predicted: the plan stage
- [ ] TB-REV-165
- [ ] CB-185 activation (V3–V5, V10, V11) → TB-EXEC/REV-166 → CB-186 V3b → R1 → RA-275 S4a → O48

Carried: Y7 (narrowed by Z3), Z5, Z6, X4/H5 elsewhere, TB-REV-159-U3/V3–V11, W3/W4/W6/W7, RA-281 F1–F3, RA-275 S4a, Amendment 14, O47/C5/O48/O49, sphere χ+4. No selector or production promotion.

## HISTORY — TB-REV-164 independent review; prose CB-183 (withdrawn by the adversarial continuation) (2026-11-22 UTC)

[Independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_164_Third_Edge_Side_Owner_Census_Independent_Review_20261122.md): immutable TB164 full gate **982/982 PASS**, CP2 **491/491**, census 3/3 unchanged (Cylinder PASS; BunnyRandom/Vase expected RED). All 16 third-edge candidate order predictions match: component1 nearest=6, component5 nearest=12. A Y6 production cellularity premise is **DEFERRED/known RED**, not passed. Site-D Y7 fan evidence is not covered. Stable 66/17/49, debt1, deferred81; CP3/497/D0/H4 held.

SUPERSEDED (Z1) — M6-CP3-CB-183-P13-THIRD-EDGE-SIDE-OWNER-SEED — only site-C seed use of exact `third_edge_side_owner`, compile/package without runtime; STOP on ambiguous, changed original singleton, foreign-sheet owner, conflict or site-D change. Independent TB-EXEC/REV-165 must separately prove sourceFaceCellularity=1 and full gates, or report RED. No selector or production promotion in Review.

- [x] CB-181 exact helper + negative tests, compiled only.
- [x] CB-182 census-only integration, compiled only.
- [x] TB-EXEC-164 982/982 and 3/3 census, immutable source.
- [x] TB-REV-164 independent archive and owner-set review, frozen CB-183 boundary.
- [~] ~~M6-CP3-CB-183-P13-THIRD-EDGE-SIDE-OWNER-SEED~~ withdrawn (Z1).
- [ ] TB-EXEC/REV-165; CB-184 later activation; TB-EXEC/REV-166; CB-185 V3b after activation.

Carried: Y7 site-D fan, X4/H5 elsewhere, TB-REV-159-U3/V3–V11, W3/W4/W6/W7, RA-281 F1–F3, RA-275 S4a, Amendment14, O47/C5/O48/O49, sphere χ+4. No selector or production promotion.

## HISTORY — TB-REV-163 independent review; typed owner-proof STOP (resolved by the adversarial continuation) (2026-11-22 UTC)

[CB-180 code/build record](.agents/Directional/Architecture_M6_CP3_CB180_P13_Staged_Uncut_Owner_Census_Receipt_Code_Build_Record_20261122.md); [adversarial record](.agents/Directional/Architecture_M6_CP3_TB_REV_162_Adversarial_Review_20261122.md) (X1–X6): TB162 PASS and H1 upheld (16 `Unavailable` faces = uncut components 1 and 5, the stars of source vertices 12 and 37). The prose owner-certification CB-180 is withdrawn: it was monolithic, named no rule and left a runtime decision to a compile-only turn (X2). From code: uncut faces get owners only from mandatory/cut arc sides and a boundary seed that needs a non-barrier edge, and trace carriers pass no orbit to the component side, so `Unavailable` can be a rule gap (X3). Candidate H5: the terminal-slit rule treats meeting terminal pieces with different side orbits as free slits (trace 0's terminal arc has orbits 0 and 2; it shares end node 1 with trace 9) (X4).

```
SUPERSEDED_REVIEW_STOP: M6-CP3-TB-REV-163-P13-STAGED-UNCUT-OWNER-CENSUS-RECEIPT-FULL-GATE
Owner: independent review; typed STOP pending REV163-O1 orientation-aware owner proof
Semantic source: 23d66f60d87329e178d9fc3963489cbef088555e
GMP/GMPXX package: 14749353214; compile run 45010876980; ZIP SHA-256 fdcba4479936b7e8b1d3ee955bd1ac069715f4fa513ec874bc4e535a8872a668
Manifest: unchanged TB161 979 rows, SHA-256 e15d616c9af2855b803dea8b5cfc4f5a0529f129c41df0c4fb0131e4ff4e7e8a
Gate: TB163 979/979 PASS and CP2 491/491; rows 1–978 identical to TB162 under N1–N3; row979 all 60 old lines retained, 48 new lines published
TB163 979/979 PASS, no production census; independent TB-REV-163 decides R-a versus H5 versus typed STOP
Do not: rebuild, edit source/tests/manifest, change selectors, switch production
```

Turn sequence:
- [x] CB-179, TB-EXEC-162, TB-REV-162 (independent review and adversarial continuation).
- [x] `M6-CP3-CB-180-P13-STAGED-UNCUT-OWNER-CENSUS-RECEIPT` — exact test-only receipt, eight-target GMP/GMPXX compile only.
- [x] `M6-CP3-TB-EXEC-163-P13-STAGED-UNCUT-OWNER-CENSUS-RECEIPT-FULL-GATE` — [report](.agents/Directional/Architecture_M6_CP3_TB163_P13_Staged_Uncut_Owner_Census_Receipt_Full_Gate_Execution_Report_20261122.md) 979/979 and 491/491; all strict comparisons PASS; 48 new lines published.
- [x] `M6-CP3-TB-REV-163-P13-STAGED-UNCUT-OWNER-CENSUS-RECEIPT-FULL-GATE` — independently verified TB163 full gate; **typed STOP**: neither R-a nor H5 proved; [review](.agents/Directional/Architecture_M6_CP3_TB_REV_163_Staged_Uncut_Owner_Census_Receipt_Independent_Review_20261122.md).
- [x] (RESOLVED by adversarial Y3/Y4) **REV163-O1 REVIEW BLOCKER:** prove directed source-edge-side candidate owner sets, cardinality, component-facing orbit and terminal-slit separation (positive/negative counterexamples); no CB-181/182 until this proof is reviewed.
- [ ] (SUPERSEDED by CURRENT) CB-181: pure helper with positive and negative tests, unwired.
- [ ] (SUPERSEDED by CURRENT: CB-182 is census-only) CB-182: wiring at the single writer → TB-EXEC/REV-164 (staged plan `built` or the next measured stage).
- [ ] CB-183 activation (V11 single-source flag; rows 393/648/858/971/972 from receipts; V5 BunnyRandom falsifier; V10 row 971 STOP-on-red) → TB-EXEC/REV-165.
- [ ] CB-184 V3b node test → R1 slide-start subdivision → RA-275 S4a → O48.

Carried: TB-REV-159-U3, V3–V11, W6, W7, X5 (H2 labels are hard-coded), X6 owner-repair constraints, RA-281 F1–F3, RA-275 S4a, Amendment 14; CP3/497/D0/H4 unpromoted. Stable 66/17/49, debt1, deferred81.

## HISTORY — TB-REV-162 independent review; prose CB-180 (withdrawn by the adversarial continuation) (2026-11-22 UTC)

[Adversarial record](.agents/Directional/Architecture_M6_CP3_TB_REV_161_Adversarial_Review_20261122.md) (W1–W8): TB161 PASS upheld. Row 979 already printed `sourceFaceCellularity=0`, so the first broken invariant is the cut-graph certificate's source-face ownership (single writer `build_source_face_ownership`); the plan's `UncutFaceComponentOrbitSeedNotUnique` is the consumer reporting it (W1). The owner evidence is already computed and formatted by the product (W2), so DEFN-161A (no reachable exit) is withdrawn (W3). TB-REV-160 V8's receipt gap is corrected (W4). Hypotheses H1–H4 with discriminating lines (W5).

```
NEXT_TURN (WITHDRAWN, TB-REV-162 X2): M6-CP3-CB-180-P13-SOURCE-FACE-ORBIT-OWNER-CERTIFICATION
Owner: Code + Build agent (source-attached owner proof at SurfaceCutGraph certificate; compile only; [review](.agents/Directional/Architecture_M6_CP3_TB_REV_162_Staged_Plan_Owner_Evidence_Receipt_Independent_Review_20261122.md))
Exact CB-179 package source: e7318b4ad1f8034f80f9665cf8f4b4a407b20719
Compile: 45001238913, package: 14746066992, ZIP SHA-256: 71fee9687b09b9f15b36adac7bca70ea389bbe4604b97f110499a877ea9846a0
Manifest: gates/Architecture_M6_TB161_P13_Staged_Slide_Entry_Stop_Downstream_Receipt_Full_Gate_Case_Manifest.tsv
SHA-256: e15d616c9af2855b803dea8b5cfc4f5a0529f129c41df0c4fb0131e4ff4e7e8a; 979 rows
Gate: TB162 PASS 979/979, CP2 491/491, rows 1–978 and row979 N1–N3 + five allowed prefixes; run 45002897420 artifact 14746794132
Row979: 41 old lines verbatim; 19 new (16 unavailable owner violations, locus, plan face, summary); full raw receipt evidence in .agents/Directional/evidence
No census (TB161 census authority 14741883606), production change, selector change, or repair
TB-REV-162 classified H1 observed, H2 unproven, H3/H4 absent; CB-180 authorized for unique source-supported owner evidence; production still STOPPED
```

Turn sequence:
- [x] `M6-CP3-TB-EXEC-161-…-FULL-GATE`, `M6-CP3-TB-REV-161-…-FULL-GATE` (independent review and adversarial continuation).
- [x] `M6-CP3-CB-179-P13-STAGED-PLAN-OWNER-EVIDENCE-RECEIPT` — exact test-only receipt, eight-target GMP/GMPXX compile only; [build record](.agents/Directional/Architecture_M6_CP3_CB179_P13_Staged_Plan_Owner_Evidence_Receipt_Code_Build_Record_20261122.md).
- [x] `M6-CP3-TB-EXEC-162-P13-STAGED-PLAN-OWNER-EVIDENCE-RECEIPT-FULL-GATE` — 979/979, rows 1–978 = TB161 (N1–N3), all 41 old row 979 lines verbatim and 19 new lines published; [report](.agents/Directional/Architecture_M6_CP3_TB162_P13_Staged_Plan_Owner_Evidence_Receipt_Full_Gate_Execution_Report_20261122.md).
- [x] `M6-CP3-TB-REV-162-P13-STAGED-PLAN-OWNER-EVIDENCE-RECEIPT-FULL-GATE` — [independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_162_Staged_Plan_Owner_Evidence_Receipt_Independent_Review_20261122.md) reverified gate, classified H1, froze CB-180.
- [ ] `M6-CP3-CB-180-P13-SOURCE-FACE-ORBIT-OWNER-CERTIFICATION` — unique source-supported owner witness, negatives and compile-only build.
- [ ] CB-180 owner repair → TB-EXEC/REV-163 (staged plan `built` or next measured stage).
- [ ] CB-181 activation (single-source flag V11; rows 393/648/858/971/972 from receipts; BunnyRandom falsifier V5; row 971 STOP-on-red V10) → TB-EXEC/REV-164.
- [ ] CB-182 V3b node test → R1 slide-start subdivision → RA-275 S4a → O48.

Carried: TB-REV-159-U3, V3–V11, W6 locus-kind label, W7 cut acceptance question, RA-281 F1–F3, W3/W4, RA-275 S4a, Amendment 14, CP3/497/D0/H4 unpromoted. Stable 66/17/49, debt1, deferred81.

## HISTORY — TB-REV-161 independent review; DEFN-161A (withdrawn by the adversarial continuation) (2026-11-22 UTC)

[Independent Review](.agents/Directional/Architecture_M6_CP3_TB_REV_161_Staged_Slide_Entry_Stop_Downstream_Receipt_Independent_Review_20261122.md): TB161 full gate **979/979 PASS**, 978/978 TB160 predecessor raw logs identical under N1–N3, CP2 491/491 unchanged, census 3/3 identical under N1–N4. Row979 staged graph V18/E30/F14 χ2 has embedded-cell certificate, but staged `GlobalTopologyPlan` fails `UncutFaceComponentOrbitSeedNotUnique` at `sourceFace=2-5-12`. This name does not distinguish absent/invalid/multiple certified face owners; direct production still fails cut search. No production, selector, D0, H4 or CP3 promotion.

> **NEXT_TURN (WITHDRAWN by the adversarial continuation, W3):** `M6-CP3-DEFN-161A-P13-SOURCE-FACE-OWNER-CONSISTENCY` — definition/review only. Disambiguate exact uncut source-face component owner evidence (missing, invalid, multiple), establish which upstream producer or downstream partition precondition fails, prescribe one falsifiable minimal repair or diagnostic-only measurement, and retain STOP rules. No CB-179 production switch before this gate. [Full criteria and carried V1–V11](.agents/Directional/Architecture_M6_CP3_TB_REV_161_Staged_Slide_Entry_Stop_Downstream_Receipt_Independent_Review_20261122.md).

Turn sequence:
- [x] `M6-CP3-TB-EXEC-161-P13-STAGED-SLIDE-ENTRY-STOP-DOWNSTREAM-RECEIPT-FULL-GATE` — immutable 979/979 PASS, 978 prior logs and 3/3 census unchanged.
- [x] `M6-CP3-TB-REV-161-P13-STAGED-SLIDE-ENTRY-STOP-DOWNSTREAM-RECEIPT-FULL-GATE` — independent byte/log/receipt review; plan-stage defect unclassified; CB-179 held.
- [ ] `M6-CP3-DEFN-161A-P13-SOURCE-FACE-OWNER-CONSISTENCY` — exact owner/partition definition and independent falsifiers, no runtime or product edit.
- [ ] Prospective: separately scoped Code + Build → immutable TB/REV → CB-179 activation if independently authorized → CB-180 V3b → R1 slide-start subdivision → RA-275 S4a → O48.

Carried: TB-REV-159-U3, V3–V11 (V1 staged-only), V3b, W3/W4, RA-281 F1/F2/F3, RA-275 S4a, sphere χ+4 at production plan/output, Amendment14, CP3/497/D0/H4. Stable 66/17/49, debt1, deferred81.

## HISTORY — TB-REV-160 independent review (2026-11-22 UTC)

[Independent review](.agents/Directional/Architecture_M6_CP3_TB_REV_160_Staged_Slide_Entry_Stop_Full_Gate_Independent_Review_20261122.md): TB160 immutable 978/978 PASS, 977/977 complete predecessor log equality under frozen N1–N3 (1,750 N3 records), 3/3 census equality under N1–N4, accepted CP2 491/491 unchanged. Row978 staged receipt: `traces=24 events=56 slideStops=4 carrierEnds=4,5,6,8,15,17,19,20 slideSegments=10 cutGraph=built`. Cut graph outcome is measured and **not asserted**; no production or sphere topology acceptance.

> **WITHDRAWN (TB-REV-160 adversarial V2) — superseded NEXT_TURN:** `M6-CP3-CB-178-P13-SLIDE-ENTRY-STOP-PRODUCTION-ACTIVATION` — separate compile-only Code + Build. Move the exact Later stop into production; update U3 sphere premises only from actual producer observations; assert full canonical cut graph and `(0,2)` V3b reaching plus same-direction negative control; preserve T5 lifetime and fail-closed consumers. Five prospective falsifiers/stop rules in review. No implementation in this Review.

- [x] `M6-CP3-TB-REV-160-P13-STAGED-SLIDE-ENTRY-STOP-FULL-GATE` — independent gate/census acceptance and CB-178 decision recorded.
- [ ] `M6-CP3-CB-178-P13-SLIDE-ENTRY-STOP-PRODUCTION-ACTIVATION` — source/test changes and GMP/GMPXX compile only.
- [ ] TB-EXEC/REV-161 independent immutable full gate; then R1 → RA-275 S4a → O48 only if reviewed.

Carried: U3, V3b, W3/W4, RA-281 F1/F2/F3, RA-275 S4a, sphere χ+4, Amendment14, CP3/497/D0/H4; T2–T5 remain closed. Stable 66/17/49, debt1, deferred81.

## HISTORY — TB160 execution (2026-11-22 UTC)
### TB160 evidence retained

[TB160 report](.agents/Directional/Architecture_M6_CP3_TB160_P13_Staged_Slide_Entry_Stop_Full_Gate_Execution_Report_20261122.md): unchanged CB-177 source `eeecf23339345f9efa295e94ffd764f4f4e5f3fa`/package `14735988461`; [gate 44979621996](https://github.com/akashskypatel/Directional/actions/runs/44979621996) artifact `14737647064` **978/978 PASS**, 977/977 exact prior log comparison under N1–N3, CP2 491/491. [census run 44979645520](https://github.com/akashskypatel/Directional/actions/runs/44979645520) artifact `14737279153` SHA-256 `94341d1128af1794f33ece3f61a7f13257fb716378ea693a1b0c54d2c368657e` (9 verified files): Cylinder PASS and both expected RED cases match TB159 under N1–N4. Staged slide-entry stop remains OFF in production; no producer promotion.

> **NEXT_TURN:** `M6-CP3-TB-REV-160-P13-STAGED-SLIDE-ENTRY-STOP-FULL-GATE`
> - Type: independent Review of TB160; rederive immutable gate, census, zero-allowance normalized logs and exact row978 receipt.
> - Decide the separately gated CB-178 producer activation or consumer correction. Do not activate production stops, repair tests, change selectors or begin any code/build in TB160.

Turn sequence:
- [x] `M6-CP3-TB-EXEC-159-P13-SLIDE-ENTRY-STOP-PREDICATE-FULL-GATE` — 977/977, census 3/3.
- [x] `M6-CP3-TB-REV-159-P13-SLIDE-ENTRY-STOP-PREDICATE-FULL-GATE` — independent and adversarial review, frozen exact CB-177.
- [x] `M6-CP3-CB-177-P13-STAGED-SLIDE-ENTRY-STOP` — code applied, GMP/GMPXX compile-only package, `runtimeExecution=false`.
- [x] `M6-CP3-TB-EXEC-160-P13-STAGED-SLIDE-ENTRY-STOP-FULL-GATE` — 978/978 PASS; 977/977 predecessor match, census 3/3 match, row 978 receipt published.
- [ ] **NEXT:** `M6-CP3-TB-REV-160-P13-STAGED-SLIDE-ENTRY-STOP-FULL-GATE` — independently inspect row 978 and decide CB-178 activation or consumer correction.
- [ ] CB-178 (only if separately authorized) → TB-EXEC/REV-161 → slide-start subdivision R1 → RA-275 S4a → O48.

**Carried:** TB-REV-159-U3, V3b, sphere χ+4, Amendment 14, RA-281 F1/F2/F3, RA-275 S4a, CP3/497/D0/H4. Stable 66/17/49, debt1, deferred81.

## HISTORY — TB-REV-159 independent review; DEFN-159A (withdrawn by the adversarial continuation) (2026-11-22 UTC)

[TB-REV-159 independent review](.agents/Directional/Architecture_M6_CP3_TB159_P13_Slide_Entry_Stop_Predicate_Full_Gate_Independent_Review_20261122.md) re-derived the immutable 977/977 gate, CP2 491/491, 976/976 frozen normalized predecessor, and the three-case census. A helper receipt is not a producer stop event. Six BunnyRandom pending-wall records require T5 ownership and lifetime proof; V3b canonical production reaching and sphere V/E/F deltas are unproved.

> **NEXT_TURN:** `M6-CP3-DEFN-159A-P13-SLIDE-STOP-OWNERSHIP-AND-REACHABILITY` — definition/review only. Derive the pending-wall segment lifetime, V3b real event test, and exact topology predictions before authorizing a CB-177 source patch. Do not start CB-177 here.

**Carried:** Sphere χ+4, Amendment 14, TB-REV-158 T5, V3b, RA-281 F1/F2/F3, RA-275 S4a and CP3/497/D0/H4 holds. Stable 66/17/49, debt1, deferred81 unchanged. No producer success or code promotion.

## HISTORY — TB-REV-158 qualified PASS; prose CB-175 (withdrawn by the adversarial continuation) (2026-11-21 UTC)

[TB158 independent Review](Architecture_M6_CP3_TB158_P13_Slide_Contact_Cut_Binding_Full_Gate_Independent_Review_20261121.md): TB158 independently upheld 976/976 PASS, CP2 491/491, TB157 975/975 empty-allowance match, and 3/3 production census match. Row976 tests the consumer helper only; production reaching remains unwitnessed. Stable 66/17/49, debt1, deferred81. Sphere χ6 vs χ2 and four unowned contacts persist; Amendment 14 and CP3/497/D0/H4 hold.

> **NEXT_TURN:** `M6-CP3-CB-175-P13-LATER-SLIDE-CONTACT-STOP-SWITCH` — compile-only Later-only producer switch. Predicate shared by both loops and receipt, reuse queued carrier event, require actual V3b producer reaching and preregister row predictions. Do not run the switch in this review.

**Sequence:** CB-175 → TB-EXEC-159/TB-REV-159 → slide-start subdivision R1 → RA-275 S4a → O48. The independent TB158 Review is complete; preserve the history below.

## HISTORY — TB-REV-157 independent Review; CB-174 v3 helper (withdrawn) (2026-11-21 UTC)

TB157 immutable artifact-only execution: 975/975 PASS, CP2 491/491, rows 1–972 exactly MATCH TB156 under N1–N3 (empty allowance), census 3/3 MATCH TB156 under N1–N4 (Cylinder PASS, BunnyRandom/Vase expected RED), forbidden reasons 0; no compile/configure/relink/benchmark; stable 66/17/49, debt 1, deferred 81 unchanged. [gate run 44934860027](https://github.com/akashskypatel/Directional/actions/runs/44934860027) artifact `14719149475` SHA-256 `9609b0e0eb8b51d692118859fef7f0556f7de5e69c336c1bb5033d2694194d11`; [census run 44934894555](https://github.com/akashskypatel/Directional/actions/runs/44934894555) artifact `14719268782` SHA-256 `9e8f561953ba4ad552a5c30cd2430d0e23c22230e074abd3e2c4ce60b92ebd63`. Sphere remains χ6 vs χ2 and stop switch unwired; no CP3/497/D0 promotion.

> **NEXT_TURN:** `M6-CP3-CB-174-P13-LATER-ENTRY-SLIDE-STOP-HELPER` — Code + Build, compile/package only. Apply the [exact frozen three-file helper patch](.agents/Directional/Architecture_M6_CP3_CB174_P13_Later_Entry_Slide_Stop_Helper_Code_Build_Proposal_20261121.md), SHA-256 `684d53d681f1e1ba82730e52239042a6947d6f5a6f035b70d0f252c41807d238`, to unchanged CB-173 semantic source. Confirm every preimage/postimage and use the authorized GMP compile workflow. Do not execute tests/benchmarks, wire stop-switch production, change cut/selector authority or promote CP3/D0/H4. [Completed TB-REV-157](.agents/Directional/Architecture_M6_CP3_TB157_P13_Edge_Locus_Along_Edge_Ray_Key_Independent_Review_20261121.md) independently rederived 975/975 and passed the full-Git boundary check in run 44946170911. The actual canonical `(0,2)` builder proof (V3b) is mandatory for the later separate stop-switch wiring gate, not accepted by helper assertions.

## HISTORY — CB-173 compiled; TB-EXEC-157 executed (2026-11-21 UTC)

[RA-280](.agents/Directional/Architecture_M6_CP3_RA280_TB_REV_155_Adversarial_Review_20261121.md) upholds the [TB-REV-155](.agents/Directional/Architecture_M6_CP3_TB155_P13_Trace_Piece_Producer_Switch_Full_Gate_Independent_Review_20261121.md) STOP on TB155 (970/971; row858 RED; `RotationTraceRaysAlongSharedEdge` rows 644/669/698). Cause: on the all-disc sphere, cut-search saturation adds every source edge, including the ten slid carriers; cut nodes exist only at segment entry points, so the Cut arc on 0–69 overlaps trace 14's slide piece. The guard was right. CB-172A (compile-only turn deciding on runtime evidence) withdrawn. RA-278's C3 prediction ("sphere has none") was wrong: row 971 measures the network before any cut.

[RA-281](.agents/Directional/Architecture_M6_CP3_RA281_RA280_Adversarial_Review_20261121.md) upholds RA-280's diagnosis and the exact CB-172B diff. Corrections: R2 narrows DESIGN Amendment 14 (total cut set) and is now recorded there as an interim restriction (F1); R1 (cut the uncovered remainder at the slide start) is unsafe until the stop switch makes sliding-wall contacts nodes, because the four contacts lie on slid carriers 6–8/16–21/33–34/45–46 (F2); the stop switch will create edge-locus nodes where the wall's pieces run along the carrier, tripping CB-171's `RayRunsAlongLocusEdge`, so its sequence must define the along-locus-edge key (F3).

The [TB-REV-156 adversarial continuation](.agents/Directional/Architecture_M6_CP3_TB_REV_156_Adversarial_Review_20261121.md) upholds TB156 GREEN and withdraws the prose CB-173 plan (V1: no diff, open orientation convention, falsifier F3 contradicts the required 2·side+1 shift; V2: `edge_piece_ray` already classifies along-edge pieces exactly, so only the key rule is missing). CB-173 is now an exact diff: a trace ray along the locus edge takes the edge-arc slot of its direction (0/2), counts as an edge ray, composition (0,0)/(2,0)/(0,2) only, same-direction pair fails closed. The wired branch is unwitnessed until the stop switch (V3: still undefined, frozen by TB-REV-157). V4: TB157 has an empty allowance.

> **NEXT_TURN:** `M6-CP3-TB-EXEC-157-P13-EDGE-LOCUS-ALONG-EDGE-RAY-KEY-FULL-GATE` (Test + Benchmark, separate turn). Use CB-173 semantic source `47a874ee8baa86284eeee11b4a28f9cca06d73f9`, [GMP compile 44932960771](https://github.com/akashskypatel/Directional/actions/runs/44932960771), artifact `14718074764` (ZIP SHA-256 `cad613506dbadff3179f17a8492a57062d31cf27cfff6d1378417f351ab5ad09`); exact TB157 manifest 975 rows, rows 1–972 MATCH TB156 with empty allowance, census 3/3. Then independently review at `M6-CP3-TB-REV-157-P13-EDGE-LOCUS-ALONG-EDGE-RAY-KEY-FULL-GATE`. No runtime was executed in CB-173.

Turn sequence:
- [x] `M6-CP3-TB-EXEC-155-P13-TRACE-PIECE-PRODUCER-SWITCH-FULL-GATE` — RED 970/971; census 3/3; CP2 491/491.
- [x] `M6-CP3-TB-REV-155-P13-TRACE-PIECE-PRODUCER-SWITCH-FULL-GATE` — STOP; continued after handover by adversarial-review records RA-280 (cause decided; R2 frozen as CB-172B; CB-172A withdrawn) and RA-281 (CB-172B upheld; Amendment 14 interim restriction; stop-switch sequence corrected).
- [x] **COMPLETE:** `M6-CP3-CB-172B-P13-SLIDE-CARRIER-CUT-ADMISSIBILITY` — exact diff applied as `23c43e6fa01a`; [compile 44919774599](https://github.com/akashskypatel/Directional/actions/runs/44919774599), package `14713691307`; no runtime. [Record](.agents/Directional/Architecture_M6_CP3_CB172B_P13_Slide_Carrier_Cut_Admissibility_Code_Build_Record_20261121.md).
- [x] **COMPLETE:** `M6-CP3-TB-EXEC-156-P13-SLIDE-CARRIER-CUT-ADMISSIBILITY-FULL-GATE` — [TB156 manifest](.agents/Directional/gates/Architecture_M6_TB156_P13_Slide_Carrier_Cut_Admissibility_Full_Gate_Case_Manifest.tsv) `cbba9e76fa436f1e2e6ef34d50bb377b931c19fc4780660412a9f6072128dc6a` (972 rows); STOP criteria in RA-280.
- [x] **COMPLETE:** `M6-CP3-TB-REV-156-P13-SLIDE-CARRIER-CUT-ADMISSIBILITY-FULL-GATE` — independently verified 972/972, census 3/3 baseline match; RA-279-C1/C2 narrowly discharged, RA-281 F3 carried. [Record](.agents/Directional/Architecture_M6_CP3_TB156_P13_Slide_Carrier_Cut_Admissibility_Full_Gate_Independent_Review_20261121.md). Continued after handover: prose CB-173 plan withdrawn, exact diff frozen.
- [x] **COMPLETE:** `M6-CP3-CB-173-P13-STOP-SWITCH-RAY-HELPERS` — exact frozen three-file diff on `47a874ee8baa86284eeee11b4a28f9cca06d73f9`; [compile 44932960771](https://github.com/akashskypatel/Directional/actions/runs/44932960771), artifact `14718074764`; no runtime. [Record](.agents/Directional/Architecture_M6_CP3_CB173_P13_Edge_Locus_Along_Edge_Ray_Key_Code_Build_Record_20261121.md).
- [x] **COMPLETE:** `M6-CP3-TB-EXEC-157-P13-EDGE-LOCUS-ALONG-EDGE-RAY-KEY-FULL-GATE` — 975/975 PASS; 972/972 N1–N3 MATCH; census 3/3 N1–N4 MATCH; no forbidden guards.
- [ ] **NEXT:** `M6-CP3-TB-REV-157-P13-EDGE-LOCUS-ALONG-EDGE-RAY-KEY-FULL-GATE` — independent review; on green freeze the stop-switch helper CB exactly.
- Prospective: stop-switch helper CB → stop-switch wiring CB → TB/REV → slide-start subdivision CB (R1, deletes the Amendment 14 interim restriction) → TB/REV → slide-plan conformity (RA-275 S4a) → O48 carrier turns. O49 held; FC-6, terminal-cut outcome and row858 face-witness DEFNs held; CB-145 parked. D11=A, D12=A.
- Withdrawn: `M6-CP3-CB-172A-P13-CUT-CANDIDATE-SHARED-EDGE-INCIDENCE` (RA-280 D3); prose CB-173 plan (TB-REV-156 adversarial V1).

## HISTORY — TB-REV-155 rejects gate (2026-11-21 UTC)

TB155 970/971 on CB-171 source `65ae140e4`; row858 RED; guard rows 644/669/698; 960/960 non-A MATCH; census 3/3; CP2 491/491. Successor CB-172A withdrawn by RA-280.

## HISTORY — RA-277 qualified PASS; test-oracle gap carried (2026-11-21 UTC)

[RA-277 adversarial review](.agents/Directional/Architecture_M6_CP3_RA277_TB154_Adversarial_ReReview_20261121.md) independently upheld the immutable 971/971 PASS, accepted 491/491 prefix and unchanged census. It corrected row971 non-vacuity: ten along-edge rays and zero failures are observed but not fully asserted. **RA-277-NV1** requires independent slide identity, type, carrier, full coverage, ordinary-ray and collision controls in the next bounded compile-only CB; later TB must execute them. The existing next turn and STOP remain unchanged. No producer or successor work was started by RA-277.

## HISTORY — TB154 Review upheld; bounded producer switch next (2026-11-21 UTC)

[Independent TB154 Review](.agents/Directional/Architecture_M6_CP3_TB154_P13_Trace_Piece_Ray_Helpers_Full_Gate_Independent_Review_20261121.md) re-derived the 971/971 gate, 968/968 TB153 N1–N3 match, census 3/3 TB151 N1–N4 match and CP2 491/491 from immutable logs. Row971 confirms ten along-edge slide ends, no edge coincidences and zero ordinary-ray changes. The helper is not production-wired; the four sphere slide contacts and χ+4 are unresolved. Stable 66/17/49, one witness debt, 81 deferred. No checkpoint, selector497, D0 or H4 promotion.

> **PREVIOUS_TURN:** `M6-CP3-CB-169S-P13-TRACE-PIECE-PRODUCER-SWITCH` (Code + Build, compile-only). Scope and independent falsifiers in [TB154 Review](.agents/Directional/Architecture_M6_CP3_TB154_P13_Trace_Piece_Ray_Helpers_Full_Gate_Independent_Review_20261121.md#recommendation--one-frozen-successor).
> - Wire piece-path producer/counts and piece-ray ranking together, include counts in digest, and retain all source/sheet/face/edge ownership. Address accepted chord-pinning assertions with independent controls instead of weakening them.
> - Do not start the stop switch, sphere repair, tests, benchmark, or any CP3/selector promotion in this turn.

- [x] `M6-CP3-TB-EXEC-154-P13-TRACE-PIECE-RAY-HELPERS-FULL-GATE` — 971/971 PASS; first 968/968 N1–N3 MATCH; census 3/3 N1–N4 MATCH.
- [x] `M6-CP3-TB-REV-154-P13-TRACE-PIECE-RAY-HELPERS-FULL-GATE` — independent PASS, ray predictions checked, RA-274 S5 reviewed; producer switch scoped.
- [x] **COMPLETE:** `M6-CP3-CB-169S-P13-TRACE-PIECE-PRODUCER-SWITCH` — compiled cutover, no tests or stop switch.
- Prospective: producer-switch TB/independent Review → stop switch CB → TB/Review (sphere χ2 and rows669/698 plus suffix/conformity evidence) → CB-170 → CB-171 → CB-172 (O48). O49 held. FC-6, TERMINAL-CUT-OUTCOME, row858 held; CB145 parked. D11=A, D12=A.

## RA-276 (2026-11-20 UTC) — RA-275 realigned

RA-276 withdrew RA-275's CB168P for four reasons:
- Its row 968 asserted a chord path from inside a slide, which `trace_segment_canonical_exit` makes impossible, so it would fail.
- It wired one of three ownership readers. The other two are plan fragments (`GlobalTopologyPlan.cpp:1259–1283`) and corner incidence (`:458–704`).
- O49's readers read trace segments, so the producer switch does not change them.
- The switch's precondition, that real pieces exist for every sphere trace, was never measured.

## RA-275 (2026-11-20 UTC) — CB168P/TB153 plan withdrawn by RA-276

[RA-275](.agents/Directional/Architecture_M6_CP3_TB152_P13_Edge_Piece_Face_Side_Full_Gate_Independent_Review_20261120.md#ra-275--adversarial-re-review-of-this-review-2026-11-20-utc) re-derived TB152: ZIP hashes and digests match, rows 1–966 are identical to TB151, and the row 686 oracle records are byte-identical. It withdraws both TB152-REV patches for three reasons:
- CB168P read whole-segment pieces (an RA-274 S4 error), which is wrong for an arc starting inside a slide (the stop-switch case). It had no test, and no fixture reaches the code. It also wrote fragment sides for uncut faces, and its exclusion reason was relabelled `Other`.
- CB168Q accepted records the producer rejects.
- Both diffs were zero-context, with no preimage hashes.

The replacement diffs pass `-fsyntax-only` with 0 errors, warning counts equal HEAD, and apply stacked on `da57cbe63`. Neither has been built or run.

- [x] RA-275 re-review of `M6-CP3-TB152-P13-EDGE-PIECE-FACE-SIDE-FULL-GATE-REV`.
- [x] ~~`M6-CP3-CB168P-P13-O49-ARC-PIECE-EDGE-ONLY-OWNERSHIP`~~ (withdrawn by RA-276; retained in Git at `41b94c585`) (Code + Build, compile only; eight RA-245 targets, `runtimeExecution=false`).
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB168P_O49_Arc_Piece_Edge_Only_Ownership_Exact.diff`, SHA-256 `ddc146d198c1ecaa3c8b0f5ec2046a97e8b4c806b1070cf82341d53966f5757e` (`2 0` SurfaceCutGraph.h, `23 0` EGT.cpp, `11 0` EGT.h, `33 0` SCG.cpp, `118 0` tests).
  - Precheck `git diff --quiet 1df6a09ad HEAD -- src include tests`; `git apply --check`. Preimage hashes are in RA-275 S3.
  - Adds `trace_arc_segment_pieces` and arc-piece O49 ownership: edge-only part → barrier plus side owners for both faces, no cut, no fragment sides, reason `EdgeOnly`. It is inert until the producer switch.
  - Adds row 968 `FieldAlignedCarrierOccupancy.TraceArcSegmentPiecesReadTheArcsOwnPartOfASlide`.
- [x] ~~CB168Q on CB168P~~ (rebased onto CB168R by RA-276).
  - Diff `.agents/Directional/Architecture_M6_CP3_CB168Q_Row686_Real_Piece_Oracle_Fail_Closed_Exact.diff`, SHA-256 `b30af8e7053ab8ada2920d85569701f3db44e4e8d7a1ba4661b1cc65e84c4a28` (`72 4` tests).
  - Preimage: tests after CB168P `dc6e600c1ae666835c86447bafde8b40a9ad1fc3cc606f3193e947450472b547`.
- [x] ~~TB153 over CB168P+CB168Q~~ (replaced by RA-276's TB153).
  - Manifest `.agents/Directional/gates/Architecture_M6_TB153_P13_Arc_Piece_Ownership_And_Row686_Oracle_Full_Gate_Case_Manifest.tsv`, SHA-256 `d5cff5133a579da8416f9eb0cc708b74f2cae6ecdcf805c0526ee99e910912cb` (TB152 + row 968; 968+81). STOP unless:
    - row 968 PASS;
    - rows 1–967 except 686 MATCH TB152 under N1–N3, receipts raw;
    - row 686: two-ring and torus records equal TB152; sphere `oracleAvailable` true and all `boundaryCyclesValid=true`; full sphere record reported (predicted χ6; a change is reported, not a STOP);
    - census 3/3 MATCH TB151 under N1–N4;
    - 491/491.
- [x] ~~RA-275 TB153-REV scope~~ (replaced by RA-276).
- Prospective:
  - producer switch → TB;
  - → stop switch CB → TB (row 686 χ=2, rows 669/698, four nodes, real-piece conformity);
  - → CB170 → CB171 → CB172 (O48).
  - Held: FC-6, TERMINAL-CUT-OUTCOME, row 858 DEFN. Parked: CB145. D11=A, D12=A.

## TB152 independent Review PASS (2026-11-20 UTC) — successors replaced by RA-275

[Independent Review](.agents/Directional/Architecture_M6_CP3_TB152_P13_Edge_Piece_Face_Side_Full_Gate_Independent_Review_20261120.md) rechecked 967/967 PASS, prior 966/966 MATCH, all 504 unchanged slide contacts and 491/491 CP2, with exact frozen O49 and later row686 patches. Neither proposed code patch has been implemented or built. O49 CB168P is the only next turn; row686 CB168Q is later. Keep sphere χ+4, rows669/698, H4 and CP3 promotion open; stable 66/17/49, debt1, deferred81.

- [x] `M6-CP3-TB152-P13-EDGE-PIECE-FACE-SIDE-FULL-GATE-REV` (independent Review, no runtime).
- [x] ~~`M6-CP3-CB168P-P13-EDGE-ONLY-SOURCE-FACE-OWNERSHIP`~~ — withdrawn by RA-275 (segment pieces, no test); patch retained in Git at `e3a7bfc38`.
- [x] ~~CB168Q zero-context patch~~ — replaced by RA-275's fail-closed exact diff; original retained in Git at `e3a7bfc38`.

## HISTORICAL — TB152 execution and predecessor

## TB152 full gate PASS (2026-11-20 UTC) — historical

[TB152 execution](.agents/Directional/Architecture_M6_CP3_TB152_P13_Edge_Piece_Face_Side_Full_Gate_Execution_Report_20261120.md): immutable CB168O package `14628449217` (source `1df6a09ad386791a9befddd9658ddc4d5bb795f2`) ran [44739657527](https://github.com/akashskypatel/Directional/actions/runs/44739657527). Result `14630642490` SHA-256 `5bfce8410e736c1fce63c4c6fa9b272b20ff91ceac8044bb339c814bfaa3cd04`: 967/967 PASS; 966/966 MATCH TB151 N1–N3 with all 504 raw slide-contact records unchanged; 491/491 CP2; no rebuild or census. Stable 66/17/49, debt1, deferred81. Source helper remains unwired; no CP3/selector497/D0/H4 or row686 promotion.

- [x] **COMPLETE:** `M6-CP3-TB152-P13-EDGE-PIECE-FACE-SIDE-FULL-GATE-EXEC` (artifact-only Test + Benchmark), [report](.agents/Directional/Architecture_M6_CP3_TB152_P13_Edge_Piece_Face_Side_Full_Gate_Execution_Report_20261120.md).
- [ ] **NEXT:** `M6-CP3-TB152-P13-EDGE-PIECE-FACE-SIDE-FULL-GATE-REV` — independently recheck TB152 full gate, freeze exact O49 ownership wiring and row686 piece-oracle (test-only) patches per [RA-274 S4.2](.agents/Directional/Architecture_M6_CP3_TB151_P13_Source_Piece_Counts_Full_Gate_Independent_Review_20261120.md#ra-274--adversarial-re-review-of-this-review-2026-11-20-utc). Review only; no source/test runtime or later implementation.

## TB152 predecessor and RA-274 frozen scope (2026-11-20 UTC)

## HISTORICAL — RA-274: TB151 PASS upheld; reader classification completed; CB168O compiled; TB152 next (2026-11-20 UTC)

[RA-274](.agents/Directional/Architecture_M6_CP3_TB151_P13_Source_Piece_Counts_Full_Gate_Independent_Review_20261120.md#ra-274--adversarial-re-review-of-this-review-2026-11-20-utc) re-derived TB151 (966/966; 964/964 N1–N3; 3/3 N1–N4; controls caught) and checked that CB168M+N reproduce `2d587a2e7` byte-for-byte. It withdraws the reader-classification DEFN and completes the classification in S3. The DEFN repeated EPO-1, had no executing exit and inherited RA-273 S4's errors:
- `:530/:617` read Mandatory arcs only;
- conformity span support (`RemeshPipeline.cpp:1014`, `GlobalConformityBaseline.cpp:830`) is the missed geometry reader.

The EPO-6 side rule is now exact. F takes the forward dart iff F winds the carrier in the piece's direction, and the face across takes the other.

- [x] RA-274 re-review of `M6-CP3-TB151-P13-SOURCE-PIECE-COUNTS-FULL-GATE-REV`.
- [x] **COMPLETE:** `M6-CP3-CB168O-P13-EDGE-PIECE-FACE-SIDE-HELPER` (Code + Build, compile only; eight RA-245 targets, `runtimeExecution=false`).
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB168O_P13_Edge_Piece_Face_Side_Helper_Exact.diff`, SHA-256 `b8daffc93c26260e9ad7af464560fe24de38054db66b57fa866ab1deacfa0d34` (`34 0` cpp, `13 0` h, `115 0` tests).
  - Precheck `git diff --quiet 2d587a2e7 HEAD -- src include tests`; `git apply --check`.
  - Adds unwired `edge_piece_face_side` and row 967 `FieldAlignedCarrierOccupancy.EdgePieceFaceSideFollowsTheFaceWindingAlongTheSlide`.
  - [Compile record](.agents/Directional/Architecture_M6_CP3_CB168O_P13_Edge_Piece_Face_Side_Helper_Code_Build_Record_20261120.md): source `1df6a09ad386791a9befddd9658ddc4d5bb795f2`; run 44736786708, artifact 14628449217, GMP/GMPXX, `runtimeExecution=false`.
- [x] **COMPLETE (historical):** `M6-CP3-TB152-P13-EDGE-PIECE-FACE-SIDE-FULL-GATE-EXEC`. Manifest `.agents/Directional/gates/Architecture_M6_TB152_P13_Edge_Piece_Face_Side_Full_Gate_Case_Manifest.tsv`, SHA-256 `cab375d014112b6ab48fe468003b9a57b2918a717e6f56e7478f0417362c0204` (TB151 + row 967; 967+81). STOP unless:
  - row 967 PASS;
  - rows 1–966 MATCH TB151 under N1–N3, receipts compared raw;
  - 491/491;
  - no compile, relink, configure or benchmark.
  No census: the helper has no production caller; the TB report shows this by grep.
- [ ] **Next Review (listed above):** `M6-CP3-TB152-P13-EDGE-PIECE-FACE-SIDE-FULL-GATE-REV`: freeze the O49 ownership wiring CB and the row 686 piece oracle CB (test-only) as exact patches.
- Prospective:
  - O49 wiring CB → TB → row 686 oracle CB → TB;
  - → producer switch (paths, counts, rays, ranks; counts enter the digest), frozen after the RA-274 S5 checks → TB;
  - → stop switch CB → TB (row 686 χ=2, rows 669/698, four nodes, real-piece conformity);
  - → CB170 → CB171 → CB172 (O48).
  - Held: FC-6, TERMINAL-CUT-OUTCOME, row 858 DEFN. Parked: CB145. D11=A, D12=A.

## TB151 independent Review upheld (2026-11-20 UTC) — successor replaced by RA-274

[RA-273](.agents/Directional/Architecture_M6_CP3_TB150_P13_Slide_Interior_Cut_Position_Full_Gate_Independent_Review_20261120.md#ra-273--adversarial-re-review-of-this-review-2026-11-20-utc) re-derived TB150: 963/963 MATCH N1–N3 and census 3/3 MATCH N1–N4, with negative controls caught. It withdraws the prose CB168M for three reasons:
- it was not an exact patch;
- its two-piece positive could not pass the producer replay (`GlobalTopologyPlan.cpp:2953`);
- hashing counts would change the census `global-topology-plan=` field, breaking its own MATCH.

The [frozen plan](.agents/Directional/Architecture_M6_CP3_CB168M_P13_Source_Piece_Counts_Binding_Plan_20261120.md) holds the exact sequence.

- [x] RA-273 re-review of `M6-CP3-TB150-P13-SLIDE-INTERIOR-CUT-POSITION-FULL-GATE-REV`.
- [x] **COMPLETE:** `M6-CP3-CB168M-P13-SOURCE-PIECE-BINDING-HELPER` (Code + Build, compile only). [Record](.agents/Directional/Architecture_M6_CP3_CB168M_P13_Source_Piece_Binding_Helper_Code_Build_Record_20261120.md); source `0d925e4e5e8324a51ebcd2728bde43015ee38ccd`, [run 44705720371](https://github.com/akashskypatel/Directional/actions/runs/44705720371), artifact `14615216674`, `runtimeExecution=false`.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB168M_P13_Source_Piece_Binding_Helper_Exact.diff`, SHA-256 `f65b470dfa00dfedd808a3d6db9a602e77147b77747771826c78f662f30abf91` (`48 4` cpp, `26 3` h, `133 0` tests).
  - Precheck `git diff --quiet 041bde764365710e6d5148c43751da91205ffd35 HEAD -- src include tests`; `git apply --check`. Eight RA-245 targets, `runtimeExecution=false`.
- [x] **COMPLETE:** `M6-CP3-CB168N-P13-SOURCE-PIECE-COUNTS-FIELD` (Code + Build, compile only). [Record](.agents/Directional/Architecture_M6_CP3_CB168N_P13_Source_Piece_Counts_Field_Code_Build_Record_20261120.md); source `2d587a2e7ec00b7dc8d0a24df9f6902f03fec931`, [compile run 44711983065](https://github.com/akashskypatel/Directional/actions/runs/44711983065), artifact `14618335833`, `runtimeExecution=false`.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB168N_P13_Source_Piece_Counts_Field_Exact.diff`, SHA-256 `eddf8000ad40251a3b8a60b3d197229f8f8b5406b2789998e9c3d96ce4e37dc2`. It applies on the CB168M result.
  - Field, all-ones producer, validator wired, no digest change, row 966.
- [x] **COMPLETE:** `M6-CP3-TB151-P13-SOURCE-PIECE-COUNTS-FULL-GATE-EXEC`. [Execution report](.agents/Directional/Architecture_M6_CP3_TB151_P13_Source_Piece_Counts_Full_Gate_Execution_Report_20261120.md); [gate run 44716246061](https://github.com/akashskypatel/Directional/actions/runs/44716246061) 966/966 PASS, first 964/964 MATCH TB150 N1–N3, 491/491 CP2; [census run 44719007530](https://github.com/akashskypatel/Directional/actions/runs/44719007530) 3/3 MATCH TB150 N1–N4. Manifest `2a902d364612071db04ffa5a116cd988c0babccae58308152cb368df0ff612da` (TB150 + rows 965/966; 966+81). STOP unless:
  - rows 965 and 966 PASS;
  - rows 1–964 MATCH TB150 under N1–N3, with receipts compared raw;
  - 491/491;
  - census 3/3 MATCH TB150 under N1–N4.
- [x] **COMPLETE:** `M6-CP3-TB151-P13-SOURCE-PIECE-COUNTS-FULL-GATE-REV` independently verified full gate, prior prefix, census, non-vacuity, all 504 raw receipts. [Review](.agents/Directional/Architecture_M6_CP3_TB151_P13_Source_Piece_Counts_Full_Gate_Independent_Review_20261120.md). No product promotion.
- ~~`M6-CP3-DEFN-P13-SOURCE-ARC-READER-CLASSIFICATION`~~ — withdrawn by RA-274 S2.1; classification completed in RA-274 S3 ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Source_Arc_Reader_Classification_Plan_20261120.md)).

## TB150 independent Review PASS (2026-11-20 UTC) — successor replaced by RA-273

[RA-271](.agents/Directional/Architecture_M6_CP3_TB149_P13_Slide_Contact_Arrival_Full_Gate_Independent_Review_20261120.md) resolves the TB149 STOP. Gate 963/963 MATCH TB148, 491/491; census 3/3 MATCH TB147 under frozen N1–N4. RA-270 had cited only N1–N3 for the census, and the mismatched bytes are ASLR `GetParam` addresses. Sphere: four `wallCommitted=1 movingArrival=later`. Realignment: `build_arcs` writes slides as face chords and the walls are `faceThenEdge`, so the stop switch needs real pieces (EPO-3 + CB169) first. EPO-5 is amended for the piece path only.

- [x] TB149 comparison-authority Review (RA-271): N4 applies, TB149 PASS.
- [x] **COMPLETE:** `M6-CP3-CB168L-P13-SLIDE-INTERIOR-CUT-POSITION` (Code + Build, compile only). [Build record](.agents/Directional/Architecture_M6_CP3_CB168L_P13_Slide_Interior_Cut_Position_Code_Build_Record_20261120.md); [compile run 44689989713](https://github.com/akashskypatel/Directional/actions/runs/44689989713), artifact `14608341511`; eight targets, GMP/GMPXX, `runtimeExecution=false`.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB168L_P13_Slide_Interior_Cut_Position_Exact.diff`, SHA-256 `26401a6beb41aca02b0096c7079016a493b99444c0d92decd5d3b499f5ca8f3a`; numstat `61 2` cpp, `18 2` h, `118 2` tests.
  - Precheck: `git diff --quiet 0955d28e37a4f17f2488f0f4dd196a2d24aa3c11 HEAD -- src include tests`; `git apply --check`. Build the eight RA-245 targets with `runtimeExecution=false`.
- [x] **COMPLETE:** `M6-CP3-TB150-P13-SLIDE-INTERIOR-CUT-POSITION-FULL-GATE-EXEC` (artifact-only Test + Benchmark); [execution report](.agents/Directional/Architecture_M6_CP3_TB150_P13_Slide_Interior_Cut_Position_Full_Gate_Execution_Report_20261120.md); gate 964/964 PASS, previous 963/963 MATCH TB149 N1–N3, CP2 491/491, census 3/3 MATCH TB149 N1–N4.
  - Manifest `bce554e6723dfaa77f54d070aab7edc6508cd3aaf69a6120871e21b349b78926` (TB148 + row 964; 964+81).
  - Verified rows 960 and 964 PASS; all 504 slide-contact arrival records preserved; 81 deferred unchanged. No product/selector promotion.
- [x] **COMPLETE (RA-272):** `M6-CP3-TB150-P13-SLIDE-INTERIOR-CUT-POSITION-FULL-GATE-REV`: [independent Review](.agents/Directional/Architecture_M6_CP3_TB150_P13_Slide_Interior_Cut_Position_Full_Gate_Independent_Review_20261120.md); independently verified 964/964 gate PASS, 963/963 MATCH TB149 N1–N3, 491/491 accepted; 3/3 census MATCH N1–N4; all 504 slide-contact lines preserved. No production repair/promotion.
- ~~`M6-CP3-CB168M-P13-SOURCE-PIECE-COUNTS-BINDING`~~ (prose plan) — withdrawn by RA-273 S2 and replaced by the exact CB168M/CB168N below.

## CB168K compiled; TB149 executed (2026-11-20 UTC) — superseded by RA-271

[RA-270](.agents/Directional/Architecture_M6_CP3_TB148_P13_Sphere_Entry_On_Sliding_Wall_Full_Gate_Independent_Review_20261120.md#ra-270--adversarial-re-review-of-this-review-2026-11-20-utc) upholds TB148 (963/963, 491/491, 962/962 MATCH TB147; four unowned contacts strictly inside wall slides). It withdraws the prose inert-consumer CB168K, because the repair shape depends on an unmeasured fact: which trace is later at the contact. If the moving trace is later, it stops at its entry, using the existing CB168G record shape, and only a slide-piece struck cut position is new. If the wall is later, a new slide-vs-committed-exit detection is needed. The row 686 oracle must read real slide pieces before the repair TB.

- [x] RA-270 re-review of `M6-CP3-TB148-P13-SPHERE-ENTRY-ON-SLIDING-WALL-FULL-GATE-REV`.
- [x] **COMPLETE:** `M6-CP3-CB168K-P13-SLIDE-CONTACT-ARRIVAL-RECEIPT` (Code + Build, compile only). [Compile run 44679070165](https://github.com/akashskypatel/Directional/actions/runs/44679070165), artifact `14603866682`, source `0955d28e37a4f17f2488f0f4dd196a2d24aa3c11`; eight GMP/GMPXX targets, `runtimeExecution=false`, no runtime. [Build record](.agents/Directional/Architecture_M6_CP3_CB168K_P13_Slide_Contact_Arrival_Receipt_Code_Build_Record_20261120.md).
- [x] **COMPLETE (PASS per RA-271):** `M6-CP3-TB149-P13-SLIDE-CONTACT-ARRIVAL-FULL-GATE-EXEC`. Unchanged TB148 manifest `4350378c…4c01c` (963+81). Delete `FieldAlignedCurveNetwork.slideContactArrival` lines; then rows 1–963 MATCH TB148 and 491/491 (STOP otherwise). Census 3/3 MATCH TB147 after the same deletion. All new lines verbatim to Review. Prediction: four sphere `wallCommitted=1 movingArrival=later`.
- [x] **COMPLETE (RA-271):** `M6-CP3-TB149-P13-SLIDE-CONTACT-ARRIVAL-FULL-GATE-REV`. All later → slide-piece cut position CB (inert, injected test) → row 686 oracle slide-piece CB (test-only, χ stays 6) → wall-loop stop switch CB → TB (row 686 χ=2, rows 669/698 past exhaustion, four nodes). Any earlier → slide-vs-exit detection receipt. Inconclusive/unavailable → design stop.
- Prospective: → CB168 binding → [O49] → CB169 H4 remainder → CB170 → CB171 → CB172 (O48). Held: FC-6, TERMINAL-CUT-OUTCOME, row 858 DEFN. Parked: CB145. D11=A, D12=A.

## TB148 independently reviewed (2026-11-20 UTC) — successor replaced by RA-270

[RA-269](.agents/Directional/Architecture_M6_CP3_TB147_P13_Mutual_Carrier_End_Oracle_Full_Gate_Independent_Review_20261120.md#ra-269--adversarial-re-review-of-this-review-2026-11-20-utc) upholds the TB147 gate (962/962, 491/491, 961/961 MATCH) but restores the slide explanation. TB147 measured exactly four sphere slide coincidences (`movingInSlide=0 wallInSlide=1`, symmetric copies) against a +4 residual. RA-268's `faces=different` sub-prediction was mis-specified: a wall sliding along the edge the moving trace enters across is in the entered face. Code: the slide contact is logged and dropped, the classifier sees only the wall chord, and graph arcs use the true slide, so the crossing has no node. The row 686 oracle reads slides as chords (H4 consumer, switches at CB169).

- [x] RA-269 re-review of `M6-CP3-TB147-P13-MUTUAL-CARRIER-END-ORACLE-FULL-GATE-REV`.
- [x] **COMPLETE:** `M6-CP3-CB168J-P13-SPHERE-ENTRY-ON-SLIDING-WALL-RECEIPT` (Code + Build, compile-only). Frozen +113/−0 test diff `73df9e52…ce14` applied at `d78404724a7f0bfb0c9c73769e6a68b9f2addd81` and built in [run 44665889239](https://github.com/akashskypatel/Directional/actions/runs/44665889239), package `14596864941`, eight GMP/GMPXX targets, `runtimeExecution=false`. [Build record](.agents/Directional/Architecture_M6_CP3_CB168J_P13_Sphere_Entry_On_Sliding_Wall_Receipt_Code_Build_Record_20261120.md).
- [x] **COMPLETE:** `M6-CP3-TB148-P13-SPHERE-ENTRY-ON-SLIDING-WALL-FULL-GATE-EXEC`. [Report](.agents/Directional/Architecture_M6_CP3_TB148_P13_Sphere_Entry_On_Sliding_Wall_Full_Gate_Execution_Report_20261120.md): run 44668273156, artifact 14598534659, 963/963 PASS, 962/962 prior MATCH under N1–N3, 491/491 accepted, four strict interior receipts with `sharedEvents=0`. No census. χ+4 remains.
- [x] **COMPLETE:** `M6-CP3-TB148-P13-SPHERE-ENTRY-ON-SLIDING-WALL-FULL-GATE-REV` — [independent Review](.agents/Directional/Architecture_M6_CP3_TB148_P13_Sphere_Entry_On_Sliding_Wall_Full_Gate_Independent_Review_20261120.md) reverified gate/archives, four unowned contacts, χ+4 and a face-chord/edge-slide cut-position constraint.
- ~~`M6-CP3-CB168K-P13-EXACT-SLIDE-INTERIOR-CONTACT-CONSUMER`~~ — withdrawn by RA-270 S2.2 (prose plan; restates the existing helper; no reader).
- Prospective: → CB168 binding → [O49] → CB169 H4 (+ row 686 oracle) → CB170 → CB171 → CB172 (O48). Held: FC-6, TERMINAL-CUT-OUTCOME, row 858 DEFN. Parked: CB145. D11=A, D12=A.

## TB147 independent Review verified (2026-11-20 UTC) — successor replaced by RA-269

[M6-CP3-TB147-P13-MUTUAL-CARRIER-END-ORACLE-FULL-GATE-REV](Architecture_M6_CP3_TB147_P13_Mutual_Carrier_End_Oracle_Full_Gate_Independent_Review_20261120.md) independently verifies 962/962 full gate, 491/491 accepted prefix, and 961/961 unchanged comparison rows against TB146. Four exact reciprocal records at nodes9/10 prove the narrow row393 oracle. Sphere slides: 480 records, four unique same-face, none different-face. Row686 V18/E30/F18 gives χ6 against source2 (unresolved +4), rows669/698 exhaust. Three-case census Cylinder PASS, BunnyRandom/Vase expected RED (1/3). Historical TB146 row393 RED remains historical, not the current gate result. Stable 66/17/49, debt1, deferred81, row858 and CP3/selector497/D0 not promoted.

~~Prose `M6-CP3-CB168J-P13-EXACT-TRACE-CONTACT-CENSUS`~~ — withdrawn by RA-269 S2.4 (prose plan, monolithic, not discriminating).


[RA-268](.agents/Directional/Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Independent_Review_20261119.md#ra-268--adversarial-re-review-of-this-review-2026-11-19-utc) upholds the TB146 Review. Row 393 is a stale `EXPECT_LT` premise, which RA-267 wrongly predicted would PASS; CB168H syntax-checks clean. It re-locates the sphere blocker: the row 686 independent oracle gives c=1, all faces discs, and χ 6 vs 2 (TB145 8). A nodeless transverse trace crossing adds +1, and CB168G registered 2. Frozen: CB168I, a slide-coincidence receipt (`a1b0fa41…26a4`), and TB147 on the unchanged TB146 manifest.


[TB146 Review](.agents/Directional/Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Independent_Review_20261119.md): TB146 gate 961/962 PASS; required prefix 490/491 (row393 RED, four 7 vs 7 assertions); 941/941 unaffected gate rows MATCH, unchanged 240 entry and 1,200 each slide receipts; 66→0 duplicate (0,2) diagnostics. Row648 PASS; row858 PASS (not promoted); rows669/698 now show cut-search exhaustion. No census: required-prefix stop. Stable 66/17/49, debt1, deferred81. No CP3, selector497 or D0 promotion. Row393 has a stale unconditional struck-index bound for the reciprocal carrier-end representation. Static source establishes the legal end-index case; the logs do not identify the four final contacts. Candidate TB146-ROW393-ORACLE remains non-stable and unproved at runtime. Preserve the prefix gate and require a positive exact reciprocal witness; do not use an unconditional `<=`. Next `M6-CP3-CB168H-P13-MUTUAL-CARRIER-END-ORACLE`; [exact planned diff](.agents/Directional/Architecture_M6_CP3_CB168H_P13_Mutual_Carrier_End_Oracle_Exact.diff), SHA-256 `df73a362ef9749c6806eb718540fdaf2c092007bfa8082bb62fb9e8ad533e254`.

[RA-267](.agents/Directional/Architecture_M6_CP3_TB145_P13_Carrier_Contact_Binding_And_Arrival_Receipt_Full_Gate_Independent_Review_20261119.md#ra-267--adversarial-re-review-of-this-review-2026-11-19-utc) upholds the TB145 Review MATCH, with source equal to the frozen CB168D+CB168E diffs. It withdraws the definition-only successor for three reasons:

- The symmetric rule already exists: `field_aligned_contact_termination_decision` makes an inconclusive arrival stop both traces.
- The pre-commit struck index already names the other trace's end in a mutual stop, so no new binding type is needed.
- The real consumer gap, missed by the Review, is that a cut edge splits only at trace crossings.

Frozen ([plan](.agents/Directional/Architecture_M6_CP3_CB168F_P13_Transverse_Entry_Mutual_Stop_Plan_20261119.md)):

- CB168F, consumer, inert, `1239c09d…1bc1c`;
- CB168G, the EC3 switch for pending/pending entries that are inconclusive and face different faces, `4555af7c…6aa9`;
- TB146, manifest `aa991187…b61f`. Rows outside the sphere set must MATCH TB145; sphere rows and premise rows 393, 648 and 858 go to Review.

[TB145 execution](.agents/Directional/Architecture_M6_CP3_TB145_P13_Carrier_Contact_Binding_And_Arrival_Receipt_Full_Gate_Execution_Report_20261119.md): immutable source `d43d07dd1564be90bc1a89775b17b524d4e83039`; gate artifact `14510581877` (960 PASS/known row858 RED), census artifact `14510118951` (Cylinder PASS/288, BunnyRandom/Vase RED); **964/964 prior cases MATCH** under frozen N1–N7, 1,939/1,939 hashes. Two transverse sphere contact pairs have `firstArrival=inconclusive, faces=different` and require a symmetric EC3 choice at TB145 Review; two same-face BunnyRandom pairs remain O48. No product acceptance, no new stable regression; 66/17/49, debt1, deferred81.


[RA-266](.agents/Directional/Architecture_M6_CP3_TB144_P13_Framing_And_Struck_Position_Full_Gate_Independent_Review_20261119.md#ra-266--adversarial-re-review-of-this-review-2026-11-19-utc) upholds the TB144 MATCH (source equals the frozen CB168B+CB168C diffs). It replaces the TB144 Review's prose EC2b freeze: that plan required a cut edge (wrong: a carrier contact on a non-cut edge has no crossing), demanded injected network tests (impossible, RA-248) and left EC3 without an arrival measurement. Frozen instead: CB168D exact EC2b (`cf726ced…8de`), CB168E arrival/face receipt (`67418422…dc0`), TB145 ([plan](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb168d_p13_carrier_contact_edge_node_binding_plan_20261119md "folded: Architecture_M6_CP3_CB168D_P13_Carrier_Contact_Edge_Node_Binding_Plan_20261119.md")).

[RA-265](.agents/Directional/Architecture_M6_CP3_TB143_P13_Entry_Coincidence_Receipt_Full_Gate_Independent_Review_20261119.md#ra-265--adversarial-re-review-of-this-review-2026-11-19-utc) reclassifies TB143 as MATCH: rows 169/477 match under N3 as frozen in the TB131 Review (prefix-split record multiset with byte-equal remainder; built for this exact `std::async` output race). It re-freezes the prose CB168B as an exact diff covering all seven M3 emitters, freezes EC2a (CB168C: `carrierLocus{}` + pure `carrier_contact_struck_position` + injected test) and TB144, and lifts the EC2/EC3 hold. It also restricts EC3 to transverse coincidences: the BunnyRandom `15:21/43:15` and `15:22/43:16` receipts are a co-directional merge downstream of O48's onset.

[RA-264](.agents/Directional/Architecture_M6_CP3_TB142_P13_Trace_Piece_Path_Helper_Full_Gate_Independent_Review_20261119.md#ra-264--adversarial-re-review-of-this-review-2026-11-19-utc) upholds the TB142 MATCH and withdraws the 3-file EC1 patch (`539fd774…`): its receipt duplicated the EC3 predicate instead of calling the accepted `first_field_aligned_carrier_contact`, its only test asserted `std::optional` semantics, `carrierLocus` had no reader or injectable digest (RA-263's own error), it added 10 warnings, and no TB was frozen. EC1 is now receipt-only (+40, one file); `carrierLocus{}` moves to EC2 with its first reader; TB143 is frozen.

[RA-263](.agents/Directional/Architecture_M6_CP3_TB141_P13_Committed_Slide_Receipt_Full_Gate_Independent_Review_20261118.md#ra-263--adversarial-re-review-of-this-review-2026-11-18-utc) upholds MATCH and CB167. It corrects RA-262's R0 (receipt vs publication) and tightens TB144 to strict equality, since no fixture publishes a slide. It moves the sphere O47 (entry, entry) contact (rule already defined in RA-259 S3 / RA-260 S2; no slide pieces needed) before the H4 cutover, so CB169 gets a real positive witness (networks cannot be hand-built).

[RA-262](.agents/Directional/Architecture_M6_CP3_TB140_P13_Trace_Segment_Pieces_Helper_Full_Gate_Independent_Review_20261118.md#ra-262--exact-piece-ownership-contract-design-stop-resolved-2026-11-18-utc) resolves the TB140-REV design stop. It upholds the stop on the plan validator (`GlobalTopologyPlan.cpp:2689–2705`, 1:1 face pieces). It rejects partial cut-graph barriers as out of scope: region and cut graph are traversal-level certifiers, unchanged for grazing. It records O49 (edge-only segment ownership) and the unmeasured publication of slides (S1.4).
- **EPO contract (S2):** two layers (traversal unchanged; geometry from real pieces); one leaf decomposition; explicit `sourcePieceCounts` binding; rays and ranks from actual first/last pieces with no new tie-break; edge-only segments fail closed until O49.
- **Revised sequence (S3)** replaces RA-261 S4.

**TB143 independent Review:** [Architecture_M6_CP3_TB143_P13_Entry_Coincidence_Receipt_Full_Gate_Independent_Review_20261119.md](.agents/Directional/Architecture_M6_CP3_TB143_P13_Entry_Coincidence_Receipt_Full_Gate_Independent_Review_20261119.md) re-derives strict 960/962 prior matches (rows169/477 joined complete diagnostic lines outside N3), 491/491 accepted, 3,874 hashes, 19/19 sphere-row witness, six BunnyRandom receipts, unchanged 1,266 raw slide records each kind. No new stable event, promotion, or EC2 authority. **Next Code + Build only:** `M6-CP3-CB168B-P13-REGION-SUPPORT-DIAGNOSTIC-FRAMING` to make complete diagnostic record emission indivisible with no payload or normalization change; a later immutable TB must prove 962/962 under unchanged N1–N7.

Turn sequence:
- [x] RA-262 (Review, TB140-REV resumed): contract, sequence, CB166 exact diff, TB141 criteria frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB166-P13-COMMITTED-SLIDE-RECEIPT`: [compile record](.agents/Directional/Architecture_M6_CP3_CB166_P13_Committed_Slide_Receipt_Code_Build_Record_20261118.md); source `3b599879ac05a79fb2ddce9a930da3683051017d`, package `14468664897`, SHA-256 `02382960246e34577e34780b842472213ac7fa6925d60dc886fba2f7273d7ddc`; exact +38/-0 in `SurfaceCellTracing.cpp`, eight GMP/GMPXX targets, no runtime.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB141-P13-COMMITTED-SLIDE-RECEIPT-FULL-GATE-EXEC`; [report](.agents/Directional/Architecture_M6_CP3_TB141_P13_Committed_Slide_Receipt_Full_Gate_Execution_Report_20261118.md): 962/962 MATCH, 958/959 gate and census unchanged; 1,266 traversed (1,215 faceThenEdge, 51 edgeOnly), zero R-x. No promotion.
- [x] RA-263 re-review (Review): CB167 upheld; EC1–EC3 inserted before CB168; TB144 strict.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB141-P13-COMMITTED-SLIDE-RECEIPT-FULL-GATE-REV` — [TB141 Review](.agents/Directional/Architecture_M6_CP3_TB141_P13_Committed_Slide_Receipt_Full_Gate_Independent_Review_20261118.md): MATCH; R+/R-edge; CB167 frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB167-P13-TRACE-PIECE-PATH-HELPER` — [compile record](.agents/Directional/Architecture_M6_CP3_CB167_P13_Trace_Piece_Path_Helper_Code_Build_Record_20261118.md); source `ecc67015cc4ff28ec15c086787a9450bd585bf94`, package `14481197196`, SHA-256 `274064da966f5a0257115c851cbc530c5f8fd9a3b1979b5d06844dab0ce1f04b`; exact +222/-22 across three files, eight GMP/GMPXX targets, no product caller switch or runtime.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB142-P13-TRACE-PIECE-PATH-HELPER-FULL-GATE-EXEC` — [execution report](.agents/Directional/Architecture_M6_CP3_TB142_P13_Trace_Piece_Path_Helper_Full_Gate_Execution_Report_20261118.md): gate 959/960, row960 PASS, expected row858 RED; census 1 PASS/2 RED; all 962 prior rows match TB141 under N1–N6; 3,872 archive checksums verified, no new regression. No promotion.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB142-P13-TRACE-PIECE-PATH-HELPER-FULL-GATE-REV` — [review](.agents/Directional/Architecture_M6_CP3_TB142_P13_Trace_Piece_Path_Helper_Full_Gate_Independent_Review_20261119.md) independently confirms 962/962 prior-record MATCH, raw receipts and 491/491 prefix; EC1 exact diff frozen.
- [x] RA-264 re-review (Review): TB142 MATCH upheld; EC1 patch withdrawn and re-frozen receipt-only; `carrierLocus` → EC2; TB143 frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB168A-P13-ENTRY-COINCIDENCE-RECEIPT` — [revised plan](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb168a_p13_entry_coincidence_receipt_plan_20261119md), patch SHA-256 `013e8d0701cfed054d33b9f4da1c9cb0cb2da051aaa9b690c0d7a670beab1e8e`, `40 0 src/geometry/SurfaceCellTracing.cpp`; no EC2/EC3 work. Source commit `b77a81ff5250aabbf6dd58cf4e9e6c208d4a973f`; exact apply PASS. Compile-only PASS [run 44438276172](https://github.com/akashskypatel/Directional/actions/runs/44438276172), package `14488684741` (28/28 manifest), source `b77a81ff5250aabbf6dd58cf4e9e6c208d4a973f`; [Code + Build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb168a_p13_entry_coincidence_receipt_code_build_record_20261119md).
- [x] **TB143 evidence closeout:** [execution report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb143_p13_entry_coincidence_receipt_full_gate_execution_report_20261119md); full gate 960/960, 959 PASS / row858 RED, 240 entry receipts and 66/66 sphere witness; rows 169/477 have exact-layout deviations; census 3/3 (Cylinder PASS, BunnyRandom/Vase expected RED), 9/9 hashes, all three logs match under N1/N2/N4/N7; BunnyRandom 6 entry receipts; strict 960/962 combined logs match with 2 layout exceptions. Independent TB143 Review must adjudicate strict equality before EC2 can be frozen.
- [x] RA-265 re-review (Review): TB143 MATCH 962/962; CB168B exact; CB168C (EC2a) and TB144 frozen; EC3 transverse only.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB168B-P13-REGION-SUPPORT-DIAGNOSTIC-FRAMING` — [compile record](.agents/Directional/Architecture_M6_CP3_CB168B_P13_Region_Support_Diagnostic_Framing_Code_Build_Record_20261119.md), source `ddd4d158701bdcca73fe3eb5034d51dd4ff1b694`, package `14497790061` SHA-256 `7df9fa3c092e9e761803566f7d00445f2f2e4010f358bd9362c6723f04a41d68`. Frozen patch `7ec11b82448a3f2c563852a796a6eb3774e5674a625d7f38bf4db6adeaedaf12`; 28/19 `GlobalTopologyPlan.cpp`; no runtime.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB168C-P13-CARRIER-CONTACT-STRUCK-POSITION-HELPER` (EC2a) — [record](.agents/Directional/Architecture_M6_CP3_CB168C_P13_Carrier_Contact_Struck_Position_Helper_Code_Build_Record_20261119.md); source `e0f085eb65ed186bf836305f2896c69c6c90c519`, [compile run 44457640890](https://github.com/akashskypatel/Directional/actions/runs/44457640890), package `14498438448` SHA-256 `041ee85006926b674b3692a1315e9ba0695397a144ea0f00c406b4a6cfee081f`. Frozen patch `f8badfdf09864bb88b9ff4d2a870b8e0ba1b03f57b4513d5dfc0f9f7719ee204`: 5 files +126/-0, unwired helper and injected test; eight GMP/GMPXX targets, no runtime.
- [x] **COMPLETE (Test + Benchmark):** `M6-CP3-TB144-P13-FRAMING-AND-STRUCK-POSITION-FULL-GATE-EXEC` — [report](.agents/Directional/Architecture_M6_CP3_TB144_P13_Framing_And_Struck_Position_Full_Gate_Execution_Report_20261119.md); gate `14501920082` 961/961 (960 PASS, known 858 RED), census `14502085765` 3/3 (1 PASS/2 RED); 963/963 TB143 prior records MATCH under N1–N7, zero double M3 lines, 491/491 accepted, row961 PASS. No new stable event; 66/17/49, debt1, 81 deferred.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB144-P13-FRAMING-AND-STRUCK-POSITION-FULL-GATE-REV` — [Review](.agents/Directional/Architecture_M6_CP3_TB144_P13_Framing_And_Struck_Position_Full_Gate_Independent_Review_20261119.md) independently confirms 963/963 MATCH, 3,876 runtime checksums, 491/491, row961 PASS, row858 known RED, 0 double-M3 lines, raw 1,266 slide receipts each and 246 entry receipts preserved. No new stable regression, no promotion.
- [x] RA-266 re-review (Review): TB144 MATCH upheld; prose EC2b replaced by exact CB168D/CB168E; TB145 frozen.
- [x] **COMPLETE (Code + Build; compile only):** `M6-CP3-CB168D-P13-CARRIER-CONTACT-EDGE-NODE-BINDING` (EC2b) — exact diff `.agents/Directional/Architecture_M6_CP3_CB168D_P13_Carrier_Contact_Edge_Node_Binding_Exact.diff`, SHA-256 `cf726ced720530467d4d36552fa19880196473a9e5856c0d0408aacb406de8de`, `89 9` + `14 0` EmbeddedGraphTopology.{cpp,h}; [plan](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb168d_p13_carrier_contact_edge_node_binding_plan_20261119md "folded: Architecture_M6_CP3_CB168D_P13_Carrier_Contact_Edge_Node_Binding_Plan_20261119.md"); source `60357edb20132b20263fc5a1997f8af50343e2ae`, compile run `44478377983`, artifact `14507741391` (28/28 hashes), [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb168d_p13_carrier_contact_edge_node_binding_code_build_record_20261119md "folded: Architecture_M6_CP3_CB168D_P13_Carrier_Contact_Edge_Node_Binding_Code_Build_Record_20261119.md"); `runtimeExecution=false`, no tests.
- [x] **COMPLETE (Code + Build; compile only):** `M6-CP3-CB168E-P13-ENTRY-COINCIDENCE-ARRIVAL-RECEIPT` — [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb168e_p13_entry_coincidence_arrival_receipt_code_build_record_20261119md "folded: Architecture_M6_CP3_CB168E_P13_Entry_Coincidence_Arrival_Receipt_Code_Build_Record_20261119.md"); exact frozen diff `67418422…dc0`, source `d43d07dd1564be90bc1a89775b17b524d4e83039`, [compile run 44481277693](https://github.com/akashskypatel/Directional/actions/runs/44481277693), package `14508452647` SHA-256 `5daeba011fc49fde4ad083f5104b5a3847abe8b6742dec841465762b0bd1b609`; +34/-7 `SurfaceCellTracing.cpp`, eight GMP/GMPXX targets, `runtimeExecution=false`.
- [x] **COMPLETE (Test + Benchmark):** `M6-CP3-TB145-P13-CARRIER-CONTACT-BINDING-AND-ARRIVAL-RECEIPT-FULL-GATE-EXEC` — TB144 manifest `fc1264e9…e949`; 964 records vs TB144 under N1–N7 with receipt suffix stripped; EC3 census (firstArrival, faces, cut-edge).
- [x] **COMPLETE (independent Review):** `M6-CP3-TB145-P13-CARRIER-CONTACT-BINDING-AND-ARRIVAL-RECEIPT-FULL-GATE-REV` — 964/964 independently matched, 491/491 accepted, known row858 RED, 246 entry receipts; rejected unproved EC3 patch due EC3-SYM-1 pre-entry/struck-entry contract conflict. [Review](.agents/Directional/Architecture_M6_CP3_TB145_P13_Carrier_Contact_Binding_And_Arrival_Receipt_Full_Gate_Independent_Review_20261119.md).
- [x] **COMPLETE (adversarial re-review):** [RA-267](.agents/Directional/Architecture_M6_CP3_TB145_P13_Carrier_Contact_Binding_And_Arrival_Receipt_Full_Gate_Independent_Review_20261119.md#ra-267--adversarial-re-review-of-this-review-2026-11-19-utc) — MATCH upheld; DEFN-P13-SYMMETRIC-TRANSVERSE-ENTRY-EDGE-BINDING withdrawn; CB168F/CB168G/TB146 frozen.
- [x] **COMPLETE (Code + Build; compile only):** `M6-CP3-CB168F-P13-MUTUAL-CARRIER-CONTACT-CONSUMER` — exact diff `.agents/Directional/Architecture_M6_CP3_CB168F_P13_Mutual_Carrier_Contact_Consumer_Exact.diff`, SHA-256 `1239c09d217078a753764d0bc244991b75be852bab3ea91d29062e117fb1bc1c`, numstat `64 3` EmbeddedGraphTopology.cpp, `15 1` .h, `70 0` FieldAlignedCurveNetworkTests.cpp. Precheck `git diff --quiet d43d07dd1 HEAD -- src include tests`; eight RA-245 targets, `runtimeExecution=false`; compiled at `3825f82eefad94c2be7553037ba329b086bc15a3` in run `44499908949`, artifact `14516872541`, ZIP SHA-256 `3fd84e86cd96a30d4ab01ce33ede8078067b659adf75a3eb152c0b112adf6cd2` ([record](.agents/Directional/Architecture_M6_CP3_CB168F_P13_Mutual_Carrier_Contact_Consumer_Code_Build_Record_20261119.md)).
- [x] **COMPLETE (Code + Build; compile only):** `M6-CP3-CB168G-P13-TRANSVERSE-ENTRY-MUTUAL-STOP` (EC3) — exact diff `.agents/Directional/Architecture_M6_CP3_CB168G_P13_Transverse_Entry_Mutual_Stop_Exact.diff`, SHA-256 `4555af7c88d96cafae2feca72a503735fbcd218629f88dfe20126fc151596aa9`, `89 6` SurfaceCellTracing.cpp. Source `ebbe893bd5415e05ea828d5587a265d08326d1fa`, [compile run 44599291384](https://github.com/akashskypatel/Directional/actions/runs/44599291384), package `14566343560` SHA-256 `41fc237f91b24cdc369908f483579ef3e16d55b7c7743ccd97ded4f30b83c717`; 28/28 checksums, `runtimeExecution=false` ([record](.agents/Directional/Architecture_M6_CP3_CB168G_P13_Transverse_Entry_Mutual_Stop_Code_Build_Record_20261119.md)).
- [x] **COMPLETE (Test + Benchmark, RED):** `M6-CP3-TB146-P13-TRANSVERSE-ENTRY-MUTUAL-STOP-FULL-GATE-EXEC` — [TB146 execution](.agents/Directional/Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Execution_Report_20261119.md): gate run `44603830217`, artifact `14569832286`, source `ebbe893bd5415e05ea828d5587a265d08326d1fa`, 961/962 PASS, accepted prefix **490/491** (row393 RED at :17144, four `7 vs 7` assertions), row858 PASS, rows961/962 PASS, 941/941 unaffected prior rows MATCH, all 240 entry receipts unchanged, 66→0 duplicate (0,2) records; cut-search exhaustion at 669/698. Required STOP: no three-row census. Candidate not adjudicated; stable 66/17/49, debt1, deferred81; no promotion.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB146-P13-TRANSVERSE-ENTRY-MUTUAL-STOP-FULL-GATE-REV` — [TB146 Review](.agents/Directional/Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Independent_Review_20261119.md), required RED upheld, no promotion.
- [x] **COMPLETE (adversarial re-review):** [RA-268](.agents/Directional/Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Independent_Review_20261119.md#ra-268--adversarial-re-review-of-this-review-2026-11-19-utc) — RED upheld; sphere residual attributed to nodeless crossings; CB168I + TB147 frozen.
- [x] **COMPLETE (test-only Code + Build; compile only):** `M6-CP3-CB168H-P13-MUTUAL-CARRIER-END-ORACLE` — exact diff `.agents/Directional/Architecture_M6_CP3_CB168H_P13_Mutual_Carrier_End_Oracle_Exact.diff`, SHA-256 `df73a362ef9749c6806eb718540fdaf2c092007bfa8082bb62fb9e8ad533e254`; precheck `git diff --quiet ebbe893bd HEAD -- src include tests`; eight RA-245 targets; compiled source `63563a40eda9c6712970f7d9063f343a28e0fdd0` in run `44645373199`, package `14587824913`, 28/28 manifest, `runtimeExecution=false` ([record](.agents/Directional/Architecture_M6_CP3_CB168H_P13_Mutual_Carrier_End_Oracle_Code_Build_Record_20261120.md)).
- [x] **COMPLETE (Code + Build; compile only):** `M6-CP3-CB168I-P13-SLIDE-COINCIDENCE-RECEIPT` — exact frozen diff `a1b0fa41…26a4`, +23/-2 SurfaceCellTracing.cpp, source `0f738b1c6d3971c1e414039623336d1baa7965d1`, [compile run 44648915530](https://github.com/akashskypatel/Directional/actions/runs/44648915530), artifact `14589748220`, eight GMP/GMPXX targets, `runtimeExecution=false`; [record](.agents/Directional/Architecture_M6_CP3_CB168I_P13_Slide_Coincidence_Receipt_Code_Build_Record_20261120.md).
- [x] **COMPLETE (Test + Benchmark):** `M6-CP3-TB147-P13-MUTUAL-CARRIER-END-ORACLE-FULL-GATE-EXEC` — TB146 manifest `aa9911870a7514ea5674f869e74d8681f1ad0fcc8a14f43096b8da4f5210b61f`. Requires rows 393/961/962 PASS and 491/491. Other rows must MATCH TB146 after deleting `slideCoincidence` lines. Row 393 must print four `SphereMutualCarrierEnd` lines on two nodes. Census runs after the gate, compared with TB145 (Cylinder 288, BunnyRandom trace 82, Vase measured). Also: a slide census and the row 686/669/698 lines verbatim.
- [ ] **NEXT (Review):** `M6-CP3-TB147-P13-MUTUAL-CARRIER-END-ORACLE-FULL-GATE-REV` — attributes the χ residual, then freezes the slide-contact switch (RA-259 S3/H4) or a vertex-meeting receipt.
- [ ] Prospective ([RA-268 S4](.agents/Directional/Architecture_M6_CP3_TB146_P13_Transverse_Entry_Mutual_Stop_Full_Gate_Independent_Review_20261119.md#ra-268--adversarial-re-review-of-this-review-2026-11-19-utc)): residual fix → CB168 binding → [O49] → CB169 H4 cutover → CB170 → CB171 → CB172 (O48, incl. same-face merge).
- Held: FC-6, TERMINAL-CUT-OUTCOME, row-858 fix. Parked: CB145. D11=A, D12=A unchanged.

## PRIOR — TB140 independent MATCH; CB166 scope stopped; Review blocked, resolved by RA-262 (2026-11-18 UTC)

[RA-261](.agents/Directional/Architecture_M6_CP3_TB139_P13_Slide_Contact_Helpers_Full_Gate_Independent_Review_20261118.md#ra-261--adversarial-re-review-of-this-review-2026-11-18-utc) upholds MATCH (source = CB164) and accepts the TB139 Review's 1,200-grazing count, its contact-truncation guard and its vertex-overlap obligation. Findings:
- **Prose successor (S1.1).** CB165 was a plan for the implementer to design. It is now an exact diff (S2).
- **Monolithic switch (S1.2).** CB166 covered every reader in four files. It is split by consumer (S4).
- **RA-260 corrections (S1.3–S1.4).** H4 is live, not latent (20 sphere rows have grazing slides). `SurfaceCutGraph:268` and `trace_segment_exit_support` are not H4 sites. S2.6 wrongly excluded parameters 0 and 1: only a single-point meeting is excluded, and a positive overlap that starts at a vertex still needs a rule before CB170.

Turn sequence:
- [x] RA-261 re-review (Review): CB165 exact diff and TB140 manifest/criteria frozen; switch split.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB165-P13-TRACE-SEGMENT-PIECES-HELPER`: [compile record](.agents/Directional/Architecture_M6_CP3_CB165_P13_Trace_Segment_Pieces_Helper_Code_Build_Record_20261118.md); source `fb51da7142646ebed97527d976fd8b382607160a`, package `14459000178`, SHA-256 `501bc0fe607d38a14fa3afe49814809fd0a7505c18f0ad61bb2e09674ffd486e`. Exact +184 lines, eight targets; no runtime.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB140-P13-TRACE-SEGMENT-PIECES-HELPER-FULL-GATE-EXEC`. [Execution report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb140_p13_trace_segment_pieces_helper_full_gate_execution_report_20261118md): MATCH 961/961 prior rows under N1–N4; new row 959 PASS, gate `14458589267` 958/959, census `14460885073`; slide receipts byte-identical, membership 1,040 and deferred 81. No new regression or promotion.
- [x] **COMPLETE via RA-262 (Review, was blocked):** `M6-CP3-TB140-P13-TRACE-SEGMENT-PIECES-HELPER-FULL-GATE-REV`: [TB140 Review](.agents/Directional/Architecture_M6_CP3_TB140_P13_Trace_Segment_Pieces_Helper_Full_Gate_Independent_Review_20261118.md) independently rederived MATCH, but the embedded-only CB166 scope is incompatible with mandatory cut/region certifiers and plan validation. Obtain decision on coordinated exact-piece ownership, revised scope and falsifiers. No successor frozen.
- [x] ~~Held prospective CB166–CB170 sequence~~ superseded by RA-262 S3 (see CURRENT).
- [ ] Held: FC-6, terminal-cut outcome, row858 fix. Parked CB145. D11=A, D12=A unchanged; stable 66/17/49, debt 1, deferred 81; CP2 491/491; no promotion.

## Historical checkpoint — RA-260: TB138 Review upheld; H4 opened; S5.3 defined; CB162–CB164 compile PASS; TB139 independent MATCH; CB165 next (2026-11-18 UTC)

[RA-260](.agents/Directional/Architecture_M6_CP3_TB138_P13_Departure_Chord_Classifier_Switch_Full_Gate_Independent_Review_20261118.md#ra-260--adversarial-re-review-of-this-review-2026-11-18-utc) upholds the TB138 Review's MATCH, the narrow H3 closure and the CB162 authorization (source = CB161; CB162 → CB163 apply; hashes unchanged; boundary check passes locally). Findings:
- **H4 (S1).** No geometry consumer reads `edgeTransitEntry`. A grazing slide is published as entry → slide end, which skips the slide start (`EmbeddedGraphTopology.cpp:258–305, 730–770, 1948, 2174`; `GlobalTopologyPlan.cpp:260, 349`; `SurfaceCutGraph.cpp:268`; polylines :94). Latent until O48 wiring; BunnyRandom has three such slides.
- **S5.3 defined (S2).** Face piece plus slide piece (edge support); `TraceCutPosition{segment, piece, parameter}`; `carrierLocus` on the terminal record; struck position from the locus; edge contact node. Prediction: trace 15 ends at `{19, Slide, 0.71837}`, and trace 43 is cut at `{13, Slide, ∅}`.
- **Measure first (S3).** CB164 slide-proposal receipt, then TB139 re-frozen with N5, a seed identity and a grazing prediction.

Turn sequence:
- [x] RA-260 re-review (Review): H4 opened; S5.3 defined; EDGE-ENDPOINT-CONTACT DEFN discharged; CB164 frozen; TB139 re-frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB162-P13-SLIDE-ARRIVAL-HELPER`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB162_P13_Slide_Arrival_Helper_Code_Build_Record_20261118.md); source `9a17c743b94d6f2026c18756092105e2b8118b5a`, package `14433316382`, eight targets, no runtime. Frozen scope: `.agents/Directional/Architecture_M6_CP3_CB162_P13_Slide_Arrival_Helper_Exact.diff`, SHA-256 `1a3cbb1a74dd4d071e29006b49f379b3af053a3fcc71f17609d2612c5efcb853`, 139 lines, `12 0` header, `32 0` .cpp, `65 0` tests. Precheck: `git diff --quiet f14761715004d7ddc27e032698f6540ae1a9b0c4 HEAD -- src include tests`.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB163-P13-CARRIER-CONTACT-HELPER`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB163_P13_Carrier_Contact_Helper_Code_Build_Record_20261118.md); source `03a2c07bcd46f860fa74c6c78f61dc934fc1af60`, package `14436907669`, eight targets, no runtime. Frozen SHA-256 `3a7f96f20eb9f9f6d8af825b7649d7bd603baa5b4007a639ceb60f9a918e67a8`, 175 lines; +20 header/+44 implementation/+81 test; preimage = CB162 postimage.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB164-P13-SLIDE-PROPOSAL-RECEIPT`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB164_P13_Slide_Proposal_Receipt_Code_Build_Record_20261118.md); source `4d8ddfee7dfa8dc651406cfb1de816027c859df2`, package `14440134091`; frozen +17 .cpp, eight targets, no runtime.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB139-P13-SLIDE-CONTACT-HELPERS-FULL-GATE-EXEC`. [Execution report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb139_p13_slide_contact_helpers_full_gate_execution_report_20261118md): MATCH 959/959 prior rows under N1–N5; rows 957/958 PASS. Gate `14444439110` 957/958; census `14446181288` Cylinder PASS/288, BunnyRandom/Vase RED. All 68 other receipts unchanged; zero crossing lines; 48 seed/departure pairs, 3 vertex and 1,215 grazing receipts; all three predicted grazing witnesses present. No new regression or promotion. [Counts](.agents/Directional/evidence/Architecture_M6_CP3_TB139_P13_Slide_Proposal_Counts_20261118.tsv) (961 rows).
- [x] **COMPLETE (independent Review):** `M6-CP3-TB139-P13-SLIDE-CONTACT-HELPERS-FULL-GATE-REV`. [Review](.agents/Directional/Architecture_M6_CP3_TB139_P13_Slide_Contact_Helpers_Full_Gate_Independent_Review_20261118.md): 959/959 prior rows MATCH, both controls PASS, H4 remains open.
- [x] ~~EXACT NEXT~~ superseded by RA-261: the CB165 prose plan is replaced by an exact diff (see CURRENT).
- [x] ~~Then~~ superseded by the RA-261 S4 split.
- [ ] Held: FC-6, terminal-cut outcome, row858 fix. Parked CB145. D11=A, D12=A unchanged; stable 66/17/49, debt 1, deferred 81; CP2 491/491; no promotion.

## Historical checkpoint — TB138 independent MATCH; slide-arrival helper frozen (2026-11-18 UTC)

[RA-259](.agents/Directional/Architecture_M6_CP3_TB137_P13_Departure_Chord_Crossing_Receipt_Full_Gate_Independent_Review_20261118.md#ra-259--adversarial-re-review-of-this-review-2026-11-18-utc) upholds the TB137 Review's MATCH and accepts CB161 (Haiku re-derived the field branches and the fail-before/pass-after behaviour). It finds:
- **Dead receipt (S2.1).** After CB161 a departure piece is a point, so CB160's receipt cannot fire. TB138's "zero crossing lines" criterion therefore holds by construction; the real tests are row 956 and the equality. The slide-contact wiring CB deletes the receipt.
- **Stalled definition (S2.2).** Slide contact had been "parallel Review" through three Reviews. RA-259 S3 now defines it: edge-keyed entry/slide occupancy, first locus along the moving trace, vertex-only meetings excluded, existing arrival rule. It predicts that trace 15 ends at X43 on BunnyRandom, and it covers the sphere O47 as the entry/entry case.

Turn sequence:
- [x] RA-259 re-review (Review): slide contact defined; CB162, CB163 and the TB139 manifest/criteria frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB161-P13-DEPARTURE-CHORD-CLASSIFIER-SWITCH`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB161_P13_Departure_Chord_Classifier_Switch_Code_Build_Record_20261118.md); exact source `f14761715004d7ddc27e032698f6540ae1a9b0c4`, package `14424780973`; eight GMP/GMPXX targets, no runtime. Frozen diff `133a940200872ad956da25faae135b9f25b956986eba064134dfe493a7983095`.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB138-P13-DEPARTURE-CHORD-CLASSIFIER-SWITCH-FULL-GATE-EXEC`. [Execution MATCH](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb138_p13_departure_chord_classifier_switch_full_gate_execution_report_20261118md): gate `14425931505` 955/956, census `14425229608` Cylinder PASS/288, BunnyRandom/Vase RED. All 958 prior rows equal under N1–N4, row 956 PASS, 68 receipts unchanged, 48 departures, zero crossing lines; 491/491 prefix, 81 deferred. No promotion.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB138-P13-DEPARTURE-CHORD-CLASSIFIER-SWITCH-FULL-GATE-REV`. [Review](.agents/Directional/Architecture_M6_CP3_TB138_P13_Departure_Chord_Classifier_Switch_Full_Gate_Independent_Review_20261118.md): 958/958 old rows MATCH under N1–N4 only, row 956 PASS, 68 receipts identical, exact departure counts; H3 narrowly closed. No product execution or promotion.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB162-P13-SLIDE-ARRIVAL-HELPER`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB162_P13_Slide_Arrival_Helper_Code_Build_Record_20261118.md); source `9a17c743b94d6f2026c18756092105e2b8118b5a`, package `14433316382`, eight targets, no runtime. Frozen scope: `.agents/Directional/Architecture_M6_CP3_CB162_P13_Slide_Arrival_Helper_Exact.diff`, SHA-256 `1a3cbb1a74dd4d071e29006b49f379b3af053a3fcc71f17609d2612c5efcb853`, 139 lines, `12 0` header, `32 0` .cpp, `65 0` tests. Precheck: product source = CB160 + CB161 exactly.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB163-P13-CARRIER-CONTACT-HELPER`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB163_P13_Carrier_Contact_Helper_Code_Build_Record_20261118.md); source `03a2c07bcd46f860fa74c6c78f61dc934fc1af60`, package `14436907669`, eight targets; no runtime. Frozen scope: `.agents/Directional/Architecture_M6_CP3_CB163_P13_Carrier_Contact_Helper_Exact.diff`, SHA-256 `3a7f96f20eb9f9f6d8af825b7649d7bd603baa5b4007a639ceb60f9a918e67a8`, 175 lines, `20 0` header, `44 0` .cpp, `81 0` tests. Precheck: product source = CB160 + CB161 + CB162 exactly. Mismatch for both: `M6-CP3-PLAN-P13-SLIDE-CONTACT-HELPERS-STOP`; infrastructure `M6-CP3-CB162A-P13-SLIDE-CONTACT-HELPERS-ORCH`.
- [x] (Test + Benchmark; completed under superseding RA-260 S3) `M6-CP3-TB139-P13-SLIDE-CONTACT-HELPERS-FULL-GATE-EXEC`: manifest `.agents/Directional/gates/Architecture_M6_TB139_P13_Slide_Arrival_And_Carrier_Contact_Helpers_Full_Gate_Case_Manifest.tsv` (`96766f760965c01216cbe94f92f67eefcfc40bf78e17dbcd5379bee7556f2d29`, 958 rows, membership 1,039); census, deferred and harness unchanged. MATCH: rows 1–956 and the census equal TB138 under N1–N4, receipts byte-identical, rows 957/958 PASS. Then `…-REV`. Historical RA-259 criteria; the current RA-260 S3 sequence above supersedes the package and comparison scope.
- [x] ~~(Review, parallel)~~ discharged by RA-260 S2: `M6-CP3-DEFN-P13-EDGE-ENDPOINT-CONTACT`, narrowed to RA-257 S5.3: Contact-event, terminal-record and `TraceCutPosition` representation of a locus inside a slide or at an entry. It freezes the slide-contact wiring CB, which also deletes the CB160 receipt.
- [ ] (Code + Build, then Test + Benchmark) slide-contact wiring CB + TB, frozen by that DEFN.
- [ ] Held: FC-6, terminal-cut outcome, row858 fix. Parked CB145. D11=A, D12=A unchanged; stable 66/17/49, debt 1, deferred 81; CP2 491/491; no promotion.

## Historical checkpoint — TB137 independent MATCH; CB161 frozen (2026-11-18 UTC)

[RA-258](.agents/Directional/Architecture_M6_CP3_TB136_P13_Carrier_Occupancy_Helpers_Full_Gate_Independent_Review_20261118.md#ra-258--adversarial-re-review-of-this-review-2026-11-18-utc) upholds the TB136 Review's MATCH (956/956 + row 954) and finds:
- **Routing (S1).** The Review skipped RA-257's first Review-track item (the H3 receipt, S5.1), left it as prose, and again gave the implementation agent no turn.
- **H3 scope (S2).** Both contact loops recompute both segments' exits; only a wall's terminal contact is overridden. The departure set is geometric (slide start equals entry by barycentric coordinates). Switching the classifier to the stored exit changes exactly the ProperCrossings that involve a departure segment, so CB160's receipt counts exactly that delta.

Turn sequence:
- [x] RA-258 re-review (Review): CB160 exact diff, TB137 manifest and criteria frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB160-P13-DEPARTURE-CHORD-CROSSING-RECEIPT`. [Record](.agents/Directional/Architecture_M6_CP3_CB160_P13_Departure_Chord_Crossing_Receipt_Code_Build_Record_20261118.md); exact source `66fb0c5ec42fa57614a504437724b18d7004cbb1`, package `14414860103`; no runtime.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB160_P13_Departure_Chord_Crossing_Receipt_Exact.diff`: SHA-256 `d6b045aff9e489fd7428bd60de76a3e0e30935d5a14628c8059636fdc625823d`, 155 lines. Numstat: `6 0` SurfaceCellTracing.h, `50 0` SurfaceCellTracing.cpp, `48 0` FieldAlignedCurveNetworkTests.cpp.
  - Precheck `git diff --quiet 18cc4a7d3e8ae43ce854c0edc834ab156156dcbf HEAD -- src include tests`. Eight RA-245 GMP/GMPXX targets; runtimeExecution=false.
  - Mismatch route `M6-CP3-PLAN-P13-DEPARTURE-CHORD-RECEIPT-STOP`; infrastructure route `M6-CP3-CB160A-P13-DEPARTURE-CHORD-RECEIPT-ORCH`.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB137-P13-DEPARTURE-CHORD-CROSSING-RECEIPT-FULL-GATE-EXEC`. Manifest `.agents/Directional/gates/Architecture_M6_TB137_P13_Departure_Chord_Crossing_Receipt_Full_Gate_Case_Manifest.tsv` (`46200a6042923619d6bb5d5216f62ff6ff1ec1944e2651b040bfabfa04dd9141`, 955 rows, membership 1,036); census `3af1dc0d…`, deferred `fd433f54…`, harness `78b8002c…` unchanged. Comparator TB136 gate `14406791564`, census `14406826878`. MATCH: rows 1–954 and census equal under N1–N4 + N5 (delete only `FieldAlignedCurveNetwork.departureChordCrossing ` lines); all other receipts byte-identical; row 955 PASS. Report per-row counts of `departureChordCrossing` and `edgePortDeparture` lines and the distinct receipt lines. [TB137 execution MATCH](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb137_p13_departure_chord_crossing_receipt_full_gate_execution_report_20261118md): 957/957 existing rows + row 955 PASS; gate `14418131624` 954/955; census `14416913949` Cylinder PASS/288, BunnyRandom/Vase RED; 68 other receipts unchanged, zero crossing lines, 48 departure lines (BunnyRandom only). No promotion.
- [x] ~~(Review, parallel)~~ discharged by RA-259 S3: `M6-CP3-DEFN-P13-OPPOSING-TRACE-OVERLAP` (RA-257 S5.2: carrier-keyed slide-piece contact across incident faces, exact first shared parameter, arrival seniority and inconclusive outcome).
- [x] **COMPLETE (independent Review)** `M6-CP3-TB137-P13-DEPARTURE-CHORD-CROSSING-RECEIPT-FULL-GATE-REV`: [TB137 independent Review](.agents/Directional/Architecture_M6_CP3_TB137_P13_Departure_Chord_Crossing_Receipt_Full_Gate_Independent_Review_20261118.md); 957/957 prior rows MATCH; row 955 PASS; 68 other receipts byte-identical; zero departure-chord crossing lines and 48 edge-port departure lines (BunnyRandom only). RA-217 direct-call grep clear; S5 zero-line branch upheld.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB161-P13-DEPARTURE-CHORD-CLASSIFIER-SWITCH`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB161_P13_Departure_Chord_Classifier_Switch_Code_Build_Record_20261118.md); package `14424780973`, no runtime.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB138-P13-DEPARTURE-CHORD-CLASSIFIER-SWITCH-FULL-GATE-EXEC`. [Execution MATCH](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb138_p13_departure_chord_classifier_switch_full_gate_execution_report_20261118md): gate `14425931505` 955/956, census `14425229608` Cylinder PASS/288, BunnyRandom/Vase RED. All 958 prior rows equal under N1–N4, row 956 PASS, 68 receipts unchanged, 48 departures, zero crossing lines; 491/491 prefix, 81 deferred. No promotion.
- [ ] (Review) `M6-CP3-DEFN-P13-EDGE-ENDPOINT-CONTACT`, remainder: S5.3 terminal-in-slide and cut ordering, S5.4 sphere entry-occupancy equality; helpers CB + wiring CB each.
- [ ] Held: FC-6, terminal-cut outcome, row858 fix. Parked CB145. D11=A, D12=A unchanged; stable 66/17/49, debt 1, deferred 81; CP2 491/491; no promotion.

## Historical checkpoint — TB136 independent MATCH; overlap definition next (2026-11-18 UTC)

[RA-257](.agents/Directional/Architecture_M6_CP3_TB135_P13_Edge_Transit_Entry_Full_Gate_Independent_Review_20261118.md#ra-257--adversarial-re-review-of-this-review-2026-11-18-utc) upholds the TB135 Review's MATCH (956/956), and the measured onset X43 (t43=0.26324148596788688 on (94,210)) confirms RA-256 S1. It finds two defects:
- **H3 is real (S1).** For edge-departure segments (edge-port seed or `vertexSlide`), the traced face piece has zero length and the whole segment is a slide. The classifier still recomputes an opposite-edge chord that was never traced. That chord is either skipped as Unevaluated or able to produce a phantom ProperCrossing. The BunnyRandom grazing slides are unaffected.
- **No implementation turn (S2).** The successor was again a Review-only DEFN. The shared-carrier computation is needed under any ownership rule, so CB159 lands it unwired now.

Turn sequence:
- [x] RA-257 re-review (Review): CB159 exact diff, TB136 manifest and criteria frozen; DEFN obligations S5.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB159-P13-CARRIER-OCCUPANCY-HELPERS`. [Record](.agents/Directional/Architecture_M6_CP3_CB159_P13_Carrier_Occupancy_Helpers_Code_Build_Record_20261118.md); source `18cc4a7d3e8ae43ce854c0edc834ab156156dcbf`, package `14405225071`, ZIP SHA-256 `2e142b042d02b81e6626c40b03f2116628d017adf510a9c2ea7f96f9a8994e8c`. Exact +162/-0, eight GMP/GMPXX targets; no runtime.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB136-P13-CARRIER-OCCUPANCY-HELPERS-FULL-GATE-EXEC`. Manifest `.agents/Directional/gates/Architecture_M6_TB136_P13_Carrier_Occupancy_Helpers_Full_Gate_Case_Manifest.tsv` (`dac17a50…`, 954 rows, membership 1,035); census, deferred and harness unchanged. MATCH: rows 1–953 and census equal TB135 under N1–N4, receipts byte-identical, row 954 PASS; nothing else differs. Mismatch `M6-CP3-PLAN-P13-CARRIER-OCCUPANCY-HELPERS-STOP`; infrastructure `M6-CP3-CB159A-P13-CARRIER-OCCUPANCY-HELPERS-ORCH`. Execution MATCH: [report](.agents/Directional/Architecture_M6_CP3_TB136_P13_Carrier_Occupancy_Helpers_Full_Gate_Execution_Report_20261118.md), 956/956 existing rows plus row 954 PASS; gate `14406791564`, census `14406826878`.
- [ ] (Review, parallel) `M6-CP3-DEFN-P13-EDGE-ENDPOINT-CONTACT`: H3 measuring receipt first (S5.1), slide-piece cut ordering and terminal-in-slide (S5.3), sphere entry-occupancy equality (S5.4); helpers CB + wiring CB.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB136-P13-CARRIER-OCCUPANCY-HELPERS-FULL-GATE-REV`. [Review](.agents/Directional/Architecture_M6_CP3_TB136_P13_Carrier_Occupancy_Helpers_Full_Gate_Independent_Review_20261118.md): 956/956 old cases MATCH, row 954 helper PASS, 68 receipts byte-identical, accepted prefix 491/491; no production correction.
- [ ] ~~EXACT NEXT~~ superseded by RA-258: CB160/TB137 (H3 receipt) run first on the implementation track; `M6-CP3-DEFN-P13-OPPOSING-TRACE-OVERLAP` stays on the Review track in parallel.
- [ ] Held: FC-6, terminal-cut outcome, row858 fix. Parked CB145. D11=A, D12=A unchanged; stable 66/17/49, debt 1, deferred 81; CP2 491/491; no promotion.

## Historical checkpoint — TB135 independent MATCH; edge-locus overlap definition next (2026-11-18 UTC)

[RA-256](.agents/Directional/Architecture_M6_CP3_TB134_P13_Trace_Path_Receipt_Full_Gate_Independent_Review_20261118.md#ra-256--adversarial-re-review-of-this-review-2026-11-18-utc) upholds the TB134 Review's MATCH and its correction of RA-255's vertex-onset claim. It finds three defects:
- **Onset (S1).** The receipt settles it. Trace 15 is trace 43 scaled about v210 by k=0.0886278847694713, which equals trace 15's entry on (210,290). So X43 is nearer v94, the shared interval is [X43, v94], and the first shared locus is X43 in either arrival order. Trace 43 arrived first, so trace 15 should end at X43.
- **Representation (S2).** `FieldAlignedCandidateTraceSegment` formerly dropped the slide start (`decision.exitPoint`); CB158 now stores it and TB135 independently verifies it. The producer classifier still does not classify slide pieces, and the consumer cannot yet represent X43 as a cut. H3 (unverified): the classifier's recomputed exit may differ from the traced one on vertex-slide segments.
- **Routing (S3/S6).** The Review-only successor left the implementation agent without a turn. Now CB158/TB135 run first, and the two DEFNs share one edge-locus representation.

Turn sequence:
- [x] RA-256 re-review (Review): CB158 exact diff and TB135 criteria frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB158-P13-EDGE-TRANSIT-ENTRY-RECORD`. [Record](.agents/Directional/Architecture_M6_CP3_CB158_P13_Edge_Transit_Entry_Record_Code_Build_Record_20261118.md); source `5bdc7c092a8935faeab75cf7a739928fd8ddca46`, package `14397197316`, SHA-256 `9282956b0115eb9455b0504e0b32bb6d9200b465313fcb30392954af02310bda`. Eight GMP/GMPXX targets, 28/28 checksums, four frozen inputs, no runtime.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB158_P13_Edge_Transit_Entry_Record_Exact.diff`: SHA-256 `17dd9ac558f9d2e24bd4d5010262b9d3092c9414c8d9d9bfbbbfa3b4ef12822f`, 51 lines. Numstat: `5 0` header, `4 0` EmbeddedGraphTopology.cpp, `2 0` SurfaceCellTracing.cpp.
  - Precheck `git diff --quiet a8d1cc9603f9a556564f0b741692217ec6a791ef HEAD -- src include tests`. Eight RA-245 GMP/GMPXX targets; runtimeExecution=false.
  - Mismatch route `M6-CP3-PLAN-P13-EDGE-TRANSIT-ENTRY-RECEIPT-STOP`; infrastructure route `M6-CP3-CB158A-P13-EDGE-TRANSIT-ENTRY-RECEIPT-ORCH`.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB135-P13-EDGE-TRANSIT-ENTRY-FULL-GATE-EXEC`. [Execution report](.agents/Directional/Architecture_M6_CP3_TB135_P13_Edge_Transit_Entry_Full_Gate_Execution_Report_20261118.md): 956/956 MATCH under RA-256 S5; gate `14398029488` 952/953 and census `14398329619` Cylinder PASS/288, BunnyRandom/Vase RED; accepted prefix 491/491. 66 sphere receipts on 19 rows have no slide tokens; both BunnyRandom receipts carry precisely 43:11, 43:13, 15:19. On (94,210), t43=0.26324148596788688, t15=0.93470265131543506, ratio=0.0886278847694711840154612716578249278676129003001871014945774 (relative 1e-12 criterion met).
- [ ] (Review, parallel) `M6-CP3-DEFN-P13-EDGE-ENDPOINT-CONTACT` per RA-255 S2 + RA-256 S3: shared edge-locus cut representation, including slide-piece ordering; freeze helpers CB + wiring CB.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB135-P13-EDGE-TRANSIT-ENTRY-FULL-GATE-REV`. [Review](.agents/Directional/Architecture_M6_CP3_TB135_P13_Edge_Transit_Entry_Full_Gate_Independent_Review_20261118.md); 956/956 MATCH upheld under RA-256 S5; 952/953 gate, 491/491 accepted prefix; Cylinder PASS/288, BunnyRandom/Vase RED. On (94,210), t43=0.26324148596788688 and t15=0.93470265131543506; ratio 0.088627884769471184 (relative error 1.31e-15 to the frozen prediction).
- [ ] ~~EXACT NEXT~~ superseded by RA-257: `M6-CP3-DEFN-P13-OPPOSING-TRACE-OVERLAP` now follows CB159/TB136 on the Review track.
- [ ] Held: FC-6, terminal-cut outcome, row858 fix. Parked CB145. D11=A, D12=A unchanged; stable 66/17/49, debt 1, deferred 81; CP2 491/491; no promotion.

## Historical checkpoint — TB134 independent MATCH; common carrier overlap and arrival order (2026-11-18 UTC)

[RA-255](.agents/Directional/Architecture_M6_CP3_TB133_P13_Same_Face_Segment_Pair_Receipt_Full_Gate_Independent_Review_20261118.md#ra-255--adversarial-re-review-of-this-review-2026-11-18-utc) and [TB134 Review](.agents/Directional/Architecture_M6_CP3_TB134_P13_Trace_Path_Receipt_Full_Gate_Independent_Review_20261118.md):
- **Sphere.** The TB133 signs plus consistent chart orientation give an alternating four-ray order. Traces 4/6 cross at P on edge (0,2) (Haiku re-derived this).
- **Sphere DEFN scope.** Reuse the existing crossing seniority rule and state its inconclusive outcome. Detect at edge transport by an exact (edge, parameter) key. O47 reuses `TraceCutPosition{k, nullopt}`.
- **BunnyRandom.** Distinct earlier parallel face segments lead to a shared co-directional slide interval on (94,210) before v94; 43 earlier. The first equal face entry is v94, not the exact carrier onset. "Remeasure after sphere repair" is withdrawn; O48 (carrier interval and vertex locus) remains open.

Turn sequence:
- [x] RA-255 re-review (Review): CB157 exact diff and TB134 criteria frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB157-P13-TRACE-PATH-RECEIPT`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB157_P13_Trace_Path_Receipt_Code_Build_Record_20261118.md); source `a8d1cc9603f9a556564f0b741692217ec6a791ef`, package `14389450751`, eight GMP/GMPXX targets, `runtimeExecution=false`.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB157_P13_Trace_Path_Receipt_Exact.diff`: SHA-256 `56ef75c91cf72be85752af61cb276c73aeaf1ca692f92aa5061326fac9eb5f18`, 68 lines; numstat `50 0 src/geometry/EmbeddedGraphTopology.cpp`.
  - Precheck `git diff --quiet 779fe661e260f506592c64791fbe655734029478 HEAD -- src include tests`; eight RA-245 GMP/GMPXX targets; runtimeExecution=false.
  - Mismatch route `M6-CP3-PLAN-P13-TRACE-PATH-RECEIPT-STOP`; infrastructure route `M6-CP3-CB157A-P13-TRACE-PATH-RECEIPT-ORCH`.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB134-P13-TRACE-PATH-RECEIPT-FULL-GATE-EXEC`. [Execution report](.agents/Directional/Architecture_M6_CP3_TB134_P13_Trace_Path_Receipt_Full_Gate_Execution_Report_20261118.md); Gate `14390702505` 952/953; census `14391390784` Cylinder PASS/288, BunnyRandom/Vase RED; 956/956 MATCH under RA-255 S5; 66 sphere lines across 19 rows and two BunnyRandom lines, two ` path=` fields per receipt. Both postflight valid; accepted prefix 491/491.
- [ ] (Review, parallel) `M6-CP3-DEFN-P13-EDGE-ENDPOINT-CONTACT` per RA-255 S2: freeze a helpers CB (alternation predicate, edge-key coincidence, exact unit tests) and a stacked wiring CB with TB criteria; define the face/edge/vertex locus representations.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB134-P13-TRACE-PATH-RECEIPT-FULL-GATE-REV`. [Review](.agents/Directional/Architecture_M6_CP3_TB134_P13_Trace_Path_Receipt_Full_Gate_Independent_Review_20261118.md); 956/956 MATCH, first equal face entry v94, same-direction overlap starts on (94,210), 43 earlier by bounded arc length.
- [ ] ~~EXACT NEXT~~ superseded by RA-256: `M6-CP3-DEFN-P13-OPPOSING-TRACE-OVERLAP` now follows CB158/TB135.
- [ ] Held: FC-6, terminal-cut outcome, row858 fix (after sphere repair). Parked CB145. Carried C5/O42/O43/O46/O47/O48, H2, FC-1/FC-4, middle-piece witness; stable 66/17/49, debt 1, deferred 81; CP2 491/491; no promotion.

## Historical checkpoint — TB133 independent Review MATCH; sphere edge-endpoint definition next (2026-11-18 UTC)

[TB133 Review](.agents/Directional/Architecture_M6_CP3_TB133_P13_Same_Face_Segment_Pair_Receipt_Full_Gate_Independent_Review_20261118.md): independent 956/956 MATCH; sphere transverse same-edge endpoint, BunnyRandom co-directional overlap across three exact terminal segments. O47 is open; O45 narrow closure kept.

Turn sequence:
- [x] RA-254 re-review (Review): CB156 exact diff and TB133 criteria frozen.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB156-P13-SAME-FACE-SEGMENT-PAIR-RECEIPT`. [Compile record](.agents/Directional/Architecture_M6_CP3_CB156_P13_Same_Face_Segment_Pair_Receipt_Code_Build_Record_20261117.md); source `779fe661e260f506592c64791fbe655734029478`, package `14369087138`, eight GMP/GMPXX targets, `runtimeExecution=false`.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB156_P13_Same_Face_Segment_Pair_Receipt_Exact.diff`: SHA-256 `1246f12b3cc22f62aa70ea503cf14e1f8438b160995e85225ba26c8fb7bfc205`, 90 lines; numstat `65 0 src/geometry/EmbeddedGraphTopology.cpp`.
  - Precheck `git diff --quiet cce5be20ea7237f59f3c0acca25a4ba57813644e HEAD -- src include tests`; eight RA-245 GMP/GMPXX targets; runtimeExecution=false. Mismatch `M6-CP3-PLAN-P13-SEGMENT-PAIR-RECEIPT-STOP`; infrastructure `M6-CP3-CB156A-P13-SEGMENT-PAIR-RECEIPT-ORCH`.
- [x] **COMPLETE (Test + Benchmark, artifact only):** `M6-CP3-TB133-P13-SAME-FACE-SEGMENT-PAIR-RECEIPT-FULL-GATE-EXEC`. [Execution report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb133_p13_same_face_segment_pair_receipt_full_gate_execution_report_20261118md); Gate `14381507340` 952/953; census `14383400603` Cylinder PASS/288, BunnyRandom/Vase RED; 956/956 MATCH under RA-254 S4, 66 sphere and two BunnyRandom receipts with `sameFacePairs=`. Both postflight valid; 491/491 prefix unchanged.
- [x] **COMPLETE (independent Review):** `M6-CP3-TB133-P13-SAME-FACE-SEGMENT-PAIR-RECEIPT-FULL-GATE-REV`. [Review](.agents/Directional/Architecture_M6_CP3_TB133_P13_Same_Face_Segment_Pair_Receipt_Full_Gate_Independent_Review_20261118.md): 952/953 gate, 491/491 accepted prefix; sphere transverse endpoint and BunnyRandom overlap.
- [ ] **Moved to the Review track in parallel with CB157 by RA-255 (definition only):** `M6-CP3-DEFN-P13-EDGE-ENDPOINT-CONTACT` — C5/O47; exact incidence and owner, guard/arrival/role proof and falsifiers per Review. No implementation or runtime.
- [ ] Historical hold superseded by RA-255 and TB134-REV; do not merge nodes alone.
- [ ] Held: FC-6, terminal-cut outcome, row858 face-witness fix (after sphere repair). Parked CB145. Carried items as below.

## Historical checkpoint — TB132 independent Review MATCH upheld; O45 narrow closure (2026-11-17 UTC)

[Review](.agents/Directional/Architecture_M6_CP3_TB132_P13_Cut_Binding_Conflict_Receipt_Full_Gate_Independent_Review_20261117.md): 956/956 independently compared, 952/953 gate, 858 permitted premise RED; accepted 491/491. Cylinder PASS 288, BunnyRandom/Vase RED; no CP3 acceptance.

- [x] TB132 EXEC and independent Review complete: sphere missing producer-owned edge endpoint incidence (traces 4/6, edge (0,2)); BunnyRandom producer nodes220/222 claim one exact struck-trace82 position in face (21,72,273). O45 closes for consumer proxy misuse only; FC-1/FC-4 broader proof open.
- [ ] **WITHDRAWN as immediate successor by RA-254 (definition only):** `M6-CP3-DEFN-P13-EDGE-ENDPOINT-CONTACT` — exact producer-side source-edge contact/roles, guard-preserving positive/negative evidence and stop rules in Review. No consumer welding or guessed cut.
- [ ] Held: `M6-CP3-DEFN-P13-COINCIDENT-CONTACT-NODE-IDENTITY` — one exact coincident-contact incidence identity; re-derive if sphere repair changes site. FC-6, terminal-cut outcome and row858 face-witness DEFN held (858 after sphere repair).
- [ ] Carried: H2 unobserved, C5/O42/O43/O46, FC-1/FC-4, middle-piece direction witness; CB145 parked, CB149B/CB152/comparison DEFN withdrawn. Stable 66/17/49, debt1, deferred81. CP2 accepted 491/491; CP3/selector497/D0 unpromoted; D11=A, D12=A, D10 deferred, D6 pending, chainRimSchedules=false.

## Historical checkpoint — TB131 Review upheld MISMATCH; comparison definition next (2026-11-17 UTC)

[RA-252 DEFN](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Carrier_Contact_Switch_Review_20261117.md) re-opened the TB130 gate and census archives (digests match). Every build with a proxy contact is followed by exactly two H1 receipts, so all are rejected at A2a′ and no accepted output carries a proxy contact.
- **FC-7′.** A non-port node with a TraceIntersection or TraceSelfClosure event is a face-contact node, whatever its proxy edge. Barrier and port `FirstContact` keep the edge path. The producer keeps publishing the proxy (digest stability).
- **Staging.** The switch ships unstaged. This corrects my RA-251 §S6 trigger: it fired on rows whose proxy builds are all rejected.
- **Premise tests.** Rows 648 and 858 use the sphere as a failing example. They may go RED only at their premise assertions.

Turn sequence:
- [x] `M6-CP3-DEFN-P13-CARRIER-CONTACT-SWITCH` (RA-252): Review, COMPLETE.
- [x] `M6-CP3-CB154-P13-CARRIER-CONTACT-NODE-SWITCH`: exact switch compiled; [record](.agents/Directional/Architecture_M6_CP3_CB154_P13_Carrier_Contact_Node_Switch_Code_Build_Record_20261117.md).
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB154_P13_Carrier_Contact_Node_Switch_Exact.diff`: SHA-256 `98e14bfe3fb030a691eed5d181f8e427e28072c2b00e96e47b2372ed214430b9`, 230 lines; numstat `30 105 src/geometry/EmbeddedGraphTopology.cpp`, `6 9 src/geometry/EmbeddedGraphTopology.h`.
  - Source `452eb3d789016e744e99d88811add0f7e0949165`; package `14347130681`, all eight targets verified, runtimeExecution=false.
- [x] **COMPLETE (Test + Benchmark, MISMATCH):** `M6-CP3-TB131-P13-CARRIER-CONTACT-SWITCH-FULL-GATE-EXEC`. [Execution report](.agents/Directional/Architecture_M6_CP3_TB131_P13_Carrier_Contact_Switch_Full_Gate_Execution_Report_20261117.md). Gate 952/953 PASS; 858 permitted premise RED at line 155; 17/17 neutral PASS; zero H1 or proxy census records. Unaffected logs 931/934 match; 174/176/179 differ; Vase parameter bytes differ under literal frozen rules. Sphere `InvalidCutGraphBinding` trace 4; BunnyRandom `TraceEventPositionNodeConflict` trace 82. No promotion or O45 closure.
- [x] **COMPLETE (independent Review, MISMATCH upheld):** `M6-CP3-TB131-P13-CARRIER-CONTACT-SWITCH-FULL-GATE-REV`. [Review](.agents/Directional/Architecture_M6_CP3_TB131_P13_Carrier_Contact_Switch_Full_Gate_Independent_Review_20261117.md). Forensic presentation equivalence only; no stable loss, no O45 closure. Sphere and BunnyRandom rejection-site candidates; row858 premise and row648 unreached sphere assertions preserved.
- [x] **WITHDRAWN by RA-253:** `M6-CP3-DEFN-P13-CARRIER-CONTACT-SWITCH-COMPARISON`. Freeze prospective exact comparator and negative controls, preserve all existing gate identities, define whether a fresh artifact-only comparison is needed. No code/runtime, no historic MATCH or promotion. Held: `M6-CP3-DEFN-P13-TERMINAL-CUT-OUTCOME` → `M6-CP3-DEFN-P13-FACE-CONTACT-OUTCOME` (FC-6).
- [ ] Withdrawn: CB149B, CB152. Parked: CB145. O45 is resolved by FC-7′ only on TB131 MATCH.
- [ ] Carried: H2 (not observed), O46, C5/O42/O43, FC-1/FC-4 producer proof, middle-piece direction witness. Stable 66/17/49, debt 1, deferred 81; CP2 491/491; CP3/selector497 unpromoted. D11=A, D12=A, D10 deferred, D6 pending.

## Historical checkpoint — TB130 MATCH; carrier-contact switch definition next (2026-11-17 UTC)

[RA-251](.agents/Directional/Architecture_M6_CP3_TB129_P13_Terminal_Cut_Receipt_Full_Gate_Independent_Review_20261117.md#ra-251--adversarial-re-review-of-this-review-2026-11-17-utc) upholds the TB129 MISMATCH and H1, and verifies the failure replay (two receipts per rejection).
- **Common carrier.** It is the generic case: it is empty only when a segment has no incoming carrier (origin, vertex hit, edge transit). Outgoing-proxy contacts pass the guard but get an edge locus, which violates Amendment 13 even in accepted output.
- **Switch predicate.** It must be node-level (a non-port node with a TraceIntersection or TraceSelfClosure event). A blanket drop of the edge test breaks barrier `FirstContact` nodes.
- **CB152.** Prose-only and observing the wrong population (one test). Withdrawn and replaced by the exact gate-wide CB153 dry run.
- Also recorded: my own RA-250 §R6 error (row scope and replay multiplicity).

Turn sequence:
- [x] `M6-CP3-TB129-P13-TERMINAL-CUT-RECEIPT-FULL-GATE-REV` + RA-251: Review, COMPLETE.
- [x] **COMPLETE (Code + Build, compile only):** `M6-CP3-CB153-P13-CARRIER-PROXY-CONTACT-DRY-RUN`. [Record](.agents/Directional/Architecture_M6_CP3_CB153_P13_Carrier_Proxy_Contact_Dry_Run_Code_Build_Record_20261117.md). Source `95f082b144f2bbe145d764cbf6b3d10d123a6514`; package `14338920906`; eight GMP/GMPXX targets, no runtime.
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB153_P13_Carrier_Proxy_Contact_Dry_Run_Exact.diff`: SHA-256 `c8b9bc2115c1bc40da9520f473949b50d52ad5866782e58cf09d1acdd205e350`, 171 lines; numstat `102 2 src/geometry/EmbeddedGraphTopology.cpp`, `7 2 src/geometry/EmbeddedGraphTopology.h`.
  - Precheck: `git diff --quiet c45e9abe5085f39c1f5bcb149ec07f95b719177e HEAD -- src include tests`. Build the eight RA-245 targets; runtimeExecution=false.
- [x] **COMPLETE (Test + Benchmark, MATCH):** `M6-CP3-TB130-P13-CARRIER-PROXY-CONTACT-FULL-GATE-EXEC`. [Report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb130_p13_carrier_proxy_contact_full_gate_execution_report_20261117md). Frozen gate `941287fa…` 953/953 PASS; census `3af1dc0d…` Cylinder PASS 288, BunnyRandom/Vase RED unchanged; deferred `fd433f54…` 81. All S5 criteria met; 19 PASS rows have outgoing proxies.
- [x] **COMPLETE (RA-252):** `M6-CP3-DEFN-P13-CARRIER-CONTACT-SWITCH`. Freeze FC-7′ (the node-level switch at `:1075`/`:1910`/`build_node_loci`). RA-251 §S6 staging condition is met: 19 PASS rows, including six selector identities, print `lastOutgoing>0`. Off-by-default option first. Start only after TB130 COMPLETE. Then switch CB → TB.
- [ ] Held: `M6-CP3-DEFN-P13-TERMINAL-CUT-OUTCOME`, then `M6-CP3-DEFN-P13-FACE-CONTACT-OUTCOME` (FC-6).
- [ ] Withdrawn: CB149B, CB152. Parked: CB145. O45 = carrier-proxy defect, open until switch TB.
- [ ] Carried: H2 (not observed), O46, C5/O42/O43, FC-1/FC-4 producer proof, middle-piece direction witness. Stable 66/17/49, debt 1, deferred 81; CP2 491/491; CP3/selector497 unpromoted. D11=A, D12=A, D10 deferred, D6 pending.

## Historical checkpoint — TB129 independent Review upholds MISMATCH (2026-11-17 UTC)

[RA-250](.agents/Directional/Architecture_M6_CP3_TB128_P13_Face_Contact_Full_Gate_Independent_Review_20261117.md#ra-250--adversarial-re-review-of-this-review-2026-11-17-utc) upholds the TB128 MISMATCH and corrects the Review in four places:
- **Row 952.** The Review's witness is verified exactly, under both truncating and rounding conversion.
- **Row 164.** It is `std::async` interleaving of `M3_CP4AB_FRAGMENT_DIAG` records, and is compared as a multiset from TB129 on.
- **Terminal owner.** It is narrowed statically to H1 (a common-carrier contact proxy on the terminator's incoming edge; this is an FC-7 defect) or H2 (a limit-cycle event published on the re-entered face). Barrier events and the origin shortcut are excluded.
- **CB149B.** The prose plan is withdrawn and replaced by the exact CB151.

Also recorded: my own RA-248/RA-249 errors (the GMP rounding premise, the name-only gate argument, the O46 prediction).

- [x] `M6-CP3-TB128-P13-FACE-CONTACT-FULL-GATE-REV` + RA-250: Review, COMPLETE.
- [x] **COMPLETE:** `M6-CP3-CB150-P13-FACE-CHART-WITNESS-CORRECTION`. [Code + Build record](.agents/Directional/Architecture_M6_CP3_CB150_P13_Face_Chart_Witness_Correction_Code_Build_Record_20261117.md).
  - Exact diff `.agents/Directional/Architecture_M6_CP3_CB150_P13_Face_Chart_Witness_Correction_Exact.diff`: SHA-256 `63a6bd0b95099f0be05b22ca5d0adb539569e5f5afa6b2d8950a6b2ab9e905ba`, 49 lines, `10 7 tests/FieldAlignedCurveNetworkTests.cpp`.
  - Precheck: `git diff --quiet 85f9c703c5de86fb2b401cf83c03499a1ce73a27 HEAD -- src include tests`.
  - Eight RA-245 targets compiled; package `14325348753`. No runtime.
- [x] **COMPLETE:** `M6-CP3-CB151-P13-TERMINAL-CUT-BEFORE-END-RECEIPT`. [Code + Build record](.agents/Directional/Architecture_M6_CP3_CB151_P13_Terminal_Cut_Before_End_Receipt_Code_Build_Record_20261117.md). Source `c45e9abe5085f39c1f5bcb149ec07f95b719177e`; package `14327212608`. No runtime.
- [x] **COMPLETE (MISMATCH):** `M6-CP3-TB129-P13-TERMINAL-CUT-RECEIPT-FULL-GATE-EXEC`. [Execution report](.agents/Directional/Architecture_M6_CP3_TB129_P13_Terminal_Cut_Receipt_Full_Gate_Execution_Report_20261117.md). 953/953 PASS; raw-log scope/count violates RA-250 §R6. All 66 sphere and two BunnyRandom receipts classify H1; Cylinder/Vase unchanged.
- [x] **COMPLETE (MISMATCH upheld):** `M6-CP3-TB129-P13-TERMINAL-CUT-RECEIPT-FULL-GATE-REV`. [Independent Review](.agents/Directional/Architecture_M6_CP3_TB129_P13_Terminal_Cut_Receipt_Full_Gate_Independent_Review_20261117.md). Two restored REDs, 68 H1 lines; 54 out-of-scope lines and duplicate BunnyRandom from diagnostic replay. No promotion.
- [ ] ~~NEXT~~ **Withdrawn by RA-251:** `M6-CP3-CB152-P13-COMMON-CARRIER-CONTACT-CENSUS`. [Frozen test-observation plan](.agents/Directional/Architecture_M6_CP3_CB152_P13_Common_Carrier_Contact_Census_Plan_20261117.md). Count unique contact nodes and terminal bindings on actual Cylinder/Vase/BunnyRandom snapshots in later TB. No semantic switch or runtime now. Start only after COMPLETE beacon.
- [ ] Held: MATCH-only `M6-CP3-DEFN-P13-TERMINAL-CUT-OUTCOME` and `M6-CP3-DEFN-P13-FACE-CONTACT-OUTCOME` (FC-6); no automatic activation.
- [ ] Withdrawn: CB149B. Parked: CB145; O45 remains open, FC-7 unconditional rule disproved; measure switch coverage first.
- [ ] Carried: C5/O42/O43/O45/O46 open; FC-1/FC-4 producer proof; middle-piece direction witness. Stable 66/17/49, debt 1, deferred 81; CP2 491/491; CP3/selector497 unpromoted.

## Historical checkpoint — TB128 MISMATCH reviewed; bounded receipt next (2026-11-17 UTC)

[TB128 report](.agents/Directional/Architecture_M6_CP3_TB128_P13_Face_Contact_Full_Gate_Execution_Report_20261117.md) — immutable CB149 package `14315237769`, 951/953 PASS, all cases ran, postflight valid. Census comparison MATCH; Cylinder PASS 288, Vase RED unchanged, BunnyRandom RED `ArcTraceTerminalCutPositionMismatch`, vertex 3. The O46 ownership prediction did not occur. Separate middle-piece direction witness remains open. No promotion.

- [x] `M6-CP3-CB147-P13-FACE-CONTACT-EXACT-HELPERS`: compiled.
- [x] `M6-CP3-DEFN-P13-FACE-CONTACT-NODE-FREEZE` (RA-249): Review, COMPLETE; CB148/CB149 exact diffs frozen and 953-row gate frozen.
- [x] `M6-CP3-CB148-P13-FACE-CONTACT-NODE-HELPERS`: exact diff compiled; package `14311412337`.
- [x] `M6-CP3-CB149-P13-FACE-CONTACT-NODE-SWITCH`: exact diff compiled; package `14315237769`.
- [x] `M6-CP3-TB128-P13-FACE-CONTACT-FULL-GATE-EXEC`: full gate MISMATCH, census MATCH. Both executions complete.
- [x] `M6-CP3-TB128-P13-FACE-CONTACT-FULL-GATE-REV`: [independent Review](.agents/Directional/Architecture_M6_CP3_TB128_P13_Face_Contact_Full_Gate_Independent_Review_20261117.md) upholds MISMATCH. Terminal event and owner unmeasured, row952 conversion premise disproved, row858 locus not established. Formal completion depends on root STATUS.
- [ ] **NEXT (Code + Build only):** `M6-CP3-CB149B-P13-TERMINAL-CUT-AUTHORITY-RECEIPT`: [bounded receipt plan](.agents/Directional/Architecture_M6_CP3_CB149B_P13_Terminal_Cut_Authority_Receipt_Plan_20261117.md). Add the deterministic terminal-cut receipt without changing product decisions, tests or gates. Compile eight GMP/GMPXX targets; no runtime. Start only after the Review's final COMPLETE beacon.
- [ ] Carry separately: row952 exact witness correction, row858 actual locus and positive face/vertex witnesses, row164 order proof, FC-1/FC-4 conformance and middle-piece direction proof. No bundled corrections.
- [ ] Held: MATCH-only `M6-CP3-DEFN-P13-FACE-CONTACT-OUTCOME` and CB150 → TB129 → CB151 → TB130 (FC-6). Not authorized by TB128 mismatch.
- [ ] Parked: CB145, O45. C5/O42/O43/O45/O46 open; narrow C3/O44/C1 closed. Stable 66/17/49, debt 1, deferred 81; CP2 491/491; CP3/selector497 unpromoted.

## Historical checkpoint — CB147 compiled; CB148 freeze Review next (2026-11-17 UTC)

**Defined** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Face_Contact_Node_Definition_Review_20261117.md)):
- **FC-1–FC-5:** A2a′ face-contact node for a contact with no shared carrier edge.
  - Locus: the face plus the exact terminal-contact point.
  - Positions: the terminating trace ends there; the struck trace gets an interior cut (k, t).
  - Arcs on the struck trace share segment k, with an exact partial `sourcePath`.
  - Rotation uses an exact counter-clockwise ray order in the face chart.
- **FC-6:** boundary-interval corner ownership for faces holding such a node.
- **FC-7:** contacts with a shared carrier edge keep the proxy (O45).

**New finding O46:** the A2b fragment-corner and SurfaceCutGraph ownership stages still follow M3 Amendment 7 (one full chord per face; slits never separate), which no longer holds for the canonical tracer. So BunnyRandom's next terminal is predicted downstream of A2a′.

**Fixture limit:** `make_from_candidate` rejects hand-built networks, so the wired paths have only the BunnyRandom census as a witness. The middle-piece direction witness is BunnyRandom too.

**Turn sequence:**
- [x] `M6-CP3-DEFN-P13-EDGE-TERMINAL-CORRECTION-OUTCOME` (RA-248): Review, COMPLETE.
- [x] COMPLETE: `M6-CP3-CB147-P13-FACE-CONTACT-EXACT-HELPERS`: exact change committed; compile verified. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb147_p13_face_contact_exact_helpers_code_build_record_20261117md).
- [ ] **NEXT (Review only):** `M6-CP3-DEFN-P13-FACE-CONTACT-NODE-FREEZE`: freezes CB148 (FC-1–FC-5) and the TB128 manifest (TB127 manifest + rows 952 and 953).
- [ ] `M6-CP3-CB148-P13-FACE-CONTACT-NODE-SWITCH`: gate unchanged by construction.
- [ ] `M6-CP3-TB128-P13-FACE-CONTACT-FULL-GATE-EXEC`: gate + census.
- [ ] `M6-CP3-DEFN-P13-FACE-CONTACT-OUTCOME`: Review; freezes CB149 (FC-6, measuring).
- [ ] CB149 → TB129 → CB150 → TB130.
- [ ] Parked: CB145, O45.

## Historical checkpoint — RA-247 adversarial re-review of TB127-REV (2026-11-17 UTC)

**Upheld:**
- The gate is 951/951.
- The census MISMATCH is only the assertion lines moving by 61. That criterion defect was RA-246's own: it ignored lesson RA-102.1.
- Narrow C3 closure.
- The C5 site at `trace_event_position`.

**Findings:**
- **G1.** The source already decides event 18's class: a trace–trace contact inside face (5,104,359), involving trace 0, with no common carrier edge. No observation is needed.
- **G2.** Fixing the position alone would fail next at `EventLocusMissingSourceEdge`. `NodeLocus` has only vertex and edge, rotation has no face branch, and ten consumers read arc segment ranges.
- **G3.** The common-carrier rule is a proxy that conflicts with Amendment 13 (O45, deferred).
- **G4.** The rejection was never reached by any test.
- **G5.** No user decision is needed.

[Record §RA-247](.agents/Directional/Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md#owner-requested-adversarial-re-review-ra-247-2026-11-17-utc).

**Turn sequence:**
- [x] `M6-CP3-TB127-P13-GUARD-AND-ROTATION-LOCUS-FULL-GATE-REV` (+ RA-247): Review, COMPLETE.
- [ ] **NEXT (Review only):** `M6-CP3-DEFN-P13-EDGE-TERMINAL-CORRECTION-OUTCOME`. Defines the face-interior contact node: representation, audit of all ten consumers, rotation rule, a reaching fixture. Freezes CB147.
- [ ] `M6-CP3-CB147-P13-FACE-CONTACT-EXACT-HELPERS`: pure exact helpers, not wired (first implementation turn).
- [ ] `M6-CP3-CB148-P13-FACE-NODE-LOCUS-AND-INTERIOR-CUT`: representation and consumers, not wired, with an equal-product test.
- [ ] `M6-CP3-CB149-P13-FACE-CONTACT-SWITCH`: contacts with no common carrier use the face-node path, with a reaching unit test.
- [ ] `M6-CP3-TB128-P13-FACE-CONTACT-FULL-GATE-EXEC`: gate unchanged; census BunnyRandom moves past C5.
- [ ] Outcome Review.
- [ ] Parked: CB145 (C4 and grazing), O45 conformance switch, middle-piece direction witness (planned in the DEFN).

## Historical checkpoint — TB127 mismatch independently adjudicated (2026-11-17 UTC)

**Situation:** [TB127 independent Review](.agents/Directional/Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md): strict RA-246 comparison MISMATCH upheld; gate 951/951, all 950 inherited rows match. Four census assertion locations shifted by 61 lines, exact unchanged assertions verified; non-semantic comparison discrepancy, not a new regression.

**Background:** CB146 source `48e6f97d278b2226036f658ce9060a38b8a374b5`, package `14301616031`; TB127 gate `14302887671`, census `14302668940`. Cylinder PASS 288; BunnyRandom and Vase RED. CP2 491/491 accepted; CP3/selector497 not accepted.

**Assessment:** C3 narrow split-cardinality obligation discharged by independent adjudication; not proof of middle-piece direction. C5 trace 0/event 18, face (5,104,359), `rotationReason=TraceEventPositionInvalid trace=0 eventIndex=18 eventPositionReason=NoCarrierMatch eventPositionPass=SourceEdgeUnavailable`: non-origin non-terminal event lacks sourceEdge, rejected before ray ordering. Exact event-node/role/contact position and struck segment unproven. Stable 66/17/49, debt1, deferred81; C5/O42/O43 open, O44/C1 closed, chainRimSchedules=false; D11=A, D12=A, D10 deferred, D6 pending.

**Recommendation:**
- [x] `M6-CP3-TB127-P13-GUARD-AND-ROTATION-LOCUS-FULL-GATE-REV`: Independent Review, no runtime.
- [ ] **NEXT:** `M6-CP3-DEFN-P13-EDGE-TERMINAL-CORRECTION-OUTCOME`: separate Definition Review, follow exact scope/falsifiers in [TB127 independent Review](.agents/Directional/Architecture_M6_CP3_TB127_P13_Guard_And_Rotation_Locus_Independent_Review_20261117.md). Define event authority and exact path split or freeze a discriminating observation if evidence is insufficient. No repair or runtime. Preserve separate middle-piece direction oracle through rotation.
- [ ] Parked: `M6-CP3-CB145-P13-VERTEX-FOLLOW-BOUNDARY` (C4/exact grazing).

## Historical checkpoint — TB126 independent Review adjudication (2026-11-17 UTC)

**Situation:** Independent TB126 Review (M6-CP3-TB126-P13-EDGE-TERMINAL-CORRECTION-FULL-GATE-REV) adjudicated the immutable full-gate MISMATCH; the additional guard has an invalid test input. [RA-245 independent review](.agents/Directional/Architecture_M6_CP3_TB126_P13_Edge_Terminal_Correction_Independent_Review_20261117.md).
**Background:** CB144 source `7b0668d432ccb187c5a2d856494064f0bcb2fb95`, package `14293047782`. TB126 gate result `14294372593` (**950/951**, 1,910/1,910 checksums) and census result `14294313207` (9/9 checksums); TB125 gate/census `14289730737`/`14289927334` independently rechecked. All 950 inherited semantic rows and meaningful receipts match.
**Assessment:** Row 951 constructs trace 38 with extent 16, yielding `IndexOutOfRange` and then the observed `std::get` exception before the two-cut call. No valid PASS for that guard. Cylinder PASS (288 quads), Vase RED unchanged, BunnyRandom RED now `RotationSystemInconsistent` / `CellularityNotEstablished`, face `(5,104,359)`; prior receipts and four inventory records unchanged. Exact rejection subreason is not published by the census formatter; latent versus introduced is unresolved. C3/O42/O43 open; O44/C1 closed. Stable 66/17/49, debt1, deferred81; CP2 491/491, package `11391685901`; CP3/selector497 unpromoted; `chainRimSchedules=false`; D11=A, D12=A, D10 deferred, D6 pending.
**Recommendation:** Only next, separately, `M6-CP3-CB144B-P13-EDGE-TERMINAL-GUARD-EXTENT-CORRECTION` (Code + Build, compile-only). Apply the exact test-only [diff](.agents/Directional/Architecture_M6_CP3_CB144B_P13_Edge_Terminal_Guard_Extent_Exact.diff) (`20aeaf0d6e999c12d634f7c505418628add662b4484fdfa6dddaa63c3b1ed4ae`), preserving all assertions and test identities; then obtain an immutable full gate/census and independent review as specified in RA-245. Do not start CB145, the MATCH-only outcome DEFN, product repair, or promotion. No successor work in this Review.

## Historical checkpoint — TB124 and edge-terminal inventory sequence (2026-11-16)

- [x] `M6-CP3-TB124-P13-CORRECTED-FULL-GATE-EXEC`: immutable CB142 949/949 PASS, 0 skipped, 1,906/1,906 result hashes, 28/28 package hashes before/after; no build/census. [TB124 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb124_p13_corrected_full_gate_execution_report_20261116md). Four inherited legacy diagnostic logs have ordering/line-join variation only; semantic receipts and record multisets unchanged.
- [x] `M6-CP3-DEFN-P13-EDGE-TERMINAL-INVENTORY`: separate Review accepts scoped gate, defines all-edge exact multi-terminal inventory and freezes CB143 diff per RA-242. Do not start implementation from this turn.
- [x] CB143 diagnostic-only compile → TB125 full gate/census → equivalence Review → CB144 one-owner correction → TB126 gate/census → independent technical adjudication (RA-245 MISMATCH, invalid row951 input). Formal Review closeout is governed by root STATUS; do not replay this sequence. C4 and exact grazing remain parked at CB145. Keep all frozen selector, product and acceptance constraints.

## Historical checkpoint — RA-242 adversarial re-review of TB123-REV; TB124 gate-only next (2026-11-16 UTC)

> **RA-242: owner-requested adversarial re-review of `M6-CP3-TB123-REV-P13-CROSS-FACE-ORACLE-OUTCOME`.** [Record §RA-242](.agents/Directional/Architecture_M6_CP3_TB123_REV_P13_Cross_Face_Oracle_Outcome_Review_20261116.md). The CB142 oracle is correct: it compares the transported label with the outward branch. Corrections to the first pass:
- The TB122 BunnyRandom receipts already confirm S1–S3: Slide at vertex 48 on carrier (48,271), Cross at vertex 349 into (5,306,349), and vertex 137 resolved by the seed. **O44 closes.**
- The TB124 census is redundant: the product source is byte-identical CB141→CB142→HEAD, so TB124 is the gate only.
- C4 (`Unresolved`) is a coverage gap: it keeps the pre-CB141 election.
- Grazing semantics differ between the producer and the oracle.
- Row 949's original cross-frame equality was an error in the RA-241 freeze.

The next blocker is the `build_arcs` limit of one terminal cut per mandatory edge. Its validator reports only the first such edge, so inventory every edge first. **TB124 MATCH:** 949/949, 0 skipped, 28/28 hashes before and after, rows 1–948 receipts = TB122, no `vertexOutflowFollow`/`Unresolved` line in the gate. Mismatch → `M6-CP3-TB124-P13-CORRECTED-FULL-GATE-REV`; infrastructure → `M6-CP3-TB124A-P13-CORRECTED-FULL-GATE-ORCH`. Carry: O42/O43/C3 open; D11=A, D12=A, D10 deferred, D6 pending; stable 66/17/49, debt 1, deferred 81; CP2 491/491; CP3/selector497 unpromoted; `chainRimSchedules=false`.

**Turn sequence**

| # | Turn | Owner |
|---|---|---|
| 1 NEXT | `M6-CP3-TB124-P13-CORRECTED-FULL-GATE-EXEC` (gate only, no census) | Test + Benchmark (artifact only) |
| 2 | `M6-CP3-DEFN-P13-EDGE-TERMINAL-INVENTORY` (accept TB124, freeze CB143 diff) | Review |
| 3 | `M6-CP3-CB143-P13-EDGE-TERMINAL-EXACT-INVENTORY` (diagnostic only) | Code + Build (compile only) |
| 4 | `M6-CP3-TB125-P13-EDGE-TERMINAL-EXACT-INVENTORY-EXEC` | Test + Benchmark |
| 5 | `M6-CP3-DEFN-P13-EDGE-TERMINAL-EQUIVALENCE-DECISION` | Review |
| 6 | `M6-CP3-CB144-P13-EDGE-TERMINAL-OWNER-CORRECTION` | Code + Build |
| 7 | `M6-CP3-TB126-P13-EDGE-TERMINAL-CORRECTION-FULL-GATE-EXEC` | Test + Benchmark |
| 8 COMPLETE (adjudication) | `M6-CP3-TB126-P13-EDGE-TERMINAL-CORRECTION-FULL-GATE-REV` | Review |
| 9 COMPLETE | `M6-CP3-CB144B-P13-EDGE-TERMINAL-GUARD-EXTENT-CORRECTION` | Code + Build (test-only, compile only) |
| 10 COMPLETE | `M6-CP3-CB146-P13-ROTATION-TERMINAL-LOCUS-PRINT` | Code + Build (test-only, compile only) |
| 11 COMPLETE | `M6-CP3-TB127-P13-GUARD-AND-ROTATION-LOCUS-FULL-GATE-EXEC` | Test + Benchmark (gate MATCH; combined MISMATCH) |
| 12 COMPLETE | `M6-CP3-TB127-P13-GUARD-AND-ROTATION-LOCUS-FULL-GATE-REV` | Independent Review adjudicated; see CURRENT. |
| parked | `M6-CP3-CB145-P13-VERTEX-FOLLOW-BOUNDARY` (typed `Unresolved` fail-closed; exact-grazing test) | Code + Build, then TB and Review |

## Historical checkpoint — TB123-REV static oracle reviewed; TB124 full gate is next (2026-11-16 UTC)

> [Independent TB123 outcome review](.agents/Directional/Architecture_M6_CP3_TB123_REV_P13_Cross_Face_Oracle_Outcome_Review_20261116.md): corrected Cross oracle compares A1-transported branch with independently derived strict destination-field wedge and rejects four negative helper inputs. TB123 reported 2/2 focused PASS, but raw local logs were not accessible for independent re-count. The historical TB122 948/949 outcome stands; CP3/selector497 are not accepted. **Next one turn:** `M6-CP3-TB124-P13-CORRECTED-FULL-GATE-AND-CENSUS`, using unchanged CB142 package. Carry O41/O42/O43/O44, BunnyRandom terminal `(241,251)` and separate Unresolved follow work. Do not start the successor from this review.

## Historical checkpoint — TB123 focused 2/2 PASS; independent Review only next (2026-11-16 UTC)

> `M6-CP3-TB123-P13-CROSS-FACE-ORACLE-FOCUSED-EXEC` completed a focused direct local immutable-artifact run, not a GitHub Actions full gate. [Report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb123_p13_cross_face_oracle_focused_execution_report_20261116md): corrected rows 948 and 949 passed, each ran exactly once, 28/28 hashes verified before/after, zero skips. Negative controls are embedded row949 assertions. **Next distinct turn:** `M6-CP3-TB123-REV-P13-CROSS-FACE-ORACLE-OUTCOME`. Do not run TB124, CB143, a production matrix or selector promotion in this turn. Carry all TB122 failure history and O42/O43/O44 obligations unchanged.

## Historical checkpoint — CB142 Code + Build complete; TB123 focused artifact-only gate next (2026-11-16 UTC)

> **NEXT_TURN:** `M6-CP3-TB123-P13-CROSS-FACE-ORACLE-FOCUSED-EXEC` (Test + Benchmark, immutable artifact only). [CB142 Code + Build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb142_p13_cross_face_branch_oracle_correction_code_build_record_20261116md). Test-only oracle correction compiled with GMP/GMPXX in [run 43864872021](https://github.com/akashskypatel/Directional/actions/runs/43864872021), artifact `14224898790`, **28/28** package hashes, `runtimeExecution=false`. The new assertion and its negative controls are **not executed**. Do not claim row949 PASS or change product behavior without TB123 plus independent Review.

- [x] Recheck TB122 artifact (948/949) and BunnyRandom cut-graph RED against the code and binding `DESIGN.md` §§2/5, Amendment 22, RA-241.
- [x] Separate geodesic owner election from D12=A field-follow in `DESIGN.md`; correct prior Review's incomplete architecture assessment.
- [x] **CB142:** one test file with exact A1 cross-face lift, strict outward destination-wedge oracle, and four negative controls. All eight GMP/GMPXX targets compiled; no runtime execution.
- [x] **TB123:** immutable local focused row948/949 2/2 PASS; four embedded negative inputs; no full-suite or production acceptance inferred.
- [x] **TB123-REV:** independent static oracle and field-follow review; no raw TB123 log re-count; no product acceptance.
- [ ] **TB124:** immutable full 949-case gate + 3-case census after focused Review only.
- [ ] **TB124-REV:** adjudicate gate and O44, require full trace evidence; no automatic promotion.
- [x] **CB143:** exact multi-terminal edge inventory compiled only; no graph edit.
- [x] **TB125:** immutable BunnyRandom inventory (950/950 MATCH).
- [x] **DEFN:** RA-244 decided distinct ordered terminal parameters and owner A2a′.
- [x] **CB144:** one selected ownership correction, compile only.
- [x] **TB126:** full gate and census executed, MISMATCH (950/951).
- [x] `M6-CP3-TB126-P13-EDGE-TERMINAL-CORRECTION-FULL-GATE-REV`: adjudicated row951 invalid input; separate new terminal not yet causal.
- [x] `M6-CP3-CB144B-P13-EDGE-TERMINAL-GUARD-EXTENT-CORRECTION`; compile-only exact test input fix, no product edits or runtime.
- [x] `M6-CP3-CB146-P13-ROTATION-TERMINAL-LOCUS-PRINT`: test-only compile verified.
- [x] `M6-CP3-TB127-P13-GUARD-AND-ROTATION-LOCUS-FULL-GATE-EXEC`: combined MISMATCH.
- [x] `M6-CP3-TB127-P13-GUARD-AND-ROTATION-LOCUS-FULL-GATE-REV` (see CURRENT).
- [ ] Separate later guard: demonstrate that `Unresolved` vertex follow fails closed before publishing invalid segments. Separate Vase/O41 work unaffected.

**Sequence, owner and stop gates:** CB142 (Code + Build) → TB123 (Test + Benchmark) → TB123-REV (Review) → conditional TB124 (Test + Benchmark) → TB124-REV (Review) → CB143 (Code + Build) → TB125 (Test + Benchmark) → DEFN (Review) → conditional CB144 (Code + Build) → TB126 (Test + Benchmark) → Review. Each turn owns one bounded change or evidence gate; stop immediately at any falsifier. Exact identifiers and acceptance conditions appear in the adversarial report and handoff.

## Historical checkpoint — TB122 independent Review: test-oracle defect; one bounded Code + Build next (2026-11-16 UTC)

> **Next turn only:** `M6-CP3-CB142-P13-CROSS-FACE-BRANCH-ORACLE-CORRECTION` (test-only oracle correction + compile-only). [Independent review](.agents/Directional/Architecture_M6_CP3_TB122_REV_P13_Vertex_Transit_Carrier_Seed_And_Outflow_Independent_Review_20261116.md). TB122 948/949; row949 mistakenly compares face-local Cross branches. BunnyRandom separately has unsupported multiple terminal cuts on source edge `(241,251)`. P13-e.21 must not start; CP2 491/491 and selector497 frozen.

- [x] **TB122-REV:** independently classify row949 as wrong cross-frame test equality, and cut graph as multi-terminal unsupported path (no ordering proof).
- [ ] **CB142:** independently derive destination-frame branch from field/wedge and add wrong-branch negative control; correct test only. Compile with required GMP/GMPXX; do not execute tests or benchmarks.
- [ ] **Later separate item:** inventory exact cuts and derive multi-cut mandatory edge subdivision without positional merging.
- [ ] **Separate TB gate then P13-e.21:** verify corrected immutable full gate and product evidence before promotion.

## Historical checkpoint — TB122 full-gate MISMATCH; independent Review next (P13-e.20), 2026-11-16 UTC

> **Next separate turn:** `M6-CP3-TB122-P13-VERTEX-TRANSIT-CARRIER-SEED-AND-OUTFLOW-FOLLOW-FULL-GATE-REV` (Review only). [TB122 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb122_p13_vertex_transit_carrier_seed_and_outflow_follow_full_gate_execution_report_20261116md). Frozen CB141 package `14213982150`; full gate [43848562969](https://github.com/akashskypatel/Directional/actions/runs/43848562969) executed 949 cases: **948 PASS / 1 RED** (row949 cross-face branch value assertion); census [43848642973](https://github.com/akashskypatel/Directional/actions/runs/43848642973) observed BunnyRandom surface-cut-graph terminal at `(241,251)`. No test or producer repair in TB122.

- [x] **P13-e.20 / TB122 execution:** 949/949 cases executed; scoped **MISMATCH**; 1,906/1,906 and 9/9 checksums, inherited 947 rows unchanged.
- [ ] **TB122 full-gate Review:** adjudicate row949 branch-frame contract and BunnyRandom new cut-graph terminal; preserve failures and independent oracles.
- [ ] **P13-e.21 outcome Review:** not authorized while TB122 mismatch remains unreviewed; no production promotion.

## Historical checkpoint — CB141 compile complete; TB122 next (P13-e.20), 2026-11-16 UTC

> **Canonical next (separate turn):** `M6-CP3-TB122-P13-VERTEX-TRANSIT-CARRIER-SEED-AND-OUTFLOW-FOLLOW-FULL-GATE-EXEC` (artifact-only Test + Benchmark). [CB141 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb141_p13_vertex_transit_carrier_seed_and_outflow_follow_code_build_record_20261116md): compile [43841809892](https://github.com/akashskypatel/Directional/actions/runs/43841809892) succeeded; exact source `2dedeb097a7d652fd50979c9edbf7acc11222a9c`; artifact `14213982150`, 28/28 hashes, GMP/GMPXX, `runtimeExecution=false`. Use the frozen RA-241 §4 gate and census; do not rebuild.

- [x] **P13-e.18 / RA-241:** TB121 accepted (re-downloaded, hashes verified). The AX1 carrier-seed switch is measured neutral on all 947 gate rows. **D12 = A** (user, follow the field).
- [x] **P13-e.19 / CB141:** carrier seed (O44) + D12 outflow follow + two tests compiled; no runtime.
- [ ] **P13-e.20 / TB122:** manifest `a56ad00c…` (949 rows, membership 1,030) + census `3af1dc0d…`; MATCH per RA-241 §4.
- [ ] **P13-e.21 (Review only):** read BunnyRandom's next terminal; close O44.
- [ ] O42/O43 open; O44 open until P13-e.21.
- **Carry:** D11=A, D12=A, D10 deferred, D6 pending; accepted CP2 491/491; stable 66/17/49, debt 1, deferred 81; CP3/selector497 unpromoted; `chainRimSchedules=false`; O41 and activation in 65C; O31/O32 open.

**Turn sequence**

| Step | Turn | Owner |
|---|---|---|
| P13-e.17 COMPLETE / MATCH | `M6-CP3-TB121-P13-EDGE-TRANSIT-SEED-CONFORMANCE-RECEIPT-FULL-GATE-EXEC` | Test + Benchmark (artifact only) |
| P13-e.18 COMPLETE | `M6-CP3-DEFN-P13-EDGE-TRANSIT-SEED-CONFORMANCE-OUTCOME` (RA-241) | Review |
| P13-e.19 COMPLETE | `M6-CP3-CB141-P13-VERTEX-TRANSIT-CARRIER-SEED-AND-OUTFLOW-FOLLOW` | Code + Build (compile only) |
| P13-e.20 NEXT | `M6-CP3-TB122-P13-VERTEX-TRANSIT-CARRIER-SEED-AND-OUTFLOW-FOLLOW-FULL-GATE-EXEC` | Test + Benchmark (artifact only) |
| P13-e.21 | `M6-CP3-DEFN-P13-VERTEX-TRANSIT-CARRIER-SEED-AND-OUTFLOW-FOLLOW-OUTCOME` | Independent Review |
| then | 65A → 65D (O41, activation in 65C); O31/O32 | Review, then implementation |

## PREVIOUS — TB121 scoped MATCH; Review completed as RA-241 (P13-e.18), 2026-11-16 UTC

> **Canonical next (separate turn):** `M6-CP3-DEFN-P13-EDGE-TRANSIT-SEED-CONFORMANCE-OUTCOME` (Review only). [TB121 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb121_p13_edge_transit_seed_conformance_receipt_full_gate_execution_report_20261116md) shows 947/947 gate PASS (membership 1,028), census 1 PASS / 2 expected RED, exact 55/55 inherited receipts, and one new `EdgeTransit` seed conformance diagnostic at BunnyRandom vertex 137 (existing owner 3, carrier-ray owner 4). No semantic gate drift, no source/selector change, and no CP3 promotion.

- [x] **P13-e.16 / CB140:** diagnostic code built, immutable GMP/GMPXX package `14206223032`.
- [x] **P13-e.17 / TB121:** artifact-only [gate run 43827835396](https://github.com/akashskypatel/Directional/actions/runs/43827835396) and [census run 43827920795](https://github.com/akashskypatel/Directional/actions/runs/43827920795) verified as scoped MATCH. Keep raw diagnostic for separate Review; do not implement the seed switch here.
- [x] **P13-e.18 (Review only):** completed as RA-241 (see CURRENT).
- [x] **D12:** answered A in RA-241.
- [ ] **O44:** `EdgeTransit` seed nonconformance; O42/O43 remain open.
- **Carry:** D11=A, D10 deferred, D6 pending; accepted CP2 491/491; stable 66/17/49, debt 1, deferred 81; CP3/selector497 unpromoted; `chainRimSchedules=false`; O41 and activation in 65C; O31/O32 open.

**Turn sequence**

| Step | Turn | Owner |
|---|---|---|
| P13-e.14 COMPLETE / MATCH | `M6-CP3-TB120-P13-VERTEX-TRANSIT-OUTFLOW-RECEIPT-FULL-GATE-EXEC` | Test + Benchmark |
| P13-e.15 COMPLETE | `M6-CP3-DEFN-P13-VERTEX-TRANSIT-OUTFLOW-OUTCOME` (RA-240) | Review |
| P13-e.16 COMPLETE / BUILD GREEN | `M6-CP3-CB140-P13-EDGE-TRANSIT-SEED-CONFORMANCE-RECEIPT` | Code + Build |
| P13-e.17 COMPLETE / MATCH | `M6-CP3-TB121-P13-EDGE-TRANSIT-SEED-CONFORMANCE-RECEIPT-FULL-GATE-EXEC` | Test + Benchmark (artifact only) |
| P13-e.18 COMPLETE | `M6-CP3-DEFN-P13-EDGE-TRANSIT-SEED-CONFORMANCE-OUTCOME` (RA-241) | Independent Review |
| then | 65A → 65D (O41, activation in 65C); O31/O32 | Review, then implementation |

## PREVIOUS — TB120 scoped MATCH (2026-11-16 UTC)

- [x] Execute the immutable 947-case CB139 gate and three-case production census, no rebuild. See [TB120 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb120_p13_vertex_transit_outflow_receipt_full_gate_execution_report_20261116md); gate 14199814782, census 14201142306.
- [x] **Next separate turn** `M6-CP3-DEFN-P13-VERTEX-TRANSIT-OUTFLOW-OUTCOME` completed as RA-240 (see CURRENT).
- [ ] Retain D10 defer, O42/O43, accepted CP2 491/491, stable 66/17/49, debt 1, deferred 81 and production switch off.

## Historical CB139 handoff — TB120 completed (P13-e.14), 2026-11-16 UTC

> **Historical CB139 successor (now complete):** `M6-CP3-TB120-P13-VERTEX-TRANSIT-OUTFLOW-RECEIPT-FULL-GATE-EXEC`. Current authority is in the TB120 section above.
> - CB139 [compiled record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb139_p13_vertex_transit_outflow_receipt_code_build_record_20261116md): source `c520674030c76be455111d7c41aae7d5f53ce900`, package `14199183882`, 28/28 checks, no runtime.
> - TB120 authority: [RA-239 §5](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Obtuse_Edge_Port_Outcome_Review_20261116.md).

- [x] **P13-e.12 / RA-239** completed `M6-CP3-DEFN-P13-OBTUSE-EDGE-PORT-OUTCOME`.
  - TB119 accepted as a scoped MATCH. Gate and census artifacts were re-downloaded and their hashes verified; row 947 has the two predicted edge ports.
  - `BranchContinuationDegenerateEntry` (exit time 0) is reachable only when a step enters at a vertex after `resolve_field_vertex_transit` elected an owner whose own field does not leave the vertex. Interior edge entries and port first steps cannot reach it.
  - Amendment 22 elects the owner by geometry alone. H1: `EdgeTransit` arrivals seed with the face field, not the carrier ray, which AX1 requires. H2: the geometric owner need not flow out (design gap, would be a user decision).
  - The log names neither trace nor vertex. CB139 prints the full star wherever an owner has no outflow (R1) and the terminal locus (R2). It does not change any decision.
- [x] **P13-e.13 / CB139 COMPLETE** — [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb139_p13_vertex_transit_outflow_receipt_code_build_record_20261116md); exact patch and eight GMP/GMPXX targets compiled; runtime not executed.
- [x] **P13-e.14 / TB120 COMPLETE** — TB119 manifest unchanged (`3aac432b…`, 947 rows, membership 1,028) plus the census. The TB120 report records the locus and every R1 and sector line.
- [x] **P13-e.15 / Review only COMPLETE (RA-240)** — `M6-CP3-DEFN-P13-VERTEX-TRANSIT-OUTFLOW-OUTCOME`.
- [ ] **O43:** ordinary grazing decides its slide with the endpoint-rate proxy. Measure per gate row before switching it.
- [ ] **O42:** contact classification ignores the slide part of grazing segments and edge-port departures.
- **Carry:** CP2 491/491; stable 66/17/49, debt 1, deferred 81; CP3/selector497 unpromoted; `chainRimSchedules=false`; D10 defer; D6 pending; O41 and activation in 65C; O31/O32 open.

**Turn sequence**

| Step | Turn | Owner |
|---|---|---|
| P13-e.11 COMPLETE (scoped MATCH) | `M6-CP3-TB119-P13-OBTUSE-EDGE-PORT-SLIDE-FULL-GATE-EXEC` | implementation agent (artifact only) |
| P13-e.12 COMPLETE | `M6-CP3-DEFN-P13-OBTUSE-EDGE-PORT-OUTCOME` (RA-239) | Review |
| P13-e.13 COMPLETE | `M6-CP3-CB139-P13-VERTEX-TRANSIT-OUTFLOW-RECEIPT`. Mismatch → `M6-CP3-PLAN-P13-VERTEX-TRANSIT-OUTFLOW-RECEIPT-STOP`; infrastructure → `M6-CP3-CB139A-P13-VERTEX-TRANSIT-OUTFLOW-RECEIPT-ORCH` | implementation agent (compile only) |
| P13-e.14 COMPLETE | `M6-CP3-TB120-P13-VERTEX-TRANSIT-OUTFLOW-RECEIPT-FULL-GATE-EXEC`. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB120A-P13-VERTEX-TRANSIT-OUTFLOW-RECEIPT-ORCH` | implementation agent (artifact only) |
| P13-e.15 | `M6-CP3-DEFN-P13-VERTEX-TRANSIT-OUTFLOW-OUTCOME` | **Review agent only** |
| then | 65A → 65D (O41, activation in 65C); O31/O32 | Review, then implementation |

## PREVIOUS — TB119 scoped MATCH; BunnyRandom now reaches network continuation (P13-e.11), 2026-11-16 UTC

> **Canonical next (separate Review):** `M6-CP3-DEFN-P13-OBTUSE-EDGE-PORT-OUTCOME`. [TB119 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb119_p13_obtuse_edge_port_slide_full_gate_execution_report_20261116md): gate 947/947 PASS, 1,028 membership, 1,902 hashes; census Cylinder PASS, BunnyRandom/Vase registered RED, 9 hashes. BunnyRandom vertex367 both ports attached and both departures execute; new first terminal `NotProductionReady/field-aligned-network`, `BranchContinuationDegenerateEntry`. No CP3 promotion.
> - [Exact patch](.agents/Directional/Architecture_M6_CP3_CB138_P13_Obtuse_Edge_Port_Slide_Exact.diff) `53985fef66e2e7262d4624c79f5b037e58e4760f4db18403d37c683a4e0e5d60`: 334 lines, keep 5 single-space context lines; 4 files, `+211 −25`.
> - Base: HEAD `c8bd85e5c`. Authority: [RA-238 §4](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Edge_Port_Trace_Outcome_Review_20261116.md).

- [x] **P13-e.9 / RA-238** completed `M6-CP3-DEFN-P13-EDGE-PORT-TRACE-OUTCOME`.
  - TB118 accepted as a scoped MATCH. The legacy diagnostic text duplication is pre-existing; MATCH conditions compare receipt lines.
  - Vertex 367: A1 refused straddle (170,367) on the weight-on-S proxy (w₃₆₇ = +8.77, because face (162,170,367) is obtuse at 367). The exact along-edge rate leaves 367 in both faces. A2a's grazing endpoint test is undecided there too.
  - Fix: A1 attaches iff T = d·(x_far − x_S) > 0 in both faces (exact). A2a's edge-port departure slides to the far vertex through `resolve_field_edge_port_slide`.
  - New test `FieldTransportAtlas.PublishesEdgeSupportedPortFromFaceObtuseAtVertex` uses a planar fan with a 140° face. It fails on CB137.
- [x] **P13-e.10 / CB138 COMPLETE** — exact patch applied at `2e551bdd9ac72ccf3cd65326d58aa7911adee36f`; [compile 43796972574](https://github.com/akashskypatel/Directional/actions/runs/43796972574) SUCCESS, artifact `14195465639`, 28/28 hashes, GMP/GMPXX, `runtimeExecution=false`; [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb138_p13_obtuse_edge_port_slide_code_build_record_20261116md). No tests or benchmarks.
- [x] **P13-e.11 / TB119 (scoped MATCH)** — manifest TB118 + row 947 (`3aac432b…`, `SELF_CHECK_PASS cases=947 deferred=81`, membership 1,028) plus the census.
  - MATCH: row 947 has two attached edge ports; BunnyRandom `(170,367) attached=1` with no vertex-367 mismatch.
  - Observed next first terminal: `BranchContinuationDegenerateEntry` in field-aligned network; Review owns cause and repair.
- [x] **P13-e.12 / Review only** — `M6-CP3-DEFN-P13-OBTUSE-EDGE-PORT-OUTCOME` (RA-239, see CURRENT).
- [ ] **O43 (new):** ordinary grazing decides its slide with the endpoint-rate proxy, which can disagree with the exact along-edge rule. Measure per gate row before switching it.
- [ ] **O42:** contact classification ignores the slide part of grazing segments and edge-port departures.
- **Carry:** CP2 491/491; stable 66/17/49, debt 1, deferred 81; CP3/selector497 unpromoted; `chainRimSchedules=false`; D10 defer; D6 pending; O41 and activation in 65C; O31/O32 open.

**Turn sequence**

| Step | Turn | Owner |
|---|---|---|
| P13-e.8 COMPLETE (scoped MATCH) | `M6-CP3-TB118-P13-EDGE-SUPPORTED-PORT-TRACE-FULL-GATE-EXEC` | implementation agent |
| P13-e.9 COMPLETE | `M6-CP3-DEFN-P13-EDGE-PORT-TRACE-OUTCOME` (RA-238) | Review |
| P13-e.10 COMPLETE | `M6-CP3-CB138-P13-OBTUSE-EDGE-PORT-SLIDE` — source `2e551bdd9…`; compile 43796972574 SUCCESS, immutable artifact `14195465639`, 28/28 | implementation agent (compile only) |
| P13-e.11 COMPLETE (scoped MATCH) | `M6-CP3-TB119-P13-OBTUSE-EDGE-PORT-SLIDE-FULL-GATE-EXEC`. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB119A-P13-OBTUSE-EDGE-PORT-SLIDE-ORCH` | implementation agent (artifact only) |
| P13-e.12 | `M6-CP3-DEFN-P13-OBTUSE-EDGE-PORT-OUTCOME` | **Review agent only** |
| then | 65A → 65D (O41, activation in 65C); O31/O32 | Review, then implementation |

## PREVIOUS — TB118 scoped MATCH: vertex49 fixed, BunnyRandom next terminal vertex367 (P13-e.8); Review next, 2026-11-16 UTC

> **Canonical next (separate turn):** `M6-CP3-DEFN-P13-EDGE-PORT-TRACE-OUTCOME` (Review-only; RA-237 §5). [TB118 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb118_p13_edge_supported_port_trace_full_gate_execution_report_20261116md): 946/946 gate PASS and 1,027 membership; production Cylinder PASS, BunnyRandom and Vase expected RED; BunnyRandom's new first terminal is vertex367. No A2a departure ran, no CP3/selector promotion.

- [x] **P13-e.6 / RA-237** completed `M6-CP3-DEFN-P13-EDGE-SLIDING-SEPARATRIX-TRACE`.
  - The straddle is the precondition of A2a's existing grazing transit.
  - A1 attaches a straddle whose slide leaves the vertex (negative weight on it in both faces) as an edge port, whose radial `firstOutgoingCarrier` contains the vertex. It sits at ratio 0 in slot order.
  - A2a departs at the vertex on that carrier and slides by the existing grazing path.
  - Test `FieldTransportAtlas.PublishesEdgeSupportedPortForRadialStraddle` uses a planar saddle fan, with a control and a straddle case.
- [x] **P13-e.7 / CB137** — exact five-file patch compiled with GMP/GMPXX; source `4a63be7a17b5784f0fa742883bbf99e4fe546360`, [run 43784411304](https://github.com/akashskypatel/Directional/actions/runs/43784411304), package `14190250585`; runtime not executed.
- [x] **P13-e.8 / TB118 (scoped MATCH)** — 946/946, 1,900/1,900 hashes; census 3/3, 9/9 hashes. Vertex49 `attached=1`, next first terminal vertex367 `SingularityPortClassCountMismatch`; no trace/departure executed. Five inherited legacy raw diagnostic lines duplicate nondeterministically, but required receipts and verdicts agree.
- [ ] **P13-e.9 / Review only (NEXT)** — `M6-CP3-DEFN-P13-EDGE-PORT-TRACE-OUTCOME`.
- [ ] **O42 (new):** contact classification ignores the slide part of grazing segments, and now of edge-port departures too.
- **Carry:** CP2 491/491; stable 66/17/49, debt1, deferred81; CP3/selector497 unpromoted; `chainRimSchedules=false`; D10 defer; D6 pending; O41 and activation in 65C; O31/O32 open.

**Turn sequence**

| Step | Turn | Owner |
|---|---|---|
| P13-e.5 COMPLETE (MATCH) | `M6-CP3-TB117-P13-EDGE-PORT-STRADDLE-CENSUS-FULL-GATE-EXEC` | implementation agent |
| P13-e.6 COMPLETE | `M6-CP3-DEFN-P13-EDGE-SLIDING-SEPARATRIX-TRACE` (RA-237) | Review |
| P13-e.7 COMPLETE | `M6-CP3-CB137-P13-EDGE-SUPPORTED-PORT-TRACE`. Mismatch → `M6-CP3-PLAN-P13-EDGE-SUPPORTED-PORT-TRACE-STOP`; infrastructure → `M6-CP3-CB137A-P13-EDGE-SUPPORTED-PORT-TRACE-ORCH` | implementation agent (compile only) |
| **P13-e.8 COMPLETE (scoped MATCH)** | `M6-CP3-TB118-P13-EDGE-SUPPORTED-PORT-TRACE-FULL-GATE-EXEC`. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB118A-P13-EDGE-SUPPORTED-PORT-TRACE-ORCH` | implementation agent (artifact only) |
| **P13-e.9 NEXT** | `M6-CP3-DEFN-P13-EDGE-PORT-TRACE-OUTCOME` | **Review agent only** |
| then | 65A → 65D (O41, activation in 65C); O31/O32 | Review, then implementation |

## Historical checkpoint — TB117 full gate MATCH (P13-e.5); edge-sliding Review next, 2026-11-15 UTC

> **Canonical next Review-only:** `M6-CP3-DEFN-P13-EDGE-SLIDING-SEPARATRIX-TRACE` under [RA-236 §6](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Singularity_Port_Owner_Review_20261112.md). [TB117 evidence](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb117_p13_edge_port_straddle_census_full_gate_execution_report_20261115md): immutable CB136 artifact, 945/945 gate, three-case census unchanged, all 470 edge-port identities valid; only BunnyRandom vertex 49 has one radial-edge straddle.

- [x] **P13-e.5 / TB117:** MATCH; all TB116 receipts unchanged; no rebuild or selector promotion.
- [ ] **P13-e.6 / Review:** define A1 radial-edge port attachment and A2a edge-supported trace start; freeze subsequent wiring Code + Build and Test + Benchmark scope. Do not implement during TB117.
- **Carry:** CP2 491/491; stable 66/17/49, debt1, deferred81; CP3/selector497 unpromoted; `chainRimSchedules=false`; O41 and activation remain in 65C; O31/O32 open.

## Historical checkpoint — CB136 exact edge-port census compiled (P13-e.4); TB117 next, 2026-11-15 UTC

> **Canonical next:** `M6-CP3-TB117-P13-EDGE-PORT-STRADDLE-CENSUS-FULL-GATE-EXEC` (artifact-only Test + Benchmark; do not rebuild). [CB136 evidence](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb136_p13_edge_port_straddle_census_code_build_record_20261115md): exact semantic source `1d5c9514b8ec479d90e059107dd627656e37d15f`; compile [run 43772905298](https://github.com/akashskypatel/Directional/actions/runs/43772905298), package `14184697141` (SHA-256 `e0b781baffb3057eae1197d5539f7850221269042393def73ae17c06abe1bc7a`). Eight GMP/GMPXX targets compiled; no runtime.

- [x] **P13-e.4 / CB136:** report-only exact edge-port straddle detector committed and compiled, 59 added lines in `src/authority/FieldTransportAtlas.cpp`; no behavior changes.
- [ ] **P13-e.5 / TB117:** verify the unchanged 945-case gate and production census against immutable CB136 package. Require identity on every edge-port line and one BunnyRandom vertex49 straddle.
- **Carry:** CP2 491/491, stable 66/17/49, debt 1, deferred 81; CP3/selector497 unpromoted; `chainRimSchedules=false`; D10 defer.

## PREVIOUS — RA-236 and CB136 planning (retained)

## Historical checkpoint — RA-236: P13-e owner is A1's sector rule; D11 = A (edge-sliding ports); CB136 next, 2026-11-12

> **Canonical next:** `M6-CP3-CB136-P13-EDGE-PORT-STRADDLE-CENSUS` (implementation agent, compile only). [Exact patch](.agents/Directional/Architecture_M6_CP3_CB136_P13_Edge_Port_Straddle_Census_Exact.diff) `cca1ce4cc55aa3e9173ba548cf2d0faaa4bda42c1aad72978daf8a6356740dc4`, 70 lines, keep 1 single-space context line. Numstat: `59 0` `src/authority/FieldTransportAtlas.cpp`. Base: HEAD `3ad99427f`.

- [x] **RA-236** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Singularity_Port_Owner_Review_20261112.md)) completed `M6-CP3-DEFN-P13-SINGULARITY-PORT-OWNER`.
  - An unfolding model of vertex 49's fan, built from the repository mesh and the TB116 directions, confirms index −1 and small jumps (the +3 lift is a −7.8° jump).
  - One separatrix straddles the ray to vertex 48 and slides along edge (49,48).
  - The owner is A1's sector rule; the lift is cleared.
  - Identity for any valid fan: `classes + edgePorts = 4 − index`.
- [x] **D11** — answered by the user (2026-11-12): **A, edge-sliding ports** (A1 port on the radial edge plus an A2a edge-supported trace start).

| Step | Turn | Owner |
|---|---|---|
| P13-e.3 **COMPLETE** | `M6-CP3-DEFN-P13-SINGULARITY-PORT-OWNER` (RA-236; D11 = A) | Review |
| **P13-e.4 NEXT** | `M6-CP3-CB136-P13-EDGE-PORT-STRADDLE-CENSUS`: report-only exact straddle detector, `partition edgePorts` lines. Mismatch → `M6-CP3-PLAN-P13-EDGE-PORT-STRADDLE-CENSUS-STOP`; infrastructure → `M6-CP3-CB136A-P13-EDGE-PORT-STRADDLE-CENSUS-ORCH` | implementation agent |
| P13-e.5 | `M6-CP3-TB117-P13-EDGE-PORT-STRADDLE-CENSUS-FULL-GATE-EXEC`: TB116's manifest byte for byte plus the census. MATCH needs 945/945, verdicts unchanged, every TB116 receipt unchanged, `identity=1` on every `edgePorts` line, and only BunnyRandom singularity 6 with `edgePorts=1` (0,1,48-49). Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB117A-P13-EDGE-PORT-STRADDLE-CENSUS-ORCH` | implementation agent |
| P13-e.6 | `M6-CP3-DEFN-P13-EDGE-SLIDING-SEPARATRIX-TRACE`: A1 edge-port attachment and A2a edge-supported trace start; freezes the wiring CB/TB | **Review agent only** |
| then | Wiring CB → TB (BunnyRandom expected past the atlas); 65A → 65D (O41 and switch activation in 65C); O31/O32 | Review, then implementation |

## PREVIOUS — TB116 MATCH (P13-e.2), 2026-11-12

- [x] **TB116 P13-e.2** completed the 945/945 immutable full gate and the three-case census. The matched outcome is recorded in [Architecture_M6_CP3_TB116_P13_Singularity_Port_Direction_Census_Full_Gate_Execution_Report_20261112.md](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb116_p13_singularity_port_direction_census_full_gate_execution_report_20261112md). Vertex 49 still has 4 of 5 required port classes. All 32 direction records were captured; in-sector fan/branch pairs are (0,2), (2,0), (4,0), (6,0). No new stable regression.
- [ ] **Next:** `M6-CP3-DEFN-P13-SINGULARITY-PORT-OWNER`, Review only. Decide the A1 sector rule against the transport-lift representative. No implementation work is authorized before that decision.
- **Carry:** CP2 491/491, stable 66/17/49, debt 1, deferred 81; CP3/selector497 unpromoted; `chainRimSchedules=false`; D10 remains defer.

## PREVIOUS — CB135 compiled; TB116 plan (completed)

## CB135 compiled singularity-port directions; TB116 plan (historical), 2026-11-12

> **Canonical next, separate Test + Benchmark turn:** `M6-CP3-TB116-P13-SINGULARITY-PORT-DIRECTION-CENSUS-FULL-GATE-EXEC`. [CB135 Code + Build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb135_p13_singularity_port_direction_census_code_build_record_20261112md); exact source `40f979d203b08cec236d047e4e9968b5d86d15d3`, [compile 43271247925](https://github.com/akashskypatel/Directional/actions/runs/43271247925), artifact `13968642290`; eight GMP targets; no runtime.

- [x] **CB135 P13-e.1:** exact 28-line atlas `partition direction` diagnostics compiled; no algorithm, validator, test, or fixture changes. Source snapshot 5,529/5,529 and compile package checksums valid.
- [ ] **TB116 P13-e.2:** run immutable artifact-only 945-row gate and BunnyRandom direction census. Require prior receipts/verdicts unchanged and four `inSector=1` incidences (fan/branch 0/2, 2/0, 4/0, 6/0). On mismatch use named Review/stop path; do not silently repair.
- [ ] **P13-e.3:** only independent Review `M6-CP3-DEFN-P13-SINGULARITY-PORT-OWNER` may assign A1 versus lift owner after TB116.

## PREVIOUS — RA-235 and CB135 plan (kept for history)

## Historical checkpoint — RA-235: P13-e port count measured (P13-e.0); CB135 next, 2026-11-12

> **Canonical next:** `M6-CP3-CB135-P13-SINGULARITY-PORT-DIRECTION-CENSUS` (implementation agent, compile only). [Exact patch](.agents/Directional/Architecture_M6_CP3_CB135_P13_Singularity_Port_Direction_Census_Exact.diff) `fd9ccba26c722edfb75644083ae017c3896fe27bc0f138d90b935332f6c29996`, 39 lines, no single-space context lines. Numstat: `28 0` `src/authority/FieldTransportAtlas.cpp`. Base: HEAD `ca7586757`.

- [x] **RA-235** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_Singularity_Port_Count_Review_20261112.md)) completed `M6-CP3-DEFN-P13-SINGULARITY-PORT-COUNT`.
  - The TB115 census artifact shows BunnyRandom vertex 49 (index −1) with 4 sector incidences in 4 classes, against `4 − index` = 5. Its eight radial lifts sum to 5 ≡ 1 (mod 4).
  - A continuous field's separatrix count has the parity of `4 − index`, so the per-face wedge rule lost one separatrix. It lies on a radial edge where the face-wise field jumps across the edge direction.
  - The owner is either A1's sector rule, which has no edge ports, or the lift representative (+3 at edge (49,109)). CB135 prints fan-face directions to decide.

| Step | Turn | Owner |
|---|---|---|
| P13-e.0 **COMPLETE** | `M6-CP3-DEFN-P13-SINGULARITY-PORT-COUNT` (RA-235) | Review |
| **P13-e.1 NEXT** | `M6-CP3-CB135-P13-SINGULARITY-PORT-DIRECTION-CENSUS`: atlas `partition direction` stderr lines. Mismatch → `M6-CP3-PLAN-P13-SINGULARITY-PORT-DIRECTION-CENSUS-STOP`; infrastructure → `M6-CP3-CB135A-P13-SINGULARITY-PORT-DIRECTION-CENSUS-ORCH` | implementation agent |
| P13-e.2 | `M6-CP3-TB116-P13-SINGULARITY-PORT-DIRECTION-CENSUS-FULL-GATE-EXEC`: TB115's manifest byte for byte plus the census. MATCH needs 945/945, verdicts unchanged, every TB115 receipt unchanged, and the singularity-6 direction lines with `inSector=1` exactly at the four incidences. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB116A-P13-SINGULARITY-PORT-DIRECTION-CENSUS-ORCH` | implementation agent |
| P13-e.3 | `M6-CP3-DEFN-P13-SINGULARITY-PORT-OWNER` | **Review agent only** |
| then | 65A → 65B → 65C (O41, switch activation) → 65D; O31/O32 in parallel | Review, then implementation |

## PREVIOUS — RA-234: D10 = defer the switch (64E.12), 2026-11-12

> **Canonical next (Review agent only):** `M6-CP3-DEFN-P13-SINGULARITY-PORT-COUNT` (P13-e, BunnyRandom vertex 49). **Implementation agent: no runnable turn.** RA-234 froze no patch. Wait for the P13-e Review's CB/TB.

- [x] **RA-234** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A4_Size_Grading_Decision_Review_20261112.md)) completed `M6-CP3-DEFN-P13-A4-SIZE-GRADING-DECISION` (64E.12).
  - **D10 answered by the user (2026-11-12): defer the switch.** Production stays per-arc and `chainRimSchedules` stays off.
  - O41 and switch activation fold into 65C (A4 interior size transitions). Options B and C are not taken.
  - TB115 shows Vase's RED is unrelated. Vase's phase front is not applicable, A3 covers nothing, and its legacy-path quads are about 20× undersized and geometrically invalid. Those belong to O31/O32 and 65C.
- [x] **D10** — answered: defer.
- [ ] **P13-e** `M6-CP3-DEFN-P13-SINGULARITY-PORT-COUNT` (Review, next): BunnyRandom index −1 vertex 49 has 4 sector incidences where A1 requires `4 − index` port classes. Decide whether A1's sector rule or the field owns it.

| Step | Turn | Owner |
|---|---|---|
| 64E.12 **COMPLETE** | `M6-CP3-DEFN-P13-A4-SIZE-GRADING-DECISION` (RA-234; D10 = defer) | Review |
| **NEXT** | `M6-CP3-DEFN-P13-SINGULARITY-PORT-COUNT` (P13-e) → its CB → TB | **Review agent only**, then implementation |
| then | 65A `M6-CP3-DEFN-P13-A3-BOUNDARY-SPAN-CARRIER-BINDING` → 65B `M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS` → 65C `M6-CP3-DEFN-P13-A4-DISC-DOMAIN-CONSTRUCTION` (carries O41 and switch activation) → 65D `M6-CP3-DEFN-P13-A3-CONSUMPTION-RECEIPT-VALIDATION` | Review, then implementation |
| parallel | O31 `M6-CP3-DEFN-P13-RELIEF-NOISE-TIES`; O32e (Vase legacy density) | Review |

## PREVIOUS — TB115 scoped MATCH (64E.11), 2026-11-12

> **Canonical next, separate Review-only turn:** `M6-CP3-DEFN-P13-A4-SIZE-GRADING-DECISION` (RA-233 §6). [TB115 evidence](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb115_p13_a4_production_size_census_full_gate_execution_report_20261112md). Do not start it in TB115.

- [x] **64E.11 TB115:** immutable CB134 package, full gate 945/945 PASS, 1,026 memberships, 1,898/1,898 hashes; 48/48 retained TB114 receipts, 12 new `production` lines. Census Cylinder PASS, BunnyRandom/Vase registered RED, 9/9 hashes. No recompile, new stable regression, or accepted-green loss.
- [ ] **D10 — user decision (RA-233 §3):** A = A4 graded size transitions; B = region-aware A3 count; C = gate-policy change. No option selected. The Review must consider Vase's separate shape/geometry defects as well as extreme size variation before planning a repair.
- [ ] **O41:** A4 interior-size grading and the existing Vase completion obligation remain open. Vase interior p5 `0.00346652`, 134,598/135,290 interior edges below half target, plus negative Jacobian, nonconvex and angle failures. Do not infer that one change fixes all failures.
- [ ] **Production switch:** stay disabled (`chainRimSchedules=false`); CP3/selector497 unpromoted. Retain CP2 491/491, stable 66/17/49, debt 1, deferred 81.

## PREVIOUS — CB134 compiled (64E.10); TB115 next; user decision D10 pending, 2026-11-12

> **Canonical next:** `M6-CP3-TB115-P13-A4-PRODUCTION-SIZE-CENSUS-FULL-GATE-EXEC` (artifact-only Test + Benchmark). [CB134 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb134_p13_a4_production_size_census_code_build_record_20261112md), source `c565a3ada13d4b785fb45182db80fd5adf665add`, [compile 43244784978](https://github.com/akashskypatel/Directional/actions/runs/43244784978), artifact `13956118408`. Follow RA-233 §5; no rebuild and no successor work in CB134.

- [x] **RA-233** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A4_Interior_Size_Grading_Review_20261112.md)) completed `M6-CP3-DEFN-P13-A4-INTERIOR-SIZE-GRADING` (64E.9).
  - H2 is refuted: no parity moves.
  - H1 holds: on MultiFaceSeam chained, boundaries sit at target (≈1.02) and interior p5 is 0.434; the target grows up to 3× inward.
  - Per-arc passes only by over-coarsening boundaries (1.28×).
  - O41's owner is A4 construction.
- [ ] **D10 (user decision, new):** how to repair O41.
  - **A:** A4 size transitions (graded constructions with irregular vertex pairs; overlaps 65C).
  - **B:** region-aware A3 count (changes D7; coarsens boundaries on purpose).
  - **C:** gate policy (accept undersized interior cells).

  Activation is held until D10 is answered and O41 is fixed. CB134 compiled the production-labelled test receipts without executing them.

| Step | Turn | Owner |
|---|---|---|
| 64E.9 **COMPLETE** | `M6-CP3-DEFN-P13-A4-INTERIOR-SIZE-GRADING` (RA-233) | Review |
| 64E.10 **COMPLETE** | `M6-CP3-CB134-P13-A4-PRODUCTION-SIZE-CENSUS`: the receipts on the production design-acceptance runs, including Vase. Mismatch → `M6-CP3-PLAN-P13-A4-PRODUCTION-SIZE-CENSUS-STOP`; infrastructure → `M6-CP3-CB134A-P13-A4-PRODUCTION-SIZE-CENSUS-ORCH` | implementation agent |
| **64E.11 NEXT** | `M6-CP3-TB115-P13-A4-PRODUCTION-SIZE-CENSUS-FULL-GATE-EXEC`: TB114's manifest byte for byte plus the census. MATCH needs 945/945, census verdicts unchanged, every TB114 receipt unchanged, `production` lines recorded, and Vase's completion `switch-run` with `switch-validation accepted=0 strict=0`. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB115A-P13-A4-PRODUCTION-SIZE-CENSUS-ORCH` | implementation agent |
| D10 | A, B or C (RA-233 §3) | **user** |
| 64E.12 | `M6-CP3-DEFN-P13-A4-SIZE-GRADING-DECISION`: applies D10 with Vase evidence | **Review agent only** |
| later | Activation, after O41 | Review, then implementation |

## PREVIOUS — TB114 scoped MATCH (64E.8), 2026-11-12

> **Exact next turn:** `M6-CP3-DEFN-P13-A4-INTERIOR-SIZE-GRADING` (**Review only**, RA-232 §6). [TB114 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb114_p13_a4_completed_mesh_size_census_execution_evidence_20261112md), [gate run 43231582288](https://github.com/akashskypatel/Directional/actions/runs/43231582288). The immutable CB133 source `e60f2c76cc782767daf149d9a78af09474eb310e` passed **945/945**, 1,026 memberships, 1,898/1,898 hashes, 945 inherited ledger rows and 46/46 inherited receipt lines. Eight `switch-size` and four `switch-spans` lines were observed. Product switch still off; CP3/selector497 unpromoted.

- [x] **64E.8 TB114:** scoped MATCH, immutable package. No code, fixture, manifest, threshold, option, selector, or runtime artifact mutation.
- [ ] **O41 (existing unpromoted candidate):** MultiFaceSeam chained size p5 `0.43405`; boundary p50 `1.02344`, interior below half `36`, target range `0.0942809–0.282843`, and no parity count raised or lowered. The Review must adjudicate A4 interior-size grading (H1) versus A3 parity rounding (H2), define the corrective owner and evidence gate, and re-evaluate activation. Do not choose a fix in TB114.
- [ ] **64E.9 Review only:** `M6-CP3-DEFN-P13-A4-INTERIOR-SIZE-GRADING`. Keep production `chainRimSchedules=false`, CP2 491/491, stable 66/17/49, debt 1, deferred 81, and unpromoted CP3/selector497.

## PREVIOUS — CB133 compile complete (64E.7); TB114 was next, 2026-11-12

> **Canonical next:** `M6-CP3-TB114-P13-A4-COMPLETED-MESH-SIZE-CENSUS-FULL-GATE-EXEC` (artifact-only Test + Benchmark). [CB133 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb133_p13_a4_completed_mesh_size_census_code_build_record_20261112md); exact compiled source `e60f2c76cc782767daf149d9a78af09474eb310e`, package `13947781593`, run 43224657893, 28/28 hashes, GMP/GMPXX, no runtime. TB114 inherits 945 rows and manifest `16a909bd6d3fe2b9ba37d263b89fb8ca16dcc3dd42214e4cabcae26c05c91020`. O41 remains open; `chainRimSchedules=false`.

- [x] **CB133:** exact test-only 97-add/4-delete patch applied and eight-target compile-only passed. No runtime, product, fixture, selector, or threshold change.

## PREVIOUS — RA-232: O41 narrowed (64E.6); CB133 compiled, 2026-11-12

> **Canonical next:** `M6-CP3-CB133-P13-A4-COMPLETED-MESH-SIZE-CENSUS` (implementation agent, compile only, test only). [Exact patch](.agents/Directional/Architecture_M6_CP3_CB133_P13_A4_Completed_Mesh_Size_Census_Exact.diff) `874773240cc5934854915a0f7ed8076c10dc5073100c41030859c32f44e570ee`, 129 lines, keep 5 single-space context lines. Numstat: `97 4` `tests/SurfaceCellDesignAcceptanceTests.cpp`. Base: HEAD `b2ae6d7c9`.

- [x] **RA-232** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A4_Completed_Mesh_Gate_Review_20261112.md)) completed `M6-CP3-DEFN-P13-A4-COMPLETED-MESH-GATE` (64E.6).
  - SmoothRimDisc fails by construction: a constant field on a round rim, with corner cells at 168.75° (Jacobian sin 168.75° = 0.19509, as measured). The gate is right; the row stays as the O38 pipeline receipt.
  - O41 is narrowed to MultiFaceSeam chained: size p5 0.434 from interior edges, since the gate counts rail edges as on target.
  - Gate thresholds are unchanged, and activation is held.
- [ ] **O41 (narrowed):** MultiFaceSeam chained size p5 below 0.5. H1: one uniform lattice under a target that grows inward. H2: a parity-raised span.

| Step | Turn | Owner |
|---|---|---|
| 64E.6 **COMPLETE** | `M6-CP3-DEFN-P13-A4-COMPLETED-MESH-GATE` (RA-232) | Review |
| 64E.7 **COMPLETE / compile-only** | `M6-CP3-CB133-P13-A4-COMPLETED-MESH-SIZE-CENSUS`: `switch-size` and `switch-spans` lines. Mismatch → `M6-CP3-PLAN-P13-A4-COMPLETED-MESH-SIZE-CENSUS-STOP`; infrastructure → `M6-CP3-CB133A-P13-A4-COMPLETED-MESH-SIZE-CENSUS-ORCH` | implementation agent |
| **64E.8 NEXT** | `M6-CP3-TB114-P13-A4-COMPLETED-MESH-SIZE-CENSUS-FULL-GATE-EXEC`: TB113's manifest byte for byte. MATCH needs 945/945, every TB113 receipt unchanged, the new lines recorded, and a `switch-size` line for MultiFaceSeam chained. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB114A-P13-A4-COMPLETED-MESH-SIZE-CENSUS-ORCH` | implementation agent |
| 64E.9 | `M6-CP3-DEFN-P13-A4-INTERIOR-SIZE-GRADING` (O41 owner: H1 or H2) | **Review agent only** |
| later | Activation, after O41 | Review, then implementation |

## PREVIOUS — TB113 scoped MATCH (64E.5), 2026-11-12

> **Canonical next separate turn:** `M6-CP3-DEFN-P13-A4-COMPLETED-MESH-GATE` (**Review-only**, RA-231 §6). [TB113 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb113_p13_a4_completed_mesh_gate_census_full_gate_execution_report_20261112md): immutable CB132 source `196f611769ee738a86d4aa46903d0ed592384691`, result [run 43213775926](https://github.com/akashskypatel/Directional/actions/runs/43213775926), artifact `13944045361`; 945/945 PASS, 1,026 memberships, 1,898/1,898 verified hashes, 46/46 TB112 receipts unchanged and ten new gate input records. All three expected failures print `accepted=0 strict=0`. No build, test-source, product, fixture, or selector changes in TB113.

- [x] **TB113** artifact-only census full gate: scoped MATCH, no new stable regression. CP2 491/491 accepted; stable 66 events / 17 categories / 49 recurrences, debt 1, deferred 81.
- [ ] **O41** Review: assign owner and fix for the bounded-disk completed-mesh gate; compare MultiFaceSeam chained and SmoothRimDisc perArc/chained, and check Vase if comparable evidence exists. Do not infer root cause solely from the printed values.
- [ ] **Activation** remains separately gated after O41. `chainRimSchedules=false`, CP3/selector497 unpromoted.

| Step | Turn | Owner |
|---|---|---|
| 64E.5 **COMPLETE / scoped MATCH** | `M6-CP3-TB113-P13-A4-COMPLETED-MESH-GATE-CENSUS-FULL-GATE-EXEC` | implementation agent |
| **64E.6 NEXT** | `M6-CP3-DEFN-P13-A4-COMPLETED-MESH-GATE` | Review agent only |
| Later | Switch activation redefinition after O41 | Review, then implementation |

## PREVIOUS — CB132 compile complete (64E.4); TB113 was next, 2026-11-12

> **Canonical next:** `M6-CP3-TB113-P13-A4-COMPLETED-MESH-GATE-CENSUS-FULL-GATE-EXEC` (artifact-only Test + Benchmark; separate turn). CB132 [compiled record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb132_p13_a4_completed_mesh_gate_census_code_build_record_20261112md): source `196f611769ee738a86d4aa46903d0ed592384691`, [run 43210849945](https://github.com/akashskypatel/Directional/actions/runs/43210849945), package `13941286743`, 28/28 checksums, GMP/GMPXX, `runtimeExecution=false`. No tests or benchmarks ran.

- [x] **RA-231** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Switch_Activation_Review_20261112.md)) completed `M6-CP3-DEFN-P13-A3-SWITCH-ACTIVATION` (64E.3): **not activated.**
  - Chained MultiFaceSeam fails completion, and its per-arc design-acceptance row 796 is accepted green.
  - The switch's own stages work.
  - SmoothRimDisc fails the same gate under per-arc too, so the cause does not depend on the schedule.
- [ ] **O41** (new, precondition of activation): the bounded-disk completed mesh fails the final gate with no strict issue (`AggregateCompletionValidationFailure`). Witnesses: SmoothRimDisc (both schedules), MultiFaceSeam (chained). Possibly related: Vase's registered RED.

| Step | Turn | Owner |
|---|---|---|
| 64E.3 **COMPLETE (not activated)** | `M6-CP3-DEFN-P13-A3-SWITCH-ACTIVATION` (RA-231) | Review |
| 64E.4 **COMPLETE / compile-only** | `M6-CP3-CB132-P13-A4-COMPLETED-MESH-GATE-CENSUS`: a `switch-validation` line with every input of the final mesh gate. Mismatch → `M6-CP3-PLAN-P13-A4-COMPLETED-MESH-GATE-CENSUS-STOP`; infrastructure → `M6-CP3-CB132A-P13-A4-COMPLETED-MESH-GATE-CENSUS-ORCH` | implementation agent |
| **64E.5 NEXT** | `M6-CP3-TB113-P13-A4-COMPLETED-MESH-GATE-CENSUS-FULL-GATE-EXEC`: TB112's manifest byte for byte (945 rows). MATCH needs 945/945, every TB112 receipt unchanged, `switch-validation` lines recorded, and `accepted=0 strict=0` on the three failing runs. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB113A-P13-A4-COMPLETED-MESH-GATE-CENSUS-ORCH` | implementation agent |
| 64E.6 | `M6-CP3-DEFN-P13-A4-COMPLETED-MESH-GATE` (O41 cause and fix) | **Review agent only** |
| later | Activation re-defined after O41 | Review, then implementation |

## PREVIOUS — TB112 scoped MATCH (64E.2), 2026-11-12

> **Canonical next (Review only):** `M6-CP3-DEFN-P13-A3-SWITCH-ACTIVATION`. [TB112 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb112_p13_a3_rim_chain_switch_staging_full_gate_execution_report_20261112md) establishes scoped MATCH: 945/945 PASS, 1,026 members, all TB110 inherited receipts byte-identical, ten switch-run receipts. Chained MultiFaceSeam and SmoothRimDisc do not produce valid output and require Review ownership; the default remains per-arc. No CP3/selector497 promotion.

- [x] **RA-230** (64E, Review) defined O36, O37 and the option-staged switch. The `chainRimSchedules` default remains off; production uses per-arc until activation.
- [x] **CB131** (64E.1, Code + Build): exact nine-file patch committed as source `240d2a1948c95521e9b90740244e7dd7de46483a`, compile-only verified; no runtime tests, benchmarks, selector change or CP3 promotion.
- [x] **TB112** (64E.2, Test + Benchmark): 945/945 PASS; TB110 inherited receipts unchanged; ten switch-run receipts; per-arc A3 counts match. Chained MultiFaceSeam and SmoothRimDisc completion failures retained as non-stable Review evidence (RA-230 §5).
- [ ] **Switch activation** (64E.3, Review only): inspect the chained MultiFaceSeam/SmoothRimDisc failures; select A4 construction or narrower stop rule before any default change (RA-230 §6).

| Step | Turn | Owner |
|---|---|---|
| 64E COMPLETE | `M6-CP3-DEFN-P13-A3-PRODUCTION-SWITCH` (RA-230) | Review |
| **64E.1 COMPLETE** | `M6-CP3-CB131-P13-A3-RIM-CHAIN-SWITCH-STAGING` (compile-only, source `240d2a1948c9`, package `13931894182`) | implementation agent |
| **64E.2 COMPLETE / MATCH** | `M6-CP3-TB112-P13-A3-RIM-CHAIN-SWITCH-STAGING-FULL-GATE-EXEC` (945/945, ten receipts, 944 inherited unchanged) | implementation agent |
| **64E.3 NEXT** | `M6-CP3-DEFN-P13-A3-SWITCH-ACTIVATION` (Review conditional on chained completion evidence) | **Review agent only** |

## PREVIOUS — 64E assigned after TB110, 2026-11-12

> **Canonical next (Review agent only):** `M6-CP3-DEFN-P13-A3-PRODUCTION-SWITCH`, the O36 switch definition that RA-228 §7 authorized on TB110 MATCH. The Review track assigned this ID on 2026-11-12, replacing TB110's `Successor: UNKNOWN`.
> **Implementation agent: no runnable turn.** CB125–CB130 are all applied, and no frozen exact patch is open. Do not open, draft or resume the Review; do not apply patches, run gates, wire O36, change selectors or promote CP3 until the Review freezes its CB/TB pair.

- [ ] **64E O36 switch definition** (Review): one definition, two switch patches (D5 chains, D4 consumption), each with its own CB and TB. It must decide or carry:
  - O35 (met on TB97).
  - O38 corner product: applied, not wired into the pipeline.
  - The exact branch owner and O39: done.
  - O34: narrowed.
  - O37, one-pass breakpoint location: open.
  - The bounded-disk producer builds plain regions: met (TB99).
  - A smooth-rim disc receipt: owed.
  - The switch digest and cell-count plan, with amendments to `RemeshPipeline.PublishesOneValidatedGlobalConformityBaselineImmediatelyAfterA2b` and `A3SourceRimIntervalsAreRecordedSingleSidedAndValidated`.
  - The RA-228 annulus clause: annulus rim vertices are chain stops.
  - O40 is not opened (`paired=16`).

| Step | Turn | Owner |
|---|---|---|
| 64D.9 **COMPLETE** | `M6-CP3-CB130-P13-A3-ANNULUS-RIM-PAIR-CENSUS` (compile only) | implementation agent |
| 64D.10 **COMPLETE / scoped MATCH** | `M6-CP3-TB111-P13-A3-ANNULUS-RIM-PAIR-CENSUS-FULL-GATE-EXEC`: `paired=16 planRims=32/32` | implementation agent |
| 64D.6 **COMPLETE** | `M6-CP3-CB129-P13-A3-ANNULUS-RIM-CONSUMPTION` (compile only) | implementation agent |
| 64D.7 **COMPLETE / scoped MATCH** | `M6-CP3-TB110-P13-A3-ANNULUS-RIM-CONSUMPTION-FULL-GATE-EXEC`: 944/944, row 729 `equalOutput=32 recorded=64` | implementation agent |
| **64E NEXT** | `M6-CP3-DEFN-P13-A3-PRODUCTION-SWITCH` (O36 switch definition) | **Review agent only** |
| after 64E | The CB/TB pairs frozen by 64E (measuring or unwired CB first, then the D5 and D4 switch CBs) | implementation agent |

## PREVIOUS — TB110 full gate scoped MATCH (64D.7), 2026-11-12

> **TB110 COMPLETE / scoped MATCH.** [Evidence report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb110_p13_a3_annulus_rim_consumption_full_gate_execution_report_20261112md): CB129 immutable source `4bef62be917318caad514768a316029e55c6c230`, artifact `13922992326`; [gate 43178827546](https://github.com/akashskypatel/Directional/actions/runs/43178827546) **944/944 PASS**, 1,025 memberships, 1,896/1,896 checksums; [census 43178858839](https://github.com/akashskypatel/Directional/actions/runs/43178858839) Cylinder PASS, BunnyRandom/Vase previously registered RED, 9/9 checksums. Row729 `rimEdges=32 readable=32 equalOutput=32 outputRimEdges=64 recorded=64`; pairing remains 16/16; only authorized Cylinder tracing/coverage and D4 rim receipt changes. No new regression. **Next separate Review: O36 switch definition**, since assigned the ID `M6-CP3-DEFN-P13-A3-PRODUCTION-SWITCH` (see CURRENT). O36 unwired, CP3/selector497 unpromoted; CP2 491/491, stable 66/17/49, debt 1, deferred 81 unchanged.

- [x] **64D.7 TB110** frozen artifact-only gate MATCH under RA-228 §7 / RA-229 §5; no recompilation or mutation.
- [x] **O36 Review definition ID assigned:** `M6-CP3-DEFN-P13-A3-PRODUCTION-SWITCH` (64E; tracked in CURRENT).

## Historical checkpoint — CB129 compile-only complete (64D.6); TB110 next, 2026-11-12

> **Next separate turn:** `M6-CP3-TB110-P13-A3-ANNULUS-RIM-CONSUMPTION-FULL-GATE-EXEC` (artifact-only test/benchmark). CB129 exact source `4bef62be917318caad514768a316029e55c6c230`, [compile 43173104948](https://github.com/akashskypatel/Directional/actions/runs/43173104948), [package 13922992326](https://github.com/akashskypatel/Directional/actions/runs/43173104948/artifacts/13922992326), 28/28 checksums, GMP/GMPXX, eight targets, `runtimeExecution=false`. [Code/build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb129_p13_a3_annulus_rim_consumption_code_build_record_20261112md).

- [x] **64D.6 CB129** frozen annulus consumption patch applied and compile verified; no runtime executed.
- [ ] **64D.7 TB110** run only as next distinct turn with immutable package and RA-229 §5 gate.
- [ ] O36 later review; unwired. CP2 491/491 accepted, stable 66/17/49, debt 1, deferred 81; CP3/selector497 unpromoted.

## Historical checkpoint — TB111 paired-annulus gate complete (64D.10); CB129 next, 2026-11-12

> **Canonical next separate turn:** `M6-CP3-CB129-P13-A3-ANNULUS-RIM-CONSUMPTION` (Code + Build, compile only). [TB111 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb111_p13_a3_annulus_rim_pair_census_full_gate_execution_report_20261112md): immutable CB130 source `d9dde92f938fab7688644fe2e420214bcefa93cb`, package `13918449673`; [full gate 43166348659](https://github.com/akashskypatel/Directional/actions/runs/43166348659) **944/944 PASS**, 1,025 members, 1,896/1,896 hashes; [census 43166395557](https://github.com/akashskypatel/Directional/actions/runs/43166395557) one PASS and two unchanged registered RED, 9/9 hashes. All 41 prior receipts unchanged. Row 729 has `strips=16 paired=16 rimSources=16/16 planRims=32/32`; the RA-229 §5 condition is met.

- [x] RA-229 pairing definition and CB130 compile-only receipt.
- [x] **64D.10 TB111 complete / scoped MATCH**; no rebuild or source/test/fixture/selector change.
- [ ] **64D.6 CB129 next:** use unchanged RA-228 patch `Architecture_M6_CP3_CB129_P13_A3_Annulus_Rim_Consumption_Exact.diff`, SHA-256 prefix `ce80f25e`, on top of CB130; compile-only. See RA-229 §5 for re-registered TB110 acceptance. Do not begin in TB111.
- [ ] **64D.7 TB110 after CB129:** separate immutable artifact test/benchmark.
- [ ] Later O36 switch Review; remains unwired. CP2 491/491 accepted, stable 66/17/49, debt 1, deferred 81. No CP3 or selector497 promotion.

## PREVIOUS — TB109 scoped MATCH (64D.5), 2026-11-12

> **Canonical next, separate Review-only:** `M6-CP3-DEFN-P13-A3-ANNULUS-RIM-PAIRING`, because TB109's row 729 has `rimEdges=32`, `readable=32`, `equalOutput=24`, `outputRimEdges=56`, `recorded=0`. **TB109 COMPLETE / scoped MATCH:** [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb109_p13_a3_annulus_rim_edge_schedule_full_gate_execution_report_20261112md); [gate 43155345821](https://github.com/akashskypatel/Directional/actions/runs/43155345821) **944/944 PASS**, membership 1,025, 1,896/1,896 hashes and all 41 reference receipts unchanged; [census 43155374160](https://github.com/akashskypatel/Directional/actions/runs/43155374160) Cylinder PASS/BunnyRandom and Vase registered RED, 9/9 hashes, census digests unchanged. **CB129 prohibited until pairing Review decides paired count consistency.** O36 unwired; CP3/selector497 unpromoted; stable 66/17/49, debt 1, deferred 81.

- [x] **RA-228** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Annulus_Rim_Schedule_Review_20261112.md)) completed `M6-CP3-DEFN-P13-A3-ANNULUS-RIM-SCHEDULE` (64D.3).
  - Both producers read an arc on its source edge through one function.
  - An annulus strip reads when both rim edges split exactly into `k/n` with the same `n` and every arc end on a breakpoint.
  - O36 clause: annulus rim vertices are chain stops.
  - Row 729 runs the annulus at a length ratio no census covered, so TB109 measures it before CB129 switches.

| Step | Turn | Owner |
|---|---|---|
| 64D.4 **COMPLETE / compile-only** | `M6-CP3-CB128-P13-A3-ANNULUS-RIM-EDGE-SCHEDULE`: shared arc reader, unwired rim reader, row 944 test, row 729 receipt. Mismatch → `M6-CP3-PLAN-P13-A3-ANNULUS-RIM-EDGE-SCHEDULE-STOP`; infrastructure → `M6-CP3-CB128A-P13-A3-ANNULUS-RIM-EDGE-SCHEDULE-ORCH` | implementation agent |
| 64D.5 **COMPLETE / scoped MATCH** | `M6-CP3-TB109-P13-A3-ANNULUS-RIM-EDGE-SCHEDULE-FULL-GATE-EXEC`: 944 rows `46e5c8a8…`, membership 1,025. Matched 944/944 and all 41 reference receipts; census unchanged. Row 729 `readable=32`, `equalOutput=24`, `rimEdges=32`, `recorded=0`; therefore Review-only `M6-CP3-DEFN-P13-A3-ANNULUS-RIM-PAIRING` NEXT; CB129 not authorized. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB109A-P13-A3-ANNULUS-RIM-EDGE-SCHEDULE-ORCH` | implementation agent |
| 64D.6 **CONDITIONAL / NOT AUTHORIZED** | `M6-CP3-CB129-P13-A3-ANNULUS-RIM-CONSUMPTION`: `ce80f25e…`, 166 lines, keep 4 single-space context lines; numstat `105 2` / `8 0` / `4 0`; base CB128. Mismatch → `M6-CP3-PLAN-P13-A3-ANNULUS-RIM-CONSUMPTION-STOP`; infrastructure → `M6-CP3-CB129A-P13-A3-ANNULUS-RIM-CONSUMPTION-ORCH` | implementation agent |
| 64D.7 | `M6-CP3-TB110-P13-A3-ANNULUS-RIM-CONSUMPTION-FULL-GATE-EXEC`: TB109 manifest; changes registered in RA-228 §7. Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB110A-P13-A3-ANNULUS-RIM-CONSUMPTION-ORCH` | implementation agent |
| later | O36 switch definition, with the annulus clause | Review |

## PREVIOUS — TB108 full gate MATCH (64D.2), 2026-11-12

> **Canonical next, separate Review-only:** `M6-CP3-DEFN-P13-A3-ANNULUS-RIM-SCHEDULE` (64D.3). **TB108 COMPLETE / scoped MATCH:** [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb108_p13_a3_annulus_rim_census_full_gate_execution_report_20261112md); [full gate 43138368852](https://github.com/akashskypatel/Directional/actions/runs/43138368852) **943/943 PASS**, membership 1,024, 1,894/1,894 hashes, 25 inherited receipts and four rim-branch receipts unchanged; 12 annulus-rim lines. [Census 43138410775](https://github.com/akashskypatel/Directional/actions/runs/43138410775) Cylinder PASS / BunnyRandom and Vase registered RED, 9/9 hashes. Cylinder perArc 32/32 equal-output breakpoints; chained and stopped 28/32. No O36 wiring, selector edit or CP3 promotion.

- [x] **RA-227** ([record](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Annulus_Plan_Consumption_Review_20261112.md)) completed `M6-CP3-DEFN-P13-A3-ANNULUS-PLAN-CONSUMPTION` (64D). The annulus producer does not read A3 and cannot decline (no other producer builds an Euler-0 region), so under a plan it consumes its two rims. A strip is readable when both rim edges have breakpoints at their ends and the same split. Per-arc schedules give today's `k/n`. Chained schedules spread ordinals by run weight and usually bridge rim vertices. The ring scoring (RA-226 F4) gets no code.

| Step | Turn | Owner |
|---|---|---|
| 64D.1 **COMPLETE / compile-only** | `M6-CP3-CB127-P13-A3-ANNULUS-RIM-CENSUS`: three `annulus-rim` lines per rim-census case. Mismatch → `M6-CP3-PLAN-P13-A3-ANNULUS-RIM-CENSUS-STOP`; infrastructure → `M6-CP3-CB127A-P13-A3-ANNULUS-RIM-CENSUS-ORCH` | implementation agent |
| 64D.2 **COMPLETE / scoped MATCH** | `M6-CP3-TB108-P13-A3-ANNULUS-RIM-CENSUS-FULL-GATE-EXEC`: TB107 manifest (943 rows). MATCH needs 943/943, earlier receipts unchanged, the Cylinder `perArc` line `rimEdges=32 split=0 vertexBreaks=32 equalOutput=32 evenSplit=32` with `periodic`≥1, and Cylinder `chained` = `stopped`. MATCH → 64D.3; otherwise `M6-CP3-TB108-P13-A3-ANNULUS-RIM-CENSUS-FULL-GATE-REV`; infrastructure `M6-CP3-TB108A-P13-A3-ANNULUS-RIM-CENSUS-ORCH` | implementation agent |
| 64D.3 **COMPLETE (RA-228)** | `M6-CP3-DEFN-P13-A3-ANNULUS-RIM-SCHEDULE`: shared side reader, annulus rim reader with reversed-boundary tamper, O36 annulus clause | Review agent |
| later | O36 switch definition; its preconditions now include "annulus rims readable under the switch schedule" | Review |

## PREVIOUS — TB107 COMPLETE / scoped MATCH (64B.27), 2026-11-12

> **Authorized next separate turn:** `M6-CP3-DEFN-P13-A3-ANNULUS-PLAN-CONSUMPTION` (Review-only; not started). [TB107 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb107_p13_a3_exact_rim_branch_owner_full_gate_execution_report_20261112md): CB126 immutable source `3ac6801e4bffb721ffce993cba1e4157b6fa31b8`, artifact `13898984781`; [gate 43123561178](https://github.com/akashskypatel/Directional/actions/runs/43123561178) 943/943 PASS, 1,024 membership, 1,894/1,894 evidence checks, 19 inherited gate receipts and four rim receipts identical to TB106, zero agreement receipts; [census 43123599679](https://github.com/akashskypatel/Directional/actions/runs/43123599679) 1 PASS / 2 registered RED, six inherited receipts identical, 9/9 evidence checks. Across both streams 25/25 inherited receipts unchanged. No new stable regression: CP2 491/491, stable 66/17/49, debt 1, deferred 81. O36 remains unwired and CP3/selector497 unpromoted.

## Historical checkpoint — CB126 compile complete (64B.26); TB107 artifact-only gate next, 2026-11-11

> **Current canonical next:** `M6-CP3-TB107-P13-A3-EXACT-RIM-BRANCH-OWNER-FULL-GATE-EXEC` (64B.27, artifact-only Test + Benchmark). **CB126 (64B.26) COMPILE COMPLETE**: applied the frozen RA-226 exact owner patch at source `3ac6801e4bffb721ffce993cba1e4157b6fa31b8`. [Compile run 43117594163](https://github.com/akashskypatel/Directional/actions/runs/43117594163), [artifact 13898984781](https://github.com/akashskypatel/Directional/actions/runs/43117594163/artifacts/13898984781), ZIP SHA-256 `6fd3b5a1a4aa2845afd74a4fa48bbb884c68a8977657dbb7634e840c8524f341`. All eight targets compiled with GMP/GMPXX (`GMPXX_LIBRARIES + GMP_LIBRARIES linked`), 28/28 packaged checksums verified, `runtimeExecution=false`. **Next separate turn TB107**; no tests, benchmarks, selector change, or production promotion. [CB126 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb126_p13_a3_exact_rim_branch_owner_code_build_record_20261111md). CP2 491/491 accepted; stable 66/17/49, debt 1, deferred 81 unchanged. O36 remains unwired.

- [x] **RA-226** completed `M6-CP3-DEFN-P13-A3-EXACT-RIM-ARITHMETIC` (64B.23). The rim branch rule is an exact predicate on the stored doubles: in-plane cosines compared as rational squares, the family with the larger square wins, equal squares tie, and the winner needs `cos ≥ 7/10`. No tolerance and no normalization. The fan carry is unchanged (atlas quarter-turn, then the tracer's forward test, which has a 45° margin under principal matching). No vertex-level Changed/Undecided type is added: both are stops and nothing reads the difference.
- [x] **TB104 and TB105 read against RA-225's predictions:** both match. One owner of the per-edge rule is in place.

- [x] **RA-225** ([RA-225](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Boundary_Fan_Stop_Identity_Review_20261111.md)) completed `M6-CP3-DEFN-P13-A3-BOUNDARY-FAN-STOP-IDENTITY` (64B.18). A corner stop needs no face-fan identity: the network has one node per source vertex, a chain joins only at a node with exactly two incidences, and a vertex shared by two fans is a node with four. The 16-row conditional plan below is replaced and `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION` is withdrawn before use. The earlier reviews' other two points are kept as CB123 (a derived-corner witness) and CB124 (one owner for the branch rule), and the exact rule (O39) becomes a precondition of the O36 switch.
- [x] **Recorded against RA-224:** TB100 closed 937/938 because row 938's expected corner set was wrong. The atlas has no transport across a hard-feature edge, so the product reports the rim ends of a hard rail as undecided. CB119B corrected the test; TB100B closed 938/938.

**Turn sequence**

  64B.19. [x] **COMPLETE — implementation agent, compile only, test only** `M6-CP3-CB123-P13-A3-DERIVED-FIELD-CORNER-WITNESS`: [exact patch](.agents/Directional/Architecture_M6_CP3_CB123_P13_A3_Derived_Field_Corner_Witness_Exact.diff) `332b3d3e5cd0fc435062d2cb8378c4364a1f39dd5cb58b66a6c74860e72c1199`, 110 lines, keep 2 single-space context lines; numstat `99 0` `tests/GlobalConformityBaselineTests.cpp`. Adds tests 941–942. [Compile record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb123_p13_a3_derived_field_corner_witness_code_build_record_20261111md); immutable artifact 13867931016. Mismatch → `M6-CP3-PLAN-P13-A3-DERIVED-FIELD-CORNER-WITNESS-STOP`; infrastructure → `M6-CP3-CB123A-P13-A3-DERIVED-FIELD-CORNER-WITNESS-ORCH`.
  64B.20. [x] **COMPLETE / scoped MATCH** `M6-CP3-TB104-P13-A3-DERIVED-FIELD-CORNER-WITNESS-FULL-GATE-EXEC`: manifest `.agents/Directional/gates/Architecture_M6_TB104_P13_A3_Derived_Field_Corner_Witness_Full_Gate_Case_Manifest.tsv` (942 rows, `7b0b4545e607b138c03caab682c6d6b698639335fcf497fa8da71751bcea4b9e`, membership 1023). 942/942; the 7 + 7 lines, 4 `d4-rim`, 4 `d4-corner` and 2 `FIELD_CORNER_RECEIPT` lines identical to TB101C; record the `DERIVED_CORNER_RECEIPT` line. MATCH → 64B.21. Mismatch → `M6-CP3-TB104-P13-A3-DERIVED-FIELD-CORNER-WITNESS-FULL-GATE-REV`; infrastructure → `M6-CP3-TB104A-P13-A3-DERIVED-FIELD-CORNER-WITNESS-ORCH`.
  64B.21. [x] **COMPLETE — implementation agent, compile only** `M6-CP3-CB124-P13-A3-SHARED-RIM-BRANCH-RULE`: [exact patch](.agents/Directional/Architecture_M6_CP3_CB124_P13_A3_Shared_Rim_Branch_Rule_Exact.diff) `5a39539eea26246f2758bd5bea40ca9ae339fce1b502ee98daf8c26630be7e1a`, 172 lines, keep 5 single-space context lines; numstat `51 83` `src/geometry/SurfaceCellTracing.cpp`. The bounded-disk producer calls the one per-edge rule; arithmetic unchanged. Mismatch → `M6-CP3-PLAN-P13-A3-SHARED-RIM-BRANCH-RULE-STOP`; infrastructure → `M6-CP3-CB124A-P13-A3-SHARED-RIM-BRANCH-RULE-ORCH`.
  64B.22. [x] **COMPLETE / scoped MATCH** `M6-CP3-TB105-P13-A3-SHARED-RIM-BRANCH-RULE-FULL-GATE-EXEC`: manifest `.agents/Directional/gates/Architecture_M6_TB105_P13_A3_Shared_Rim_Branch_Rule_Full_Gate_Case_Manifest.tsv` (942 rows, the TB104 manifest byte for byte). 942/942 and every receipt and digest line identical to TB104. MATCH → 64B.23. Mismatch → `M6-CP3-TB105-P13-A3-SHARED-RIM-BRANCH-RULE-FULL-GATE-REV`; infrastructure → `M6-CP3-TB105A-P13-A3-SHARED-RIM-BRANCH-RULE-ORCH`.
  64B.23. [x] **COMPLETE — Review** `M6-CP3-DEFN-P13-A3-EXACT-RIM-ARITHMETIC` (O39): [RA-226](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Exact_Rim_Arithmetic_Review_20261111.md).
  64B.24. [x] **COMPLETE — implementation agent, compile only** `M6-CP3-CB125-P13-A3-EXACT-RIM-BRANCH-RULE`: [exact patch](.agents/Directional/Architecture_M6_CP3_CB125_P13_A3_Exact_Rim_Branch_Rule_Exact.diff) `f257368a3c6848af144f730794e840a077204cef0dae979df8275f050d4f2e37`, 251 lines, keep 9 single-space context lines; numstat `12 0` `include/directional/geometry/SurfaceCellTracing.h`, `72 3` `src/geometry/SurfaceCellTracing.cpp`, `51 0` `tests/SurfaceCellDesignAcceptanceTests.cpp`, `62 0` `tests/SurfaceCellsPhase10Tests.cpp`; base CB124 source `acffbffe7f8cb247f9d6118526f37f7d5a7cebad`. Adds the exact rule unwired, test 943 and the `rim-branch` receipts. Mismatch → `M6-CP3-PLAN-P13-A3-EXACT-RIM-BRANCH-RULE-STOP`; infrastructure → `M6-CP3-CB125A-P13-A3-EXACT-RIM-BRANCH-RULE-ORCH`.
  64B.25. [x] **COMPLETE / scoped MATCH — artifact-only Test + Benchmark** `M6-CP3-TB106-P13-A3-EXACT-RIM-BRANCH-RULE-FULL-GATE-EXEC`: manifest `.agents/Directional/gates/Architecture_M6_TB106_P13_A3_Exact_Rim_Branch_Rule_Full_Gate_Case_Manifest.tsv` (943 rows, `938836fc3326df11ccb3d475e0c6a3a4d629d8ac6e252436dcfac47286bfb651`, membership 1024). Expect 943/943; the 25 receipt lines of TB105 identical; record four `rim-branch` and four `rim-branch-agreement` lines; `exactOnly=0` and `binary64Only=0` on each. MATCH → 64B.26. A red row, a missing line or a nonzero count → `M6-CP3-TB106-P13-A3-EXACT-RIM-BRANCH-RULE-FULL-GATE-REV`; infrastructure → `M6-CP3-TB106A-P13-A3-EXACT-RIM-BRANCH-RULE-ORCH`.
  64B.26. [x] **COMPLETE — Code + Build, compile only, TB106 MATCH established** `M6-CP3-CB126-P13-A3-EXACT-RIM-BRANCH-OWNER`: [exact patch](.agents/Directional/Architecture_M6_CP3_CB126_P13_A3_Exact_Rim_Branch_Owner_Exact.diff) `f5526f22d3f04a9c5e0120dd969c8586a79d247b9b5a0d2506f7a3e7b4c9bc25`, 174 lines, keep 5 single-space context lines; numstat `2 6` header, `13 53` `src/geometry/SurfaceCellTracing.cpp`, `1 23` `tests/SurfaceCellDesignAcceptanceTests.cpp`; base CB125 applied. The producer and the corner product read the exact rule; the binary64 rule is deleted. [CB126 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb126_p13_a3_exact_rim_branch_owner_code_build_record_20261111md); compiled source `3ac6801e4bffb721ffce993cba1e4157b6fa31b8`, artifact `13898984781`. Mismatch → `M6-CP3-PLAN-P13-A3-EXACT-RIM-BRANCH-OWNER-STOP`; infrastructure → `M6-CP3-CB126A-P13-A3-EXACT-RIM-BRANCH-OWNER-ORCH`.
  64B.27. [x] **COMPLETE / scoped MATCH — artifact-only test gate** `M6-CP3-TB107-P13-A3-EXACT-RIM-BRANCH-OWNER-FULL-GATE-EXEC`: manifest `.agents/Directional/gates/Architecture_M6_TB107_P13_A3_Exact_Rim_Branch_Owner_Full_Gate_Case_Manifest.tsv` (the TB106 manifest byte for byte). Expect 943/943; the 25 earlier receipt lines and the four `rim-branch` lines identical to TB106; no `rim-branch-agreement` line; census unchanged. MATCH → `M6-CP3-DEFN-P13-A3-ANNULUS-PLAN-CONSUMPTION` (Review only). Mismatch → `M6-CP3-TB107-P13-A3-EXACT-RIM-BRANCH-OWNER-FULL-GATE-REV`; infrastructure → `M6-CP3-TB107A-P13-A3-EXACT-RIM-BRANCH-OWNER-ORCH`.
  64D. [ ] **NEXT — Review agent only** `M6-CP3-DEFN-P13-A3-ANNULUS-PLAN-CONSUMPTION`; independent, may run alongside. Input: the ring scoring keeps its own binary64 alignment rule (RA-226 F4).
  O36. [ ] D5 and D4 uniform production switches, **unscheduled**. Precondition list in RA-226 §9: O38 applied and witnessed (TB104); one owner of the branch rule (TB105); **O39 exact rule implemented and verified (64B.24–64B.27)**; O34 narrowed; O37 open; a pipeline receipt on a smooth-rim disc (none exists; the L-shaped fixture is rejected); the switch TB pre-registers cell-count changes.
  Stated gaps (RA-226 §9): no test drives the producer through a near-tie; the carry's forward test stays binary64; the agreement receipt covers four fixtures.
- Then 65A–65D → 66+.

## SUPERSEDED by RA-225 — independent review of the TB101C audit revision (2026-11-11)

- [x] **Review complete; correction required.** [Decision](.agents/Directional/Architecture_M6_CP3_TB101C_Audit_Revision_Independent_Review_20261111.md) verified that `nodeByVertex` builds one network node per source vertex and the D5 partition permits a join only when the total node degree is two. A node-level fan resolver and vertex-only stop cannot give separate fan join states. The earlier 15-row sequence is superseded. This is an unpromoted design defect, not an accepted-green regression.
- [x] **WITHDRAWN before use (RA-225)** `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION`: Code + Build only. Resolve **per oriented arc endpoint** with a verified fan/sheet key. Preserve multiple fan occurrences at one shared node. Do not change node identity, join behavior or production routing. Reject unresolved provenance. Follow with its separate immutable TB.

### Current conditional order (supersedes the older sequence below)

| Order | Turn | Bounded obligation |
|---|---|---|
| 1 (withdrawn, RA-225) | `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION` | Code + Build. Add an unwired exact arc-endpoint occurrence resolver. Key its output by node ID, arc ID, and endpoint orientation. Use an exact source face carrier and the bound source-chart graph to return a typed component, vertex fan, and sheet. A network node may have several distinct fan results. Reject missing or conflicting supports. Do not change A2b topology, chain partition, or corner producer. |
| 2 | `M6-CP3-TB102A-P13-A3-FAN-STOP-IDENTITY-EXEC` | Test + Benchmark. First establish that the source authority admits a relevant two-fan shared-node witness. If it does, prove separate per-incidence identities. Check one-fan positive, edge-only support with no owning face, conflicting faces, sheet mismatch, and face-row/winding permutations. The test must fail if the resolver merges fan results into one node identity. |
| 3 | `M6-CP3-DEFN-P13-A3-FAN-INCIDENCE-CHAIN-JOINS` | Review definition only. Decide whether a shared node can support independent admissible arc-pair continuations without changing the certified A2b embedding. Prove pair uniqueness, rail ownership, source component/fan/sheet match, region-side compatibility, and cycle handling. If the current rotation cannot support this, stop this route and define a separate A2b fan-instance correction before the next Code + Build. |
| 4 | `M6-CP3-CB121B-P13-A3-INCIDENCE-JOIN-PAIRS` | Code + Build. Implement only the new unwired per-incidence join-pair representation authorized by the definition. Retain the old node-degree-two partition as the production path. Reject incompatible or unpaired incidences and preserve hard-feature and port stops. |
| 5 | `M6-CP3-TB102B-P13-A3-INCIDENCE-JOIN-PAIRS-EXEC` | Test + Benchmark. One shared node with two disjoint admissible fan pairs forms two independent joins. A stopped pair splits without changing the other. Reject crossed pairing, different rails, wrong region sides, conflicting sheets, duplicate endpoints, and cycles that violate the frozen definition. Compare old behavior on single-fan controls. |
| 6 | `M6-CP3-DEFN-P13-A3-EXACT-RIM-ARITHMETIC` | Review definition only. Freeze stored-double source/field input identity, exact normal and projection construction, branch gauge transport, exact tie handling, and binary64 0.7 versus rational 7/10 threshold. Resolve undecided versus changed semantics before any positive derived-corner test. |
| 7 | `M6-CP3-CB122A-P13-A3-EXACT-RIM-BRANCH-OWNER` | Code + Build. Publish one unwired directed-edge branch certificate keyed by verified source fan/sheet, with a selected branch or a typed Undecided status and explicit invalid-source/transport reason. Do not change either consumer. |
| 8 | `M6-CP3-TB103A-P13-A3-EXACT-RIM-BRANCH-EXEC` | Test + Benchmark. Prove certified branch decisions at exact ties, both threshold sides, opposite orientations, degenerate normals, changed atlas gauge, two fans, and face-row permutations. Removing the exact decision must fail a decisive assertion. |
| 9 | `M6-CP3-CB122B-P13-A3-FAN-KEYED-CORNER-PRODUCER` | Code + Build. Publish an unwired corner record with a verified component/vertex/fan/sheet key and one branch certificate for each rim traversal. Compare certified incoming and outgoing branches to label Changed or Unchanged. An Undecided input is not a certified stop. Preserve the legacy vertex-list API as historical only. |
| 10 | `M6-CP3-TB103B-P13-A3-FAN-KEYED-CORNER-EXEC` | Test + Benchmark. One of two source fans has a certified field change and the other does not. Verify two separate producer records, directed-transport agreement, no false corner for undecided, and invariance to source-row and winding changes. |
| 11 | `M6-CP3-CB121C-P13-A3-FAN-SCOPED-STOP-FILTER` | Code + Build. Connect only the unwired new corner product and per-incidence pair join map. Stop exactly the certified matching pair. Do not broaden port, feature, or hard-edge stops. Do not activate the production switch. |
| 12 | `M6-CP3-TB102C-P13-A3-FAN-SCOPED-STOP-EXEC` | Test + Benchmark. A certified stop splits one admissible fan pair; the other remains joined at the same shared network node. If the source support is unresolved, the factory refuses the new path. Prove the test fails under vertex-only or node-global stops. |
| 13 | `M6-CP3-CB121D-P13-A3-DERIVED-CORNER-WITNESS` | Code + Build, test-source only. Build one straight, non-feature, degree-two rim with an exact certified branch change and a paired no-change field. Supply the real producer output to the unwired chain consumer. No manual stop IDs. |
| 14 | `M6-CP3-TB102D-P13-A3-DERIVED-CORNER-EXEC` | Test + Benchmark. Check exactly one intended chain split, one untouched other fan, one no-turn control, and a negative mutation that removes the derived corner. Do not treat an undecided branch or an already-unjoined node as a positive result. |
| 15 | `M6-CP3-CB122C-P13-A3-RIM-BRANCH-A4-CONSUMER` | Code + Build. Make only the unwired A4 bounded-disk side classifier read the same certified directed-edge branch decisions. Preserve previous production routing and source-cut ownership. |
| 16 | `M6-CP3-TB103C-P13-A3-RIM-BRANCH-A4-EXEC` | Test + Benchmark. Check all admitted rim sides against branch and corner certificates, opposite-region side compatibility, hard features, and the complete immutable gate. Any mismatch requires a separate Review. No CP3 or 497-selector promotion. |

Stop after any RED or failed architecture proof. The incidence-pair Review must decide if the existing A2b rotation permits two fan-local continuation pairs at one shared node. The exact arithmetic Review must run before any field-derived positive gate. O34/O35/O37, O38/O36 and D6 stay separate. No CP3 or 497-selector promotion.

---

**Historical audit sequence below: superseded by the new conditional order above.** Retained for traceability only.

**SUPERSEDED by RA-225 (was CURRENT NEXT, 2026-11-11, user-authorized technical audit):** `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION`. Compile-only, unwired source-fan/sheet binding. [Audit](.agents/Directional/Architecture_M6_CP3_TB101C_REV_Audit_Code_Architecture_20261111.md). The older next Review `M6-CP3-DEFN-P13-A3-BOUNDARY-FAN-STOP-IDENTITY` was discharged by this audit; do not open it. No production wiring, test runtime in CB, or selector promotion. See the exact conditional sequence below.

### CURRENT — adversarial TB101C audit review (2026-11-11)

- [x] **Review COMPLETE, technical correction required** `M6-CP3-TB101C-P13-A3-FIELD-CORNER-STOPS-FULL-GATE-REV-AUDIT-REV`: [record](.agents/Directional/Architecture_M6_CP3_TB101C_Audit_Adversarial_Review_20261111.md). The old audit skipped the fan-keyed corner producer and was not exact at the normal/threshold decision source. Keep 940/940 gate scoped and leave CP3/selector497 unpromoted.
- [x] **WITHDRAWN before use (RA-225)** `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION`: use exact A2b endpoint carriers and bound `SourceChartTransitionGraph` to resolve each network node. Return typed unresolved for missing, conflicting or cross-fan evidence. Do not read the bare vertex-list corner product in this turn.

**Mandatory conditional turns:**

| Order | Turn | Scope and acceptance |
|---|---|---|
| 1 (withdrawn, RA-225) | `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION` | Compile only. Create an unwired, source-supported network-node fan resolver using existing A2b exact arc endpoint carriers and the verified `SourceChartTransitionGraph`. Return typed unresolved when supports do not identify one component/fan/sheet. Do not guess from `sourceVertex` or position. No corner producer or factory changes. |
| 2 | `M6-CP3-TB102A-P13-A3-FAN-STOP-IDENTITY-EXEC` | Immutable focused test: one fan positive, shared vertex in separate fans/sheets negative, missing and conflicting endpoint carriers RED, row and winding invariance. Vertex-only replacement must fail. |
| 3 | `M6-CP3-CB121B-P13-A3-FAN-KEYED-CORNER-PRODUCT` | Compile only. Add an unwired **fan-keyed corner output** from each boundary-fan traversal, using the same verified graph and source authority. Preserve separate records when one source vertex has two fans. Retain the old vertex-list API as a non-authoritative historical path. Do not change A3 stops or A4. |
| 4 | `M6-CP3-TB102B-P13-A3-FAN-KEYED-CORNER-EXEC` | Immutable positive two-fan witness: one fan is a corner, one is not. Confirm no merging, no duplicated fan record, failure on missing graph or inconsistent transport, row/winding invariance. |
| 5 | `M6-CP3-CB121C-P13-A3-FAN-SCOPED-STOP-FILTER` | Compile only. Unwired chained-factory path accepts fan-keyed corners and resolved nodes. Compare exact identities, not raw vertex numbers. Keep port, feature and hard-edge endpoint stops under their existing independent rules. Reject unresolved corner matches. |
| 6 | `M6-CP3-TB102C-P13-A3-FAN-SCOPED-STOP-EXEC` | Immutable focused test: only intended fan chain splits. Other fan remains joined. Port and hard-edge stops remain. Negative replacement with vertex-only matching must fail. |
| 7 | `M6-CP3-CB121D-P13-A3-DERIVED-CORNER-WITNESS` | Compile only, test source only. Add a straight source-rim, degree-two, non-feature field-turn witness plus no-turn control. Test derived product-to-factory consumption without a manually supplied corner. No production changes. |
| 8 | `M6-CP3-TB102D-P13-A3-DERIVED-CORNER-EXEC` | Immutable focused test. Exactly one intended chain splits. Negative control does not split. Remove the derived product and the positive assertion must fail. If RED, open a separate review/correction. |
| 9 | `M6-CP3-DEFN-P13-A3-EXACT-RIM-ARITHMETIC` | Runtime-free Review. Freeze authoritative conditioned coordinates and field frame, exact normal/tangent construction, binary64-versus-7/10 threshold policy, atlas branch gauge, and undecided semantics. Do not implement before these choices are evidenced. |
| 10 | `M6-CP3-CB122A-P13-A3-EXACT-RIM-BRANCH-OWNER` | Compile only. Publish an unwired directed-edge branch decision with fan/sheet/source certificate or typed undecided reason. Use exact arithmetic from the frozen source, not rounded normals. No consumer changes. |
| 11 | `M6-CP3-TB103A-P13-A3-EXACT-RIM-BRANCH-EXEC` | Immutable tests: opposite directions, exact tie, either side of threshold, degenerate normal, gauge rotation, two fans, invalid transport, row/winding permutations. Prove mutation detection. |
| 12 | `M6-CP3-CB122B-P13-A3-RIM-BRANCH-CORNER-CONSUMER` | Compile only. Unwired corner producer reads the branch certificate and emits typed fan-keyed corners. Remove its independent floating branch selection on this path. |
| 13 | `M6-CP3-TB103B-P13-A3-RIM-BRANCH-CORNER-EXEC` | Immutable tests prove derived corner equivalence and typed undecided behavior. Re-check fan-scoped positive case and independent hard-feature stops. |
| 14 | `M6-CP3-CB122C-P13-A3-RIM-BRANCH-A4-CONSUMER` | Compile only. A4 boundary-side walk consumes the same certified branch values. No A3 chained production switch or general pipeline wiring. |
| 15 | `M6-CP3-TB103C-P13-A3-RIM-BRANCH-A4-EXEC` | Immutable full gate plus adversarial rim/fan/hard-edge tests. Require all admitted boundary segments to have one owner and compatible global-branch gauge. Differences require separate Review. |

Stop on RED for independent Review. The O39 arithmetic DEFN is required before CB122A. O34/O35/O37 remain independent prerequisites to O36. D6 needs owner approval.

## User-authorized technical review audit — 2026-11-11

The [TB101C technical audit](Architecture_M6_CP3_TB101C_REV_Audit_Code_Architecture_20261111.md) **supersedes the old next Review-only definition** `M6-CP3-DEFN-P13-A3-BOUNDARY-FAN-STOP-IDENTITY`. It completes that definition using the existing `SourceVertexEntityIdentity`, source-chart fan and sheet authority. It also freezes the exact single-writer boundary-branch decision (O39). The 940/940 gate is valid only as an unwired test gate. The derived positive corner-stop contract is not proved. The first implementation action is **only** `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION` (compile-only, unwired fan resolver). Each later row in the audit requires its own immutable TB and may stop on RED. No O36 switch or CP3 promotion.

**Conditional sequence:**

1. `M6-CP3-CB121A-P13-A3-FAN-STOP-IDENTITY-RESOLUTION` → `M6-CP3-TB102A-P13-A3-FAN-STOP-IDENTITY-EXEC` (typed source fan and sheet resolver).
2. `M6-CP3-CB121B-P13-A3-FAN-SCOPED-STOP-FILTER` → `M6-CP3-TB102B-P13-A3-FAN-SCOPED-STOP-EXEC` (unwired stop filter).
3. `M6-CP3-CB121C-P13-A3-DERIVED-CORNER-POSITIVE-ORACLE` → `M6-CP3-TB102C-P13-A3-DERIVED-CORNER-POSITIVE-EXEC` (derived positive test; may intentionally produce RED).
4. `M6-CP3-CB122A-P13-A3-EXACT-RIM-BRANCH-OWNER` → `M6-CP3-TB103A-P13-A3-EXACT-RIM-BRANCH-EXEC` (unwired exact branch owner).
5. `M6-CP3-CB122B-P13-A3-RIM-BRANCH-CORNER-CONSUMER` → `M6-CP3-TB103B-P13-A3-RIM-BRANCH-CORNER-EXEC` (corner reader).
6. `M6-CP3-CB122C-P13-A3-RIM-BRANCH-A4-CONSUMER` → `M6-CP3-TB103C-P13-A3-RIM-BRANCH-A4-EXEC` (A4 reader).

O34, O35 and O37 retain separate later definitions/CB/TB before O36. The user has not approved D6's expected Vase exit. All later tasks are conditional; they are **not** one combined agent turn.

**TB101C independent Review COMPLETE / scoped MATCH (2026-11-11):** [independent record](.agents/Directional/Architecture_M6_CP3_TB101C_REV_P13_A3_Field_Corner_Stops_Independent_Review_20261111.md); 940/940 full gate and 1 PASS/2 registered RED census accepted only within test scope. Absent historical stop receipt not inferred. Fan/sheet identity and O39 exact branch ownership remain open, CP3/selector497 unpromoted. Next Review only `M6-CP3-DEFN-P13-A3-BOUNDARY-FAN-STOP-IDENTITY`.

**TB101C COMPLETE / MATCH (2026-11-11; scoped immutable gate):** [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb101c_p13_a3_field_corner_stops_full_gate_execution_report_20261111md); 940/940 PASS, membership 1021, 1,888 checksums; census 1 PASS/2 existing RED, 9 checksums; seven platform and seven A3 lines unchanged, four d4-rim and four new d4-corner receipts recorded. Historical `FIELD_CORNER_STOP_RECEIPT` not emitted; independent Review required. No new stable regression evidence; 66/17/49, debt1, deferred81, CP2 491/491 unchanged; CP3/selector497 unpromoted, O39 before O36. Next `M6-CP3-TB101C-P13-A3-FIELD-CORNER-STOPS-FULL-GATE-REV`.

> **Technical re-review (2026-11-11):** [adversarial findings and corrected gate](.agents/Directional/Architecture_M6_CP3_TB100B_REV_P13_A3_Corrected_Corner_Gate_Independent_Review_20261111.md#owner-requested-adversarial-re-review--technical-corrections-2026-11-11). The prior Review incorrectly called any off-rim feature-endpoint stop and any pass-through rim stop a failure. The existing helper already stops at every hard-feature edge endpoint; a pass-through source-rim field corner **must** stop a chain. The 938/938 gate does not establish fan/sheet-scoped identity, a nontrivial field-transport corner on a straight rim, or a certified exact common branch owner. The narrow gate remains accepted; no CP3 promotion.

- [x] **COMPLETE / MATCH — independent runtime-free Review** `M6-CP3-TB100B-P13-A3-BOUNDARY-FIELD-CORNERS-CORRECTED-GATE-REV`: source/atlas oracle and immutable artifacts rechecked, inherited 936 preserved, 938/938 green, Cylinder PASS, BunnyRandom/Vase existing RED; accepted only the source-boundary unwired product. [Record](.agents/Directional/Architecture_M6_CP3_TB100B_REV_P13_A3_Corrected_Corner_Gate_Independent_Review_20261111.md). **Next only:** `M6-CP3-CB120A-P13-A3-FIELD-CORNER-STOP-NODES`; do not start as part of Review.


## TB72 invalid gate evidence and TB72A correction (2026-11-02)

- [x] **TB72 invalid gate documentation closeout:** [run 41533361438](https://github.com/akashskypatel/Directional/actions/runs/41533361438) used stale TB71 executor (no TB72 manifest). Preflight exit 90, planned/executed 0/0; no semantic verdict. [Failure report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB72_Orchestration_Failure_Report_20261102.md"). Census run `41533460744` was independently verified at 1 PASS and 2 registered RED, within 600 s for Vase; supplementary only. No changes to accepted CP2 or TB71.
- [x] **TB72A orchestration corrected and immutable gate verified:** [run 41540264758](https://github.com/akashskypatel/Directional/actions/runs/41540264758), exact executor `df586285…`, CB78 immutable artifact `13181887585`, **883/883 PASS**, 81 deferred, membership 964, 1,774/1,774 packaged hashes, no rebuild; preserved invalid TB72 attempt. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB72A_Orchestration_Record_20261102.md").
- [x] **P13-j Review/Definition closed by [RA-200](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_assembly_stitched_vertex_probe_adjudication_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Assembly_Stitched_Vertex_Probe_Adjudication_20261103.md")** (scratch probes; the ChatGPT same-turn records' `REVIEW_BLOCKER` was procedural: the completed lineage could not be measured without C++). Their measured facts stand; their open conditions are closed by RA-200.3. See step 19 and the Review track.
- [x] **P13-k Review/Definition closed by [RA-201](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_optimizer_source_query_cost_probe_adjudication_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Optimizer_Source_Query_Cost_Probe_Adjudication_20261103.md")** (scratch probes). The ChatGPT [static preflight](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_optimizer_source_query_cost_static_preflight_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Optimizer_Source_Query_Cost_Static_Preflight_20261103.md")'s `REVIEW_BLOCKER` was procedural: the DEFN needed scratch execution. Its requirements are met. See steps 21–27 and the Review track.

## Historical checkpoint — owner-requested TB100B Review technical audit (2026-11-11)

- [x] Re-reviewed `M6-CP3-TB100B-P13-A3-BOUNDARY-FIELD-CORNERS-CORRECTED-GATE-REV` against source, tests and `DESIGN.md` Amendments 18–19. Its original narrow MATCH gate remains valid. **Two stop-set falsifiers are withdrawn** as technically wrong; see the amended Review document. No production or CP3 acceptance follows.
- [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB120A-P13-A3-FIELD-CORNER-STOP-NODES`: stop-node helper + focused tests only; preserved hard-feature endpoints (on or off rim), added declared field corners including pass-through rim; no unrelated stops. Source `47afc84ec1104a7457324a967b9362deff549624`; [compile 42993845258](https://github.com/akashskypatel/Directional/actions/runs/42993845258), artifact `13843326855`; no runtime. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb120a_p13_a3_field_corner_stop_nodes_code_build_record_20261111md).
- [x] **COMPLETE / MATCH** `M6-CP3-TB101A-P13-A3-FIELD-CORNER-STOP-NODES-EXEC`: 1/1 focused helper test PASS on immutable artifact `13843326855`; [run 42998151385](https://github.com/akashskypatel/Directional/actions/runs/42998151385), result `13845480844`; no rebuild. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb101a_p13_a3_field_corner_stop_nodes_focused_execution_report_20261111md).
- [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB120B-P13-A3-FIELD-CORNER-FACTORY-FORWARDING`: unwired factory forwarding + focused regression compiled only; source `5e603a239d9d7519668b9c42cb3c2b6e8f16d2f8`, [run 43004287273](https://github.com/akashskypatel/Directional/actions/runs/43004287273), artifact `13848350912`. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb120b_p13_a3_field_corner_factory_forwarding_code_build_record_20261111md).
- [x] **COMPLETE / MATCH** `M6-CP3-TB101B-P13-A3-FIELD-CORNER-FACTORY-EXEC`: [run 43010509767](https://github.com/akashskypatel/Directional/actions/runs/43010509767), focused 1/1 PASS on immutable CB120B package, no rebuild. [Report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb101b_p13_a3_field_corner_factory_focused_execution_report_20261111md).
- [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB120C-P13-A3-FIELD-CORNER-CENSUS`: added four-case source-boundary field-corner census assertions in `tests/SurfaceCellDesignAcceptanceTests.cpp`, no producer or selector changes. Source `e1e5b17e94f189c88c74172e12dfd6ac93cc532b`; [compile 43013777504](https://github.com/akashskypatel/Directional/actions/runs/43013777504), artifact `13852160952`, 8 GMP/GMPXX targets, `runtimeExecution=false`. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb120c_p13_a3_field_corner_census_code_build_record_20261111md).
- [x] **COMPLETE / scoped MATCH** `M6-CP3-TB101C-P13-A3-FIELD-CORNER-STOPS-FULL-GATE-EXEC` and its independent Review `M6-CP3-TB101C-P13-A3-FIELD-CORNER-STOPS-FULL-GATE-REV`. [Independent review](.agents/Directional/Architecture_M6_CP3_TB101C_REV_P13_A3_Field_Corner_Stops_Independent_Review_20261111.md).
- [x] **HISTORICAL / superseded by technical and adversarial review:** `M6-CP3-DEFN-P13-A3-BOUNDARY-FAN-STOP-IDENTITY` (verify source-vertex-to-node fan/sheet validity), then `M6-CP3-DEFN-P13-A3-EXACT-BOUNDARY-BRANCH-OWNER` (single-writer certified exact decision from conditioned input, O39). Any code work these definitions authorize must be split into one concern per compile-only Code + Build and a separate artifact-only Test + Benchmark. No O36 switch until O34/O35/O37/O39 and wiring are independently verified.

## Historical checkpoint — TB100 review audit complete; narrow correction sequence (64B.15), 2026-11-11

- [x] **RA-222** ([RA-222](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Uniform_Plan_Consumption_Review_20261110.md)): under an A3 plan the uniform producer declines every region and the bounded-disk producer consumes the plan. The one-line switch is not frozen; it needs the chained schedule and corner stops, so it joins O36.

- [x] **RA-223** ([RA-223](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Uniform_Plan_Consumption_Adversarial_Review_20261110.md)) re-reviewed RA-222: it had frozen nothing that runs the bounded-disk producer on a plain region. Added CB118 → TB99; confirmed the annulus producer passes a disc on; found the corner predicate misses turns sharper than 135°; made O34 a switch precondition.

- [x] **RA-224** ([RA-224](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Disc_Corner_Stops_Review_20261110.md)) completed 64B.13 (O38): the corner product is defined and CB119 → TB100 (the product, unwired) and CB120 → TB101 (the stop set reads it) are frozen. It narrows one item of the O38 addendum: the producer does not read its side starts from the product, because sides also start at trace, cut and hard-rail nodes; a test proves the two derivations equal instead. It corrects RA-222's false prediction that the chained count equals the uniform lattice (10 against 8 on Plane). New debt O39.

**Turn sequence**

  64C.1. [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB117-P13-A3-RIM-CENSUS-RECEIPT`, exact [RA-222 patch](.agents/Directional/Architecture_M6_CP3_CB117_P13_A3_Rim_Census_Receipt_Exact.diff) SHA-256 `f2238aebf8a98eee00c3842c37f6cf1e97607e3c6d94734295d3a6add06e8c8b` (206 lines, +188/−0, one preserved space-only context line). Applied in [commit f3ad580](https://github.com/akashskypatel/Directional/commit/f3ad580ba0f0178e399d1cfeda258e55a5055f7f). [Compile 42890766143](https://github.com/akashskypatel/Directional/actions/runs/42890766143): eight GMP/GMPXX targets, [artifact 13798262569](https://github.com/akashskypatel/Directional/actions/runs/42890766143/artifacts/13798262569), 28/28 packaged hashes, no runtime. [Record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb117_p13_a3_rim_census_receipt_code_build_record_20261110md).
  64C.2. [x] **COMPLETE / MATCH** `M6-CP3-TB98-P13-A3-RIM-CENSUS-RECEIPT-FULL-GATE-EXEC`: [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb98_p13_a3_rim_census_receipt_full_gate_execution_report_20261110md), 935/935 PASS, membership 1016, 1,878/1,878 checksums, 7+7 TB97 raw lines equal, four `d4-rim` lines recorded without numerical acceptance constraints. [Census 42897885854](https://github.com/akashskypatel/Directional/actions/runs/42897885854) unchanged 1 PASS/2 registered RED. Initial older-executor [run 42897740832](https://github.com/akashskypatel/Directional/actions/runs/42897740832) executed 0 cases; corrected [run 42898298137](https://github.com/akashskypatel/Directional/actions/runs/42898298137) is authoritative. MATCH → CB118.
  64C.3. [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB118-P13-A3-UNIFORM-DECLINES-CHAINED-PLAN`: frozen patch `5e0837d07a2fc46e96cabd73ca0bab6c587f1bca0c6992c43c4245b81fc8976b` applied as [commit 6f0f9331a0dd3cf5a8d404134b0ad0669e5719c7](https://github.com/akashskypatel/Directional/commit/6f0f9331a0dd3cf5a8d404134b0ad0669e5719c7); [compile run 42909557526](https://github.com/akashskypatel/Directional/actions/runs/42909557526), [artifact 13806737420](https://github.com/akashskypatel/Directional/actions/runs/42909557526/artifacts/13806737420), eight GMP/GMPXX targets, 28/28 hashes, `runtimeExecution=false`. [Code/build record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb118_p13_a3_uniform_declines_chained_plan_code_build_record_20261110md). No source edits beyond exact frozen diff; no runtime.
  64C.4. [x] **COMPLETE / MATCH** `M6-CP3-TB99-P13-A3-UNIFORM-DECLINES-CHAINED-PLAN-FULL-GATE-EXEC`: [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb99_p13_a3_uniform_declines_chained_plan_full_gate_execution_report_20261110md); [full gate 42913554879](https://github.com/akashskypatel/Directional/actions/runs/42913554879) **936/936 PASS**, 926 GUARD + 10 POSITIVE, 1,880/1,880 hashes, membership 1017. [Census 42913713088](https://github.com/akashskypatel/Directional/actions/runs/42913713088) Cylinder PASS, BunnyRandom and Vase registered RED, 9/9 hashes. All 7+7 TB97 raw lines match byte-for-byte; the two `D4_UNIFORM_RECEIPT` lines are verbatim in the report. No source/test/fixture/selector or package changes; no promotion. MATCH → `M6-CP3-DEFN-P13-A3-DISC-CORNER-STOPS` (Review only), not entered in TB99.
  64B.13. [x] **COMPLETE ([RA-224](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Disc_Corner_Stops_Review_20261110.md))** `M6-CP3-DEFN-P13-A3-DISC-CORNER-STOPS` (O38): the corner product is the list of source-boundary vertices where the boundary-following field branch changes across the vertex's own faces; it needs no region. The stop set reads it as a fourth source. The producer keeps deriving its side starts and a test proves the two equal. The field rule also catches every turn the feature map misses (RA-223 F4).
  64B.14. [x] **COMPLETE / BUILD GREEN — implementation agent, compile only** `M6-CP3-CB119-P13-A3-BOUNDARY-FIELD-CORNERS`: [exact patch](.agents/Directional/Architecture_M6_CP3_CB119_P13_A3_Boundary_Field_Corners_Exact.diff) `06d6cadd1640b30107db7d4e4a5299849a8a041f5ed33cef1bdb9e6bcbb90b0f`, 307 lines, keep 4 single-space context lines; numstat `15 0` `SurfaceCellTracing.h` / `117 0` `SurfaceCellTracing.cpp` / `142 0` `SurfaceCellsPhase10Tests.cpp`. Adds the product, unwired, and tests 937–938. Mismatch → `M6-CP3-PLAN-P13-A3-BOUNDARY-FIELD-CORNERS-STOP`; infrastructure → `M6-CP3-CB119A-P13-A3-BOUNDARY-FIELD-CORNERS-ORCH`.
  64B.15. [x] **COMPLETE / MISMATCH — artifact-only Test + Benchmark** `M6-CP3-TB100-P13-A3-BOUNDARY-FIELD-CORNERS-FULL-GATE-EXEC`: manifest `.agents/Directional/gates/Architecture_M6_TB100_P13_A3_Boundary_Field_Corners_Full_Gate_Case_Manifest.tsv` (938 rows, `2df4bd96ee8a52323ffa4f07292e37a3b6e4aedd6424fb9dc68e805da2cbc24c`, membership 1019). 938/938, 7 + 7 lines byte-identical to TB97, `d4-rim` lines identical to TB98; record both `FIELD_CORNER_RECEIPT` lines. MATCH → 64B.16. Mismatch → `M6-CP3-TB100-P13-A3-BOUNDARY-FIELD-CORNERS-FULL-GATE-REV`; infrastructure → `M6-CP3-TB100A-P13-A3-BOUNDARY-FIELD-CORNERS-ORCH`. Verified [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb100_p13_a3_boundary_field_corners_full_gate_execution_report_20261111md), 937/938 gate, inherited 936/936 PASS, source unchanged. Next independent Review required.
  64B.15-REV. [x] **COMPLETE — independent Review** `M6-CP3-TB100-P13-A3-BOUNDARY-FIELD-CORNERS-FULL-GATE-REV`: adjudicate the hard-rail full-corner-set versus rim-side-start contract for four extra vertices, verify both source-face orders and the scoped equality; freeze any correction and falsifiers. No CB120 before review.
  64B.16. [ ] **SUPERSEDED as a one-shot implementation by the audit slices above — old exact-patch reference only** `M6-CP3-CB120-P13-A3-FIELD-CORNER-STOPS`: [exact patch](.agents/Directional/Architecture_M6_CP3_CB120_P13_A3_Field_Corner_Stops_Exact.diff) `71a21f6dbdc55eaad1f8d6d25978d4f8508444536b3343a346e7f7da3b00c189`, 248 lines, keep 8 single-space context lines; numstat `6 3` / `3 2` / `9 5` / `5 3` / `27 0` / `34 0` / `50 0` (RA-224 §6). The stop set and the unwired chained factory read the product; tests 939–940; a `d4-corner` census line per produced fixture. Mismatch → `M6-CP3-PLAN-P13-A3-FIELD-CORNER-STOPS-STOP`; infrastructure → `M6-CP3-CB120A-P13-A3-FIELD-CORNER-STOPS-ORCH`.
  64B.17. [ ] **SUPERSEDED as a one-shot execution by TB101C above; old 940-row manifest retained** `M6-CP3-TB101-P13-A3-FIELD-CORNER-STOPS-FULL-GATE-EXEC`: manifest `.agents/Directional/gates/Architecture_M6_TB101_P13_A3_Field_Corner_Stops_Full_Gate_Case_Manifest.tsv` (940 rows, `8caccb929155a960bee8c8fe5b0c0ca67a24dabdb8d1ad50c76e426eb96a23db`, membership 1021). 940/940, 7 + 7 lines byte-identical to TB97, `d4-rim` lines identical to TB98; record the `FIELD_CORNER_STOP_RECEIPT` line and the 4 `d4-corner` lines. MATCH → 64D. Mismatch → `M6-CP3-TB101-P13-A3-FIELD-CORNER-STOPS-FULL-GATE-REV`; infrastructure → `M6-CP3-TB101A-P13-A3-FIELD-CORNER-STOPS-ORCH`.
  64D. [ ] **Review agent only** `M6-CP3-DEFN-P13-A3-ANNULUS-PLAN-CONSUMPTION`; independent of 64B.14–64B.17, may run alongside them.
  O36. [ ] D5 and D4 uniform production switches, **unscheduled**: one Review definition, separate CBs (pipeline wiring of the corner product, the producer calling the shared per-edge rule, then the two switches). Precondition list in RA-224 §8: mixed stage produces on the rectangular fixture (TB97); plain regions built on the two-square fixture (TB99); O38 defined, product and stop set pending CB119–TB101; O34 narrowed to rims with no field corner; O37 open; the switch TB must pre-register cell-count changes (TB98: sides 8 → 10 on Plane and MultiFaceSeam, 10 → 11 on CloseSheets).
  O39. [ ] **Required before O36 production switch (TB100 audit):** boundary branch selection is floating point in both the bounded-disk producer and the corner helper; a near-tie can change topological stops. DESIGN Amendment 18 requires an exact decision or certified exact fallback even if no platform mismatch has appeared. Handle in a dedicated Review definition, then distinct producer/product Code + Build and artifact-only gates.
- Then 65A–65D → 66+.

## CLOSED — RA-221: step 64B.8 re-reviewed; CB113 split into factory (CB113 → TB96) and consumers (CB116 → TB97) (2026-11-10)

- [x] **RA-220** ([RA-220](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Boundary_Chain_Consumption_Review_20261110.md)) read every A3 schedule consumer. Finding: stage 1 rounds a chained boundary side and the per-arc hard rail facing it separately; the bounded-disk producer needs opposite sides equal.
- [x] **RA-221** ([RA-221](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Boundary_Chain_Consumption_Adversarial_Review_20261110.md)) re-reviewed RA-220 adversarially: withdrew its monolithic CB113/TB96, shared the accepted chain-support function with the factory, and corrected the switch conditions.

**Turn sequence**

  64B.9. [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB113-P13-A3-CHAINED-INPUT-FACTORY`, compile only. [Diff](.agents/Directional/Architecture_M6_CP3_CB113_P13_A3_Chained_Input_Factory_Exact.diff) `2e9f4d348c505f34c5e799a5d1744748a41899af3f1dfafc9e383b8c44fb897d`, 265 lines, 8 single-space context lines, numstat `13 0` / `33 0` / `6 4` / `1 0` / `129 0`. [CB113 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb113_p13_a3_chained_input_factory_code_build_record_20261110md): source `62493cee6c779613dae389e42ef2e60206fec522`, compile run `42818942851`, artifact `13767625281`, GMP/GMPXX, 28/28 hashes, no runtime. Mismatch route was not entered.
  64B.10. [x] **COMPLETE / MATCH** `M6-CP3-TB96-P13-A3-CHAINED-INPUT-FACTORY-FULL-GATE-EXEC`: [manifest](.agents/Directional/gates/Architecture_M6_TB96_P13_A3_Chained_Input_Factory_Full_Gate_Case_Manifest.tsv) 930 rows `227405f4e775717f7941fc1366fac41098e3dadd36b51eeb7b238e6feb633b26`, membership 1011. Verified 930/930, 7 + 7 lines byte-identical to TB95, two `D5_FACTORY_RECEIPT` lines; [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb96_p13_a3_chained_input_factory_full_gate_execution_report_20261110md). MATCH → CB116. Mismatch → `M6-CP3-TB96-P13-A3-CHAINED-INPUT-FACTORY-FULL-GATE-REV`; infrastructure → `M6-CP3-TB96A-P13-A3-CHAINED-INPUT-FACTORY-ORCH`.
  64B.11. [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB116-P13-A3-CHAIN-AWARE-CONSUMERS`, compile only, on top of CB113. [Diff](.agents/Directional/Architecture_M6_CP3_CB116_P13_A3_Chain_Aware_Consumers_Exact.diff) `954b11df326285b2aaa5a293d36ef1c82380628d8ea4209a13d8b8461562a7cf`, 527 lines, 8 single-space context lines, numstat `184 72` / `137 0`. Mismatch → `M6-CP3-PLAN-P13-A3-CHAIN-AWARE-CONSUMERS-STOP`; infrastructure → `M6-CP3-CB116A-P13-A3-CHAIN-AWARE-CONSUMERS-ORCH`.
  64B.12. [x] **COMPLETE / MATCH** `M6-CP3-TB97-P13-A3-CHAIN-AWARE-CONSUMERS-FULL-GATE-EXEC`: [manifest](.agents/Directional/gates/Architecture_M6_TB97_P13_A3_Chain_Aware_Consumers_Full_Gate_Case_Manifest.tsv) 931 rows `111afe9375f78ac12d5118f2af494fac87cf43f7ad79fe5ee274bada1aa16341`, membership 1012. Verified 931/931 and 7 + 7 lines byte-identical to TB95; both `D5_CONSUMER_RECEIPT` lines in [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb97_p13_a3_chain_aware_consumers_full_gate_execution_report_20261110md). MATCH → `M6-CP3-DEFN-P13-A3-UNIFORM-PLAN-CONSUMPTION` (Review only). Mismatch → `M6-CP3-TB97-P13-A3-CHAIN-AWARE-CONSUMERS-FULL-GATE-REV`; infrastructure → `M6-CP3-TB97A-P13-A3-CHAIN-AWARE-CONSUMERS-ORCH`.
  64C. [x] **COMPLETE (RA-222, section above)** `M6-CP3-DEFN-P13-A3-UNIFORM-PLAN-CONSUMPTION` (D4); TB96/TB97 receipts recorded against O36. Then 64D → 65A–65D → 66+.

**Obligations opened or amended**

  O36. [ ] D5 production switch, **unscheduled**. Needs: O35 (hard-feature rails chain, with 65C) or a producing TB97 `fixtureTarget` receipt; O38 (decided; 64B.13); O37; a TB that pre-registers which digests may change and amends the two tests named in RA-221 §4.
  O37. [ ] Locate a span's breakpoints in one pass over its runs (today each call recomputes every run's weight).
  O38. [x] **Decided (user, 2026-11-10): disc corners are chain stops.** The corner nodes become a published upstream product read by the D5 stop set and by the bounded-disk producer; A4 never moves a corner. This is not D6 (Vase success criterion), which stays pending. Work: 64B.13 below.
  64B.13. [x] **COMPLETE ([RA-224](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Disc_Corner_Stops_Review_20261110.md))**: see the current section above.

## CLOSED — RA-219: step 64B.3 (D5 span switch) taken over and completed; exact CB111 + TB94 and CB112 + TB95 frozen (2026-11-09)

- [x] **RA-219** ([RA-219](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Mandatory_Chain_Span_Switch_Takeover_Review_20261109.md)) took over the stalled span-switch DEFN (five resumes, 4 WIP records, no patch; all banner-superseded).
  - **Decisions:** the baseline input carries chain membership; the baseline and validator check structure only (rails, stops and maximality belong to the factory); a chain's side is read once at its identifying arc; consumers use `find_arc_binding`; stage 1 chains source-boundary rails only.
  - **New debt O35:** hard-feature rails stay per arc until A4 has a route for a multi-piece span.
  64B.4. [x] **COMPLETE / compile-only** `M6-CP3-CB111-P13-A3-CHAIN-STOP-NODES`. [Diff](.agents/Directional/Architecture_M6_CP3_CB111_P13_A3_Chain_Stop_Nodes_Exact.diff) `f71c1abad17ba1539d8fe869e86cb4e25d05fb31d7c96d6c2b4c2b284aef03f4`, 177 lines, 5 single-space context lines, numstat `26 0` / `12 0` / `102 0`. Mismatch → `M6-CP3-PLAN-P13-A3-CHAIN-STOP-NODES-STOP`; infrastructure → `M6-CP3-CB111A-P13-A3-CHAIN-STOP-NODES-ORCH`.
  - [CB111 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb111_p13_a3_chain_stop_nodes_code_build_record_20261110md): applied `abad9902b29e555bc568072b41189e10cad24138`, GMP compile run 42784806547; 28/28 checksums, eight targets, runtimeExecution=false; no gate or CP3 promotion.
  64B.5. [x] **COMPLETE / MATCH** `M6-CP3-TB94-P13-A3-CHAIN-STOP-NODES-FULL-GATE-EXEC`: [manifest](.agents/Directional/gates/Architecture_M6_TB94_P13_A3_Chain_Stop_Nodes_Full_Gate_Case_Manifest.tsv) 925 rows `ebaf1972c824b0b6256e77c15c309d6a0595f46b26d365368eec8145333bfce9`, membership 1006. Verified 925/925 and 7 + 7 raw lines byte-identical to TB93, 2 D5 stop receipts; [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb94_p13_a3_chain_stop_nodes_full_gate_execution_report_20261110md). MATCH → CB112. Mismatch → `M6-CP3-TB94-P13-A3-CHAIN-STOP-NODES-FULL-GATE-REV`; infrastructure → `M6-CP3-TB94A-P13-A3-CHAIN-STOP-NODES-ORCH`.
  64B.6. [x] **COMPLETE / compile only** `M6-CP3-CB112-P13-A3-CHAIN-ARC-BINDINGS`, compile only, on top of CB111. [Diff](.agents/Directional/Architecture_M6_CP3_CB112_P13_A3_Chain_Arc_Bindings_Exact.diff) `ae7da62fb0ca96bf51da6baed2a49084b992c4acd00baeecb175bbfe14d86ae9`, 703 lines, 16 single-space context lines, numstat `28 2` / `46 8` / `75 0` / `14 0` / `31 7` / `317 0`. Mismatch → `M6-CP3-PLAN-P13-A3-CHAIN-ARC-BINDINGS-STOP`; infrastructure → `M6-CP3-CB112A-P13-A3-CHAIN-ARC-BINDINGS-ORCH`.
  - [CB112 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb112_p13_a3_chain_arc_bindings_code_build_record_20261110md): source `35912b11ff870d914c08599ef7b3d45f5a09c89b`, [compile run 42798741749](https://github.com/akashskypatel/Directional/actions/runs/42798741749), artifact `13754529459`, GMP/GMPXX, 28/28 SHA-256 checksums, no runtime.
  64B.7. [x] **COMPLETE / MATCH** `M6-CP3-TB95-P13-A3-CHAIN-ARC-BINDINGS-FULL-GATE-EXEC`: [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb95_p13_a3_chain_arc_bindings_full_gate_execution_report_20261110md), exact CB112 artifact `13754529459`; 929/929 PASS, membership 1010, 1,866/1,866 gate + 9/9 census checksums; four binding receipts; 7+7 raw lines identical to TB94, census Cylinder PASS / BunnyRandom + Vase registered RED. No new stable regression or CP3/selector497 promotion. Next Review 64B.8.
  64B.8. [x] **COMPLETE (RA-220, section above)** `M6-CP3-DEFN-P13-A3-BOUNDARY-CHAIN-CONSUMPTION`. Original scope, as amended by RA-220: freeze CB113 (factory emits chains; bounded-disk, cut-domain and preflight consumers; per-arc test assertions amended) and TB96 per RA-219 §4. Exit: those, or `M6-CP3-PLAN-P13-A3-BOUNDARY-CHAIN-CONSUMPTION-STOP`. The implementation agent must not start it.
- Then 64C/64D D4 → 65A–65D → 66+.

## CLOSED — RA-218: step 64B (D5) taken over and completed; exact CB110 + TB93 frozen; switch DEFN 64B.3 on the Review track (2026-11-09)

- [x] **RA-218** ([RA-218](.agents/Directional/Architecture_M6_CP3_DEFN_P13_A3_Mandatory_Chain_Scheduling_Takeover_Review_20261109.md)) took over the stalled D5 DEFN. The implementation agent's attempt ran 13 h with 11 WIP records, all now banner-superseded, and froze no patch.
  - **Stands:** spans are bijective with arcs; rails span feature corners (`emit_run`), so corners must be stops; a closed rail opens only at a stop; Vase's rim has no corner (maximum 29.8°); no sidecars (RA-214).
  - **W1:** the separate diagnostic chain-partition product is withdrawn. D5 changes the A3 span set.
  - **W2:** the validator does not re-derive the floating corner predicate; the feature map is upstream authority.
  - **W3:** a production Vase join is not required before any CB; it belongs to the switch TB.
  - **W4:** no new chain-unit identity type; the partition is canonical.
  - **W5:** no merging in A2b, which assumes one edge per Mandatory arc at about 30 sites.
  - **Contract:** A3 chains over an unchanged A2b. Arcs join at a node only when the rotation has degree 2, both arcs are Mandatory on the same `HardRailId`, and the node is not a stop (port, feature corner or junction). Uncut closed rails stay per arc (new debt **O34**). DESIGN §7.4 is amended, effective at CB113.
- **Step 64B sliced (each step independently testable):**
  64B.0. [x] **COMPLETE** `M6-CP3-CB114-SELECTOR-PATHS` (user-instructed 2026-11-09): all 54 selector files moved byte-identically to `.agents/Directional/selectors/`. The implementation agent applies [the diff](.agents/Directional/Architecture_M6_CP3_CB114_Selector_Paths_Exact.diff) `59ebcadcf3615f63966c6e43220eafb09afa697577ed08d63a3f07e476ce6f29` (810 lines, 18 single-space context lines, 42 tool files, +153 −138) to update every tool and harness selector reference.
     - **Verified:** CB114 exact 42-file selector-path patch committed as `555d7bf4195200da589f11157485bee5ac82d31c`; [full-history boundary verification](https://github.com/akashskypatel/Directional/actions/runs/42674255536) at source `b9f45a29222552cc02538f9e34905975336c58de` passed unmodified `review_check.py boundary` with genuine Git ancestry; 38/38 `bash -n`, 3/3 `py_compile`, zero old-path grep hits, 54 relocated selectors; no build/runtime/selector bytes changed. Historical pre-existing handoff/orientation size warnings retained without unauthorized edits. Do not regenerate the selector manifest.
     - Mismatch → `M6-CP3-PLAN-SELECTOR-PATHS-STOP`; infrastructure → `M6-CP3-CB114A-SELECTOR-PATHS-ORCH`.
  64B.0b. [x] **COMPLETE** `M6-CP3-CB115-TOOL-DATA-PATHS` (user-instructed 2026-11-09, after CB114): five tool-read TSVs moved byte-identically to `.agents/Directional/tools/data/` (`RETENTION_POLICY.md` § `.agents/Directional` layout). Apply [the diff](.agents/Directional/Architecture_M6_CP3_CB115_Tool_Data_Paths_Exact.diff) `d4b79b8cb2837ce64502d5b263331168ada3b469c584561f9668294b6078be85` (169 lines, 13 harness `.sh`, +13 −13).
     - **Verified:** [CB115 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb115_tool_data_paths_code_build_record_20261109md): 13/13 `bash -n`, old-path grep 0, `git diff --check` clean; exact patch applied and pushed by [workflow 42677764349](https://github.com/akashskypatel/Directional/actions/runs/42677764349) as `6a5f11a47358443979e8ebbd1c78283f36f6dc2b`. Static-only turn; no Directional runtime or build.
     - Mismatch → `M6-CP3-PLAN-TOOL-DATA-PATHS-STOP`; infrastructure → `M6-CP3-CB115A-TOOL-DATA-PATHS-ORCH`.
  64B.1. [x] `M6-CP3-CB110-P13-A3-MANDATORY-CHAIN-PARTITION`: unwired partition + support functions, plus GUARD 919–923. [Diff](.agents/Directional/Architecture_M6_CP3_CB110_P13_A3_Mandatory_Chain_Partition_Exact.diff) `ff3fdf5f1a34ea942075f681a760cbec423df4a4800c2024992ceb77a05054f0`, 522 lines, 6 single-space context lines, numstat `112 0` / `25 0` / `333 1`. **Verified:** [CB110 record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb110_p13_a3_mandatory_chain_partition_code_build_record_20261109md), source `3f81e804ac8dc44e16557339be7881a2d653fc61`, [eight-target GMP compile 42681720745](https://github.com/akashskypatel/Directional/actions/runs/42681720745), 28/28 hashes, no runtime. Mismatch → `M6-CP3-PLAN-P13-A3-MANDATORY-CHAIN-PARTITION-STOP`; infrastructure → `M6-CP3-CB110A-P13-A3-MANDATORY-CHAIN-PARTITION-ORCH`.
  64B.2. [x] **COMPLETE / MATCH** `M6-CP3-TB93-P13-A3-MANDATORY-CHAIN-PARTITION-FULL-GATE-EXEC` (gate inputs in `.agents/Directional/gates/`: TB93 manifest, ledger v5, TB63 census manifest): [manifest](.agents/Directional/gates/Architecture_M6_TB93_P13_A3_Mandatory_Chain_Partition_Full_Gate_Case_Manifest.tsv) 923 rows `a8c4a59920ee22c8f3260de2d5b467f9ce3aa4a72526d1dcd593a3b063e9095a`, membership 1004. Verified 923/923 with all 7 platform + 7 A3 raw lines byte-identical to TB92, membership 1004, 5 `D5_CHAIN_RECEIPT` lines; [report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb93_p13_a3_mandatory_chain_partition_full_gate_execution_report_20261109md). Mismatch → `M6-CP3-TB93-P13-A3-MANDATORY-CHAIN-PARTITION-FULL-GATE-REV`; infrastructure → `M6-CP3-TB93A-P13-A3-MANDATORY-CHAIN-PARTITION-ORCH`.
  64B.3. [x] **COMPLETE (RA-219, section above)** `M6-CP3-DEFN-P13-A3-MANDATORY-CHAIN-SPAN-SWITCH`. Original scope, as amended by RA-219:
     - CB111: stop-set derivation, unwired.
     - CB112: curved-disk arc → span/piece-offset consumption, behaviour-neutral.
     - CB113: span switch, validator and wiring. Vase prediction: 145 Mandatory spans → 3; no join → `NoCertifiedProductionJoin`.
     - Exit: those patches, or `M6-CP3-PLAN-P13-A3-MANDATORY-CHAIN-SPAN-SWITCH-STOP`.
- Then 64C/64D D4 → 65A–65D → 66+, per the table below.

## CLOSED — RA-217: step 64.5 (D7b) re-entered; CB108/TB91/CB109/TB92 verified (2026-11-09)

- [x] **RA-217** ([RA-217](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_metric_breakpoint_placement_adversarial_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Metric_Breakpoint_Placement_Adversarial_Review_20261108.md")) re-entered the step-64.5 [D7b decision](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_metric_breakpoint_placement_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Metric_Breakpoint_Placement_Review_20261108.md").
  - **Stands:** the placement formula, the zero-weight reversal analysis, the single-piece `(j,n)` rule, baseline-only ownership, single-piece-only `denominator == n`.
  - **G1:** no exact patch; CB108 bundled five changes with open choices. Now split into unwired CB108 and atomic switch CB109.
  - **G2:** rule 1's extra run splits contradicted the count. Now one shared `derive_partition_stable_metric_runs`.
  - **G3:** zero floor weights would fail the baseline build. Now ceiling weights `⌈2⁶⁴·metric⌉ ≥ 1`.
  - **G4:** "canonical source entity" / "typed provenance" are unrepresentable; the half-open rule decides joins.
  - **G5:** width receipt = values validation encounters (M4 §5.5); single-piece widths unchanged.
  - **G6:** validator re-derives from input via the shared function.
  - **G7:** CB109 amends accepted selector:392's assertions (0:2/4 → 0:1/2, same point).
  - **G8/G9:** unrepresentable falsifiers to D5's TB; production effect stated (multi-piece width receipts only).
- **Step 64.5 re-sliced (each step independently testable):**
  64.6. [x] **COMPLETE / COMPILE ONLY** `M6-CP3-CB108-P13-A3-METRIC-BREAKPOINT-PLACEMENT` — run profile + placement function + 3 GUARD tests, not wired. [Diff](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB108_P13_A3_Metric_Breakpoint_Placement_Exact.diff") `c56559ae0d2abced96151cb6ad113fc53c7a70b47200eec04499b847ae08f202`, 532 lines, 11 single-space context lines, numstat `15 0` / `124 13` / `18 0` / `266 0`. Compile-only [record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB108_P13_A3_Metric_Breakpoint_Placement_Code_Build_Record_20261108.md"): source `8599a9ee…`, run `42533109619`, package `13638776269`, eight GMP/GMPXX targets, 28/28 hashes, no runtime. Original mismatch/infrastructure stop routes did not fire.
  64.7. [x] **COMPLETE / MATCH** `M6-CP3-TB91-P13-A3-METRIC-BREAKPOINT-PLACEMENT-FULL-GATE-EXEC` — [manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB91_P13_A3_Metric_Breakpoint_Placement_Full_Gate_Case_Manifest.tsv") 917 rows `0b16a30e332e42888339c6bdd8bcb66127281fca2c6430e22ef7e98065fb1752`, membership 998. Verified 917/917 PASS and 7 platform + 7 A3 lines byte-identical to TB90; [TB91 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB91_P13_A3_Metric_Breakpoint_Placement_Full_Gate_Execution_Report_20261109.md"), gate run 42536610714, census run 42536628967. Mismatch → `M6-CP3-TB91-P13-A3-METRIC-BREAKPOINT-PLACEMENT-FULL-GATE-REV`; infrastructure → `M6-CP3-TB91A-P13-A3-METRIC-BREAKPOINT-PLACEMENT-ORCH`
  64.8. [x] **COMPLETE / BUILD GREEN** `M6-CP3-CB109-P13-A3-METRIC-BREAKPOINT-PLACEMENT-SWITCH` — exact RA-217 six-file patch, [record](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_cb109_p13_a3_metric_breakpoint_placement_switch_code_build_record_20261109md); source `3f64cbf2c79ab580bbf97509142df1d5415c4404`, package `13641673331`, 8/8 GMP/GMPXX targets, 28/28 hashes; compile only, no runtime.
  64.9. [x] **COMPLETE / MATCH** `M6-CP3-TB92-P13-A3-METRIC-BREAKPOINT-PLACEMENT-SWITCH-FULL-GATE-EXEC` — [manifest](.agents/Directional/gates/Architecture_M6_TB92_P13_A3_Metric_Breakpoint_Placement_Switch_Full_Gate_Case_Manifest.tsv) 918 rows `d714a52e4f3c7716dd08ea40258ad04fea0c93ecc998b77aa0eab60a77846d13`, membership 999; RA-217 §7 outcome table (a3-coverage identical; baseline hash may change, `/count` identical; later counts and `validationIssues` identical). Mismatch → `M6-CP3-TB92-P13-A3-METRIC-BREAKPOINT-PLACEMENT-SWITCH-FULL-GATE-REV`; infrastructure → `M6-CP3-TB92A-P13-A3-METRIC-BREAKPOINT-PLACEMENT-SWITCH-ORCH` [verified TB92 report](.agents/Directional/M6_Consolidated_Record_Vol_D3_CP3_P13_from_20261109.md#architecture_m6_cp3_tb92_p13_a3_metric_breakpoint_placement_switch_full_gate_execution_report_20261109md): 918/918, 999 membership, 7/7 A3 unchanged, Vase baseline hash registered; 1 PASS/2 expected RED census.
- **Then 64B D5:** COMPLETE by RA-218 (section above).

## EARLIER — RA-216: step 64 (D7) re-entered; exact CB106 + CB107, TB89 + TB90 frozen; placement split to D7b (2026-11-08)

- [x] **RA-216** ([RA-216](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_partition_stable_metric_adversarial_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Partition_Stable_Metric_Adversarial_Review_20261108.md")) re-entered the step-64 [D7 decision](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_partition_stable_metric_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Partition_Stable_Metric_Review_20261108.md").
  - **Stands:** the diagnosis, the ρ = interpolated 1/h density, collinear canonicalization, tie-down and minimum one.
  - **F1:** exact rounding of a sum of square roots cannot be decided by the kernel. The count is now run-wise ⌊2⁶⁴·metric⌋, rounded once (DESIGN §7.4 corrected).
  - **F2:** algebraic inverse breakpoints would be irrational. D7b places by metric across runs and by length within a run.
  - **F3:** placement has no multi-piece consumer yet (curved-disk takes single-piece edge arcs), so the count lands first.
  - **F4:** the framed CP1/CP2 copies stay frozen.
  - **F5:** single-piece counts change where h varies; the digest outcome is pre-registered.
  - **F6:** CB106 is now exact.
  - **F7/F8:** profile storage goes to D7b; the falsifiers are rebound.
- **Step 64 re-sliced (each step independently testable):**
  64.1. [x] **COMPLETE** `M6-CP3-CB106-P13-A3-PARTITION-STABLE-METRIC` — count function and 3 GUARD tests, not wired. [Diff](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB106_P13_A3_Partition_Stable_Count_Exact.diff") `2ee8401442bed8e1df7f5f92de199acc18477df3e7e10ed36e56b4d715afb777`, 382 lines, 7 single-space context lines, numstat `86 0` / `7 0` / `238 0`. Compile only. Mismatch → `M6-CP3-PLAN-P13-A3-PARTITION-STABLE-METRIC-STOP`; infrastructure → `M6-CP3-CB106A-P13-A3-PARTITION-STABLE-METRIC-ORCH`.
  64.2. [x] **COMPLETE / MATCH** `M6-CP3-TB89-P13-A3-PARTITION-STABLE-METRIC-FULL-GATE-EXEC` — [manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB89_P13_A3_Partition_Stable_Count_Full_Gate_Case_Manifest.tsv") 913 rows `8a4a6fef2a8b8b6e3c81ef1aa11de8f71dab883ee2d1d43b653f0ab129811ef8`, membership 994. Verified 913/913, 1,834/1,834 checksums, 7 platform and 7 A3 lines byte-identical to TB88; [Architecture_M6_CP3_TB89_P13_A3_Partition_Stable_Metric_Full_Gate_Execution_Report_20261108.md](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB89_P13_A3_Partition_Stable_Metric_Full_Gate_Execution_Report_20261108.md"). Mismatch → `M6-CP3-TB89-P13-A3-PARTITION-STABLE-METRIC-FULL-GATE-REV`; infrastructure → `M6-CP3-TB89A-P13-A3-PARTITION-STABLE-METRIC-ORCH`.
  64.3. [x] **COMPLETE (compile-only)** `M6-CP3-CB107-P13-A3-PARTITION-STABLE-COUNT-SWITCH` — after TB89 MATCH; the scheduler's objective becomes the D7 count, plus GUARD 914. [Diff](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB107_P13_A3_Partition_Stable_Count_Switch_Exact.diff") `c1caefb973f8157823018dbd6fcb2d4ff2f47bcf79f41d3ef77d0b216ab9aa5f`, 217 lines, 10 single-space context lines, numstat `2 56` / `1 1` / `52 22`, applied on top of CB106. Mismatch → `M6-CP3-PLAN-P13-A3-PARTITION-STABLE-COUNT-SWITCH-STOP`; infrastructure → `M6-CP3-CB107A-P13-A3-PARTITION-STABLE-COUNT-SWITCH-ORCH`.
  64.4. [x] **COMPLETE / MATCH** `M6-CP3-TB90-P13-A3-PARTITION-STABLE-COUNT-SWITCH-FULL-GATE-EXEC` — [manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB90_P13_A3_Partition_Stable_Count_Switch_Full_Gate_Case_Manifest.tsv") 914 rows `45dfbb533ed3668f48a0146a3ce6800f57a2221368380c31c8e60a7974c64607`, membership 995. Verified [TB90](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB90_P13_A3_Partition_Stable_Count_Switch_Full_Gate_Execution_Report_20261108.md"): 914/914 PASS, 1,836/1,836 hashes, census 1 PASS/2 registered RED, 9/9 hashes; RA-216 §7 verified: A3 lines identical; census verdicts unchanged; platform tokens through `global-topology-plan` identical; later tokens change only with a changed baseline hash (uniform/annulus `/count` and `validationIssues` identical). Mismatch → `M6-CP3-TB90-P13-A3-PARTITION-STABLE-COUNT-SWITCH-FULL-GATE-REV`; infrastructure → `M6-CP3-TB90A-P13-A3-PARTITION-STABLE-COUNT-SWITCH-ORCH`.
  64.5. [x] **COMPLETE** Review (runtime-free) `M6-CP3-DEFN-P13-A3-METRIC-BREAKPOINT-PLACEMENT` (D7b): [definition](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_metric_breakpoint_placement_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Metric_Breakpoint_Placement_Review_20261108.md"), re-entered by RA-217 (section above): CB108 → TB91 → CB109 → TB92 (64.6–64.9). It must precede 64B.
- Then 64B D5 (its consumer accepts multi-piece spans) → 64C/64D D4 → 65A–65D → 66+, per the table below.

## EARLIER — TB88 verified; D7 definition (re-entered by RA-216) (2026-11-08)

- [x] **TB88 COMPLETE / MATCH:** [verified report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB88_P13_A3_Observed_Route_Orientation_Full_Gate_Execution_Report_20261108.md"); 910/910 gate, membership 991, 1,828/1,828 hashes; GUARD 909/910 PASS. Census 1 PASS / 2 expected RED, 9/9 hashes, 7/7 platform + 7/7 A3 lines identical to TB86. No CP3/selector497 or direct production promotion.
- [x] **TB87-REV** [decision](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb87_rev_p13_a3_observed_route_orientation_adjudication_20261108md "moved: Architecture_M6_CP3_TB87_REV_P13_A3_Observed_Route_Orientation_Adjudication_20261108.md"): observed orientation must use `CanonicalRoute::oriented_steps()`, not canonical storage `steps()`. 32 matching rim indices in both row orders, 64 failures, no producer sign violation shown. Frozen exact test-only [CB105 diff](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB87_REV_P13_A3_Observed_Route_Oracle_Exact.diff"), [CB105 compile record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB105_P13_A3_Observed_Route_Orientation_Oracle_Code_Build_Record_20261108.md"), and separate TB88; no review-time or CB105 runtime. No CP3 promotion.

**Re-audit findings (source/design):** the stored single-step `CanonicalRoute` sign is always `-1` under current lexical normalization; the 64 TB87 mismatches do not prove any producer sign. `oriented_steps()` was verified by TB88 GUARD 910 (both face-row orders). Factory validation accepts sign-consistent wrong spans/paired ordinal-sign reversal without A3 schedule binding (D9c), and receipt digests do not prove A3 consumption (D8); uniform/annulus D4 and partition D7 vs chain D5 remain separate production gaps. None is a new accepted-green regression. CB105 compiled the exact oracle correction without executing it. TB88 is COMPLETE/MATCH; the next turn is the separate D7 runtime-free definition.

**Post-TB88 implementation sequence — no monolithic assignment:** each row is an independent runtime-free DEFN followed, *after approval*, by a narrow exact CB (compile-only) and an immutable TB (positive, tamper, row-invariance, accepted-prefix-preserving) before the next row.

| Order | Review-definition owner | Separate proof obligation |
|---|---|---|
| 64 D7 | `M6-CP3-DEFN-P13-A3-PARTITION-STABLE-METRIC` (COMPLETE, RA-216) → CB106 → TB89 → CB107 → TB90 | Same geometric path across different piece splits → same count |
| 64.5 D7b | `M6-CP3-DEFN-P13-A3-METRIC-BREAKPOINT-PLACEMENT` (COMPLETE, RA-217) → CB108 → TB91 → CB109 → TB92 | Same path → same breakpoint points; single-piece spans unchanged |
| 64B D5 | `M6-CP3-DEFN-P13-A3-MANDATORY-CHAIN-SCHEDULING` (COMPLETE, RA-218) → CB110 → TB93; 64B.3 switch DEFN (COMPLETE, RA-219) → CB111 → TB94 → CB112 → TB95; 64B.8 `M6-CP3-DEFN-P13-A3-BOUNDARY-CHAIN-CONSUMPTION` (COMPLETE, RA-220/RA-221) → CB113 → TB96 → CB116 → TB97; 64B.13 `M6-CP3-DEFN-P13-A3-DISC-CORNER-STOPS` (COMPLETE, RA-224) → CB119 → TB100 → CB120 → TB101; production switch O36 (unscheduled) | Chain topology, original-arc lineage, positivity, exact coverage |
| 64C D4 | `M6-CP3-DEFN-P13-A3-UNIFORM-PLAN-CONSUMPTION` (COMPLETE, RA-222) → CB117 → TB98; switch with O36 | Uniform A3 coverage or typed decline; omission falsifier |
| 64D D4 | `M6-CP3-DEFN-P13-A3-ANNULUS-PLAN-CONSUMPTION` | Annulus periodic/cut coverage and orientation falsifier |
| 65A D9c | `M6-CP3-DEFN-P13-A3-BOUNDARY-SPAN-CARRIER-BINDING` | Factory rejects wrong span/carrier and paired sign/ordinal tamper; absent physical rim remains legal |
| 65B D9 | `M6-CP3-DEFN-P13-A2B-RECIPROCAL-TRACE-INTERVALS` | Exact cross-region reciprocal trace identity and tamper |
| 65C A4 | `M6-CP3-DEFN-P13-A4-DISC-DOMAIN-CONSTRUCTION` | Three Vase A2b discs, independent domain construction; no fill/dispatch |
| 65D D8 | `M6-CP3-DEFN-P13-A3-CONSUMPTION-RECEIPT-VALIDATION` | Receipt reflects actual accepted schedule consumption |
| 66+ | Corners/D6 → fill → dispatch | Distinct DEFN/CB/TB each, D6 user decision pending |

The previous combined 64/64A/65 entries below are *historical umbrellas only*; this table supersedes their bundled implementation scopes. [Decision and falsifiers](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb87_rev_p13_a3_observed_route_orientation_adjudication_20261108md "moved: Architecture_M6_CP3_TB87_REV_P13_A3_Observed_Route_Orientation_Adjudication_20261108.md#requested-substantive-re-audit--independent-static-source-analysis-2026-11-08").

## EARLIER — RA-215: step 61 re-entered; exact CB104 + TB87 frozen; D9c and D4 owned (2026-11-08)

- [x] **RA-215** ([record](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_recorded_boundary_intervals_adversarial_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Recorded_Boundary_Intervals_Adversarial_Review_20261108.md")) re-entered the step-61 D9 decision.
  - **Stands:** the producer/factory contract (single-sided rim interval, absent rim interval legal at the factory, HardRail presence unchanged) and the reader census.
  - **F1:** the rectangular hard-rail fixture *is* a curved-disk A3 rim witness. Under A3, the uniform and annulus producers decline regions that touch rails.
  - **F2:** CB104 asked the implementation agent to design a test. It is now an exact patch.
  - **F3:** no "source attachment" check exists. It becomes a test oracle, and the factory side is D9c (scoped step 65A).
  - **F4:** a cross-region rim cannot be constructed; that falsifier moves to reciprocal-trace step 65B.
  - **F5:** digest expectations are pinned: all 7 lines unchanged.
  - **F6:** a physical hard edge is now accepted.
  - **F7:** the dropped comment facts are restored.
  - **F8:** D4 is split into 64C uniform and 64D annulus (old 64A bundle superseded).
- The active step list (59–66) follows; TB87 is COMPLETE / MISMATCH and routes to the independent Review before step 64.

## Historical checkpoint STEP LIST (59–66) — RA-214 slices, realigned by RA-215 and RA-216 (2026-11-08)

- [x] **RA-214** ([record](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a4_a2b_disc_producer_runtime_free_resolution_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A4_A2b_Disc_Producer_Runtime_Free_Resolution_20261108.md")) resumed the `BLOCKED` step 58.
  - **Block:** valid. `REVIEW_TURN_POLICY.md` §4.3 makes Reviews and DEFNs runtime-free. RA-213 §4 (a prototype and gate measurement inside a Review) is withdrawn, and the "Claude, scratch build" label is suspended on steps 44, 44A, 44B and 44C.
  - **Earlier attempt:** F1 is confirmed and widened (D7). The trace-arm pole witness is rejected. The exporter is withdrawn.
  - **D7:** the A3 count `round(√(m·Σλ²))` and the piece-index breakpoints depend on how an arc is split, so face-crossing arcs (Vase's traces) are inflated and clustered.
  - **D8:** the conformity receipt is minted before any producer runs, yet says "consumed".
  - **D9:** intervals are allowed only on HardRail and PeriodicCut edges. Curved-disk consumes rim breakpoints without recording them, and there is no plan-trace edge kind.
  - **D6:** expected D1 recommended (one rim corner per disc). **User approval pending.**
  - **D5:** sequenced after D7.
- [x] Step 58 complete (runtime-free).
  59. [x] **COMPLETE `M6-CP3-CB103-P13-A3-SPAN-COVERAGE-RECEIPT`** (compile only; [record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB103_P13_A3_Span_Coverage_Receipt_Code_Build_Record_20261108.md")).
     - Patch: [diff](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB103_P13_A3_Span_Coverage_Receipt.diff"), `0982bd4ae02d98c876ee42c53b19b7f9452cc90708db991d9ee415609db531ec`, 292 lines, keep its 8 single-space context lines.
     - Numstat: `8 0` / `36 1` / `71 0` / `22 0` / `11 0` / `63 0`.
     - Compile only.
     - Routes: mismatch → `M6-CP3-PLAN-P13-A3-SPAN-COVERAGE-RECEIPT-STOP`; infrastructure → `M6-CP3-CB103A-P13-A3-SPAN-COVERAGE-RECEIPT-ORCH`.
  60. [x] **COMPLETE / MATCH `M6-CP3-TB86-P13-A3-SPAN-COVERAGE-FULL-GATE-EXEC`**: [manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB86_P13_A3_Span_Coverage_Full_Gate_Case_Manifest.tsv"), 909 rows, `3573ffbf6cba47592489c34f2177988c1b66871db4cd983577694dbb9dcabe76`, membership 990.
     - Expected: 909/909.
     - Rows 795, 796, 797 and 864 and the census `platform-digest` lines byte-identical to TB85.
     - `a3-coverage`: partial=0, foreign=0, and covered + unrecorded = scheduled; Vase observed=0.
     - [Result report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB86_P13_A3_Span_Coverage_Full_Gate_Execution_Report_20261108.md"): gate 909/909 PASS, membership 990, 1,826/1,826 checksums; 7/7 pinned digests exact, 7/7 A3 records satisfy invariants; census 1 PASS / 2 expected RED, 9/9 hashes; no promotion.
     - Routes were not activated: no mismatch or infrastructure failure.
  61. [x] **COMPLETE Review (runtime-free), re-entered by RA-215** `M6-CP3-DEFN-P13-A3-RECORDED-BOUNDARY-INTERVALS` — [decision](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_A3_Recorded_Boundary_Intervals_Review_20261108.md") (contract and reader census stand) → [RA-215](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_recorded_boundary_intervals_adversarial_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Recorded_Boundary_Intervals_Adversarial_Review_20261108.md"). The core-only patch `916c591a…` is superseded: do not apply it alone.
  62. [x] **COMPLETE Code + Build** `M6-CP3-CB104-P13-A3-RECORDED-BOUNDARY-INTERVALS` (implementation agent, compile only).
     - Patch: [exact diff](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB104_P13_A3_Source_Rim_Intervals_Exact.diff"), `dfacc5cbc535b16b8b387431a4078c3db3120acbee2ab7e2eac71b044364bb0c`, 227 lines, keep its 2 single-space context lines.
     - Numstat: `3 1` / `10 5` / `147 0`. Base: product = CB103 `000752d8…`.
     - Applied exact patch at `b41fbf72…`; [compile run 42484665857](https://github.com/akashskypatel/Directional/actions/runs/42484665857) eight-target GMP/GMPXX PASS, package `13619640763` SHA-256 `0273b89a…`, 28/28 hashes; `runtimeExecution=false`. [CB104 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB104_P13_A3_Source_Rim_Intervals_Code_Build_Record_20261108.md").
     - Routes: mismatch → `M6-CP3-PLAN-P13-A3-RECORDED-BOUNDARY-INTERVALS-STOP`; infrastructure → `M6-CP3-CB104A-P13-A3-RECORDED-BOUNDARY-INTERVALS-ORCH`.
  63. [x] **COMPLETE / MISMATCH TB87** `M6-CP3-TB87-P13-A3-RECORDED-BOUNDARY-INTERVALS-FULL-GATE-EXEC`.
     - Manifest: [manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB87_P13_A3_Source_Rim_Intervals_Full_Gate_Case_Manifest.tsv"), 910 rows, `c435519f6304fdcedb794e45187c8c4645e0bb36d32ec567e7979d292fb245bf`, membership 991, ledger v5 81, census `3af1dc0d…`.
     - Expected: 910/910 (GUARD 909 and 910 PASS). Rows 795/796/797/864 and the 3 census `platform-digest` **and** `a3-coverage` lines are byte-identical to TB86.
     - [Verified TB87 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB87_P13_A3_Source_Rim_Intervals_Full_Gate_Execution_Report_20261108.md"): gate 909/910, GUARD 910 RED at `SurfaceCellsPhase10Tests.cpp:7445` (−1 route step vs +1 interval orientation), 1,828/1,828 checksums; census 1 PASS / 2 expected RED, 9/9 checksums; 7/7 pinned platform and 7/7 A3 lines exact. No repair inside TB. **Activated mismatch route → `M6-CP3-TB87-P13-A3-RECORDED-BOUNDARY-INTERVALS-FULL-GATE-REV` (Review, runtime-free)**; step 64 is deferred until adjudication.
  64. [x] **D7 runtime-free Review definition, re-entered by RA-216** `M6-CP3-DEFN-P13-A3-PARTITION-STABLE-METRIC`: [decision](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_partition_stable_metric_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Partition_Stable_Metric_Review_20261108.md") (diagnosis and density stand) → [RA-216](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_a3_partition_stable_metric_adversarial_review_20261108md "moved: Architecture_M6_CP3_DEFN_P13_A3_Partition_Stable_Metric_Adversarial_Review_20261108.md") (exact run-wise count; placement to D7b).
  64.3–64.9. [x] CB107 **compiled (complete)** → TB90 **COMPLETE / MATCH** → D7b DEFN **COMPLETE (RA-217)** → CB108 **COMPLETE / BUILD GREEN** → TB91 **MATCH** → CB109 **BUILD GREEN** → TB92 **COMPLETE / MATCH**: see the RA-217 section above. The former prose CB108 scope is superseded.
  64A. [ ] **Superseded combined D4 bundle**; separate 64C uniform and 64D annulus, each DEFN/CB/TB, before CP3 promotion.
  65. [ ] **Superseded combined D9c+trace+disc bundle**; separate 65A, 65B and 65C, plus 65D D8, per table above.
  66. [ ] Per-disc boundary and corners (needs D6) → fill (§4.9) → dispatch and honest `Declined` flags (D3). One DEFN → CB → TB each.
  - Parallel: step 44 (P13-e), re-scoped runtime-free when opened. O31 and P13-n1/2/3 are legacy-only and not scheduled.

## EARLIER — RA-213 (its §4 withdrawn by RA-214): Vase producer-path Review re-entered; A4 per A2b disc, not a singularity-capable front; CB102 withdrawn; next Review A2B-DISC-PRODUCER (2026-11-08)

- [x] **RA-213** ([record](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_vase_producer_path_adversarial_review_a2b_disc_construction_20261108md "moved: Architecture_M6_CP3_DEFN_P13_Vase_Producer_Path_Adversarial_Review_A2b_Disc_Construction_20261108.md")) re-entered the runtime-free Vase Review on the Claude scratch build. The veto proof stands; the direction, CB102 and the gate attribution do not.
  - **D1:** measured by probe instead of CB102 plus a TB. Vase has 1 source region (χ=1), 0 hard features, and one singularity (v357, +¼) with 3 ports. Port→region ownership is already a typed field.
  - **D2:** A2b already gives **3 certified singularity-free discs** (145 Mandatory + 3 Trace arcs; A3 187 edges, region sums 70/94/46). The producers construct per source region and use A2b only when one A2b region equals the whole source region.
  - **D3:** with the veto bypassed, curved-disk returns `Rejected InvalidBoundedDiskTransport`, fail-closed, not silent. The veto is what admits the legacy fallback. The `Declined` flags misreport `000`.
  - **D4:** no produced census fixture consumes A3. Boundary edges, A3 vs output: Plane 42 vs 32, MultiFaceSeam 48 vs 32, CloseSheets 96 vs 80; Cylinder's cut arcs are ignored. Validation checks only `HardRail` intervals.
  - **D5:** one Mandatory arc per source boundary edge, so Vase's A3 boundary is 164 edges against about 62 at target (2.6×).
  - **D6:** the field turns −270° against the rim (76 % of rim edges > 15° off). Any pure-quad mesh needs net +3 irregularity, so zero boundary-valence mismatches and singularity-free disc interiors cannot both hold.
- [x] Step 57 re-entered. **CB102 WITHDRAWN.**
  58. [x] ~~Review `M6-CP3-DEFN-P13-A4-A2B-DISC-PRODUCER` (Claude, scratch build)~~ **completed runtime-free by RA-214**; the scope below is withdrawn (RA-214 §1, §7):
     1. Vase success criterion (D6): (i) field-derived boundary-valence targets, (ii) expected tier D1, or (iii) a boundary-aligned field. Recommend one and ask the user before any gate changes.
     2. A2b Mandatory-arc granularity (D5): measure A3 with maximal chains; amend DESIGN §7.4 if adopted.
     3. Scratch prototype of one per-disc A4 on Vase: A2a′ fragment domain, A3 breakpoints with shared trace arcs identical on both sides, port corners, §4.9 fill. Measure every gate.
     4. A4→A3 conformance verification scope (D4), and the typed state of the four produced fixtures.
     5. Freeze exact compile-only slices: conformance check, disc domain, boundary breakpoints, fill plus registration. Each goes to a full-gate TB.
     - **Exit:** slices, or `M6-CP3-PLAN-P13-A4-A2B-DISC-PRODUCER-STOP` with Vase registered at its measured tier.
  - Parallel and unchanged: step 44 (P13-e). O31 and P13-n1/2/3 are legacy-only and not scheduled.

## EARLIER — RA-212: RA-211 re-entered; Vase is on the legacy fallback, relief-seeded and 20× too dense; CB100 revised + CB101 → TB85 (908) → Review Vase producer path (2026-11-08)

- [x] **RA-211 adversarially reviewed by [RA-212](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_side_subdivision_quality_review_legacy_fallback_density_20261108md "moved: Architecture_M6_CP3_DEFN_P13_Side_Subdivision_Quality_Review_Legacy_Fallback_Density_20261108.md")** (Claude scratch track; product sources = CB99):
  - **Stands:** the RA-211 census counts and the `side_halfedges` wrap defect.
  - **Missed density:** metric target mean 0.088; output median edge 0.0043; size P5/P95 0.0035/0.20; 67,750 quads where about 200 would cover Vase at target.
  - **Missed cause:** 1,131 of 1,416 seeds are relief-critical, a mechanism absent from DESIGN (O31). Withholding them in scratch gives 1,184 cells (from 26,817) and the first terminal becomes parity repair (255 odd cells).
  - **Missed producer path:** Vase is the only census fixture on the legacy tracing fallback. The phase front returns NotApplicable with no published reason; Plane, MultiFaceSeam, CloseSheets and Cylinder are produced by it. RA-211's fixture-digest falsifiers were therefore vacuous.
  - **Mis-owned n2:** `turns` has no behavioural consumer. All reflex-corner bad quads come from boundary-only backends; the owner is completion's patch model.
  - **Missed second writer:** parity repair inserted 121 breakpoints on hard rails and 35 on singularity-support edges (DESIGN §7.4).
  - **Missed metric artifact:** `normalP95` 121.56° came from the first-triangle normal (whole-quad normal: 3.74°).
  - **Wrong reference in CB100:** it used the source normal; the validator uses the quad's own normal. Its inverted-quad angles and warpage were wrong.
- **RA-212 sequence:** steps 54–56 for the implementation agent, one turn each, in order; then Review step 57.
  54. [x] **COMPLETE `M6-CP3-CB100-P13-EVALUATOR-CONCAVE-QUAD-METRICS`** (CB, compile only; RA-212.4; **revised**, supersedes `d55589c7…`):
     - Precheck: `git diff --quiet 553932b04fb433b560e24c59d23751f70f7f2c3e HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB100_P13_Evaluator_Concave_Quad_Metrics.diff`:
       - SHA-256 `8c11fb8541b5dc799f66a5ac8ea325b1e7045b8b50b93ecc6f8689ec92e947a7`, 114 lines; keep its 4 single-space context lines;
       - `29 2` `src/geometry/SurfaceMeshOptimizer.cpp` → `a0f816b3bc96050ab2c7a68189001e88d22b2a56335befb4e4893b3d456107c0`;
       - `39 0` `tests/SurfaceMeshOptimizerPhase21Tests.cpp` → `6104b59ba09a74045b5b9b4ba3a8c811b8424addc36da338bbab8bb0374537fe`.
     - [CB100 compile-only record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB100_P13_Evaluator_Concave_Quad_Metrics_Code_Build_Record_20261108.md"): source `5d8ad72c…`, [run 42441672881](https://github.com/akashskypatel/Directional/actions/runs/42441672881), immutable artifact `13601404996`, GMP/GMPXX, no runtime. Mismatch/infra routes did not fire.
  55. [x] **COMPLETE `M6-CP3-CB101-P13-EVALUATOR-QUAD-NORMAL-OWN-PLANE`** (CB, compile only; RA-212.5; precheck the CB100 results):
     - Patch `.agents/Directional/Architecture_M6_CP3_CB101_P13_Evaluator_Quad_Normal_Own_Plane.diff`:
       - SHA-256 `9b42498d9e3615488c9007499aea590c195d472b66e519c67d5ff124190155f1`, 56 lines; keep its 1 single-space context line;
       - `2 2` `src/geometry/SurfaceMeshOptimizer.cpp` → `ac441cd36be7bec02903f5c35baa85ba0f171022012457b892f99c3707793384`;
       - `23 0` `tests/SurfaceMeshOptimizerPhase21Tests.cpp` → `0362e0bd636e89543d403812c39cc96602e0fb05cb642c8c1f7366f333e0dfba`.
     - [CB101 code/build record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB101_P13_Evaluator_Quad_Normal_Own_Plane_Code_Build_Record_20261108.md"): verified exact postimages, applied source `23e35798abf0eb3584509c564166ccd97c41cc21`, [GMP compile 42443381491](https://github.com/akashskypatel/Directional/actions/runs/42443381491) and immutable package `13602662424`, `runtimeExecution=false`. New Phase21 test source compiled but not run; no acceptance promotion.
     - Mismatch → `M6-CP3-PLAN-P13-EVALUATOR-QUAD-NORMAL-OWN-PLANE-STOP`; infrastructure → `M6-CP3-CB101A-P13-EVALUATOR-QUAD-NORMAL-OWN-PLANE-ORCH`.
  56. [x] **COMPLETE / MATCH `M6-CP3-TB85-P13-CONCAVE-QUALITY-METRICS-FULL-GATE-EXEC`** (TB-EXEC; RA-212.7; [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB85_P13_Concave_Quality_Metrics_Full_Gate_Execution_Report_20261108.md")):
     - Gate: [908-row manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB85_P13_Concave_Quality_Metrics_Full_Gate_Case_Manifest.tsv") `ec088eb1121a5846605a4bb3675657b68477c88513c28795350369c03bb9f999`; ledger v5; **908/908**, membership 989.
     - **Pinned:** gate rows 795/796/797/864 and census Cylinder, BunnyRandom and Vase digests byte-identical to TB84; Vase terminal `AggregateCompletionValidationFailure`.
     - Mismatch → `M6-CP3-TB85-P13-CONCAVE-QUALITY-METRICS-FULL-GATE-REV` (Review, Claude, scratch build); infrastructure → `M6-CP3-TB85A-P13-CONCAVE-QUALITY-METRICS-ORCH`.
     - **Observed:** [gate 42444755166](https://github.com/akashskypatel/Directional/actions/runs/42444755166) 908/908 PASS, membership 989, 1,824/1,824 hashes; 4/4 pinned TB84 gate digests exact. [Census 42444788841](https://github.com/akashskypatel/Directional/actions/runs/42444788841) Cylinder PASS, BunnyRandom P13-e and Vase P13-n expected RED, 9/9 hashes; 3/3 platform digests exact. No runtime remediation or promotion.
  57. [x] **Review decision `M6-CP3-DEFN-P13-VASE-PRODUCER-PATH`** (Claude, scratch build; RA-212.3; TB85 MATCH prerequisite met):
     - publish why each A4 phase-front producer (uniform, periodic annulus, curved bounded disk) returns NotApplicable for Vase's regions, with a narrow diagnostic CB if the reason is not retained;
     - decide between extending A4 coverage (DESIGN-conformant) and keeping the fallback for P13. If the fallback is kept: fix seeding density first (relief seeds, O31); re-census at target density, where parity repair failing is the first terminal; forbid rail writes by parity repair; then take up n1/n2/n3 only as they recur;
     - attribute every failing Vase gate: field P95 36.4, size, angle, warpage, aspect, SJ, nonConvex, boundary valence 248, singularity valence 1;
     - falsifiers must run on the legacy path (Vase or legacy unit fixtures), not only on phase-front fixtures.

  58. [—] **WITHDRAWN by RA-213 (D1): CB102 `M6-CP3-CB102-P13-PHASE-FRONT-APPLICABILITY-RECEIPTS`** (Code + Build, compile-only): publish exact per-region typed singularity-port counts, topology class, and first NotApplicable reason for all three phase-front producers. Preserve all runtime dispositions, zero/failing controls and A3 schedule; add a focused negative/positive diagnostic regression but compile it only. [Frozen review, falsifiers and stop rules](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Vase_Phase_Front_Producer_Path_Review_20261108.md"). Separate immutable TB must execute before a behavioral A4 extension.

## EARLIER — RA-211 (partly superseded by RA-212): P13-n census; owners n1–n4; the representation fix is falsified as a standalone landing; CB100 → TB85 → Review P13-n1/n2/n3 (2026-11-08)

- [x] **P13-n REVIEW_BLOCKER resolved by [RA-211](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_side_subdivision_quality_census_adjudication_20261108md "moved: Architecture_M6_CP3_DEFN_P13_Side_Subdivision_Quality_Census_Adjudication_20261108.md")** (Claude scratch track; retained-geometry census; digest byte-identical; product sources = CB99):
  - **Census:** 114,913 sides carry 71,727 side-interior vertices. Only 55 are junctions; the rest are degree-2 representation nodes (46,452 source-edge crossings, 25,008 in-face, the latter including 9,079 parity insertions). Semantic counts would put 114,725 sides at 1. 5,931 cells are odd under raw counts versus 301 under semantic counts.
  - **Attribution of the 26,373 quads with a >170° corner:** representation vertex 90.2% (source-edge 53.2%, parity insertion 25.5%, arc joint 11.5%), reflex L-corner declared +1 8.5%, other 1.3%. All 4,463 valence-2 vertices are representation nodes.
  - **Owners:**
    - **P13-n1:** three count writers (`extract_sides`, parity, `effective_side_counts`) count representation halfedges (DESIGN §6.2, §7.4).
    - **P13-n2:** descriptor turns are hard-coded +1 (3,874 reflex L-corners).
    - **P13-n3:** sliver cells (677 with side ratio < 0.01).
    - **P13-n4:** A8 metrics are unsigned and use both diagonals (WIP S2).
    - A3 is not consumed on this path.
  - **Latent defect:** `side_halfedges` ignores a side that wraps around index 0.
  - **Falsified:** the n1 prototype (three variants) rejects all of Vase: side-repair offset, an L-hexagon bow-tie, or a sliver plus an asymmetric mark. [Prototype diff](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Representation_Breakpoint_Prototype_FALSIFIED.diff"), **do not apply**.
- **RA-211 sequence:** steps 54–55 for the implementation agent, one turn each, in order; then Review step 56.
  54. [ ] ~~RA-211.5 CB100 `d55589c7…`~~ **SUPERSEDED before application by RA-212.4 (`8c11fb85…`); see the CURRENT section.** Original record:
     - Precheck: `git diff --quiet 553932b04fb433b560e24c59d23751f70f7f2c3e HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB100_P13_Evaluator_Concave_Quad_Metrics.diff`:
       - SHA-256 `d55589c799776ee8449fb4eff6a037a80b228c0d64df6299edc7ab654f9638cb`, 79 lines; keep its 2 single-space context lines;
       - `15 2` `src/geometry/SurfaceMeshOptimizer.cpp` → `8798fa013a9636d5892109c44ab9e50280881176230caa30c18cf1ba913490ec`;
       - `26 0` `tests/SurfaceMeshOptimizerPhase21Tests.cpp` → `6a6d600473fe7300d74b1b414fdac50ee5117a36bc30b6110c526b9e9ece8589`.
     - [CB100 compile-only record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB100_P13_Evaluator_Concave_Quad_Metrics_Code_Build_Record_20261108.md"): source `5d8ad72c…`, [run 42441672881](https://github.com/akashskypatel/Directional/actions/runs/42441672881), immutable artifact `13601404996`, GMP/GMPXX, no runtime. Mismatch/infra routes did not fire.
  55. [ ] ~~RA-211.6 TB85 907 rows `6ee84959…`~~ **SUPERSEDED by RA-212.7 (908 rows `ec088eb1…`).** Original record:
     - Gate: [907-row manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB85_P13_Concave_Quality_Metrics_Full_Gate_Case_Manifest.tsv") `6ee8495981ae5f8fe3475ae6593c9063030c36bd76b6ceed50a5fded6cd0afbd`; ledger v5; **907/907**, membership 988.
     - **Pinned:** gate rows 795/796/797/864 and census Cylinder, BunnyRandom and Vase digests byte-identical to TB84; Vase terminal `AggregateCompletionValidationFailure`.
     - Mismatch → `M6-CP3-TB85-P13-CONCAVE-QUALITY-METRICS-FULL-GATE-REV` (Review, Claude, scratch build); infrastructure → `M6-CP3-TB85A-P13-CONCAVE-QUALITY-METRICS-ORCH`.
  56. [x] ~~Review `M6-CP3-DEFN-P13-SEMANTIC-PATCH-BOUNDARY`~~ **WITHDRAWN by RA-212.3** (measured on a noise-seeded layout 20× denser than target; the fixture falsifiers were vacuous). Original record:
     - one combined prototype in which Vase completes with no `PatchCompletionRejected` and the census improves;
     - then narrow exact CBs: representation flag and writer without consumers; wrap-correct side attribution; reflex turns (or the upstream strand fix); semantic counts in all three writers;
     - falsifiers: five fixture digests identical; a two-triangle unit test {1,2,2,1} → {1,1,1,1}; Vase valence-2 and >170° counts fall.

## EARLIER — RA-210: P13-l2 resolved; Vase residue is three contact predicates; CB97 → CB98 → CB99 → TB84; P13-n next (2026-11-06)

- [x] **P13-l2 REVIEW_BLOCKER resolved by [RA-210](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_stitch_overlap_provenance_probe_adjudication_20261106md "moved: Architecture_M6_CP3_DEFN_P13_Stitch_Overlap_Provenance_Probe_Adjudication_20261106.md")** (Claude scratch track; Review scratch probes are a Review duty):
  - **Provenance:** the retained-geometry probe has a digest byte-identical to the baseline. Node 9679 is a degree-2 source-edge crossing of layout trace 966; 36055 is the 966×459 crossing 9e-8 away. Both traces are ordinary layout support: no rail, not mandatory, not redundant.
  - **Owners of the 4 strict issues:**
    - validator length units (342 false contact pairs; faces 55/15372 are 5.7e-5 apart);
    - validator concave-quad fan (49);
    - completion accepting a corner on its own opposite edge (quads 21286 and 41746, the 3 T-junctions).
    - **RA-208/209's "1 overlap" was a false positive.**
  - **Scratch verification:** gate 905/906 (only O16); 5 fixtures identical; Vase `validationIssues=0`, failing only calibrated quality gates; all three new tests fail on legacy.
  - **Trajectory (P13-n):** 26,323 of 67,750 Vase quads (39%) have a >170° corner, and 4,543 vertices have valence 2, at source-edge-crossing side subdivisions, which DESIGN A3 assigns to the conformity plan.
- **RA-210 sequence:** steps 49–52, one turn each, in order, implementation agent; then Review step 53.
  49. [x] **COMPLETE `M6-CP3-CB97-P13-VALIDATOR-CONTACT-LENGTH-UNITS`** (CB, compile only; RA-210.5):
     - Precheck: `git diff --quiet 11c8172ad467c6dc865f2f3352e75b78f5469a2b HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB97_P13_Validator_Contact_Length_Units.diff`:
       - SHA-256 `84b8414fb58df6dfb90b5e425d15c26aac0ccaa73b4ffbf31dbf9dbc38737071`, 114 lines; keep its 5 single-space context lines;
       - `3 0` validator header → `7f3ae0db30873e88dceeecb82d24f44707d0a549dfea2a8f6dab753d473f425f`;
       - `18 9` validator source → `c71a205405b20f7cd9a2c80f13b30efaf8ebfc31fed42622b81108ac07090e01`;
       - `30 0` Phase22 tests → `627eb08676a932ea86c42a2f5ce2e9c2b5b3a7cdc9caad41ddee0b8993d01f8b`.
     - Mismatch → `M6-CP3-PLAN-P13-VALIDATOR-CONTACT-LENGTH-UNITS-STOP`; infrastructure → `M6-CP3-CB97A-P13-VALIDATOR-CONTACT-LENGTH-UNITS-ORCH`.
     - [CB97 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB97_P13_Validator_Contact_Length_Units_Code_Build_Record_20261107.md"): exact code patch applied at `9f38d2190e1ef937eb3ad7760d501ee95bc4be8b`; [compile 42417902802](https://github.com/akashskypatel/Directional/actions/runs/42417902802) PASS (8/8 targets; exit 0), package `13592317057`, `runtimeExecution=false`. No TB executed.
  50. [x] **COMPLETE `M6-CP3-CB98-P13-VALIDATOR-CONCAVE-QUAD-TRIANGLES`** (CB; precheck the CB97 results):
     - Patch `.agents/Directional/Architecture_M6_CP3_CB98_P13_Validator_Concave_Quad_Triangles.diff`:
       - SHA-256 `14986e38261eb46796262b262801bcf9c5dd255344c918f10867224510b7ce6a`, 113 lines; keep its 4 single-space context lines;
       - results `3b31cb35…` (header), `55360202…` (source), `a02f6a79…` (tests).
     - Mismatch → `M6-CP3-PLAN-P13-VALIDATOR-CONCAVE-QUAD-TRIANGLES-STOP`.
     - [CB98 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB98_P13_Validator_Concave_Quad_Triangles_Code_Build_Record_20261107.md"): exact source `e54d93a5b721c1ba4026629bf0db7a03c7d7a100`, eight-target GMP compile [run 42421455569](https://github.com/akashskypatel/Directional/actions/runs/42421455569), immutable package `13593607294`, `runtimeExecution=false`. No TB executed.
  51. [x] **COMPLETE `M6-CP3-CB99-P13-COMPLETION-CORNER-ON-OPPOSITE-EDGE`** (CB; precheck the CB98 results):
     - Patch `.agents/Directional/Architecture_M6_CP3_CB99_P13_Completion_Corner_On_Opposite_Edge.diff`:
       - SHA-256 `92c67e63bbbeabb7504e349c8f48637c3b26aee39e36423fbeee0a1e2d45dcbe`, 344 lines; keep its 14 single-space context lines;
       - numstat `11 4` / `7 0` / `4 0` / `42 15` / `14 10` / `41 0`; results in RA-210.5.
     - Mismatch → `M6-CP3-PLAN-P13-COMPLETION-CORNER-ON-OPPOSITE-EDGE-STOP`.
     - [CB99 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB99_P13_Completion_Corner_On_Opposite_Edge_Code_Build_Record_20261107.md"): exact source `553932b04fb433b560e24c59d23751f70f7f2c3e`, GMP compile [run 42425406875](https://github.com/akashskypatel/Directional/actions/runs/42425406875), immutable package `13595960339`, `runtimeExecution=false`; no TB executed.
  52. [x] **COMPLETE / MATCH `M6-CP3-TB84-P13-CONTACT-PREDICATES-FULL-GATE-EXEC`** (TB-EXEC; RA-210.6):
     - Gate: [906-row manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB84_P13_Contact_Predicates_Full_Gate_Case_Manifest.tsv") `09eff7ed146ef39836706f4d87ae8e9309e35ab16787b6d1e8c3f39314a0b7ff`; ledger v5; **906/906**, membership 987.
     - **Pinned:** gate rows 795/796/797/864, census Cylinder and BunnyRandom byte-identical to TB83; Vase through `simplification`.
     - **Registered (macOS-observed):** Vase `validationIssues=0`, terminal `AggregateCompletionValidationFailure`.
     - Mismatch → `M6-CP3-TB84-P13-CONTACT-PREDICATES-FULL-GATE-REV` (Review, Claude, scratch build); infrastructure → `M6-CP3-TB84A-P13-CONTACT-PREDICATES-ORCH`.
     - **Observed:** [TB84 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB84_P13_Contact_Predicates_Full_Gate_Execution_Report_20261108.md") — gate 906/906 PASS, membership 987, 1,820/1,820 hashes, three census cases (Cylinder PASS, BunnyRandom/Vase registered RED), 9/9 hashes; Vase `validationIssues=0`, `AggregateCompletionValidationFailure`. Stable 66/17/49, debt 1, CP2 491/491 unchanged.
  53. [x] **Review COMPLETE `M6-CP3-DEFN-P13-SIDE-SUBDIVISION-QUALITY`** (P13-n; RA-211 above; Claude, scratch build; RA-210.4):
     - exact per-patch counts of degree-2 source-edge side nodes and flat corners;
     - check that the warpage, normal and Jacobian metrics handle concave quads;
     - owner: A3 conformity plan vs completion interior-vertex patterns;
     - exact patches only after measurement.

## EARLIER — RA-209: remove the orientation pass; own-plane embedding predicate in validator and completion; CB93 → CB94 → CB95 → CB96 → TB83 (2026-11-05)

- [x] **RA-208 reviewed by [RA-209](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_completed_mesh_orientation_review_single_writer_own_plane_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Completed_Mesh_Orientation_Review_Single_Writer_Own_Plane_20261105.md")** (adversarial re-entry; scratch build):
  - **Stands:** the pre/post census and CB93's whole-quad predicate (applied at `e96e98806`).
  - **Defects in RA-208 (mine):**
    - **It repaired a second writer instead of removing it.** `orient_quads_to_source_normals` rewrites completion's product (DESIGN §3, item 4, M2), and flips 0 pipeline quads across the gate and census once CB93 is applied.
    - **CB94 adopted completion's axis projection,** which accepts 17 genuinely twisted Vase quads (12 bow-ties in both planes, dihedral up to 178.7°).
    - **"35,416 → 4" relied on that blind spot.**
  - **Realigned:**
    - CB94 removes the pass and its test;
    - CB95 makes the validator project orthogonally onto the quad's own plane (Vase twisted witness 65858);
    - CB96 gives completion the same definition. The 17 patches take other variants, and completion still makes 67,750 quads.
  - **Final scratch:** gate 902/903 (only O16); gate digests unchanged; Vase 4 genuine issues and 0 FlippedFace; both new tests fail on legacy.

- [x] **P13-l Review block resolved and the Review completed by [RA-208](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_completed_mesh_orientation_probe_adjudication_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Completed_Mesh_Orientation_Probe_Adjudication_20261105.md")** (Claude scratch track). The ChatGPT [WIP](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Completed_Mesh_Orientation_Review_WIP_20261105.md") had blocked on runtime; Review scratch probes are a duty (RA-203.1), so no policy change.
  - **Measured on CB92 Vase**, using the existing rejected-result snapshots:
    - completion's stitched output has **0** same-direction edges and **0** quads inverted against the source;
    - `orient_quads_to_source_normals` reverses **7,630 correct quads** on their first-triangle normal, giving 27,597 introduced conflicts and 35,164 FlippedFace;
    - the validator's first-triangle projection flags 447 / 248 local crossings, where completion's whole-polygon test finds **0**.
  - **Exact CB93:** the helper uses the whole-quad Newell normal; the census line gets an issue histogram; a two-quad test.
  - **Exact CB94:** the self-intersection projection uses the Newell normal (invariant to corner order); a degenerate vector area counts as self-intersecting; an 8-order test.
  - **Verified in scratch:** Vase falls from 35,416 issues to **4** (1 global overlap, 3 T-junctions; terminal still `SelfIntersectingFace`). 903-row gate 902/903 (only O16). Gate-fixture digests unchanged. Both tests fail on legacy.
  - **P13-l2** (the 4 residual issues) goes to the Review.

- [x] **TB82 artifact-only full gate and census COMPLETE / MATCH:** [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB82_P13_Source_Vertex_Fan_Seed_Full_Gate_Execution_Report_20261105.md"); immutable CB92 source `d9921cdd` / artifact `13427203329`. [Gate 42057136562](https://github.com/akashskypatel/Directional/actions/runs/42057136562): 901/901 PASS, membership 982, 1,810/1,810 SHA256SUMS; new GUARD 900–901 PASS. [Census 42057191097](https://github.com/akashskypatel/Directional/actions/runs/42057191097): Cylinder PASS, BunnyRandom expected P13-e RED, Vase expected `SelfIntersectingFace` RED in 204.77 s (189,462 traces, 30,989 strands, 26,817 cells, 67,750 informational quads); 9/9 hashes. Six pinned Linux digests equal TB81; Vase unchanged to `global-conformity-baseline`. No promotion, new stable event or accepted CP2 regression. **Next independent P13-l Review**; O32b–e, O33, O30b, O31, P13-e and adaptive tie residual carried.

- [x] **The O32a seed Review was reviewed by [RA-207](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_row_permutation_seeds_review_fan_seeding_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Row_Permutation_Seeds_Review_Fan_Seeding_20261105.md")** (re-entry; scratch build):
  - **Stands:** vertex seeds were placed by lowest face row and de-duplicated by (face row, barycentrics), so the rail collision depended on row order. Typed-fan placement gives 1,416 seeds (identical digest) and identical trace (189,462) and strand (30,989) counts in four orders. Quads still vary (O32e).
  - **Defects in the O32a Review:**
    - its CB92 was prose, not a patch, and its own spec could STOP;
    - fail-closed on multi-fan vertices drops capability and contradicts the both-sides rail rule;
    - the gate impact was never measured;
    - a four-Vase product test cannot be gated.
  - **Measured:**
    - 0 multi-fan vertex-origin requests in the whole gate (positive control logs 2);
    - 901-row local gate 900/901 (only O16);
    - census for Plane, MultiFaceSeam, CloseSheets, Cylinder and BunnyRandom unchanged; Vase changes from `tracing` on.
  - **Exact CB92:** each unseeded typed fan of a source vertex gets one seed at its minimum canonical chart. Two new GUARD tests, rows 900–901, both fail on legacy. New 901-row manifest, self-check PASS.

- [x] **The TB80 Review was reviewed by [RA-206](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb80_rev_review_final_validation_binding_per_vertex_20261105md "moved: Architecture_M6_CP3_TB80_REV_Review_Final_Validation_Binding_Per_Vertex_20261105.md")** (scratch probes; the TB80 raw artifacts were read):
  - **Stands:** the evidence verification, census MATCH, and the RA-204.9 comparison (CloseSheets equal, so O30a holds in fixed order; O30b open).
  - **Defects in the TB80 Review:**
    - it did not exclude CB90, whose diff cannot reach row 899;
    - its hypothesis, a per-quad bind at the optimizer boundary, was wrong;
    - its CB91 was investigative and conditional, for the implementation agent;
    - it kept a 2.0 s bound that cannot hold on Linux.
  - **Measured:**
    - Row 899's validation is **O(F×Q)**: 1.14 ms per quad at 28,800 faces, 0.30 at 7,200.
    - The validator re-checks the full binding **once per output vertex** (`SourceAuthoritativeMeshValidator.cpp:1186`): 130 / 450 / 1,690 checks for 121 / 441 / 1,681 vertices.
    - Linux runs this section 3.5× macOS. The 2 s bound came from macOS's 0.7 s (RA-202.8, my error).
  - **Exact CB91:** check the binding once; add a thread-local `source_binding_check_count()`; re-specify row 899 as checks ≤ 16 and equal across output sizes, plus a 5 s backstop.
    - Local gate 898/899 (only O16); census 129/129 digests unchanged.
    - The M1 (per-vertex) and M4 (CB88 revert) mutants are killed.
  - **O33 (new):** per-quad O(F) chart-face work at five sites (0.56 ms per quad remaining). It goes to the Review track.

- [x] **RA-204 reviewed by [RA-205](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_smooth_field_portability_review_row_permutation_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Smooth_Field_Portability_Review_Row_Permutation_20261105.md")** (re-entry of `M6-CP3-DEFN-P13-SMOOTH-FIELD-PORTABILITY`; scratch probes):
  - **Stands:** the cross-library cell-order mechanism and CB90. Completion's 7 hash containers are order-safe (sum, or sort then de-duplicate), which RA-204 had not checked.
  - **Corrections to RA-204:**
    - Under DESIGN §10.1, a completed count that changes with the cell schedule *is* a determinism defect. The owner is completion's ownership repair: patch-id tie and bounded budget (`PatchDescriptor.cpp` 3120–3150).
    - CB90's halfedge tie-break is a source-row-derived order, so it is interim for §10.1.
    - "Two draws" overclaims while O30b is open.
  - **O32 (new, CP3-exit):** a consistent source-face row permutation of Vase changes:
    - seeds 1,456 → 1,461;
    - trace segments 192,482 → 192,770 to 193,624;
    - strands 30,989 → 30,998 / 31,008;
    - quads 67,746 → 67,771 to 67,784.

    Counts through `global-conformity-baseline`, the 26,817 arrangement cells and the verdict are invariant. CloseSheets keeps 200 and PASS.
    - First owner: `generate_deterministic_surface_seeds`.
    - Refuted: the `AdaptiveSeedCandidate` face-row tie.
  - **Outcome:** CB90 → TB80 unchanged (steps 38–39). The Review does O32a before P13-l. Pin only permutation-invariant values.

- [x] **O30 Review completed by [RA-204](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_platform_split_review_arrangement_cell_order_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Platform_Split_Review_Arrangement_Cell_Order_20261105.md")** (Claude, scratch builds: FMA off, GCC/libstdc++ field, libc++ randomized ties):
  - **The ChatGPT [O30 Review](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Platform_Split_Digest_Adjudication_20261105.md")** compared the digests correctly. It read the atlas hash as semantic, but the atlas digest hashes exact `effort` bits. It missed CloseSheets' Linux-only arrangement on equal embedding, and froze a 2,404×12 field replay that could not find the cause. Its field branch is withdrawn.
  - **Noise carriers (measured):** under ±1-ULP field perturbations with unchanged output, these hashes change: `field-transport-atlas`, `field-aligned-network`, `surface-cut-graph`, `global-topology-plan`, `global-conformity-baseline`, `tracing`, and `strands` under FMA. RA-203.4's "first differing stage" now means the first that is not a noise carrier. That was my error.
  - **The field is not the cause:** five distinct Vase fields give the same macOS embedding, arrangement and 67,829.
  - **O30a root cause:** `SurfaceArrangement.cpp:6762` sorts cells by a non-injective `cell_cycle_key` and assigns ids in that order. There are 10,891 tied pairs among Vase's 26,817 cells.
    - With randomized ties, one build gives Vase 67,753 / 67,806 / 67,827 / 67,809.
    - With a halfedge tie-break, it gives 67,746 every time, and CloseSheets' arrangement is constant.
    - Local gate with the fix: 898/899 (only O16 row 283).
  - **Open:** O30b (Linux-only Vase embedding `f2fc0cca…`, RA-204.5); **O31** (relief critical points decided by rounding noise, RA-204.6).
  - **Outcome:** exact CB90 → TB80 (steps 38–39). P13-l starts on the post-CB90 state.

- [x] **TB78 Review closed by [RA-203](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb78_rev_p13_platform_split_adjudication_20261104md "moved: Architecture_M6_CP3_TB78_REV_P13_Platform_Split_Adjudication_20261104.md")** (scratch probes on the CB88 tree):
  - **The block.** ChatGPT's [WIP](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB78_REV_P13_Census_Count_Review_WIP_20261104.md") saw a conflict between `REVIEW_TURN_POLICY.md` §4.3 and RA-202.9's "re-run the probe recipe". The fault is RA-202.9's route, which named no track and asked one platform to explain a split between two. Review scratch probes are a duty (RA-166.6 F6, RA-188.1). Linux runtime is a TB. No policy change.
  - **RA-202.9's error.** It pinned 67,829, a macOS-only count, as the Linux expectation.
  - **TB78 matches** on every other line: gate 899/899, membership 980; Cylinder; BunnyRandom P13-e; Vase typed RED; 192,482 traces; 26,817 cells; 268.93 s < 600 s.
  - **The count is O30**, a platform split, not CB85–CB88:
    - their product hunks have no floating-point arithmetic, hashing, sorting or unordered container;
    - the macOS cross-checks show 0 mismatches;
    - Linux and macOS topology agreed through the arrangement in TB71, TB72 and TB78.
  - **Outcome:** exact CB89 (test-only `platform-digest` line per census case) → TB79 (steps 36–37), then the O30 DEFN. The macOS reference is frozen.

- [x] **TB76 independent Review adjudicated:** [decision](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB76_P13_Linux_Vase_Independent_Review_Decision_20261104.md") verified TB76 893/893 ledger/raw hashes, 1794/1794 package hashes, TB75 prefix SHA, census 1 PASS/1 RED/1 ABNORMAL (9/9 hashes). Its successor (diagnostic CB84) is superseded by RA-202.
- [x] **TB76 Review re-adjudicated by [RA-202](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb76_rev_p13_census_path_cost_probe_adjudication_20261104md "moved: Architecture_M6_CP3_TB76_REV_P13_Census_Path_Cost_Probe_Adjudication_20261104.md")** (scratch probes):
  - The Linux Vase timeout owner is **P13-m**: three memory-bound census-path scans plus two Amendment 33 sites. On macOS at HEAD they take:
    - the arrangement T-junction scan, 94.5 s;
    - the selection endpoint-degree recount, 24 s;
    - the bow-tie check, 19.7 s;
    - the per-query binding in `validate_final_surface_mesh`, ≈2 s.
  - FMA is ruled out. TB76's gate rows ran at macOS speed on Linux (median 0.96); only Vase was slower (1.55–2.0× in TB68–TB71).
  - With all four fixes, Vase reaches the same verdict in 108.5 s instead of ≈250 s. Exactness was cross-checked over the gate (16,543 lines, 0 mismatches) and on Vase.
  - Outcome: DESIGN Amendment 34 → exact CB85–CB88 → TB77/TB78 (steps 28–34); O27, O28, O29.
- [x] **WITHDRAWN `M6-CP3-CB84-P13-LINUX-VASE-DIAGNOSTIC-TIMING`:** never applied or compiled. Do not apply the patch kept in its [preservation record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB84_P13_Linux_Vase_Diagnostic_Timing_Work_Preservation_20261104.md").
- [x] **`M6-CP3-CB85-P13-ARRANGEMENT-TJUNCTION-FACE-SCAN`** compile-only: source `a405b59057045b5aaa302abd9553daba3d8b2934`, package `13338458053`. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB85_P13_Arrangement_TJunction_Face_Scan_Code_Build_Record_20261104.md").
- [x] **`M6-CP3-CB86-P13-SELECTION-ENDPOINT-NET-CHANGE`** compile-only: source `0f4c78c433211b0ece549e35cfb0bc975ca02258`, package `13347299644`, eight GMP/GMPXX targets. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB86_P13_Selection_Endpoint_Net_Change_Code_Build_Record_20261104.md").
- [x] **`M6-CP3-TB77-P13-PRE-ASSEMBLY-COST-FULL-GATE-EXEC` COMPLETE** — [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB77_P13_Pre_Assembly_Cost_Full_Gate_Execution_Report_20261104.md"), gate 896/896 PASS, membership 977 and 81 deferred (1,800/1,800 hashes); census Cylinder PASS, BunnyRandom RED, Vase ABNORMAL; MATCH.
- [x] **`M6-CP3-TB78-P13-CENSUS-PATH-COST-FULL-GATE-EXEC` execution COMPLETE / registered outcome MISMATCH:** [TB78 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB78_P13_Census_Path_Cost_Full_Gate_Execution_Report_20261104.md"); immutable CB88 gate [41906228679](https://github.com/akashskypatel/Directional/actions/runs/41906228679) **899/899 PASS**, 81 deferred, membership 980, 1,806/1,806 hashes; census [41906541304](https://github.com/akashskypatel/Directional/actions/runs/41906541304) 1 PASS/2 RED, 9/9 hashes. Vase `SelfIntersectingFace` in 268.93 s, 67,784 completed quads **versus registered 67,829 (−45)**. Accepted CP2 491/491, stable 66/17/49, debt 1 and selector497 unchanged. The Review is closed by RA-203: TB78 COMPLETE, and the count is O30.
- [x] **`M6-CP3-CB88-P13-FINAL-VALIDATION-ROW-LABELS` COMPLETE** — [record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB88_P13_Final_Validation_Row_Labels_Code_Build_Record_20261104.md"), exact source [`6cc50f87`](https://github.com/akashskypatel/Directional/commit/6cc50f878ef829711e16262759afb3367bec2aff), eight-target GMP/GMPXX compile [41902419082](https://github.com/akashskypatel/Directional/actions/runs/41902419082) PASS, package `13358062295` (28/28 hashes), runtimeExecution=false. Next separate turn TB78.
- [x] **`M6-CP3-CB87-P13-BOW-TIE-VERTEX-EDGES` COMPLETE** — [record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB87_P13_Bow_Tie_Vertex_Edges_Code_Build_Record_20261104.md"), exact source [`d02fa6ce7467`](https://github.com/akashskypatel/Directional/commit/d02fa6ce74670ade8fecbcc2b7fd9a1d793b59b2), Linux eight-target GMP/GMPXX compile [run 41897641171](https://github.com/akashskypatel/Directional/actions/runs/41897641171) PASS, artifact `13356343883`; runtimeExecution=false, GUARD rows 897–898 compiled, not executed. Next separate turn `M6-CP3-CB88-P13-FINAL-VALIDATION-ROW-LABELS`.

- [x] **CB80 rail binding once Code + Build:** exact three-file RA-201.4 source commit [`c6420b1f`](https://github.com/akashskypatel/Directional/commit/c6420b1f9a84c423f60a5b96b90d59abb8df80e4); Linux eight-target GMP/GMPXX compile-only [41732653110](https://github.com/akashskypatel/Directional/actions/runs/41732653110) PASS, package artifact `13278380590` (ZIP SHA-256 `64bdcdbe0c6d06e424e66de816db97f99f60910f1b3eae3642702b94dd077ec5`), runtimeExecution=false. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB80_P13_Rail_Binding_Once_Code_Build_Record_20261103.md"). New GUARD rows 887–888 compiled and **passed at TB74**.
- [x] **TB74 full gate and census independently verified:** immutable CB80 package `13278380590`, [gate 41736473382](https://github.com/akashskypatel/Directional/actions/runs/41736473382) **888/888 PASS**, membership 969 (81 deferred), 1784/1784 checksums; [census 41736517063](https://github.com/akashskypatel/Directional/actions/runs/41736517063) Cylinder PASS, BunnyRandom P13-e RED, Vase ABNORMAL timeout 600 s (9/9 hashes), registered outcomes. [Report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB74_P13_Rail_Binding_Once_Full_Gate_Execution_Report_20261103.md"). No new stable event; CP2 491/491, 66/17/49, debt 1 unchanged.
- [x] **CB81 lent projection cache Code + Build:** exact RA-201.6 patch on CB80 at [`39845219`](https://github.com/akashskypatel/Directional/commit/39845219f9560b1bf04288b0c308ece196982d4e); Linux eight-target GMP/GMPXX compile-only [41743413915](https://github.com/akashskypatel/Directional/actions/runs/41743413915) PASS, immutable artifact `13282539328`, `runtimeExecution=false`. GUARD rows 889–890 compiled, not executed. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB81_P13_Lent_Projection_Cache_Code_Build_Record_20261104.md").
- [x] **TB75 full gate and census independently verified:** immutable CB81 artifact `13282539328`, [gate 41748769190](https://github.com/akashskypatel/Directional/actions/runs/41748769190) **890/890 PASS**, membership 971 (81 deferred), 1788/1788 checksums; [census 41748824556](https://github.com/akashskypatel/Directional/actions/runs/41748824556) Cylinder PASS exit 0; BunnyRandom RED exit 1, `InvalidFieldTransportAtlas:field-transport-atlas/SingularityPortClassCountMismatch;sourceVertex=49` (P13-e); Vase ABNORMAL exit 124, `HARNESS_TIMEOUT 600s`, without a completed post-assembly verdict (9/9 hashes), registered outcomes. [Report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB75_P13_Lent_Projection_Cache_Full_Gate_Execution_Report_20261104.md"). No acceptance promotion; CP2 491/491, 66/17/49, debt 1 unchanged.

- [x] **CB77 Code + Build**: exact RA-198.8 patch at [`25713a0c0eb0`](https://github.com/akashskypatel/Directional/commit/25713a0c0eb0979155c6954f86f8fb13417d5463); [Linux compile 41485148422](https://github.com/akashskypatel/Directional/actions/runs/41485148422) eight GMP/GMPXX Release/static targets PASS, package `13160673891` (28/28 hashes), runtimeExecution=false. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB77_P13_Needle_Grid_Boundary_Search_Code_Build_Record_20261102.md"). **TB71 COMPLETE:** [gate 41492237758](https://github.com/akashskypatel/Directional/actions/runs/41492237758) 881/881 PASS, membership 962; [census 41492364954](https://github.com/akashskypatel/Directional/actions/runs/41492364954) Cylinder PASS, BunnyRandom P13-e RED, Vase P13-i RED (registered). [Report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB71_P13_Needle_Grid_Full_Gate_Execution_Report_20261102.md"). No selector/CP3 promotion.
- [x] Done (records in `.agents/Directional/`, history in `CHANGELOG.md`): RP-01 closure (RA-174…[RA-179](.agents/Directional/M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md#architecture_m6_cp3_tb53_rev_local_gate_platform_attribution_rp01_closure_20261030md "moved: Architecture_M6_CP3_TB53_REV_Local_Gate_Platform_Attribution_RP01_Closure_20261030.md")) → O15 (RA-180, CB55, TB54, [RA-181](.agents/Directional/M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md#architecture_m6_cp3_tb54_rev_o15_discharge_20261031md "moved: Architecture_M6_CP3_TB54_REV_O15_Discharge_20261031.md")) → row 935 (RA-182, CB56, TB55) → O2 entry gate ([RA-183](.agents/Directional/M6_Consolidated_Record_Vol_C_CP3_Gate_Turns.md#architecture_m6_cp3_defn_o2_no_atlas_entry_gate_20261031md "moved: Architecture_M6_CP3_DEFN_O2_No_Atlas_Entry_Gate_20261031.md"), CB57, TB56) → **DIAG-RETAIN** ([RA-184](.agents/Directional/M6_Consolidated_Record_Vol_A_Definitions_CP1_CP2.md#architecture_m6_defn_diag_retain_a5_a7_snapshots_20261031md "moved: Architecture_M6_DEFN_Diag_Retain_A5_A7_Snapshots_20261031.md"), [RA-185](.agents/Directional/M6_Consolidated_Record_Vol_A_Definitions_CP1_CP2.md#architecture_m6_defn_diag_retain_materialization_display_20261031md "moved: Architecture_M6_DEFN_Diag_Retain_Materialization_Display_20261031.md"), [RA-186](.agents/Directional/M6_Consolidated_Record_Vol_A_Definitions_CP1_CP2.md#architecture_m6_defn_diag_retain_cli_materialization_sidecar_20261031md "moved: Architecture_M6_DEFN_Diag_Retain_CLI_Materialization_Sidecar_20261031.md"), [RA-187](.agents/Directional/M6_Consolidated_Record_Vol_A_Definitions_CP1_CP2.md#architecture_m6_defn_diag_retain_gui_layers_20261031md "moved: Architecture_M6_DEFN_Diag_Retain_GUI_Layers_20261031.md"); CB58–CB61, last source `e1fd0e4b…`). TB57–TB60 ran on macOS arm64 only; the latest, TB60, gave **862/863** on the TB58 manifest (863 rows; only row 283, O16), membership 945. TB59 ran only CLI cases; TB60 is the full-gate TB for both CB60 and CB61 (RA-187.1).
- [x] **Independent Linux TB61 full-gate review of CB58–CB61; owner authorized exact Linux CLI/GUI successor** (user direction, 2026-10-31; handoff step 1):
  - [x] `M6-CB62-DIAG-RETAIN-LINUX-PACKAGE`: no source patch; Linux Release/static GMP/GMPXX eight-target package artifact `13034987618` from `e7c27b0a5f53…` (record: [CB62](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CB62_Diag_Retain_Linux_Package_Code_Build_Record_20261031.md")).
  - [x] `M6-TB61-DIAG-RETAIN-LINUX-FULL-GATE-EXEC`: verified Linux run `41182654107`, CB62 package `13034987618`, source `e7c27b0a…`, TB58 manifest 863, ledger v4 82, **863/863 PASS**, membership 945, row 283 PASS; [TB61 execution report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB61_Diag_Retain_Linux_Full_Gate_Execution_Report_20261031.md"). No new Linux regression; stable accounting unchanged.
  - [x] **`M6-TB61-DIAG-RETAIN-LINUX-FULL-GATE-REV` evidence adjudication:** independent artifact/manifest/log/package audit 863/863; Linux CLI/GUI switches both OFF in CB62. [Review report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB61_Linux_Full_Gate_Independent_Review_20261031.md").
  - [x] **Owner authorization 2026-10-31:** exact next `M6-CB63-DIAG-RETAIN-LINUX-CLI-GUI-COMPILE` selected; [compile plan](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CB63_Linux_CLI_GUI_Compile_Plan_20261031.md") governs Linux CLI+GUI GMP/GMPXX compile evidence. Full-history `review_check.py boundary` and `ledgers` passed on unshallow GitHub run 41200958419.
  - [x] **`M6-CB63-DIAG-RETAIN-LINUX-CLI-GUI-COMPILE`:** Linux Release/static ten-target compile/link, CLI/GUI ON, GMP/GMPXX generated links; source `f6113c4e…`, [run 41202931582](https://github.com/akashskypatel/Directional/actions/runs/41202931582), artifact `13043004468` (30/30 verified); [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CB63_Linux_CLI_GUI_Code_Build_Report_20261031.md"). No runtime.
  - [x] **`M6-TB62-DIAG-RETAIN-LINUX-CLI-GUI-FULL-GATE-EXEC`:** immutable CB63 Linux ten-target package `13043004468` (`f6113c4e…`), [run 41205693716](https://github.com/akashskypatel/Directional/actions/runs/41205693716), result `13046191343`: **863/863 PASS**, 82 DEFERRED, membership945, 1,734/1,734 result hashes, postflight true; 11/11 registered Linux CLI checks and GUI link evidence with no GUI launch, zero rebuild. [TB62 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB62_Linux_CLI_GUI_Full_Gate_Execution_Report_20261031.md"). No new Linux regression; macOS O16 separate.
- [x] **`M6-CP3-DEFN-P13-DESIGN-ACCEPTANCE-MATRIX-PROBE`** (Review/Definition): independently re-audited TB62 863/863 and CB63 30/30; ruled runtime probes cannot execute within a DEFN despite 'probe-capable' handoff; froze separate CB→TB observation without modifying 863-case gate, v4 82 ledger or design acceptance. [P13 decision](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Design_Acceptance_Decision_20261031.md").
- [x] **[RA-188](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_probe_adjudication_20261031md "moved: Architecture_M6_CP3_DEFN_P13_Probe_Adjudication_20261031.md") `M6-CP3-DEFN-P13-PROBE-ADJUDICATION`** (DEFN, Review, scratch probes on current source):
  - It upholds the P13 audit, but the decision planned on stale pre-CB55 dispositions and skipped the Review probes (RA-166.6 F6). Its CB64-REGISTRATION (a 300 s harness edit) and TB63-CYLINDER-FIRST are withdrawn.
  - **P13-a, Cylinder:** PASS in 182 s. 96% of that time is O(F) `matches_source_faces` re-validation inside `SourceChartTransitionGraph::available()`. With the fix it runs in 7.8 s with byte-identical output.
  - **P13-b, Vase:** A4 `BranchContinuationExactMagnitudeExceeded`. The exact width grows about 200 bits per step and fails at step 21. This is the O15c trigger, and it is architectural.
  - **P13-c, BunnyRandom:** A3 `CutTransportDomainIdentityMismatch`. Two tip–tip single-edge barrier arcs cannot be slit under DESIGN Amendment 15.3.
  - The patch probe gate gives 862/863 (only O16 row 283).
- [x] **`M6-CP3-CB64-P13-CHART-BINDING-CACHE`** (CB; implementation agent; Linux).
  - The RA-188.8 exact patch: SHA `fad8986c…`, numstat `7 4` and `2 2`. It caches the build-time source binding in `available()` and adds `detail=` to the design-acceptance `failure_context`.
  - Exact two-file patch committed as `d56d990580163f4fd0ceda4137f7ecd16ceb6027`; Linux eight-target compile [run 41221202501](https://github.com/akashskypatel/Directional/actions/runs/41221202501), artifact `13050072901`, 28/28 checksums, GMP/GMPXX, no runtime. [CB64 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CB64_Chart_Binding_Code_Build_Continuation_20261031.md").
- [x] **`M6-CP3-TB63-P13-CENSUS-FULL-GATE-EXEC`** (TB-EXEC; Linux; [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB63_P13_Census_Full_Gate_Execution_Report_20261031.md")).
  - CB64 immutable artifact `13050072901`, source `d56d9905…`; full [gate run 41224438897](https://github.com/akashskypatel/Directional/actions/runs/41224438897), result `13051413577`, **863/863 PASS** (854 GUARD / 9 POSITIVE), 82 DEFERRED and exact membership 945, 1734/1734 result checksums, 863 per-process logs, postflight true; no rebuild.
  - [Census run 41224395380](https://github.com/akashskypatel/Directional/actions/runs/41224395380), result `13051470763`, **1 PASS / 2 expected RED**: Cylinder PASS, BunnyRandom `CutTransportDomainIdentityMismatch` / `cutChi=-3`, Vase `detail=BranchContinuationExactMagnitudeExceeded`; no new regression. Stable 66/17/49, debt 1 and CP2 491/491 unchanged; selector497/CP3 not promoted.
- [x] **`M6-CP3-DEFN-P13-O15C-CONTINUATION-WIDTH`** (Review) — [RA-189](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_O15C_Continuation_Width_Review_20261031.md") elects versioned exact-predicate dyadic A2a output, not original exact curve equivalence; approves prospective Cylinder 864/81 gate membership only. TB63 remains 863/863 and Vase RED.
- [x] **[RA-190](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_o15c_dyadic_exit_probe_adjudication_20261031md "moved: Architecture_M6_CP3_DEFN_P13_O15C_Dyadic_Exit_Probe_Adjudication_20261031.md") closes `M6-CP3-DEFN-P13-O15C-CONTINUATION-WIDTH`** (Review, scratch probes on current source).
  - The block was procedural. The unmodified `review_check.py boundary` passes on an authentic checkout.
  - RA-189's dyadic choice and Cylinder promotion stand. Its design defects R1–R7 are ruled:
    - Rounding must happen inside the resolver, because four consumers replay it.
    - The endpoint-collapse failure is replaced by the open grid, since exact HEAD arithmetic already makes 12 near-vertex exits on the prescribed sphere.
    - The certificate and receipt obligations are withdrawn.
    - The monolithic CB is replaced by an exact patch.
    - Membership becomes 947.
  - Probes (macOS):
    - 864-row gate: 863/864 (only O16); 74 rounding rows pass.
    - Deferred rows: 81/81 verdicts unchanged.
    - **Vase passes A4**, then fails at completion `SideSubdivisionRepair:InvalidInputIncidence`; uncapped exact arithmetic gives the same result.
  - DESIGN Amendment 24 is rewritten.
- [x] **`M6-CP3-CB65-P13-CANONICAL-DYADIC-TRACE-EXIT`** (CB; implementation agent; Linux).
  - RA-190.8 exact patch, SHA `ed125319…`, numstat `26 1` / `26 2` / `79 0` / `2 1`, on base `d56d9905…`.
  - Linux eight-target compile [run 41253674256](https://github.com/akashskypatel/Directional/actions/runs/41253674256), artifact `13062413347`, source `dbc38661efabdfa051f48f8f71ee3c604841842c`, ZIP `1a2ab39d43742cfa5d3b7b2c09242482ef63712b2efbaf9644a54b83e2b0948b`; no runtime. [CB65 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB65_P13_Canonical_Dyadic_Trace_Exit_Code_Build_Report_20261031.md").
  - Mismatch → `M6-CP3-PLAN-P13-DYADIC-EXIT-STOP`; infrastructure → `M6-CP3-CB65A-P13-DYADIC-EXIT-ORCH`.
- [x] **`M6-CP3-TB64-P13-CANONICAL-DYADIC-FULL-GATE-EXEC`** (TB-EXEC; Linux; [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB64_P13_Canonical_Dyadic_Full_Gate_Execution_Report_20261101.md")).
  - Gate: 866-row manifest `289d887c…` plus ledger v5 `fd433f54…`, pre-registered 866/866, membership 947.
  - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom `CutTransportDomainIdentityMismatch` `cutChi=-3`; Vase `NotProductionReady:completion` with `completion=SideSubdivisionRepair:InvalidInputIncidence`.
  - Mismatch → `M6-CP3-TB64-P13-CANONICAL-DYADIC-FULL-GATE-REV`.
  - Observed: **866/866 PASS**, **947** membership, **1740/1740** checksums; independent census Cylinder PASS, BunnyRandom P13-c RED, Vase P13-d RED at registered signatures, 9/9 checksums; no rebuild, zero unexpected regression. O15c discharged for A2a, stable 66/17/49 unchanged.
- [x] **`M6-CP3-DEFN-P13-SINGLE-EDGE-BARRIER-SLIT`**:
  - [RA-191](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_single_edge_barrier_slit_review_decision_20261101md "moved: Architecture_M6_CP3_DEFN_P13_Single_Edge_Barrier_Slit_Review_Decision_20261101.md") diagnosed the slit.
  - [RA-192](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_slit_cycle_basis_probe_adjudication_20261101md "moved: Architecture_M6_CP3_DEFN_P13_Slit_Cycle_Basis_Probe_Adjudication_20261101.md") probe-adjudicated it. It proves the interior tip–tip edge is the only configuration the face array glues, and replaces RA-191's incidence product and open-ended CB66 with an A1 slit adapter (Amendment 25, rewritten) and an exact patch.
  - Probes: 869-row candidate gate 868/869 (only O16); ledger 81/81 RED in both modes; BunnyRandom reaches P13-e; mutants M1–M3 each caught.
- [x] **`M6-CP3-CB66-P13-SLIT-CYCLE-BASIS`** (CB; implementation agent; Linux workflow runner):
  - Precheck `git diff --quiet dbc38661… HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
  - Apply the RA-192.8 block, SHA-256 `c83fefa2298e8fb5fc1b6ef14a8fe47f46ce5cf92d0acc89f4fd6d7da0c4377c`. Numstat `1 0` / `173 33` / `182 0`; result SHA-256s per RA-192.5.
  - **Completed:** exact 3-path source patch at `911840c195b52ce1800b3ac7ff3ea7380137ad9c`; [eight-target compile run 41265565212](https://github.com/akashskypatel/Directional/actions/runs/41265565212), artifact `13067780359`, 28/28 hashes, GMP/GMPXX, no runtime. [Report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB66_P13_Slit_Cycle_Basis_Code_Build_Report_20261101.md").
- [x] **`M6-CP3-TB65-P13-SLIT-FULL-GATE-EXEC`** (TB-EXEC; Linux; verified CB66 package only):
  - Gate: 869-row manifest `baaef9e7…` plus ledger v5 `fd433f54…`, pre-registered 869/869, membership 950.
  - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom `terminal=InvalidFieldTransportAtlas:field-transport-atlas/SingularityPortClassCountMismatch;sourceVertex=49` with `cutChi=-5`, `cutBoundaryLoops=7`, no `CutTransportDomainIdentityMismatch`; Vase `NotProductionReady:completion` with `completion=SideSubdivisionRepair:InvalidInputIncidence`.
  - **Observed:** Linux 869/869 PASS, membership 950, 1746/1746 result checksums; census Cylinder PASS, BunnyRandom expected P13-e RED, Vase expected P13-d/O18 RED, 9/9 hashes; zero rebuild or unexpected regression. [TB65 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB65_P13_Slit_Full_Gate_Execution_Report_20261101.md"). No TB65-REV/TB65A invoked.
- [x] **`M6-CP3-DEFN-P13-VASE-COMPLETION-INCIDENCE`** (P13-d/O18, Review/Definition):
  - The [static decision](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Vase_Completion_Incidence_Review_Decision_20261101.md") left the producer unproved and froze an open-ended diagnostics CB67.
  - [RA-193](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_vase_arrangement_rotation_probe_adjudication_20261101md "moved: Architecture_M6_CP3_DEFN_P13_Vase_Arrangement_Rotation_Probe_Adjudication_20261101.md") probe-adjudicated it. The arrangement publishes zero cells (`RepeatedNodeCycle`, node 33) because its directed wedges split per face chart (R1) and 72 of 167 multi-ray edge rotations are mirrored (R2); the pipeline ignores that typed failure (R3, O18). Amendment 26 added. The decision's CB67 is withdrawn.
  - Probes: gate 868/869 in both patched states and 870/871 on the clean RA-193 build (only O16); ledger 0/81 PASS in both modes, only Vase changes; with both fixes Vase's arrangement is valid (26,827 cells) and completion exceeds 600 s (P13-f).
  - [RA-194](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_vase_landed_incidence_probe_revert_20261101md "moved: Architecture_M6_CP3_DEFN_P13_Vase_Landed_Incidence_Probe_Revert_20261101.md"): the withdrawn diagnostics CB67 landed anyway as `829a47b2d` (uncompiled). It compiles and keeps verdicts, but it still ends Vase at `completion`, records the symptom `HalfedgeCellOutOfRange` instead of the arrangement's `RepeatedNodeCycle`, and its only test is in the unbuilt historical target, in a file that no longer compiles. Ruled: revert exactly; RA-193's patches are renumbered CB69 and CB70.
- [x] **`M6-CP3-DEFN-P13-COMPLETION-OWNERSHIP-COST`** (P13-f, Review/Definition):
  - The [static decision](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Completion_Ownership_Cost_Review_Decision_20261101.md") named the two validator sites. It ran no probe, left Vase's next failure unnamed, froze an open-ended [CB71 plan](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB71_P13_Completion_Chart_Graph_Reuse_Code_Build_Plan_20261101.md") (API, binding and tests left to the agent), and set TB obligations a TB cannot observe.
  - [RA-195](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_completion_ownership_cost_probe_adjudication_20261101md "moved: Architecture_M6_CP3_DEFN_P13_Completion_Ownership_Cost_Probe_Adjudication_20261101.md") probe-adjudicated it.
    - Graph construction is 93.5 % of Vase's completion CPU, and the per-vertex closure is 83.2 %.
    - With one graph per mesh and one per pass, Vase ends in 138 s at `completion` with `InvalidCompletionQuadEmbedding` (P13-g).
    - Binding is ruled as exact borrowing (Amendment 27), replacing the decision's self-contradictory pointer-identity ban.
    - The plan is replaced by two exact patches; O20 (residual per-call O(F)) is recorded.
  - Probes, production build: gate 872/873 on macOS (only O16 row 283); ledger: only Vase (row 365) changes, TIMEOUT → RED; mutants M1 and M2 are each caught by their own new test.
- [ ] **Turn sequence (implementation agent, Linux workflow runner, one exact patch per turn):**
  1. [x] **COMPLETE `M6-CP3-CB68-P13-REVERT-INCIDENCE-BOUNDARY-PROBE`** (Code; exact revert, no build):
     - Precheck `git diff --quiet 829a47b2d96eb7313e64402c3de666266725ba7e HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-194.6 block, SHA-256 `a6b8cf62c8f9543bfa35766782906dc28c9d6cbe7263d5db0d1cabc1d4174c21`, numstat per RA-194.4.
     - Postcheck verified against exact applied commit [`90fa3a15`](https://github.com/akashskypatel/Directional/commit/90fa3a155930c2683ed0789ef88e9f8f52775437): no source/build/test path differences from CB66 `911840c1…`, package `13067780359`, TB65 869/869. Drive apply [run 41306617232](https://github.com/akashskypatel/Directional/actions/runs/41306617232), no build/runtime; Drive patch retired.
     - Mismatch → `M6-CP3-PLAN-P13-INCIDENCE-PROBE-REVERT-STOP`; infrastructure → `M6-CP3-CB68A-P13-INCIDENCE-PROBE-REVERT-ORCH`.
  2. [x] **COMPLETE `M6-CP3-CB69-P13-ARRANGEMENT-INCIDENCE-TERMINAL`** (CB, compile only; RA-193's "CB67"):
     - Precheck `git diff --quiet 911840c195b52ce1800b3ac7ff3ea7380137ad9c HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-193.10 block, SHA-256 `35727214ac067ac3337ce640ec78fd23a8e92f7f14c444d953053feef7209822`. Numstat `29 1`; result SHA-256 `d478a64c…` (RA-193.5).
     - [CB69 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB69_Arrangement_Incidence_Terminal_Code_Build_Record_20261101.md"): exact RA-193.10 applied at `5b08abe42f91`, compile [run 41310503404](https://github.com/akashskypatel/Directional/actions/runs/41310503404) artifact `13084749209`; GMP/GMPXX eight-target; runtimeExecution=false. Initial dispatcher schema error corrected in v2; no TB acceptance.
     - Mismatch → `M6-CP3-PLAN-P13-ARRANGEMENT-TERMINAL-STOP`; infrastructure → `M6-CP3-CB69A-P13-ARRANGEMENT-TERMINAL-ORCH`.
  3. [x] **COMPLETE `M6-CP3-TB66-P13-ARRANGEMENT-TERMINAL-FULL-GATE-EXEC`** (TB-EXEC): TB65 manifest 869 `baaef9e7…` + ledger v5 `fd433f54…`, pre-registered 869/869, membership 950; census `3af1dc0d…` Cylinder PASS, BunnyRandom unchanged, Vase `terminal=NotProductionReady:arrangement detail=RepeatedNodeCycle`, `arrangementCells=0`, empty `completion=`. Mismatch → `M6-CP3-TB66-P13-ARRANGEMENT-TERMINAL-FULL-GATE-REV`; infrastructure → `M6-CP3-TB66A-P13-ARRANGEMENT-TERMINAL-ORCH`.
     - **Observed:** [gate run 41312768151](https://github.com/akashskypatel/Directional/actions/runs/41312768151), artifact `13086562028`, 869/869 PASS, membership 950, 1746/1746 hashes; [census 41312834931](https://github.com/akashskypatel/Directional/actions/runs/41312834931), artifact `13086079391`, Cylinder PASS, BunnyRandom expected P13-e RED and Vase expected `arrangement/RepeatedNodeCycle` RED, 9/9 hashes. Both immutable/postflight, no unexpected regression. [Report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB66_P13_Arrangement_Terminal_Full_Gate_Execution_Report_20261101.md").
  4. [x] **COMPLETE `M6-CP3-CB70-P13-ARRANGEMENT-WEDGE-ROTATION`** (CB, compile only; RA-193's "CB68"): RA-193.11 block, SHA-256 `e93f5d8c5966f520e4650259a4d836bba1fbfa6ac025d08fe98e49a3065e0f82`, numstat `37 30` / `95 0`, result SHA-256s per RA-193.7. Mismatch → `M6-CP3-PLAN-P13-ARRANGEMENT-WEDGE-STOP`; infrastructure → `M6-CP3-CB70A-P13-ARRANGEMENT-WEDGE-ORCH`.
  5. [x] **COMPLETE `M6-CP3-TB67-P13-ARRANGEMENT-WEDGE-FULL-GATE-EXEC`** (TB-EXEC): manifest 871 `434e6d37…` + ledger v5, pre-registered 871/871, membership 952; census Cylinder PASS, BunnyRandom unchanged, Vase ABNORMAL (600 s harness timeout in completion). Mismatch → `M6-CP3-TB67-P13-ARRANGEMENT-WEDGE-FULL-GATE-REV`; infrastructure → `M6-CP3-TB67A-P13-ARRANGEMENT-WEDGE-ORCH`.
     - **Observed:** [gate run 41318594024](https://github.com/akashskypatel/Directional/actions/runs/41318594024) **871/871 PASS**, 952 membership, 1750/1750 internal hashes; [census run 41318624551](https://github.com/akashskypatel/Directional/actions/runs/41318624551) Cylinder PASS, BunnyRandom P13-e expected RED, Vase expected ABNORMAL after 600 seconds, 9/9 hashes. Both postflight true, zero rebuild or unexpected regression. [TB67 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB67_P13_Arrangement_Wedge_Full_Gate_Execution_Report_20261101.md"). P13-f Review followed (static decision, then RA-195).
  6. [x] **COMPLETE `M6-CP3-CB71-P13-COMPLETION-CHART-GRAPH-REUSE`** (CB, compile only; RA-195.4):
     - Precheck `git diff --quiet 9754500b2058229b7f0a6268838953650690b031 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-195.8 block verbatim plus a trailing newline. Keep its 6 single-space context lines. SHA-256 `8512400fe56c59f35ac3770383890366f35028c47346ba1fdeb04ca5014e5852`.
     - Numstat `14 0` PureQuadCompletion.h / `18 0` SourceChartTransitions.h / `49 9` PureQuadCompletion.cpp / `86 0` PureQuadCompletionPhase18Tests.cpp. Result SHA-256s per RA-195.4.
     - **Observed:** RA-195.8 exact patch committed [`042979f7`](https://github.com/akashskypatel/Directional/commit/042979f7a264dff21de4e3b1af25a1a27fe27c95), only four approved paths; [compile run 41329208274](https://github.com/akashskypatel/Directional/actions/runs/41329208274) eight GMP/GMPXX Release/static targets, immutable artifact `13092069619`, 28/28 hashes, source clean, `runtimeExecution=false`; no runtime. [CB71 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB71_Completion_Chart_Graph_Reuse_Code_Build_Record_20261101.md").
     - Mismatch → `M6-CP3-PLAN-P13-COMPLETION-GRAPH-STOP`; infrastructure → `M6-CP3-CB71A-P13-COMPLETION-GRAPH-ORCH`.
  7. [x] **COMPLETE `M6-CP3-CB72-P13-COMPLETION-PASS-GRAPH`** (CB, compile only; RA-195.5):
     - Precheck: the source differs from `9754500b2…` in exactly CB71's four paths, each at its RA-195.4 result SHA-256.
     - Apply the RA-195.9 block, SHA-256 `514c6d87b7ad47083262b802e7b59da931a9bbeb71e0f3c14af49a6668ff5d6f`. Numstat `6 1` / `10 1` PatchDescriptor.cpp / `17 6` / `58 0`.
     - **Observed:** exact RA-195.9 patch committed [`7b85b450`](https://github.com/akashskypatel/Directional/commit/7b85b450bc98abfb65db511fdcd524eb11f537f8) (four approved source/test paths, all resulting SHA-256 hashes matched). [Linux compile run 41333097065](https://github.com/akashskypatel/Directional/actions/runs/41333097065): 8/8 Release/static GMP/GMPXX targets, artifact `13093439789`, 28/28 packaged checksums, `runtimeExecution=false`, clean source. [CB72 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB72_Completion_Pass_Graph_Code_Build_Record_20261101.md"). No runtime/gate acceptance.
     - Mismatch → `M6-CP3-PLAN-P13-COMPLETION-PASS-GRAPH-STOP`; infrastructure → `M6-CP3-CB72A-P13-COMPLETION-PASS-GRAPH-ORCH`.
  8. [x] **COMPLETE `M6-CP3-TB68-P13-COMPLETION-GRAPH-FULL-GATE-EXEC`** (TB-EXEC; RA-195.6):
     - Gate: manifest 873 `3b6b9f42…` plus ledger v5 `fd433f54…`, pre-registered 873/873, membership 954.
     - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase RED within 600 s** at `NotProductionReady:completion` with `completion=InvalidCompletionQuadEmbedding;…` (the locus is recorded, not registered). A Vase timeout is a mismatch.
     - Mismatch → `M6-CP3-TB68-P13-COMPLETION-GRAPH-FULL-GATE-REV`; infrastructure → `M6-CP3-TB68A-P13-COMPLETION-GRAPH-ORCH`.
     - **Observed:** [gate 41336974483](https://github.com/akashskypatel/Directional/actions/runs/41336974483) 873/873 PASS, membership954, 1754/1754 hashes, 873/873 raw process logs; [census 41337227653](https://github.com/akashskypatel/Directional/actions/runs/41337227653) Cylinder PASS, BunnyRandom P13-e RED, Vase P13-g RED at completion/InvalidCompletionQuadEmbedding in 213.553 s (9/9 hashes); no rebuild or new stable event. [TB68 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB68_P13_Completion_Graph_Full_Gate_Execution_Report_20261101.md"). P13-g Review followed (static decision, then RA-196).
  9. [x] **`M6-CP3-CB73-P13-COMPLETION-EMBEDDING`** (CB, compile only; [RA-196](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_completion_quad_embedding_probe_adjudication_20261101md "moved: Architecture_M6_CP3_DEFN_P13_Completion_Quad_Embedding_Probe_Adjudication_20261101.md").4). The static decision's CB73 scope is superseded. The attempt started at 21:39:52Z under that scope changed only `STATUS`; restart from RA-196.9.
     - Precheck: `git diff --quiet 7b85b450bc98abfb65db511fdcd524eb11f537f8 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-196.9 block verbatim plus a trailing newline, keeping its 5 single-space context lines. SHA-256 `4020fad1d3a16c536504d0a3d58e11522dfd99688111bdc09e77b3a6885fabf1`.
     - Numstat `10 0` PureQuadCompletion.h / `124 63` PureQuadCompletion.cpp / `73 0` PureQuadCompletionPhase18Tests.cpp. Result SHA-256s per RA-196.4.
     - Content: the Amendment 28 source-orientation predicate (`quad_embedding_failure`, `SourceOrientationMismatch`) in the completion validator. Gate rows 874–875.
     - Mismatch → `M6-CP3-PLAN-P13-COMPLETION-EMBEDDING-STOP`; infrastructure → `M6-CP3-CB73A-P13-COMPLETION-EMBEDDING-ORCH`.
     - **Observed:** exact patch applied as `57c24325f539`, [GMP compile](https://github.com/akashskypatel/Directional/actions/runs/41357670136) immutable artifact `13104267023`; see [CB73 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB73_P13_Completion_Embedding_Code_Build_Record_20261101.md"). No tests or runtime executed.
  10. [x] **COMPLETE `M6-CP3-CB74-P13-COMPLETION-QUADRANGULATION-SEARCH`** (CB, compile only; RA-196.5):
     - Precheck: the source differs from `7b85b450…` in exactly CB73's three paths, each at its RA-196.4 result SHA-256.
     - Apply the RA-196.10 block, keeping its 5 single-space context lines. SHA-256 `b2c6a251c915371845d93c05d753cbf7ad5ed92936cf0fa66879d0dd307c7b4b`. Numstat `3 0` / `146 7` / `131 0`.
     - Content: exhaustive forward-rotation search for an embedded boundary-only quadrangulation, plus the typed `NoEmbeddedQuadrangulation`. Gate rows 876–877.
     - Mismatch → `M6-CP3-PLAN-P13-COMPLETION-QUADRANGULATION-STOP`; infrastructure → `M6-CP3-CB74A-P13-COMPLETION-QUADRANGULATION-ORCH`.
     - **Observed:** exact RA-196.10 applied at `4d4ae3ecaa7f`; [GMP/GMPXX eight-target compile](https://github.com/akashskypatel/Directional/actions/runs/41359781910), package `13105515249`, 28/28 checksums; runtimeExecution=false, focused tests compiled, no execution. See [CB74 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB74_P13_Completion_Quadrangulation_Search_Code_Build_Record_20261101.md").
  11. [x] **COMPLETE `M6-CP3-CB75-P13-COMPLETION-TERMINAL-DETAIL`** (CB, compile only; RA-196.6):
     - Precheck: the source differs from `7b85b450…` in exactly the CB73/CB74 paths, each at its RA-196.5 result SHA-256.
     - Apply the RA-196.11 block, keeping its 1 single-space context line. SHA-256 `d1f5652a979c414e53f11f8b62a71f9d528a79428c0067f2b4946ad71844d933`. Numstat `23 0` PatchDescriptor.h / `6 2` RemeshPipeline.cpp / `22 0` PatchDescriptorMilestoneETests.cpp.
     - Content: the completion terminal's detail becomes the typed completion failure kind. Gate row 878.
     - Mismatch → `M6-CP3-PLAN-P13-COMPLETION-TERMINAL-STOP`; infrastructure → `M6-CP3-CB75A-P13-COMPLETION-TERMINAL-ORCH`.
     - **Observed:** exact RA-196.11 source patch at `8656c4fed507`, [GMP/GMPXX eight-target compile](https://github.com/akashskypatel/Directional/actions/runs/41365067300), package `13107147891`, 28/28 SHA-256 checks, no binary execution. [CB75 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB75_P13_Completion_Terminal_Detail_Code_Build_Record_20261102.md"); next separate TB69.
  12. [x] **COMPLETE `M6-CP3-TB69-P13-COMPLETION-EMBEDDING-FULL-GATE-EXEC`** (TB-EXEC; RA-196.7):
     - Gate: manifest 878 `aaaba077…` plus ledger v5 `fd433f54…`, pre-registered 878/878, membership 959.
     - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase RED within 600 s** at `NotProductionReady:completion detail=PatchCompletionRejected` with `completion=InvalidCompletionQuadEmbedding;…;backend=closed-form;…`. The locus is recorded, not registered.
     - A `bounded-combinatorial`/`pattern` backend, `detail=None` or a timeout is a mismatch.
     - Mismatch → `M6-CP3-TB69-P13-COMPLETION-EMBEDDING-FULL-GATE-REV`; infrastructure → `M6-CP3-TB69A-P13-COMPLETION-EMBEDDING-ORCH`. Neither occurred.
     - **Verified:** [TB69 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB69_P13_Completion_Embedding_Full_Gate_Execution_Report_20261102.md"); gate [41367521935](https://github.com/akashskypatel/Directional/actions/runs/41367521935) 878/878 PASS, membership 959, 81 deferred; independent census [41367552244](https://github.com/akashskypatel/Directional/actions/runs/41367552244) Cylinder PASS, BunnyRandom expected P13-e RED, Vase expected P13-h closed-form RED in 256.96 s. No rebuild or CP3 promotion. **Exact next separate Review:** `M6-CP3-DEFN-P13-COMPLETION-GRID-EMBEDDING` (P13-h/P13-i).
  13. [x] **COMPLETE `M6-CP3-CB76-P13-PATCH-BOUNDARY-SIDE-START`** (CB, compile only; [RA-197](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_completion_grid_embedding_probe_adjudication_20261102md "moved: Architecture_M6_CP3_DEFN_P13_Completion_Grid_Embedding_Probe_Adjudication_20261102.md") §4, exact §7; Amendment 29):
     - Precheck `git diff --quiet 8656c4fed5070a467da491b60ead5c8ab1d99dbd HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-197.7 block verbatim (keep its 3 single-space context lines), SHA-256 `5c7918fbd6dea765848ce3bd0272aba336c22952fde398acf5beb4d3ccc6af19`. Numstat `10 0` `src/geometry/PatchDescriptor.cpp` (result `108e5481…`) and `61 0` `tests/PatchDescriptorMilestoneETests.cpp` (result `e1eda480…`).
     - Content: `derive_patch_descriptor` rotates its boundary to side 0's first halfedge; GUARD tests (rows 879–880) `PatchBoundaryStartsAtTheFirstVertexOfSideZero` and `ClosedFormStripRungsJoinOppositeSideVertices`.
     - One eight-target Linux GMP/GMPXX package, `runtimeExecution=false`.
     - Mismatch → `M6-CP3-PLAN-P13-PATCH-SIDE-START-STOP`; infrastructure → `M6-CP3-CB76A-P13-PATCH-SIDE-START-ORCH`.
     - [CB76 build record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB76_P13_Patch_Boundary_Side_Start_Code_Build_Record_20261102.md"): source `f59f92f889fc`, compile 41387260857, package 13115678045, 28/28 hashes, GMP/GMPXX, no execution.
  14. [x] **COMPLETE `M6-CP3-TB70-P13-PATCH-SIDE-START-FULL-GATE-EXEC`** (TB-EXEC; RA-197.5):
     - Gate: manifest 880 `a9f964c8…` (TB69's 878 rows plus 879–880) plus ledger v5 `fd433f54…`, pre-registered 880/880, membership 961.
     - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase RED within 600 s** at `NotProductionReady:completion detail=PatchCompletionRejected` with `completion=InvalidCompletionQuadEmbedding;…;backend=closed-form;…` and a negative (generated) id in `vertices=`. The macOS locus (patch 6095) is recorded, not registered.
     - Mismatch: all-non-negative `vertices=` (a strip still fails), `bounded-combinatorial`/`pattern`, `IncompleteSurfaceCellComplex`, `detail=None` or a timeout.
     - Mismatch → `M6-CP3-TB70-P13-PATCH-SIDE-START-FULL-GATE-REV`; infrastructure → `M6-CP3-TB70A-P13-PATCH-SIDE-START-ORCH`. Neither occurred.
     - **Observed:** [TB70 report](M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB70_P13_Patch_Side_Start_Full_Gate_Execution_Report_20261102.md"); [gate run 41388843062](https://github.com/akashskypatel/Directional/actions/runs/41388843062) 880/880 PASS, membership 961, 1768/1768 hashes; [census run 41388863937](https://github.com/akashskypatel/Directional/actions/runs/41388863937) 9/9 hashes, Cylinder PASS, BunnyRandom P13-e RED vertex49, Vase P13-h2 `closed-form` generated-vertex RED at patch6095 in 258.988 s. Both registered outcomes matched; no rebuild or CP3 promotion. **Exact next separate Review:** `M6-CP3-DEFN-P13-ARRANGEMENT-SLIVER-CELLS`.
  15. [x] **`M6-CP3-CB77-P13-NEEDLE-GRID-BOUNDARY-SEARCH`** (CB, compile only; [RA-198](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_arrangement_sliver_cells_probe_adjudication_20261102md "moved: Architecture_M6_CP3_DEFN_P13_Arrangement_Sliver_Cells_Probe_Adjudication_20261102.md") §4, exact §8; Amendment 30):
     - Precheck `git diff --quiet f59f92f889fc6fe22d689fd7559c024cd09c6c72 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-198.8 block verbatim (no single-space context lines), SHA-256 `673010d4a76f611bc3f7fbedd40306022ac3fa136ee1acea414a45cb415727db`. Numstat `23 0` `src/geometry/PureQuadCompletion.cpp` (result `9eb46a71…`) and `27 0` `tests/PatchDescriptorMilestoneETests.cpp` (result `e6f8b3cc…`).
     - Content: a closed-form grid with generated vertices whose quads do not all embed gives way to `complete_pattern` over the same boundary when that search succeeds. GUARD test (row 881) `BentNeedleGridCompletesByTheBoundarySearch`.
     - One eight-target Linux GMP/GMPXX package, `runtimeExecution=false`.
     - Mismatch → `M6-CP3-PLAN-P13-NEEDLE-GRID-STOP`; infrastructure → `M6-CP3-CB77A-P13-NEEDLE-GRID-ORCH`.
  16. [x] **`M6-CP3-TB71-P13-NEEDLE-GRID-FULL-GATE-EXEC`** (TB-EXEC; RA-198.5):
     - Gate: manifest 881 `f2503dca…` (TB70's 880 rows plus row 881) plus ledger v5 `fd433f54…`, pre-registered 881/881, membership 962.
     - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase RED within 600 s** at `NotProductionReady:completion detail=PatchCompletionRejected` with `completion=IncompleteSurfaceCellComplex;…;reason=side-count-unsupported;…`. The macOS locus (descriptor 23933, cell 26735, `failed=5`) is recorded, not registered.
     - Mismatch: `InvalidCompletionQuadEmbedding` (a needle grid still fails), any other completion code or reason, `detail=None` or a timeout.
     - **Verified:** [TB71 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB71_P13_Needle_Grid_Full_Gate_Execution_Report_20261102.md"); gate 881/881 PASS (871 GUARD + 10 POSITIVE), 962 membership; registered census 1 PASS / 2 RED; no mismatch or infrastructure route. Neither conditional successor activated.
     - Mismatch → `M6-CP3-TB71-P13-NEEDLE-GRID-FULL-GATE-REV`; infrastructure → `M6-CP3-TB71A-P13-NEEDLE-GRID-ORCH`.
  17. [x] **COMPLETE `M6-CP3-CB78-P13-SUPPORT-CHORD-ADMISSION`** (CB, compile only; [RA-199](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_flowrep_selection_probe_adjudication_20261102md "moved: Architecture_M6_CP3_DEFN_P13_FlowRep_Selection_Probe_Adjudication_20261102.md") §4, exact §8; Amendment 31):
     - Precheck `git diff --quiet 25713a0c0eb0979155c6954f86f8fb13417d5463 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-199.8 block verbatim (**keep its 3 single-space context lines**), SHA-256 `1d8b80e7f5a07c41643967a140b8290cbd563068abf000ae44775bed8159150d`. Numstat `119 0` `src/geometry/FlowRepStrands.cpp` (result `0b15f6da…`) and `153 0` `tests/FlowRepStrandsPhase15Tests.cpp` (result `c7138a47…`).
     - Content: `deactivate_unmet_support_chords` leaves inactive every support trace that returns to the rail it left and meets no other non-rail arc; called once in `build_flow_rep_selection_input` before coverage samples. GUARD tests (rows 882–883) `UnmetSupportChordIsNotAdmittedToSelection` and `CrossingSupportChordsRemainAdmitted`.
     - One eight-target Linux GMP/GMPXX package, `runtimeExecution=false`.
     - **CB78 verified:** [Code + Build record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB78_P13_Support_Chord_Admission_Code_Build_Record_20261102.md"), source `afd72107d3213a396ed7f35b53f67dceeea7e7ca`, run `41531251636`, artifact `13181887585`, 28/28 hashes, no runtime.
      - Mismatch → `M6-CP3-PLAN-P13-SUPPORT-CHORD-STOP`; infrastructure → `M6-CP3-CB78A-P13-SUPPORT-CHORD-ORCH`.
  18. [x] **INVALID ORCHESTRATION `M6-CP3-TB72-P13-SUPPORT-CHORD-FULL-GATE-EXEC`** (TB-EXEC; RA-199.5):
     - Gate: manifest 883 `e9eabb06…` (TB71's 881 rows plus rows 882–883) plus ledger v5 `fd433f54…`, pre-registered 883/883, membership 964.
     - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase RED within 600 s** at `NotProductionReady:completion detail=AssemblyRejected` with `completion=NonManifoldStitchedVertex`. The macOS counts (26,817 cells, 0 quads) are recorded, not registered.
     - Mismatch: `PatchCompletionRejected`/`IncompleteSurfaceCellComplex` (a two-sided cell remains), any other assembly or completion code, `detail=None` or a timeout.
     - Mismatch → `M6-CP3-TB72-P13-SUPPORT-CHORD-FULL-GATE-REV`; infrastructure → `M6-CP3-TB72A-P13-SUPPORT-CHORD-ORCH`.
     - **Superseded by TB72A (COMPLETE):** corrected executor, run 41540264758, 883/883 PASS, membership 964.
  19. [x] **COMPLETE `M6-CP3-CB79-P13-NODE-STITCH-KEY`** (CB, compile only; [RA-200](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_assembly_stitched_vertex_probe_adjudication_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Assembly_Stitched_Vertex_Probe_Adjudication_20261103.md") §4, exact §8; Amendment 32):
     - Precheck `git diff --quiet afd72107d3213a396ed7f35b53f67dceeea7e7ca HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Apply the RA-200.8 block verbatim (**keep its 1 single-space context line**), SHA-256 `89f37001d6eea167672c32edf73178cbf98d23e0501e28ca8795fb79a0719028`, 146 lines. Numstat `25 2` `src/geometry/PatchDescriptor.cpp` (result `cef48a85…`) and `95 0` `tests/PatchDescriptorMilestoneETests.cpp` (result `068271a6…`).
     - Content: `arrangement_node_stitch_identity` keys a completed patch's boundary corner by the arrangement node's occurrences in all of its source scopes; `derive_patch_descriptor` publishes it as `boundaryNodeIdentities`. Halfedge/domain identities unchanged. GUARD tests (rows 884–886) `SharedNodeCornersPublishOneStitchKeyAcrossSourceCharts`, `SharedInterfaceCompletesAsOneConnectedDisk`, `CoincidentNodesInDistinctRegionsKeepDistinctStitchKeys`.
     - One eight-target Linux GMP/GMPXX package, `runtimeExecution=false`.
     - Verified [CB79 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB79_P13_Node_Stitch_Key_Code_Build_Record_20261103.md"): source `3feb2a4182a5a12c2a9f306272756f8333a44b59`, compile run `41693542399`, artifact `13261460152`; no runtime.
     - Mismatch → `M6-CP3-PLAN-P13-NODE-STITCH-KEY-STOP`; infrastructure → `M6-CP3-CB79A-P13-NODE-STITCH-KEY-ORCH`.
  20. [x] **COMPLETE `M6-CP3-TB73-P13-NODE-STITCH-KEY-FULL-GATE-EXEC`** (TB-EXEC; RA-200.5):
     - Gate: manifest 886 `5d09fa33…` (TB72's 883 rows plus rows 884–886) plus ledger v5 `fd433f54…`, pre-registered 886/886, membership 967.
     - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase ABNORMAL**, harness timeout (600 s, exit 124) after assembly, inside the surface-optimizer stage (P13-k).
     - Mismatch: any Vase verdict before 600 s; in particular `AssemblyRejected` (CB79 did not take).
     - Mismatch → `M6-CP3-TB73-P13-NODE-STITCH-KEY-FULL-GATE-REV`; infrastructure → `M6-CP3-TB73A-P13-NODE-STITCH-KEY-ORCH`.
     - **Verified:** gate [41702614233](https://github.com/akashskypatel/Directional/actions/runs/41702614233) 886/886 PASS, membership 967, 81 deferred, 1780/1780 hashes; census [41702722579](https://github.com/akashskypatel/Directional/actions/runs/41702722579) Cylinder PASS, BunnyRandom P13-e RED vertex49, Vase ABNORMAL timeout 600 s/exit124, 9/9 hashes; no rebuild, no accepted-prefix change. [Report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB73_P13_Node_Stitch_Key_Full_Gate_Execution_Report_20261103.md").
  - **RA-201 sequence:** steps 21–27 are for the implementation agent, in order, one turn each. Each starts only after the previous step is verified. Each CB applies its committed `.diff` file byte for byte (SHA-256 checked) and compiles one eight-target Linux GMP/GMPXX package, `runtimeExecution=false`. Each TB is artifact-only and runs the full gate plus the census.
  21. [x] **`M6-CP3-CB80-P13-RAIL-BINDING-ONCE`** (CB, compile only; [RA-201](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_optimizer_source_query_cost_probe_adjudication_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Optimizer_Source_Query_Cost_Probe_Adjudication_20261103.md") §4; Amendment 33):
     - Precheck: `git diff --quiet 3feb2a4182a5a12c2a9f306272756f8333a44b59 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB80_P13_Rail_Binding_Once.diff`: SHA-256 `d4dda97e…`, 281 lines, 11 single-space context lines. Numstat `15 8` SurfaceMeshOptimizer.h / `31 23` SurfaceOptimizationRailConstraints.cpp / `128 0` SurfaceMeshOptimizerPhase22Tests.cpp, each at its RA-201.4 result hash.
     - Content: the rail fill checks the source binding once per fill; adds `bound_source_face_scope`. GUARD rows 887–888.
     - Mismatch → `M6-CP3-PLAN-P13-RAIL-BINDING-STOP`; infrastructure → `M6-CP3-CB80A-P13-RAIL-BINDING-ORCH`.
  22. [x] **`M6-CP3-TB74-P13-RAIL-BINDING-ONCE-FULL-GATE-EXEC`** (TB-EXEC; RA-201.5):
     - Gate: manifest 888 `bb4e771f…` (TB73's 886 rows plus rows 887–888), ledger v5; pre-registered 888/888, membership 969.
     - Census `3af1dc0d…`: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase ABNORMAL 600 s** (the per-quad label support remains).
     - Mismatch → `M6-CP3-TB74-P13-RAIL-BINDING-ONCE-FULL-GATE-REV`; infrastructure → `M6-CP3-TB74A-P13-RAIL-BINDING-ONCE-ORCH`.
  23. [x] **`M6-CP3-CB81-P13-LENT-PROJECTION-CACHE`** (CB; RA-201.6):
     - Patch `…CB81_P13_Lent_Projection_Cache.diff`: `ffa4b554…`, 169 lines, 6 single-space context lines. Numstat `7 1` / `29 11` / `58 0`. Rows 889–890.
     - Content: a lent projection cache is used only when it was built for these constraints and carries its build-time authority check; the fallback BVH is built only when needed.
     - Mismatch → `M6-CP3-PLAN-P13-LENT-PROJECTION-CACHE-STOP`; infrastructure → `M6-CP3-CB81A-P13-LENT-PROJECTION-CACHE-ORCH`.
  24. [x] **`M6-CP3-TB75-P13-LENT-PROJECTION-CACHE-FULL-GATE-EXEC`** (RA-201.7): manifest 890 `a134d941…`, 890/890, membership 971; census as TB74 (**Vase ABNORMAL 600 s**). Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB75A-P13-LENT-PROJECTION-CACHE-ORCH`.
  25. [x] **`M6-CP3-CB82-P13-LENT-LABEL-SUPPORT`** (CB; RA-201.8):
     - Patch `…CB82_P13_Lent_Label_Support.diff`: `b963ea3d…`, 349 lines, 10 single-space context lines. Numstat `19 5` SurfaceMeshOptimizer.h / `3 2` SourceAuthoritativeMeshValidator.h / `54 13` SurfaceMeshOptimizer.cpp / `122 0` tests. Rows 891–893.
     - Content: one label support per stage, lent by exact inputs; chart-face scopes read without re-checking the binding; `SourcePointLabelSupport::available()` relies on its graph's build-time check.
     - Mismatch → `M6-CP3-PLAN-P13-LENT-LABEL-SUPPORT-STOP`; infrastructure → `M6-CP3-CB82A-P13-LENT-LABEL-SUPPORT-ORCH`.
     - **CB82 complete:** semantic source `efa418bd88f8bc8f6f67bf8fd65fdea56afa78a3`, eight-target GMP/GMPXX compile-only [41755097989](https://github.com/akashskypatel/Directional/actions/runs/41755097989) PASS; artifact `13288766498` (28/28 hashes), `runtimeExecution=false`; GUARD rows 891–893 compiled, not executed. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB82_P13_Lent_Label_Support_Code_Build_Record_20261104.md"). No acceptance promotion.
  26. [x] **`M6-CP3-CB83-P13-OUTPUT-VALIDATION-TERMINAL-DETAIL`** (CB; RA-201.9):
     - Patch `…CB83_P13_Output_Validation_Terminal_Detail.diff`: `3741697e…`, 16 lines, 1 single-space context line. Numstat `4 1` RemeshPipeline.cpp.
     - Content: the completed-mesh validation rejection passes its recorded reason as the terminal detail (CB75 precedent).
     - Mismatch → `M6-CP3-PLAN-P13-OUTPUT-VALIDATION-TERMINAL-STOP`; infrastructure → `M6-CP3-CB83A-P13-OUTPUT-VALIDATION-TERMINAL-ORCH`.
     - **CB83 COMPLETE:** exact source `2278b8b649b4262fb70a522371ed282655383af5`; eight-target GMP/GMPXX compile-only [run 41759757801](https://github.com/akashskypatel/Directional/actions/runs/41759757801) PASS, package `13289188434` (SHA-256 `c4ca145a987cffef1035c95e0febedbc8b8b387c72678ec41bc59139230288b9`, 28/28 checksums), `runtimeExecution=false`. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB83_P13_Output_Validation_Terminal_Detail_Code_Build_Record_20261104.md"). No runtime promotion.
  27. [x] **`M6-CP3-TB76-P13-OPTIMIZER-SOURCE-QUERY-FULL-GATE-EXEC`** (RA-201.10):
     - Gate: manifest 893 `3b727161…`, 893/893, membership 974.
     - Census: Cylinder PASS; BunnyRandom P13-e unchanged; **Vase RED within 600 s: `NotProductionReady:completion detail=SelfIntersectingFace`, completedQuads 67829** (scratch: about 250 s). A timeout means CB82 did not take; `detail=None` means CB83 did not take.
     - Mismatch → `M6-CP3-TB76-P13-OPTIMIZER-SOURCE-QUERY-FULL-GATE-REV`; infrastructure → `M6-CP3-TB76A-P13-OPTIMIZER-SOURCE-QUERY-ORCH`.
     - **TB76 COMPLETE / CENSUS MISMATCH:** [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB76_P13_Optimizer_Source_Query_Full_Gate_Execution_Report_20261104.md"). Gate 893/893 PASS (1794/1794 hashes), census Cylinder PASS, BunnyRandom P13-e RED, Vase ABNORMAL `HARNESS_TIMEOUT 600s` (9/9 hashes), not registered `SelfIntersectingFace` RED. Next mandatory independent Review `M6-CP3-TB76-P13-OPTIMIZER-SOURCE-QUERY-FULL-GATE-REV`; no retry or acceptance promotion.
  - **RA-202 sequence:** steps 28–34, for the implementation agent, in order, one turn each. Each step starts only after the previous one is verified. Each CB applies its committed `.diff` file byte for byte (SHA-256 checked) on the previous CB's result. It compiles one eight-target Linux GMP/GMPXX package with `runtimeExecution=false`. Each TB is artifact-only and runs the full gate plus the census.
  28. [x] **`M6-CP3-TB76-P13-OPTIMIZER-SOURCE-QUERY-FULL-GATE-REV`** (Review): ChatGPT's Review, then RA-202 probe adjudication. `M6-CP3-CB84-P13-LINUX-VASE-DIAGNOSTIC-TIMING` is withdrawn (never applied or compiled).
  29. [x] **`M6-CP3-CB85-P13-ARRANGEMENT-TJUNCTION-FACE-SCAN`** (CB, compile only; [RA-202](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb76_rev_p13_census_path_cost_probe_adjudication_20261104md "moved: Architecture_M6_CP3_TB76_REV_P13_Census_Path_Cost_Probe_Adjudication_20261104.md") §4; Amendment 34):
     - Precheck: `git diff --quiet 2278b8b649b4262fb70a522371ed282655383af5 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB85_P13_Arrangement_TJunction_Face_Scan.diff`: SHA-256 `5b6d35a4…`, 178 lines; keep its 2 single-space context lines. Numstat `3 0` SurfaceArrangement.h / `25 11` SurfaceArrangement.cpp / `96 0` SurfaceArrangementRowIdentityTests.cpp, each at its RA-202.4 result hash.
     - Content: the T-junction scan reads the halfedges of the occurrence's source face, and makes the occurrence's authority scope once. The new counter `geometricTJunctionHalfedgeVisits` backs GUARD row 894.
     - Mismatch → `M6-CP3-PLAN-P13-ARRANGEMENT-TJUNCTION-STOP`; infrastructure → `M6-CP3-CB85A-P13-ARRANGEMENT-TJUNCTION-ORCH`.
     - **CB85 complete:** exact source `a405b59057045b5aaa302abd9553daba3d8b2934`; Linux eight-target GMP/GMPXX compile-only [run 41856637027](https://github.com/akashskypatel/Directional/actions/runs/41856637027) PASS; package `13338458053`, `runtimeExecution=false`, no runtime evidence. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB85_P13_Arrangement_TJunction_Face_Scan_Code_Build_Record_20261104.md").
  30. [x] **`M6-CP3-CB86-P13-SELECTION-ENDPOINT-NET-CHANGE`** (CB; RA-202.5):
     - Patch `…CB86_P13_Selection_Endpoint_Net_Change.diff`: `c2a0c308…`, 167 lines; keep its 7 single-space context lines. Numstat `7 3` / `23 14` / `61 0`.
     - Content: `transaction_keeps_protected_endpoint_degrees` checks the transaction's net change. GUARD rows 895–896.
     - Complete: source `0f4c78c4…`; Linux eight-target compile [41879102285](https://github.com/akashskypatel/Directional/actions/runs/41879102285), artifact `13347299644` (28/28 hashes), GMP/GMPXX, runtimeExecution=false; no tests run. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB86_P13_Selection_Endpoint_Net_Change_Code_Build_Record_20261104.md").
  31. [x] **`M6-CP3-TB77-P13-PRE-ASSEMBLY-COST-FULL-GATE-EXEC` COMPLETE** (TB-EXEC; RA-202.6):
     - Gate: manifest 896 `48ef4743…`, ledger v5; 896/896, membership 977.
     - Census: Cylinder PASS; BunnyRandom P13-e unchanged.
     - **Vase: RED `SelfIntersectingFace` with 67,829 quads, or ABNORMAL 600 s.** Both are registered; record the Linux wall time.
     - Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB77A-P13-PRE-ASSEMBLY-COST-ORCH`.
     - **Actual:** [TB77 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB77_P13_Pre_Assembly_Cost_Full_Gate_Execution_Report_20261104.md"), gate 896/896 PASS, membership 977, 1,800/1,800 hashes; census Cylinder PASS, BunnyRandom RED sourceVertex49, Vase ABNORMAL (ABNORMAL exit 124, HARNESS_TIMEOUT 600s, no completed terminal or completedQuads count, empty resource-time record). Registered verdicts MATCH; next `M6-CP3-CB87-P13-BOW-TIE-VERTEX-EDGES`.
  32. [x] **COMPLETE `M6-CP3-CB87-P13-BOW-TIE-VERTEX-EDGES`** (CB; RA-202.7):
     - Patch `…CB87_P13_Bow_Tie_Vertex_Edges.diff`: `eeef1a51…`, 134 lines; keep its 1 single-space context line. Numstat `15 7` MeshValidator.h / `81 0` tests.
     - GUARD rows 897–898 compiled but not executed; source `d02fa6ce74670ade8fecbcc2b7fd9a1d793b59b2`, compile [run 41897641171](https://github.com/akashskypatel/Directional/actions/runs/41897641171) PASS, package `13356343883`, 28/28 hashes. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB87_P13_Bow_Tie_Vertex_Edges_Code_Build_Record_20261104.md").
     - Mismatch → `M6-CP3-PLAN-P13-BOW-TIE-STOP`; infrastructure → `M6-CP3-CB87A-P13-BOW-TIE-ORCH`.
  33. [x] **COMPLETE `M6-CP3-CB88-P13-FINAL-VALIDATION-ROW-LABELS`** (CB; RA-202.8):
     - Patch `…CB88_P13_Final_Validation_Row_Labels.diff`: `ee12a33f…`, 72 lines, 0 single-space context lines. Numstat `5 2` SurfaceMeshOptimizer.cpp / `40 0` tests.
     - GUARD row 899 compiled, not executed; semantic source `6cc50f878ef829711e16262759afb3367bec2aff`, compile [41902419082](https://github.com/akashskypatel/Directional/actions/runs/41902419082) PASS, artifact `13358062295` (28/28 hashes), GMP/GMPXX, runtimeExecution=false. [Record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB88_P13_Final_Validation_Row_Labels_Code_Build_Record_20261104.md").
     - Mismatch → `M6-CP3-PLAN-P13-FINAL-VALIDATION-LABELS-STOP`; infrastructure → `M6-CP3-CB88A-P13-FINAL-VALIDATION-LABELS-ORCH`.
  34. [x] **COMPLETE WITH MISMATCH `M6-CP3-TB78-P13-CENSUS-PATH-COST-FULL-GATE-EXEC`** (TB-EXEC; RA-202.9):
     - Gate: manifest 899 `9d2c1ec5…`; 899/899, membership 980.
     - Census: Cylinder PASS; BunnyRandom P13-e unchanged.
     - **Vase RED within 600 s, `detail=SelfIntersectingFace`, 67,829 quads** (macOS 108.5 s).
     - Mismatch → `…-FULL-GATE-REV`; infrastructure → `M6-CP3-TB78A-P13-CENSUS-PATH-COST-ORCH`.
     - **Observed:** gate 899/899 PASS, census 1 PASS/2 RED, Vase typed RED within 600s but `completedQuads=67784` instead of registered `67829`. **Semantic MISMATCH** (45 quads); [TB78 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB78_P13_Census_Path_Cost_Full_Gate_Execution_Report_20261104.md"). Adjudicated by RA-203: the registered count was macOS-only (RA-203.2), so TB78 is COMPLETE and the split is O30.
  - **RA-203 sequence:** steps 35–37, one turn each, in order. The implementation agent takes 36 and 37, and starts 37 only after 36 is verified. The CB applies its committed `.diff` file byte for byte (SHA-256 checked).
  35. [x] **`M6-CP3-TB78-P13-CENSUS-PATH-COST-FULL-GATE-REV`** (Review): ChatGPT's WIP (BLOCKED), then [RA-203](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb78_rev_p13_platform_split_adjudication_20261104md "moved: Architecture_M6_CP3_TB78_REV_P13_Platform_Split_Adjudication_20261104.md").
  36. [x] **COMPLETE `M6-CP3-CB89-P13-CENSUS-PLATFORM-DIGEST`** (CB, compile only, test-only; RA-203.5):
     - Precheck: `git diff --quiet 6cc50f878ef829711e16262759afb3367bec2aff HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB89_P13_Census_Platform_Digest.diff`:
       - SHA-256 `64af5c71ad57a662724b077761f71c1c38893be6ed32516fc568166e85c23f71`, 68 lines; keep its 3 single-space context lines;
       - numstat `45 0` `tests/SurfaceCellDesignAcceptanceTests.cpp`;
       - result SHA-256 `ba60c6905db983b53c35a2b5e909a04152eaa557cac8382c84457c5d0f5b1941`.
     - Content: after the remesh call, `ProducesDirectSourceAuthoritativePureQuadOutput` prints one `platform-digest` line. The line holds bit-exact vertex, face and field digests, then each `debugProducts` stage hash and count. There is no new test and no changed assertion, so membership stays 980.
     - Build: one eight-target Linux Release/static GMP/GMPXX package, `runtimeExecution=false`.
     - Mismatch → `M6-CP3-PLAN-P13-CENSUS-PLATFORM-DIGEST-STOP`; infrastructure → `M6-CP3-CB89A-P13-CENSUS-PLATFORM-DIGEST-ORCH`.
     - **Verified:** [CB89 Code + Build record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB89_P13_Census_Platform_Digest_Code_Build_Record_20261104.md"), source `9c961669…`, [compile run 41932156223](https://github.com/akashskypatel/Directional/actions/runs/41932156223), artifact `13370954424`, 28/28 hashes, GMP/GMPXX eight targets, no runtime.
  37. [x] **`M6-CP3-TB79-P13-PLATFORM-DIGEST-FULL-GATE-EXEC`** (TB-EXEC; RA-203.6):
     - Gate: the TB78 manifest 899 `9d2c1ec5…`, reused unchanged; ledger v5; 899/899, membership 980. The raw logs of rows 795, 796, 797 and 864 each contain exactly one `platform-digest` line.
     - Census: Cylinder PASS; BunnyRandom P13-e at vertex 49; **Vase RED `SelfIntersectingFace` within 600 s, 192,482 / 26,817 / 67,784**. Each census log contains exactly one `platform-digest` line.
     - Record the seven digest lines verbatim. They are not a match criterion, and TB79 makes no comparison claim.
     - **Verified:** [TB79 report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB79_P13_Platform_Digest_Full_Gate_Execution_Report_20261105.md"); [gate 41938188019](https://github.com/akashskypatel/Directional/actions/runs/41938188019) 899/899, membership 980; [census 41938418260](https://github.com/akashskypatel/Directional/actions/runs/41938418260) MATCH, seven digest lines; successor `M6-CP3-DEFN-P13-PLATFORM-SPLIT`. No promotion. Mismatch route is TB79-REV; infrastructure route TB79A.
  - **RA-204 sequence:** steps 38–39, one turn each, in order. The implementation agent takes both, and starts 39 only after 38 is verified. The CB applies its committed `.diff` byte for byte (SHA-256 checked).
  38. [x] **COMPLETE `M6-CP3-CB90-P13-ARRANGEMENT-CELL-ORDER-TIEBREAK`** (CB, compile only; RA-204.7):
     - Precheck: `git diff --quiet 9c9616695ecdc8c6ec219eb7486cbe85f3915c95 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB90_P13_Arrangement_Cell_Order_Tiebreak.diff`:
       - SHA-256 `0931939d461ad2d19a6e45e9d39fb5ba130c9846a0bd286b7a9dda0d0228ab24`, 36 lines; keep its 1 single-space context line;
       - numstat `9 1` `src/geometry/SurfaceArrangement.cpp` → `94d4b4e9ba3372f87f9c5854f9735efa0ecf06853a9a4a0f6cd6bcc3f6179ad9`;
       - numstat `3 1` `tests/SurfaceCellDesignAcceptanceTests.cpp` → `2216e82e8d2da2e20c60f5063d7aec184daaece5900573866b58005c31945c35`.
     - Content:
       - the `pendingCells` comparator in `build_surface_cell_complex` breaks `cell_cycle_key` ties by `halfedges`;
       - the CB89 digest comment is corrected.
       - No new test, so membership stays 980.
     - Build: one eight-target Linux Release/static GMP/GMPXX package, `runtimeExecution=false`.
     - Mismatch → `M6-CP3-PLAN-P13-ARRANGEMENT-CELL-ORDER-STOP`; infrastructure → `M6-CP3-CB90A-P13-ARRANGEMENT-CELL-ORDER-ORCH`.
      - **Verified:** [CB90 Code + Build record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB90_P13_Arrangement_Cell_Order_Tiebreak_Code_Build_Record_20261105.md"); source `e00ef91a8a5dff8b125c9abfe388952cec20cbe1`; [compile run 41960980473](https://github.com/akashskypatel/Directional/actions/runs/41960980473) PASS, artifact `13385965448`, 28/28 hashes, eight targets, GMP/GMPXX, no runtime; Drive stage retired. An invalid initial request was corrected before compile.
  39. [x] **COMPLETE / VALID RED `M6-CP3-TB80-P13-ARRANGEMENT-CELL-ORDER-FULL-GATE-EXEC`** (TB-EXEC; RA-204.8):
     - Gate: the TB78 manifest 899 `9d2c1ec5…`, unchanged; ledger v5; 899/899, membership 980; rows 795, 796, 797 and 864 each log exactly one `platform-digest` line.
     - Census: Cylinder PASS; BunnyRandom P13-e at vertex 49; **Vase RED `SelfIntersectingFace` within 600 s with 192,482 / 26,817**. Record `completedQuads`; do not pin it.
     - Record the seven digest lines verbatim, and the RA-204.9 comparison against the [post-CB90 macOS FMA-off reference](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB90_P13_Platform_Digest_macOS_FMAoff_Reference.tsv") as observations.
     - Match → the P13-l DEFN (Review), which opens with the RA-204.9 O30 decision. Mismatch → `M6-CP3-TB80-P13-ARRANGEMENT-CELL-ORDER-FULL-GATE-REV` (Review, Claude, scratch build). Infrastructure → `M6-CP3-TB80A-P13-ARRANGEMENT-CELL-ORDER-ORCH`.
     - **Verified TB80:** [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB80_P13_Arrangement_Cell_Order_Full_Gate_Execution_Report_20261105.md") — [gate 41967375039](https://github.com/akashskypatel/Directional/actions/runs/41967375039) 898/899 (row 899 2.37405297 s against <2.0 s), membership 980, 1806/1806 checksums; [census 41967458556](https://github.com/akashskypatel/Directional/actions/runs/41967458556) matches 1 PASS / 2 registered RED, Vase 67,746 quads. Seven digests and RA-204.9 comparison recorded; **MISMATCH → NEXT `M6-CP3-TB80-P13-ARRANGEMENT-CELL-ORDER-FULL-GATE-REV`**, no replay/repair in this TB. O30b/O32 open; accepted CP2 and stable ledger unchanged.
  - [x] **`M6-CP3-TB80-P13-ARRANGEMENT-CELL-ORDER-FULL-GATE-REV`** (ChatGPT [adjudication](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB80_REV_Final_Validation_Cost_Gate_Adjudication_20261105.md")), reviewed by RA-206.
  - **RA-206 sequence:** steps 40–41, one turn each, in order. The implementation agent takes both, and starts 41 only after 40 is verified.
  40. [x] **COMPLETE `M6-CP3-CB91-P13-FINAL-VALIDATION-BINDING-COST-EVIDENCE`** (CB, compile only; RA-206.3):
     - Precheck: `git diff --quiet e00ef91a8a5dff8b125c9abfe388952cec20cbe1 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB91_P13_Final_Validation_Binding_Once.diff`:
       - SHA-256 `c323ae01e44a96998c07c2e0e0fd30b70d3d867201e49d97480003198d1c4a43`, 177 lines; keep its 5 single-space context lines;
       - numstat `10 0` `include/directional/geometry/SourceTopologyRegions.h` → `fe154e30cda51b11530caee121a3e45602d8e99489f08d769d56f768c08027e5`;
       - `8 9` `src/validation/SourceAuthoritativeMeshValidator.cpp` → `3ea9ff27940d6bfb7c8914066a4905c0a4dbaae9cbd1002019070fa15024e766`;
       - `55 31` `tests/SurfaceMeshOptimizerPhase22Tests.cpp` → `ec5c94e6adff1253bdb806c85de20a32f3b5011b2444978a28256b037eb121b8`.
     - Build: one eight-target Linux Release/static GMP/GMPXX package, `runtimeExecution=false`. Test names are unchanged, so membership stays 980.
     - Mismatch → `M6-CP3-PLAN-P13-FINAL-VALIDATION-BINDING-STOP`; infrastructure → `M6-CP3-CB91A-P13-FINAL-VALIDATION-BINDING-ORCH`.
     - **Verified CB91:** [record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB91_P13_Final_Validation_Binding_Code_Build_Record_20261105.md"); exact code source `96ee281a…`; [compile 41980448558](https://github.com/akashskypatel/Directional/actions/runs/41980448558) SUCCESS, artifact `13394321724`, 28/28 checksums, eight Linux GMP/GMPXX targets, `runtimeExecution=false`, source clean. No TB execution or selector promotion.
  41. [x] **COMPLETE / MATCH `M6-CP3-TB81-P13-FINAL-VALIDATION-BINDING-FULL-GATE-EXEC`** (TB-EXEC; RA-206.4):
     - Gate: TB78 manifest 899 `9d2c1ec5…`, unchanged; ledger v5; **899/899**, membership 980.
     - Census: Cylinder PASS; BunnyRandom P13-e at vertex 49; Vase RED `SelfIntersectingFace` within 600 s with 192,482 / 26,817. `completedQuads` recorded, not pinned.
     - **Pinned:** the seven `platform-digest` lines byte-identical to TB80's.
     - **Verified:** [TB81 report](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb81_p13_final_validation_binding_full_gate_execution_report_20261105md "moved: Architecture_M6_CP3_TB81_P13_Final_Validation_Binding_Full_Gate_Execution_Report_20261105.md") — [gate 41985957797](https://github.com/akashskypatel/Directional/actions/runs/41985957797) 899/899 PASS, 1,806/1,806 checksums; [census 41985991943](https://github.com/akashskypatel/Directional/actions/runs/41985991943) expected 1 PASS/2 RED, 9/9 hashes; seven digests byte-identical to TB80; no package/source mutation; no new stable event. **Next separate Review:** `M6-CP3-DEFN-P13-ROW-PERMUTATION-SEEDS` under RA-206.7 / RA-205.4.
  - **RA-207 sequence:** steps 42–43, one turn each, in order. The implementation agent takes both, and starts 43 only after 42 is verified.
  42. [x] **COMPLETE `M6-CP3-CB92-P13-SOURCE-VERTEX-FAN-SEED-IDENTITY`** (CB, compile only; RA-207.3):
     - Precheck: `git diff --quiet 96ee281a40920f21eb911880a3b2c458ef4f0563 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB92_P13_Source_Vertex_Fan_Seed_Identity.diff`:
       - SHA-256 `c377b206c195613b045b0f5a431df5dc31e553035343b567cdeb2ba0751834fa`, 285 lines; keep its 5 single-space context lines;
       - numstat `77 15` `src/geometry/SurfaceCellTracing.cpp` → `9e9b979f0976f3c1714e1dbcddd4d973b21f3268e443cff7518bbd4a987a4c7b`;
       - `141 0` `tests/SurfaceCellREPackageTests.cpp` → `a169667c6c6705be547b257295e6d9eb5ea2d1f933f6958370c7e806cbb28e90`.
     - Build: one eight-target Linux Release/static GMP/GMPXX package, `runtimeExecution=false`.
     - Mismatch → `M6-CP3-PLAN-P13-SOURCE-VERTEX-FAN-SEED-STOP`; infrastructure → `M6-CP3-CB92A-P13-SOURCE-VERTEX-FAN-SEED-ORCH`.
  43. [x] **COMPLETE / MATCH `M6-CP3-TB82-P13-SOURCE-VERTEX-FAN-SEED-FULL-GATE-EXEC`** (TB-EXEC; RA-207.5): 901/901, membership 982, pinned digests matched; [report](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB82_P13_Source_Vertex_Fan_Seed_Full_Gate_Execution_Report_20261105.md").
     - Gate: [901-row manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB82_P13_Vertex_Fan_Seeds_Full_Gate_Case_Manifest.tsv") `9fbf329167cbe84698d5a08eda6e5374200c7729a5f0f1e4292836227902f878` (TB78 899 prefix byte-identical plus GUARD rows 900–901); ledger v5; **901/901**, membership 982.
     - Census: Cylinder PASS; BunnyRandom P13-e at vertex 49; Vase RED `SelfIntersectingFace` within 600 s. Trace, cell and quad counts recorded, not pinned.
     - **Pinned:** gate rows 795/796/797/864 and census Cylinder and BunnyRandom digest lines byte-identical to TB81; Vase's line identical to TB81 through `global-conformity-baseline`.
     - Mismatch → `M6-CP3-TB82-P13-SOURCE-VERTEX-FAN-SEED-FULL-GATE-REV` (Review, Claude, scratch build); infrastructure → `M6-CP3-TB82A-P13-SOURCE-VERTEX-FAN-SEED-ORCH`.
  - **RA-208/RA-209 sequence:** steps 44–48, one turn each, in order. The implementation agent takes all five, and starts each only after the previous one is verified.
  44. [x] **COMPLETE `M6-CP3-CB93-P13-ORIENTATION-WHOLE-QUAD-NORMAL`** (CB, compile only; RA-208.3). Source applied at `e96e98806` (result hashes `5bb0277c…` / `48bd9850…` / `3e8604cd…` verified); previous-turn completion authority recorded.
  45. [x] **COMPLETE / COMPILE GREEN `M6-CP3-CB94-P13-ORIENTATION-SINGLE-WRITER`** (CB, compile only; RA-209.3):
     - Precheck: `git diff --quiet e96e98806cf5fd055df3dd45c629f124c77c5dd5 HEAD -- src include tests benchmarks CMakeLists.txt cmake`.
     - Patch `.agents/Directional/Architecture_M6_CP3_CB94_P13_Orientation_Single_Writer.diff`:
       - SHA-256 `a19dd0cde27d1a95f24f4c40ec89d9264fdb44f5aae59da75af5abb1465e52b7`, 183 lines; keep its 5 single-space context lines;
       - `0 7` `include/directional/pipeline/RemeshPipeline.h` → `112a024ca7d01f81a24aa4f9b98b13480052da190452f2c9b531a567c106d980`;
       - `3 104` `src/pipeline/RemeshPipeline.cpp` → `18043141fe7720915f46d7d400ff86146c8a39a8346222ea80a4986df8040629`;
       - `0 31` `tests/SurfaceCellsPhase10Tests.cpp` → `913b97e7a3731aff9899f108cb81d9499517f55071a87376355ddd8e6da27bac`.
     - Applied as `223d965a79b0e6fd294436233dd8e4c05be1781a`. [Run 42104344087](https://github.com/akashskypatel/Directional/actions/runs/42104344087) passed eight-target Linux Release GMP/GMPXX compile, `runtimeExecution=false`; artifact `13452156380` SHA-256 `03b1818aa971441b314f059261135bd2accac75d82fdd0ece5ceb13a500a1f50`, 28/28 manifest. [Owning record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB94_P13_Orientation_Single_Writer_Code_Build_Record_20261105.md"). No TB executed.
  46. [x] **COMPLETE `M6-CP3-CB95-P13-QUAD-SELF-INTERSECTION-OWN-PLANE`** (CB, compile only; RA-209.3; precheck the CB94 results):
     - Patch `.agents/Directional/Architecture_M6_CP3_CB95_P13_Quad_Self_Intersection_Own_Plane.diff`:
       - SHA-256 `8207716b9993a9d1e290ff4fe9eb4794ff505dfb601708bcd965c68cf4d0c014`, 158 lines; keep its 4 single-space context lines;
       - `40 35` `include/directional/validation/MeshValidator.h` → `15b813d3b1d312d2a7f6c742c951c002b7b633f3cee00ae317f1872d83a08f3e`;
       - `49 0` `tests/SurfaceCellsPhase10Tests.cpp` → `4cd349c3b7b6bdfa61032d38042018e013cad722c9f01d17b005907d43ae1e3a`.
     - Applied exactly at source `1c048ebeecbd94999048d242a8c0f08257b1057a`; [Linux compile 42117890862](https://github.com/akashskypatel/Directional/actions/runs/42117890862) GREEN for eight Release/static GMP/GMPXX targets; artifact `13456259325` SHA-256 `dd9e698ffa6b2fa029a35af00d65c917ac7cfb11beaa1cde289dac69b33b0392`, 28/28 verified, `runtimeExecution=false`. [CB95 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB95_P13_Quad_Self_Intersection_Own_Plane_Code_Build_Record_20261105.md"). No runtime executed.
  47. [x] **COMPLETE / COMPILE GREEN `M6-CP3-CB96-P13-COMPLETION-EMBEDDING-OWN-PLANE`** (CB, compile only; RA-209.3; precheck the CB95 results):
     - Patch `.agents/Directional/Architecture_M6_CP3_CB96_P13_Completion_Embedding_Own_Plane.diff`:
       - SHA-256 `a7e81da57d5d1bf37847ccf0b5ee3abeca5230c0605d35056e6a12d40b54f469`, 74 lines; 0 single-space context lines;
       - `9 12` `src/geometry/PureQuadCompletion.cpp` → `b756c3f29481112f10d382f479caad17861927e56e97ab4f574b6c6c87c200b8`;
       - `31 0` `tests/PureQuadCompletionPhase18Tests.cpp` → `6ca86f6e721589fae1dcf150cd88e88d152ec559b9fb4cf18a91a0874e88355d`.
     - Applied exactly as source `11c8172ad467c6dc865f2f3352e75b78f5469a2b`; [compile 42124939141](https://github.com/akashskypatel/Directional/actions/runs/42124939141) eight targets GREEN, `runtimeExecution=false`, GMP/GMPXX; immutable artifact `13460725846`, 28/28 package hashes, [CB96 record](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB96_P13_Completion_Embedding_Own_Plane_Code_Build_Record_20261105.md"). No tests/benchmarks.
     - Mismatch stop (`M6-CP3-PLAN-P13-COMPLETION-EMBEDDING-OWN-PLANE-STOP`) not reached.
  48. [x] **COMPLETE / MATCH `M6-CP3-TB83-P13-EMBEDDING-PREDICATE-FULL-GATE-EXEC`** (TB-EXEC; RA-209.4):
     - Gate: [903-row manifest](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_TB83_P13_Embedding_Predicate_Full_Gate_Case_Manifest.tsv") `61e9edbedee3731b04d7b6279b79a0fd0e0b651686638e9b832773f7aa0a36aa`; ledger v5; **903/903**, membership 984.
     - Census: Cylinder PASS; BunnyRandom P13-e at vertex 49; Vase RED within 600 s.
     - **Pinned:** gate rows 795/796/797/864 and census Cylinder byte-identical to TB82 plus ` validationIssues=0`; BunnyRandom byte-identical; Vase byte-identical through `simplification`, with a suffix containing **no FlippedFace** (counts recorded; macOS 4).
     - [TB83 evidence](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB83_P13_Embedding_Predicate_Full_Gate_Execution_Report_20261106.md"): gate [42131680146](https://github.com/akashskypatel/Directional/actions/runs/42131680146) 903/903 PASS, 984 membership, 1814/1814 hashes; census [42131702661](https://github.com/akashskypatel/Directional/actions/runs/42131702661) 1 PASS / 2 expected RED, 9/9 hashes; all pinned digests MATCH, Vase 4 issues / 0 FlippedFace. Initial census request failed infrastructure preflight (bad archived-source hash) before running cases; corrected v2, no source/test change. No CP3 promotion. NEXT Review `M6-CP3-DEFN-P13-COMPLETED-MESH-STITCH-OVERLAP`; P13-e and P13-l2 carried.
- [ ] **Review track** (probe DEFNs):
  - [x] **`M6-CP3-DEFN-P13-COMPLETION-QUAD-EMBEDDING`** (P13-g): the static [decision](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Completion_Quad_Embedding_Review_Decision_20261101.md") ran no probe and froze an open A/B CB73. [RA-196](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_completion_quad_embedding_probe_adjudication_20261101md "moved: Architecture_M6_CP3_DEFN_P13_Completion_Quad_Embedding_Probe_Adjudication_20261101.md") probes settle it:
    - Patch 1200's boundary is simple (branch A is false).
    - The fixed balanced split reaches 4 of 12 octagon quadrangulations, and the 2 embedded ones are fans.
    - The validator accepts folds: 2,552 of 12,452 accepted boundary-only completions disagree with the source normal.
    - Patch 1200 is only the first of 150 failed descriptors in one pass.
    - Outcome: Amendment 28 → exact CB73/CB74/CB75 → TB69.
  - [x] **`M6-CP3-DEFN-P13-COMPLETION-GRID-EMBEDDING`** (P13-h/P13-i): ChatGPT's [review WIP](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Completion_Grid_Embedding_Review_WIP_20261102.md") blocked on "no trace". [RA-197](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_completion_grid_embedding_probe_adjudication_20261102md "moved: Architecture_M6_CP3_DEFN_P13_Completion_Grid_Embedding_Probe_Adjudication_20261102.md") ran the probe:
    - 220 of the 224 closed-form failures are strips. `ordered_boundary` starts at the smallest halfedge id and `extract_sides` closes side 0 across it, so `boundaryVertices[0]` is often mid-side and the grid's ladder is twisted.
    - 5,868 of 23,329 four-sided descriptors are offset at HEAD; 222 fail and 2,055 more are accepted twisted.
    - With the boundary rotated to side 0, 0 strips fail. Bilinear, Coons and Tutte interiors each break some needle grid.
    - Outcome: Amendment 29 → exact CB76 → TB70.
  - [x] **`M6-CP3-DEFN-P13-ARRANGEMENT-SLIVER-CELLS`** (P13-h2 + P13-i): ChatGPT's [review WIP](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Arrangement_Sliver_Cells_Review_WIP_20261102.md") blocked on "Review policy prohibits runtime probes", though RA-197 had put this probe DEFN on the Review track. [RA-198](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_arrangement_sliver_cells_probe_adjudication_20261102md "moved: Architecture_M6_CP3_DEFN_P13_Arrangement_Sliver_Cells_Probe_Adjudication_20261102.md") ran the probes:
    - P13-h2: the four needle grids complete under the existing Amendment 28 pattern search over the same boundary; the closed-form dispatch never offers it. Scoped to grids with generated vertices (an unscoped fall-through broke gate rows 144, 570, 875).
    - P13-i: the five lenses are optional rim-seed support traces (1037/878/20/422/612). The field is not aligned with the rim (departures 0.1°–88°), so no tangent rule separates them. FlowRep selection removes 0 of 4,057 candidates: same-face coverage blocks 104 support flowlines and exact junction degrees block 11. Dropping the five named traces exposes three other two-sided cells.
    - Outcome: Amendment 30 → exact CB77 → TB71; P13-i → `M6-CP3-DEFN-P13-FLOWREP-SELECTION`; O24 new.
  - [x] **`M6-CP3-DEFN-P13-FLOWREP-SELECTION`** (P13-i): ChatGPT's [probe preflight](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_FlowRep_Selection_Probe_Preflight_20261102.md") blocked on "no scratch execution"; RA-198.6 had put this probe DEFN on the Review track. [RA-199](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_flowrep_selection_probe_adjudication_20261102md "moved: Architecture_M6_CP3_DEFN_P13_FlowRep_Selection_Probe_Adjudication_20261102.md") ran the probes:
    - Selection cannot see whether a support meets the layout: seed traces never end on another trace, so each of the 115 supports is one flowline touching only its rail.
    - Exactly 10 supports return to the rail they left and meet no other trace; all five lenses are among them. Not admitting them clears every two-sided cell (one pass is the fixed point).
    - Coverage is not the criterion: lenses 20/422/612 lie 2–6 % of target size from the rail (tolerance 2 %); cross-face coverage plus relaxed degrees removes 13 supports and still leaves 3 lenses. → O25.
    - Outcome: Amendment 31 → exact CB78 → TB72; Vase's next failure P13-j `AssemblyRejected`/`NonManifoldStitchedVertex`.
  - [x] **`M6-CP3-DEFN-P13-ASSEMBLY-STITCHED-VERTEX`** (P13-j): ChatGPT's 13 same-turn records located row 3 = node 5355 and the three split neighbour keys, then blocked on "completed lineage unmeasured; Review cannot run C++". [RA-200](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_assembly_stitched_vertex_probe_adjudication_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Assembly_Stitched_Vertex_Probe_Adjudication_20261103.md") ran the probes:
    - Typed certificates at 5351/5355/5356/5357/5359 are identical on both sides; only `boundaryNodeIdentities` differs, because it is scoped to the halfedge leaving the node.
    - Systemic: 23,221 of 66,783 Vase nodes split; HEAD assembly Euler −19,442; row 97 passed on a two-component assembly (→ O26). Cylinder never calls the stitcher.
    - Node key over all occurrences: 0 split nodes; Vase assembles to the source topology (Euler 1, one boundary loop); no typed-authority rejection anywhere.
    - Outcome: Amendment 32 → exact CB79 → TB73; Vase's next failure P13-k (surface-optimizer source-query cost).
  - [x] **`M6-CP3-DEFN-P13-OPTIMIZER-SOURCE-QUERY-COST`** (P13-k): ChatGPT's [static preflight](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_optimizer_source_query_cost_static_preflight_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Optimizer_Source_Query_Cost_Static_Preflight_20261103.md") blocked on "scratch evidence does not exist". [RA-201](.agents/Directional/M6_Consolidated_Record_Vol_D1_CP3_P13_to_20261103.md#architecture_m6_cp3_defn_p13_optimizer_source_query_cost_probe_adjudication_20261103md "moved: Architecture_M6_CP3_DEFN_P13_Optimizer_Source_Query_Cost_Probe_Adjudication_20261103.md") ran the probes:
    - One class at five instances:
      - the rail fill's binding check per (vertex, interval);
      - `source_face_scope` per chart face;
      - the complete-authority check and a BVH per `nearest_source_point` call, and a BVH in `project_vertices` and `quad_reference_surface_point` even with a lent cache;
      - a label support and chart graph per quad;
      - `SourcePointLabelSupport::available()` re-checking the binding on every query.
    - Lending the label support alone left the check one level down (46 % of samples). With all fixes, Vase reaches its verdict in about 250 s (sites 1–2 only: 1,521 s), with the verdict and completed counts unchanged.
    - P13-l named: the pre-optimization validation of the completed mesh. Topology passes; `FlippedFace` 27,966 in edge form and 7,681 in face form; `SelfIntersectingFace` 250; T-junctions 3. The terminal dropped the recorded reason (`detail=None`).
    - Outcome: Amendment 33 → exact CB80–CB83 → TB74–TB76 (steps 21–27). Scratch gate 892/893 (only O16 row 283); every mutant is killed by its row.
  - [x] **`M6-CP3-TB76-P13-OPTIMIZER-SOURCE-QUERY-FULL-GATE-REV`** (P13-m): ChatGPT's [Review](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_TB76_P13_Linux_Vase_Independent_Review_Decision_20261104.md") froze product-code stage timing. [RA-202](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb76_rev_p13_census_path_cost_probe_adjudication_20261104md "moved: Architecture_M6_CP3_TB76_REV_P13_Census_Path_Cost_Probe_Adjudication_20261104.md") ran the probes instead and found three memory-bound scans outside RA-201's stage, plus two Amendment 33 sites RA-201 missed. Outcome: Amendment 34 → exact CB85–CB88 → TB77/TB78 (steps 28–34). New obligations:
    - O27: the O(Q²) face-to-face scan; time it in the P13-l DEFN;
    - O28: nine per-query `source_face_scope` sites in the optimizer;
    - O29: `source_vertex_extent` recomputed per edge key, plus the tracing proposal cost.
  - [x] **`M6-CP3-TB78-P13-CENSUS-PATH-COST-FULL-GATE-REV`** (P13-m closure, O30): ChatGPT's WIP blocked on the review boundary. [RA-203](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_tb78_rev_p13_platform_split_adjudication_20261104md "moved: Architecture_M6_CP3_TB78_REV_P13_Platform_Split_Adjudication_20261104.md") resolved it from existing authority and owned RA-202.9's macOS-only count. It opened O30 and froze exact CB89 → TB79 with a macOS digest reference (two runs, byte-identical).
  - [x] **`M6-CP3-DEFN-P13-PLATFORM-SPLIT`** (O30 first discriminator, 2026-11-05). Compared all seven Linux lines to the [macOS reference](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_CB89_P13_Platform_Digest_macOS_Reference.tsv"), using the RA-203.4 table:
    - mesh bits differ → fixture DEFN;
    - field bits differ → `extract_cross_field`, with the design fork "invariant generator or frozen field bytes";
    - first differing stage S → probe S;
    - only `completion` differs → `PureQuadCompletion`.

    Result: Vase raw `fieldBits` differ, first differing downstream product is field-transport atlas; no completion-only attribution. [Review](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_Platform_Split_Digest_Adjudication_20261105.md"). **Reviewed by RA-204:** the atlas is a noise carrier, and the field branch is withdrawn.
  - [x] **`M6-CP3-DEFN-P13-SMOOTH-FIELD-PORTABILITY`** (O30), realigned and closed by [RA-204](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_platform_split_review_arrangement_cell_order_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Platform_Split_Review_Arrangement_Cell_Order_20261105.md"):
    - the fixed-field replay is withdrawn;
    - O30a's root cause is arrangement cell ids that follow unspecified `std::sort` ties, with exact fix CB90 (steps 38–39);
    - generator non-portability is recorded, not owned (four builds give four BunnyRandom fields), because output is robust to it.
    - Open: O30b (Linux-only Vase embedding; decided by TB80's Vase count, RA-204.9) and O31.
  - [x] **Re-entry of `M6-CP3-DEFN-P13-SMOOTH-FIELD-PORTABILITY`: [RA-205](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_smooth_field_portability_review_row_permutation_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Smooth_Field_Portability_Review_Row_Permutation_20261105.md")** reviews RA-204 and opens O32.
  - [x] **`M6-CP3-DEFN-P13-ROW-PERMUTATION-SEEDS`** (O32a), COMPLETE; reviewed by [RA-207](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_row_permutation_seeds_review_fan_seeding_20261105md "moved: Architecture_M6_CP3_DEFN_P13_Row_Permutation_Seeds_Review_Fan_Seeding_20261105.md") (prose CB92 replaced by an exact patch; per-fan seeding, not fail-closed). Residual: the `AdaptiveSeedCandidate` face-row tie, to fix when touched. Original scope:
    - Make the seed set from `generate_deterministic_surface_seeds` (`SurfaceCellTracing.cpp` 10297) invariant under source-face row permutation. Use the probe's `PROBE_PERMUTE_FACES`. The measure is the seed count plus a sorted 3D-position digest, under at least three seeds.
    - Discriminate the leads: rail-sample seeding and the `seen` de-duplication key; the face-corner node layout of `intrinsicGraph` and its `nearest` distances; seed placement toward the chosen face's centroid.
    - Then re-measure tracing and strand counts and name O32b/c.
    - **Continuation 6 (scratch Review evidence, 2026-11-05):** corrected producer emits **1,416** semantic-identical seeds under base + 3 consistent source-row permutations; typed protected-edge fan identities pass under two row orders (remote GMP compile 42030842612). Full Vase runs yield identical 189,462 trace segments / 30,989 strands / 26,817 arrangement cells, but completion counts **67,750 / 67,782 / 67,766 / 67,778** before the same typed `SelfIntersectingFace` RED. Trace/strand content hashes differ and remain semantic-oracle candidates O32b/c, not yet proved stage defects. Earlier one-sample-per-rail negative was invalid under strict rail interval ingress; a new complete two-rail test preserves both typed source-edge interval owners and rejects missing-edge / duplicate-ID tampering (remote GMP run 42034591362, artifact 13418271529). Coincident per-seed metadata alone is not authoritative interval ownership.
    - **Before Review closeout:** rail-edge vs seed annotation and fan-scope admissibility are independently adjudicated; all 1,274 actual Vase source vertices have one intrinsic fan (independent OFF topology audit, no hard-feature edge). Unscoped multi-fan vertex requests are not authorized to duplicate seeds: CB92 must emit a typed terminal rejection unless producer-owned scope narrows to one fan, or STOP for an explicit failure-contract Review. Bounded CB92 plan is revised; remaining work is final Review reconciliation/boundary checker/Drive cleanup and exact handoff/STATUS closeout. Earlier evidence and later downstream stages are unchanged.  bounded [CB92 source-fan seed plan](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_cb92_p13_source_vertex_fan_seed_identity_plan_20261105md "moved: Architecture_M6_CP3_CB92_P13_Source_Vertex_Fan_Seed_Identity_Plan_20261105.md") is written with falsifiers but not started. Perform Review checklist/boundary checker and consolidation, then authorize the successor in STATUS. [Owning evidence](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_o32a_vase_producer_scratch_result_20261105md "moved: Architecture_M6_CP3_DEFN_P13_O32a_Vase_Producer_Scratch_Result_20261105.md"). No successor or CP3 promotion yet.
    - Outcome: an exact CB → TB that pins only permutation-invariant values.
  - [x] **Review `M6-CP3-DEFN-P13-COMPLETED-MESH-STITCH-OVERLAP`** (P13-l2): ChatGPT WIP blocked on runtime provenance; resolved by [RA-210](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_stitch_overlap_provenance_probe_adjudication_20261106md "moved: Architecture_M6_CP3_DEFN_P13_Stitch_Overlap_Provenance_Probe_Adjudication_20261106.md") on the Claude scratch track. Owners: validator length units, validator concave fan, completion corner-on-opposite-edge → exact CB97–CB99 → TB84 (steps 49–52).
    - Faces 55/15372 (patches 118/54) are geometrically disjoint in XY: the terminal overlap is a false positive in the validator's determinant-vs-length collinearity predicate. A separate 4304/4308 false-positive arises from triangle-fanning a concave quad. Preserve true intersection positives.
    - Patches 4955/4957 have **exact matching reversed three-edge shared-side schedules**; BoundedCombinatorial completed quad 21286 improperly uses all four consecutive boundary nodes of **one logical side** as a face. This is completion topology, **not** a missing midpoint subdivision or authorization to weld distinct stitch keys.
    - Patches 23301/23302 have exact matching reversed two-edge side schedules. Original arrangement-owned edge (output 53049–28576) is only 8.96e-8 long, with distinct source-edge/interior support; all three boundary-only two-quad decompositions retain it (alternative diagonals produce extremely thin faces). The corresponding Vase source edge (773,775) is smooth under default adaptive thresholds; this does **not** establish optionality of the contributing retained FlowRep arcs.
    - **Independent REVIEW_BLOCKER:** the immutable output omits run-specific retained FlowRep/incident-halfedge provenance, while the mandatory Review policy forbids the scratch runtime needed to observe it. An authorized diagnostic boundary or pre-existing immutable typed capture is required before this Review can authorize the 23301 change. **Still unresolved:** capture exact original `SurfaceArrangementNodeOccurrence` / incident halfedge provenance, including sourceArc/curve/rail, mandatory/layout/singularity/proposal and all patch memberships, before deciding whether an upstream trace may be removed. The immutable final V/Q artifact omits this lifetime-limited provenance; a runtime probe cannot be silently substituted into a runtime-free Review. Calibrate source-aware quad-quality positive/negative cases and freeze an owner-specific Code+Build plan only after the authority decision. Preserve CP2 491/491, TB83 903/903 candidate, stable 66/17/49 debt 1, selector497/CP3 unpromoted.

    Owning same-turn evidence: [pre-stitch/schedule Review](.agents/Directional/M6_Consolidated_Record.md#m6-folded-document-index-2026-11-09--durable-do-not-delete "folded: Architecture_M6_CP3_DEFN_P13_PreStitch_Vector_ABI_Probe_Review_20261106.md") and [source-microedge provenance Review](.agents/Directional/M6_Consolidated_Record_Vol_D2_CP3_P13_from_20261104.md#architecture_m6_cp3_defn_p13_source_microedge_provenance_review_wip_20261106md "moved: Architecture_M6_CP3_DEFN_P13_Source_Microedge_Provenance_Review_WIP_20261106.md"). No successor implementation has started.
  - [x] **`M6-CP3-DEFN-P13-COMPLETED-MESH-ORIENTATION`** (P13-l; probe DEFN on the post-CB92 scratch state, where macOS Vase gives 67,750 with 189,462 traces; Claude; after TB80 it opens with the RA-204.9 O30 decision; also time O27 once orientation passes; its TB pins only typed verdicts and counts already observed on Linux, RA-203.2):
    - The completed Vase mesh (67,829 quads) has the source topology but is not consistently oriented: 27,966 interior edges are traversed the same way by both quads.
    - Leads, not conclusions: `orient_quads_to_source_normals` (`RemeshPipeline.cpp` 10949) flips each quad on its own by its (0,1,2) triangle normal and ignores lineage; or completed patches carry mixed winding before it.
    - First measurement: same-direction edges right after assembly and after the orientation pass, binned by patch. Then name the owner.
    - Also decide whether the pre-optimization gate applies the final quality thresholds to an un-optimized mesh. DESIGN §4.9 separates injectivity from quality; normal P95 179.9° and Jacobian −1 follow from the orientation.
  - **`M6-CP3-DEFN-P13-SINGULARITY-PORT-COUNT`** (P13-e; can run now, in parallel). A1 requires `4 − index` port classes. BunnyRandom's index −1 vertex 49 has 4 sector incidences in an 8-face fan, on macOS, FMA-off and Linux (TB65). Decide whether A1's sector rule or the field owns this.
  - **`M6-CP3-DEFN-P13-RELIEF-NOISE-TIES`** (O31; after P13-l; Claude, scratch build). With bit-identical input, relief branches are CloseSheets 40/38/40 and Cylinder 44/44/48 (Linux / macOS / macOS FMA off). The cause is a contractible weighted sum followed by exact critical-point comparisons on near-constant relief. Its falsifier is a fixture whose completed topology changes across FMA on and off.
  - **O32b–e** (Review, one stage each; RA-205.5). After CB92, trace and strand **counts** are row-invariant, so **O32e goes first**: the remaining count-level dependence, 67,750–67,786 quads, from completion ownership repair (RA-207.6):
    - b, tracing proper;
    - c, strand selection;
    - d, an injective canonical arrangement cell key: node source identity plus exact barycentrics. It makes CB90's tie-break unreachable;
    - e, completion ownership repair: a canonical tie, and a budget that does not depend on order.

    Each is falsified by counts plus a row-invariant digest under ≥3 permutations. The last O32 CB adds metamorphic census gate rows.
  - **`M6-CP3-DEFN-P13-CHART-FACE-PER-QUAD-COST`** (O33; Claude, scratch build; RA-206.5). One chart-level cache covering the five per-quad chart-face sites:
    - `OutputProjectionCache` scope scan;
    - per-sample `allowed_faces` keying (prototype: chart-keyed mask, −28%);
    - `resolve_compatible_chart` copies;
    - `consistent_source_scope`;
    - the validator's chart work.

    Its witness is a count of chart-face-list materializations, constant in quad count. It runs before Vase reaches optimization.
  - Then re-census P13, take O6/O9 where they are reached, and aim for matrix 6/6.
- [x] **DIAG-RETAIN (user-directed, 2026-10-21): closed** by CB58–CB61 (snapshots, display adapter and dump, CLI sidecar, GUI layers). Open: DR1 (no in-helper A6/A7 rejection witness; waits for a stimulus), DR3 (pre-existing snapshot fields written when retention is off). DR2 (multi-component snapshot drop) and DR4 (`--diagnostics-prefix` cut sidecars throw on SurfaceCells products, `src/cli/RemeshOutput.cpp:388–392`) → M8-CP2. The GUI layers' appearance is a manual check.
- [ ] **Then:** retire CB → FIXTURE slices (each DEFN first confirms the production pipeline reaches its stage) → PRODUCT CBs → OPEN probe DEFNs (P02a, P02b, P07b, P09b, P12b, P14c, O7, O8, O10) → CP3-REV.
  - **CP3-exit conditions (RA-174.3):** RP-01 closed (done); zero ledger rows; design-acceptance matrix gated at 6/6 (Cylinder is required); O14 enforced; O7 resolved; O15 discharged (done); **O32 closed: DESIGN §10.1 source-row permutation invariance on the matrix fixtures, as gated metamorphic census rows (RA-205)**; CP3-REV decides selector497 promotion.
- [ ] Carried separately (owners per RA-174.3):
  - **O2b** (retire the public no-atlas APIs, the legacy detail branches, their 12 gated unit tests and the historical suite) → a retirement DEFN after P13. **O16** (row 283, LegacyInteger NFunctionMesher macOS failure, not FMA) → a legacy-backend probe DEFN; not CP3-blocking.
  - O6 (bounded disks that are not rectangular are rejected by design). No P13 fixture reaches it at current source (RA-188.2) → P13 re-census.
  - **O19** (RA-192): a genus > 0 region whose `dual_cycles` handle generator crosses a slit fails closed (`HandleGeneratorCrossesSlit`). Torus sweep: 35 of 216 edges. Not CP3-blocking, because all six matrix fixtures are genus 0 → a later DEFN when a fixture needs it.
  - **O18** (the pipeline recorded the arrangement stage as succeeded even when the arrangement reported invalid incidence) → CB69; discharged by TB66.
  - **O21** (RA-196, quality, non-blocking): the boundary-only search takes the first embedded quadrangulation, not the best, and quads with a straight (180°) corner are accepted (332 in Vase's exact single-face subset). A §2.1 item 10 quality criterion, owned by the M7 quality gates.
  - **O23** (RA-197, quality, non-blocking): needle cells (thickness/length down to 6·10⁻⁴) from near-parallel traces give needle quads even when they embed. Owned by M7 quality; after CB77 the four Vase needles complete by the boundary search.
  - **O25** (RA-199, quality, non-blocking): support selection is inert. `build_coverage_index` lets only same-face arcs cover a sample (a sample one edge from a covering arc is uncovered), and `protected_endpoint_degrees` freezes every rail node, so no support is ever removed by coverage. On the census fixtures this decides only which near-duplicate supports survive (needles, O23). Owned by M7 with O23; a change must state a cross-face intrinsic metric and its falsifiers (the RA-199 preflight contract is the reference).
  - **O26** (RA-200, test oracle, non-blocking): completion-level tests that assemble meshes assert success or counts, not the assembled topology; row 97 passed while its assembly was two disjoint quads. CB79 row 885 is the first assembly-topology assertion. Further strengthening belongs to the CP3 test-quality slice.
  - **O24** (RA-198, quality, non-blocking): the cross field is not aligned with Vase's boundary rail; rim support traces leave it at 0.1°–88°, so boundary cells have arbitrary corner angles. Owned by M7 quality unless the selection DEFN finds it blocks a valid layout.
  - **O22** (RA-196, cleanup, non-blocking): reversed completion variants (pattern/bounded `n…2n−1`, transition 3–5) can never embed under Amendment 28. Drop them from `completion_variant_count`.
  - **O20** (RA-195, residual per-call O(F) source work, non-blocking):
    - the per-patch `SurfaceProjectionBvh` in `complete_pure_quad_patch` (1.0 % of HEAD completion CPU, about 0.5 ms per patch);
    - assembly's per-certificate `matches_source_faces` in `owner_validated_typed_authority_certificate`;
    - the per-lineage graph in `rebuild_aggregate_output_identity_caches`, which is multi-component aggregation only.
    - RA-201 adds the optimizer stage's residuals: `source_face_scope` per vertex in `project_vertices` and in the gradient loops, and the validator's own `validate_bow_tie_vertices` and `validate_source_authoritative_surface_mesh` costs. The optimizer stage is not yet reached on Vase, so these are unmeasured there.
    - RA-204 adds the arrangement cell sort, which rebuilds `cell_cycle_key` on every comparison: 962,136 key builds, 8.2 s per Vase run on macOS. A decorate-sort would need 26,817.
    - Owner: a performance slice, or the first fixture whose census times out in one of these.
  - The historical arrangement suite (`SurfaceArrangementPhase16Tests.cpp`, not built) is stale: none of its tests passes `sourceAuthority` (RA-193.2) → O2b's retirement DEFN.
  - **O17** (production code writes diagnostics to stderr unconditionally: `GlobalTopologyPlan.cpp:2634`, `FieldTransportAtlas.cpp:746`) → M8-CP2.
  - O7 (oracle-tests target does not compile) → its own probe DEFN.
  - O8 (`InvalidFrontBoundaryAuthority` on the 3×3 midline at `lengthRatio=0.29`) and O10 (non-hard isolation-barrier producer) → CP3-exit probe DEFNs after P13.
  - O9 ruled (RA-178.3): kept as accepted-defensive. Falsifier (a produced route with more than one step) → P13 re-census, once Vase or BunnyRandom reaches A4 routes.
  - O12 (R61 `review_check.py` selector collision) → Review tooling.
  - O14 → P8.
  - **O15c** → RA-190 dyadic exit (Amendment 24); discharged for A2a when TB64 matches. The 4,096-bit guard stays as the backstop. **O15b** (fields-stage `principal_matching` argmin tie; degenerate input only) → CP3-REV.
  - RA-152.5, DEFN-SEAM-NZ (+RA-163.4), RA-146.2/4, RA-45.4. G4-B002 exit row is gated; the discharge decision belongs to CP3-REV.
- **Rules:**
  - CB and TB run on the Linux workflow runner. A TB always runs the full current gate, even after a CLI- or GUI-only CB (RA-187); the latest verified Linux gate is TB78 (899-row manifest `9d2c1ec5…`, ledger v5 81, membership 980); TB79 reused that manifest unchanged and verified 899/899 (membership 980); earlier TB77 (896 `48ef4743…`, 977), TB76 (893 `3b727161…`, 974), TB74 (888 `bb4e771f…`, 969), TB75 (890 `a134d941…`, 971) and TB73 (886 `5d09fa33…`, 967); preceding TB72A used 883 rows and membership 964; TB71 used 881 rows (`f2503dca…`, membership 962); prior TB70 used 880 rows (`a9f964c8…`, membership 961); TB69 used 878 rows (`aaaba077…`, membership 959); TB68 used 873 rows (`3b6b9f42…`, membership 954); TB67 used the 871-row manifest `434e6d37…` (membership 952). Earlier TB65 was 869 rows, TB64 866 rows and TB58 863 rows.
  - One CB per exact patch; implementation agents get only exact patches and frozen manifests. Probe-requiring DEFN and TB-REV turns stay on the Review track. Every gate run needs `MEMBERSHIP_LEDGER`.
  - A mismatch route that needs a probe names `Review (Claude, scratch build)`, and one that needs Linux runtime names its TB (RA-203.1). A registration pins only typed verdicts, topological counts and values already observed on the executing platform (RA-203.2).
  - Before calling an order-dependent result deterministic, run the DESIGN §10.1 metamorphic invariants: source-face row permutation at least. Until O32 closes, P13 registrations pin only typed verdicts and counts shown permutation-invariant: through `global-conformity-baseline`, plus `arrangement` (RA-205).
  - A gated wall-clock bound is set from the Linux runner's ratio for that code (memory-bound sections reach 3.5× macOS), never from a macOS run. Prefer a deterministic counter that kills the regression's mutant, with time as a coarse backstop (RA-206.6).
  - A platform split is localized at the first differing stage that is not a noise carrier (RA-204.2). Before attributing one to numerics, run the census under libc++ `_LIBCPP_DEBUG_RANDOMIZE_UNSPECIFIED_STABILITY` (RA-204.4).
  - **Naming (RA-167.6):** types per `turn_type_from_turn`; DEFN/PLAN IDs carry no `-CB<n>`/`-TB<n>` segment and no final R+letters qualifier.
  - RA-170 (a gate pass says nothing about off-gate tests), RA-171 (self-check every manifest; census rows are OBSERVE), RA-172 (a DEFN needs a reachable exit), RA-174 (verify completeness against the package, not against the gate's own scope), RA-176 (a result that differs by platform is a determinism defect; compute the exact answer before classifying), RA-178 (a test that targets an accepted-defensive guard has no repair exit; witness the guard at its checked factory or retire the test), RA-179 (trace fixture use through helper accessors, not literal grep; confirm per-file flag changes in the built object).
- **Frozen:** stable 66/17/49, debt 1; CP2 491/491 last accepted; TB52 853/0 reviewed Linux candidate; TB60 862/863 latest macOS candidate; TB62 863/863 latest independently reconciled Linux full-gate candidate (ten-target scope); TB61 prior eight-target candidate (TB54 856/857 reviewed macOS, RA-181); RP-01 closed; selector497 frozen and unpromoted; Gate C suspended; PR #8 draft and unmerged.
- Completed per-turn task history before 2026-10-31 was pruned at the user's direction; it is in `CHANGELOG.md`, the per-turn records and git history (`TODO.md` at `4a5578fad`).

## Recorded observations (carried from pruned history)

- [ ] `M5-CP3-TB1-R16-REV-OBS-02` — **RECORDED / NOT FIRING.** Rows 446/447 pin inverse canonical storage. If it fires, classify it as test-authority drift and keep the pin.
- [ ] Review guard (`M5-CP3-TB2-REV-OBS-03`): every Review runs `review_check.py ledgers --base <previous-review-commit>` to catch overwritten ledgers (the tracker and CHANGELOG were each overwritten once and restored).
- [ ] M8-CP2 observations recorded in `Architecture_M6_Frozen_Definitions.md`: `M6-CP1-CB12-REV-OBS-01` (the source-row-order scope of the test-only `make_surface_optimization_overlay`, RA-26) and `M6-CP1-TB12-R1-REV-OBS-02` (the adapter drops A7's cross-sheet site, RA-27b).

---

## Deferred hygiene

- [ ] **Repair `.github/workflows/agent-turn-cleanup.yml` comment handling and trigger safety.** The workflow still deletes **all** PR conversation and inline review comments before its observer step, and creating `.agents/connector-triggers/turn-cleanup/manifest.txt` auto-triggers it. Run `32591251950 / 97075340976` demonstrated 27 conversation-comment deletions. User commit `c359ea925b04471500575a9dcc17bdc6e4bb52d1` explicitly superseded the old prohibition by requiring the manifest/workflow at every turn closeout. Until the workflow is repaired, preserve durable repository evidence before publishing the closeout manifest and treat PR comments as non-durable.

Inherited baseline-red / non-gating fixtures remain frozen in the M1 exclusion register. None may become required-green evidence before its precondition is independently established.

- [ ] `WU2A-TB-CAND-01`: successful-side-subdivision ownership-registry precondition.
- [ ] `WU2B-TB-CAND-01`: hard-rail region-copy valid front-boundary-authority precondition.
- [ ] `WU2B-TB-CAND-02`: side-repair rollback ownership-registry/domain-identity precondition.
- [ ] `WU2B-TB-CAND-03`: authoritative-cell-scope subdivision source-scope reconciliation.
- [ ] `WU2B-TB-CAND-04`: five simplification fixtures need independently proven removable/protected/healing preconditions.
- [ ] `WU2B-TB-CAND-05`: FlowRep mandatory-cycle witness needs `selectionSucceeded=true` before later-cycle evidence is creditable.
- [ ] `RA-REV-23-F3`: dispatch stitch-kind audit through an explicit classifier field rather than probe-name text; add a negative self-test.
- [ ] `RA-REV-22-F6`: remove non-falsifiable validation-used assertions or set them where each gate actually executes.
- [ ] `RA-TB6-H1`: repair repeated `TriMesh::set_mesh` / `DCEL::init` stale halfedge-twin reinitialization outside the R-A fixture path.

## Milestone status

Checkpoint decomposition, per-milestone acceptance mapping, and the path to production-ready are in **`ROADMAP.md`**. Summary only:

- [x] **M0** preserve evidence  ·  [x] **M1** single-authority cutover  ·  [x] **M2** closed stage products
- [x] **M3 — field-aligned curve network.** **CLOSED / ACCEPTED at `M3-CP4c-3-TB48-REV`.** Package113/TB48 is reviewed authority at 405 PASS / 4 RED over the final audit surface, with accepted required-green selector365 at 365/365 and the AU0–AU9 mechanical-witness criterion met. Closure: `M3_Closure_Record.md`.

- [x] **M4** global conformity plan — **CLOSED / ACCEPTED at `M4-CP4-TB3-REV`**. Final runtime authority is package `10591801825` / source `aa6cab176f4f7297c1f9ab20a7a49bf6a00a7431` / selector430 **430/430**. Closure: `M4_Closure_Record.md`; CP4 closure: `M4_CP4_Closure_Record.md`. M4 handed four periodic/relation debts to M5 and one closed-complex debt to M6; R7 Review discharged two M5 debts and R16 Review discharges the remaining two nonzero-Z4 M5 debts. The sole remaining project debt is the M6 closed-complex subject.
- [x] **M5** certificate-carrying chart/quotient relations — **CLOSED / ACCEPTED at `M5-CP4-TB2-REV`.** Final authority is package/source `10814505512 / e284fea7...` under accepted selector449 **449/449**, SHA `d4a0d1b7...d6414`, owners 32/301/75/41. All §13.1 conjuncts 1-8 are accepted; M6 Definition is frozen and M6-CP1 recovery is now active.
- [ ] **M6** occurrence, embedding, independent verification.
- [ ] **M7** disposition and graded degradation — D0–D4 plus the M1 criterion-5 forward re-proof.
- [ ] **M8** module boundaries and operational hardening — `M8-CP3` is the production-ready exit.
- [ ] **Pipeline A.** Unscheduled until Pipeline B is Certified and evidence shows integration would materially improve quality.

## Active product blockers

- [x] **CP4c-3 protected frontier census evidence:** Part XII was first runtime-proved in TB43: 390/393/406/407 executed the producer-owned census predicates and rejected same-domain corruption. `M3-CP4c3-TB40-EXEC-CAND-02` remains historically CLOSED / RUNTIME-PROVED / NON-STABLE. TB45 historically exposed the stale failure-required precondition; package113/TB48 now re-proves all four receipts non-vacuously through `PlanFrontier`.
- [x] **CP4c-3 protected Part XII success-path observability — CLOSED / RUNTIME-PROVED:** package111 ordinals 390/393/406/407 all PASS on `PlanFrontier`, execute the real census predicates, reject same-domain corruption and emit non-vacuous receipts.
- [x] **CP4c-3 ordinal367 independent oracle — CLOSED / RUNTIME-PROVED / NON-STABLE:** TB47/package112 PASSes ordinal367 under the frozen high-side-only rule; package112 is promoted. Accepted ordinal307 remains a separately recorded latent stale equality and is unchanged.
- [x] **CP4c-3 ordinals 371/372 test coupling:** TB21's atlas-scoped accessor makes both identities execute their unchanged assertions and **PASS**. `M3-CP4c3-TB10-REV-CAND-01` is CLOSED / runtime proved.
- [x] **CP4c-3 ordinal 391 diagnostic dependency:** TB22 ordinal 391 PASSes; sphere is explicitly skipped with `reason=ordinal368-open` while mechanical/torus evidence runs. `M3-CP4c3-TB21-CAND-02` is CLOSED / runtime proved / non-stable.

- [x] **CP4c-3 ordinal370 empty closed network — CLOSED / RUNTIME-PROVED / NON-STABLE:** package113 ordinal370 PASSes under the frozen identity requiring `EmptyNetworkOnClosedSurface = 6` plus a non-empty `sourceFace` locus. TB48-REV promotes package113 and closes `M3-CP4c2-TB-X2-R8-CAND-02` without changing stable accounting.
- [ ] **CP4c-3 ordinal 374 (deferred, different owner):** the folded-cone AY5 witness declares a flat-star field (`effort ≡ 0`, no singularities) on a star with `Θ = 3π/2`, so the atlas rejects it with `CycleTransportMismatch`. Corrective is test-only — derive matching/effort/singularities with `directional::fields::principal_matching`, keep the exact expected-owner derivation, certify against the whole admissibility chain. Selector 374 stays byte-frozen and is **not** withdrawn. TB8 repeated this pre-classified stop; it adds no new product evidence.
- [ ] **Prescribed sphere A2a′ upstream error:** ordinal 368 is now repeatedly measured report-only at `RotationSystemInconsistent → TraceEventPositionInvalid`, trace 2/event 30, `NoCarrierMatch / SourceEdgeUnavailable`. AL4 still forbids a sphere semantic fix until separately reviewed.
- [ ] `G4-B001 / PR8-R034 / G4-R007`: direct torus final `LocalSheetMismatch` (last measured 0/3 at artifact `9031804178`, pre-M1). **M6-DEFN disposition:** the original hard-rail→sheet root is absent from current source (production passes an empty isolation-barrier set). Carried as a direct-production evidence debt to **`M6-CP3`** (strict torus 3/3 re-proof). Unmeasured since then; do not weaken `LocalSheetMismatch`.
- [x] `G4-B002` main exact-torus hard-rail pairing blocker — **CLOSED / RECOVERY PROVED at M4-CP3-TB8-REV** on accepted package `10307919492` / selector408 **408/408**. The three produced-witness debts remain open: one closed-complex debt is M6-owned after DEFN-R2 and two periodic debts are M5-owned after DEFN-R1. This checkbox closes the blocker, not those debt items.
- [x] `G4-B003`: nonzero periodic Z4 production — **DISCHARGED at M5 R16 Review**; both direct-production debts are runtime/review proved.
- [ ] `G4-B004`: positive multi-isolation quotient witness. **M5 producer half ACCEPTED / DISCHARGED at `M5-CP4-TB2-REV`; M6 representative-consumption half OPEN.** Selector449 final authority proves the same-region producer join. `M6-DEFN` item 7 now owns representative exact-once materialization/consumption, embedding and independent verifier proof without weakening or reconstructing the producer fact.
- [ ] Bunny/Vase representative production and resource acceptance — later product gates.

## Design and calibration backlog

- [ ] Own the closed-rail cardinality contract once at the rail product boundary rather than re-guarding both closed representations at every consumer.
- [ ] **`tools/selector_manifest.py` drift (found 2026-11-09):** its ROLE table predates the hand-maintained roles of selectors 427–449 (accepted 449, historical prefixes 427/430/448). Duplicate-number rows (373, 380, 403, 408) sort by filesystem glob order. Regenerating therefore rewrites 14 rows of `Required_Green_Selector_Manifest.md`. Fix the ROLE table and sort by (number, name) in a tooling turn, then regenerate once.
- [ ] Calibrate `T5` quality/resource thresholds from measured baselines before any milestone asserts a quality gate.
- [ ] Correct `DESIGN.md` section 6.7 invariant 2 so D1 `QualityRelaxed` consistently records missed quality gates.
- [ ] Define the M7 degraded producer algorithm and its fixed-boundary completion proof.
- [ ] **Audit every remaining `kBranchTopologyTolerance` comparison for dimensional coherence.**
  `direction_in_incident_vertex_sector` compares a Gram **determinant** — an area-squared quantity — to
  `1e-10`. After E2/E3 the surviving uses are admissibility guards only, but their scale is arbitrary and
  mesh-size dependent. Not a CP4c-0 measure; do not fold it into CB2.
- [ ] **Sweep for other tolerant-selector / exact-consumer seams.** CP4c-0 found the pattern three times
  in one subsystem (flow classification, vertex sector, cross-edge flow). The same audit is owed wherever
  an exact authority was introduced downstream of a `double` decision.
