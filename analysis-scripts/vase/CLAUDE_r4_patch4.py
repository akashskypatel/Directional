import pathlib, sys
ROOT = pathlib.Path('/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region')
P = ROOT / 'src/src/pipeline/RemeshPipeline.cpp'
t = P.read_text()
if 'remesh_from_raw_cross_field_impl_with_stage_products_product' in t:
    sys.exit('ALREADY_PATCHED4')
START = '  // CLAUDE_R4 (scratch only; unset = product path below).'
END = '  if (result.is_produced() || !first.closed || !first.infeasible) {'
assert t.count(START) == 1 and t.count(END) == 1, (t.count(START), t.count(END))
a = t.index(START)
b = t.index(END)
assert a < b
t = t[:a] + t[b:]
HEAD_OLD = 'RemeshResult remesh_from_raw_cross_field_impl_with_stage_products(\n'
assert t.count(HEAD_OLD) == 1, t.count(HEAD_OLD)
t = t.replace(HEAD_OLD, 'RemeshResult remesh_from_raw_cross_field_impl_with_stage_products_product(\n')
TAIL_OLD = '  if (connected.is_produced() && connectedBalance.positiveBalance) return connected;\n  return result;\n}\n'
assert t.count(TAIL_OLD) == 1, t.count(TAIL_OLD)
WRAPPER = r'''
// CLAUDE_R4 (scratch only; unset = product path). When the product's result is refused, one pass
// with both steps at the requested length (mode "join": the join alone). That pass is returned only
// when it produces with a positive balance; otherwise the product's refusal stands.
RemeshResult remesh_from_raw_cross_field_impl_with_stage_products(
    const TriMesh &meshWhole, const Eigen::MatrixXd &rawCrossField,
    const RemeshOptions &options,
    const fields::CrossFieldResult *authoritativeCrossField,
    SurfaceCellComponentStageProducts *componentProducts,
    const SurfaceCellFeatureRailStage *prebuiltStage,
    const CrossFieldOrigin origin) {
  RemeshResult result = remesh_from_raw_cross_field_impl_with_stage_products_product(
      meshWhole, rawCrossField, options, authoritativeCrossField, componentProducts,
      prebuiltStage, origin);
  const char *r4Mode = std::getenv("CLAUDE_R4");
  if (r4Mode == nullptr || result.is_produced()) return result;
  const double r4Length = derive_absolute_target_length(meshWhole.V, options);
  LayoutBalanceReceipt r4Balance;
  RemeshResult r4Pass = remesh_from_raw_cross_field_single_pass(
      meshWhole, rawCrossField, options, authoritativeCrossField, componentProducts,
      prebuiltStage, origin, r4Length, true, &r4Balance);
  std::fprintf(stderr,
               "CLAUDE_R4_PASS mode=%s length=%.17g pass_produced=%d pass_closed=%d "
               "pass_infeasible=%d pass_positive=%d\n",
               r4Mode, r4Length, r4Pass.is_produced() ? 1 : 0, r4Balance.closed ? 1 : 0,
               r4Balance.infeasible ? 1 : 0, r4Balance.positiveBalance ? 1 : 0);
  if (r4Pass.is_produced() && r4Balance.positiveBalance) return r4Pass;
  return result;
}
'''
t = t.replace(TAIL_OLD, TAIL_OLD + WRAPPER)
P.write_text(t)
print('PATCH4_OK')
