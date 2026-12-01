# M6-CP3-TB-REV-208 — adversarial review (2026-12-01 UTC)

## Situation

TB208 ran 1093/1093 test rows PASS. Its result is `15462494323` (run `46595867886`), and its candidate is `15460192167` (ZIP `1d5eb089dc8311c9f53e03a0027997451e9a54fbd24751b8c383c67dd7254234`). The candidate contains zero `M3_CP4AB_FRAGMENT_DIAG` tokens. Receipts 1045 through 1087 are equal to TB207, and rows 1092 and 1093 PASS.

The frozen CE4 merged raw-log equality gate is RED at rows 645, 669, 686 and 1006. TB-REV-208 classified this as a non-stable evidence-capture defect and froze `DEFN-P13-STREAM-OUTPUT-EVIDENCE` as the successor.

This is a runtime-free static review at `a0e93b415`. Nothing was built or run. I spot-checked the cited lines against HEAD. CB-245 is already on the branch (`eed5f5599`), so the `:2589` call is gated and the `:1900` write now occurs only when the flag is set.

## Verdict

- TB-REV-208's facts are upheld. The gate is RED as frozen. There is no retrospective waiver and no gate credit. The product data show no demonstrated change.
- Its non-stable classification is not established. The static evidence points to a deterministic cause instead (YY1).
- The successor is realigned to a narrow, decisive replay before any harness redesign.
- The owner's Certified-vs-D1 decision is still pending.

## Findings

**YY1 — a deterministic flush-point shift caused by CB-245 (static; not proven at runtime).**

- Every moved line is a test `std::cout` record written on the main thread with `'\n'`. Examples are `FieldAlignedCurveNetworkTests.cpp` lines 15335, 15349, 17035, 17138, 24115 and 24181. They move relative to the product's unguarded `std::clog` lines in `src/authority/FieldTransportAtlas.cpp` (`:643` and `:917` among its nine clog lines). No test code uses threads.
- Same-stream order is preserved in all four rows. Rows 645 and 686 show a stdout record split mid-line at a different point. That is the signature of a block-buffer flush boundary.
- In standard C++, `std::cerr` is tied to `std::cout` and is unit-buffered, so each `cerr` write flushes stdout first. `std::clog` does neither. The driver merges stderr into the same raw log (`.agents/Directional/tools/m6_cp3_local_gate_driver.py`, lines 137–144, `stderr=subprocess.STDOUT`).
- CB-245's product change removed the default-on `std::cerr` write at `GlobalTopologyPlan.cpp:1900`. Each such write had flushed stdout. All four rows reach `GlobalTopologyPlan::make` (through `RemeshPipeline.cpp:12990`) and the atlas clog writes.
- These rows were exact or N1-only in TB206 and TB207, and they first differ in TB208, immediately after CB-245.
- Prediction: a replay of the identical TB208 package reproduces byte-identical merged logs, modulo N1 and N2.
- Falsifiers:
  - If the replay differs, the order is genuinely non-stable, and the TB-REV-208 recommendation applies.
  - Optional cause check: running the same build with `DIRECTIONAL_CP4AB_FRAGMENT_DIAGNOSTICS=1` should restore the pre-CB-245 relative order of the four records. This check is not required for closure.

**YY2 — CE4 was ill-posed (Review Agent own error).** It required merged two-stream byte order to survive a change that removes a stdout-flushing stream write. A merged stdout and stderr log is not a stable comparison object across such changes. TB-REV-208 correctly refused to waive it.

**YY3 — the TB-REV-208 successor is overbuilt as the next step.** Per-stream capture is the right long-term evidence design, so it is carried (YY4). But a full DEFN, a harness CB and a re-execution premised on non-stability should not come before one cheap replay that decides between the hypotheses. The realignment is the TB-EXEC-208R immutable replay first.

**YY4 (carried) — per-stream capture.** Adopt prospective separate stdout and stderr capture, with per-stream N1/N2 comparison, at the next authorized harness change, or immediately if the replay is unequal.

**YY5 (carried; product quality, same class as XX1) — unconditional library diagnostics.** The source contains 122 `std::clog` lines, for example `src/authority/FieldTransportAtlas.cpp` and `EmbeddedGraphTopology.cpp`, plus `cerr` writes in `Integrate.cpp`, `GenerateMesh.cpp`, `TriFlowSimplification.cpp`, `ReadOBJ.cpp` and `ReadOFF.cpp`. I found no guard for the FieldTransportAtlas or EmbeddedGraphTopology writes. Unguarded library output pollutes evidence, and under parallel components it can interleave across threads. This is carried to a tier-neutral DEFN after 65D. It is not part of the replay.

**UU3 position.** The product-output obligation is evidenced by row 1093 (both runs produced; bitwise product, lineage, oracle and final-validation authority compared) and row 1092 (zero default diagnostics). Stage products are internal, and row 1091 covers them by outcome match. UU3 is declared closed only if TB-REV-208R accepts a byte-equal replay. Until then it stays open.

## Own errors (Review Agent)

- (a) YY2: CE4 required merged-stream order to survive a stream-removing change.
- (b) The CE1 side-effect analysis checked that the `:1900` write had no non-printing side effects, but missed its stream side effect: the `cerr` tie flushes stdout.

## Realigned successor and frozen replay rules

The successor is `M6-CP3-TB-EXEC-208R-IMMUTABLE-REPLAY`. The rules are as follows.

- Execute the identical TB208 candidate package (artifact `15460192167`) with no rebuild and no change to source, tests, selectors or harness. Use the same gate TSV `c7a93fe19739dacf0b5cc84bbfc4aab2848458fc1e00f2c844f7e3da5a085470`, the same selectors and the same driver.
- Verify the package identity first. STOP if the package is unavailable or its identity differs.
- Required:
  - 1093/1093 PASS;
  - ledger, selector and receipt hashes equal to TB208;
  - zero `M3_CP4AB_FRAGMENT_DIAG` tokens;
  - every row's merged raw log equal to TB208 result `15462494323` under N1 (GoogleTest elapsed time) and N2 (CRLF) only. No stripping is needed, since both sides are after CB-245. Tolerance is zero.
- On any unequal row, record the exact moved records with line numbers on each side. Make no further normalization, and route to TB-REV-208R without adapting.
- No local execution of project binaries by the review.

## Turn sequence

1. **`M6-CP3-TB-EXEC-208R-IMMUTABLE-REPLAY` (NEXT).** The replay, as frozen above.
2. **TB-REV-208R.** If the replay is equal, YY1 is deterministic. TB208 becomes the merged-log reference, and UU3 closes on rows 1092 and 1093 plus the replay. If it is unequal, the successor is `DEFN-P13-STREAM-OUTPUT-EVIDENCE` per TB-REV-208.
3. **The owner's Certified-vs-D1 decision,** at any time.
4. **DEFN 65D.** SA3/AC2 summed admissions, option-off first, 27-row timing and the flip after UU3 is closed. Per-stream capture (YY4) is adopted at this turn's first harness change.
5. **O53/HH1 → GG3 → Vase → O50 → O41 and the switch.** YY5 (library-diagnostics gating) is a DEFN carried after 65D.

## Closeout

| Duty | Answer |
|---|---|
| Prior obligations | TB-REV-208's facts are upheld; the gate stays RED with no waiver. UU3 remains open until the replay. YY4 and YY5 are carried. |
| Owner | Certified-vs-D1 pending. Not decided here. |
| Boundary | Runtime-free static review. Documentation only: no product, test, harness, selector or gate change. |
