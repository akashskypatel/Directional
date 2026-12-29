# CLAUDE_patch_validator_route_gate.py (scratch, round 17): the scratch chain partition check ran on every baseline when
# CLAUDE_CHAIN_VALIDATE=1, including the unchained route (arm A), where it refused a correct baseline. It now runs only
# on the chained route, which is the only route that fills input.chainStops.
import sys
path = sys.argv[1] + "/src/geometry/GlobalConformityBaselineValidator.cpp"
text = open(path).read()
old = "  if (network != nullptr && chain_validation_enabled()) {  // SCRATCH CHAIN VALIDATION\n"
new = "  if (network != nullptr && chain_validation_enabled() && !input.chainStops.empty()) {  // SCRATCH CHAIN VALIDATION (chained route only)\n"
assert text.count(old) == 1, text.count(old)
open(path, "w").write(text.replace(old, new))
print("CLAUDE_ROUTE_GATE_PATCH_OK")
