# CLAUDE_patch_corner_walk.py (scratch, round 17): a corner begins a chain occurrence whose walk entry sits at the
# identifying (front) arc, which can be later in region order for a reversed occurrence. Map each corner to the
# first walk ordinal at or after it (cyclic). Exact matches are unchanged.
import sys
root = sys.argv[1] + "/src/geometry/"

def patch(path, old, new, count):
    text = open(path).read()
    got = text.count(old)
    assert got == count, (path, got, count)
    open(path, "w").write(text.replace(old, new))

prod = root + "GlobalConformityBaseline.cpp"
patch(prod,
"""    const auto found = std::find(walkOrdinals.begin(), walkOrdinals.end(),
                                 corner.boundaryOrdinal);
    if (found == walkOrdinals.end()) return std::nullopt;
    corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()),
                         corner.quarterTurns);
""",
"""    // SCRATCH (round 17): a corner begins a chain occurrence (corner nodes are chain stops); the
    // occurrence's walk entry is its identifying arc, which for a reversed occurrence is later in
    // region order. Take the first walk ordinal at or after the corner, cyclically.
    if (walkOrdinals.empty()) return std::nullopt;
    auto found = std::lower_bound(walkOrdinals.begin(), walkOrdinals.end(), corner.boundaryOrdinal);
    if (found == walkOrdinals.end()) found = walkOrdinals.begin();
    corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()),
                         corner.quarterTurns);
""", 1)

val = root + "GlobalConformityBaselineValidator.cpp"
patch(val,
"""    const auto found = std::find(walkOrdinals.begin(), walkOrdinals.end(), corner.boundaryOrdinal);
    if (found == walkOrdinals.end()) return std::nullopt;
    corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()), corner.quarterTurns);
""",
"""    // SCRATCH (round 17): first walk ordinal at or after the corner, cyclic (see producer).
    if (walkOrdinals.empty()) return std::nullopt;
    auto found = std::lower_bound(walkOrdinals.begin(), walkOrdinals.end(), corner.boundaryOrdinal);
    if (found == walkOrdinals.end()) found = walkOrdinals.begin();
    corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()), corner.quarterTurns);
""", 1)
patch(val,
"""      const auto found = std::find(walkOrdinals.begin(), walkOrdinals.end(),
                                   corner.boundaryOrdinal);
      if (found == walkOrdinals.end()) return std::nullopt;
      corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()),
                           corner.quarterTurns);
""",
"""      // SCRATCH (round 17): first walk ordinal at or after the corner, cyclic (see producer).
      if (walkOrdinals.empty()) return std::nullopt;
      auto found = std::lower_bound(walkOrdinals.begin(), walkOrdinals.end(), corner.boundaryOrdinal);
      if (found == walkOrdinals.end()) found = walkOrdinals.begin();
      corners.emplace_back(static_cast<std::size_t>(found - walkOrdinals.begin()),
                           corner.quarterTurns);
""", 1)
print("CLAUDE_CORNER_WALK_PATCH_OK")
