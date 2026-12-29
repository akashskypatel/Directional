import sys
path = sys.argv[1]
s = open(path).read()
old = """    admitted = stopInside || arrivalContinued;
  }"""
new = """    // SCRATCH TRIAL (round 11): a terminal run to the far corner. The line's last segment, every
    // visit of the arc along a mesh edge (edge-only, no cut), and the far vertex ends the line.
    const bool terminalFarEnd =
        !stopInside && weights[corner].is_zero() && !weights[farCorner].is_zero() &&
        segmentIndex + 1U == trace.segments.size() &&
        std::all_of(visits.begin(), visits.end(), [](const detail::ArcFaceVisit &visit) {
          return !visit.cut.has_value() && visit.edgeSideOrbit.has_value();
        });
    admitted = stopInside || arrivalContinued || terminalFarEnd;
  }"""
assert s.count(old) == 1, s.count(old)
s = s.replace(old, new)
if "#include <algorithm>" not in s:
    raise SystemExit("algorithm include missing")
open(path, "w").write(s)
print("TERMINAL_FAR_PATCHED")
