import sys
S = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"
path = "src/authority/FieldTransportAtlas.cpp"
old = '''        for (auto it = classes.begin(); it != classes.end();) {
          if (interiorByRun[runByFan[incidenceFanIndex[it->second.front()]]] < 2U) {'''
new = '''        if (trial_inward_launch_enabled()) {
          directional::diagnostic_stderr() << "CLAUDE_TRIAL_RUNS singularity="
                    << singularity.id.index() << " sourceVertex="
                    << singularity.sourceVertex.index() << " fan=" << fanSize
                    << " barrierRadials=";
          for (std::size_t i = 0U; i < fanSize; ++i) {
            if (radialIsBarrier[i]) directional::diagnostic_stderr() << i << ',';
          }
          directional::diagnostic_stderr() << " runs=";
          for (const auto &[run, count] : interiorByRun) {
            directional::diagnostic_stderr() << run << ':' << count << ' ';
          }
          directional::diagnostic_stderr() << " classFans=";
          for (const auto &[unusedRoot, classIndices] : classes) {
            (void)unusedRoot;
            directional::diagnostic_stderr() << incidenceFanIndex[classIndices.front()]
                      << '(' << classIndices.size() << ')';
          }
          directional::diagnostic_stderr() << " straddleFans=";
          for (const std::size_t fanIndex : edgePortFanIndex) {
            directional::diagnostic_stderr() << fanIndex << ' ';
          }
          directional::diagnostic_stderr() << '\\n';
        }
''' + old
with open(S + path) as f:
    text = f.read()
if text.count(old) != 1:
    sys.exit("anchor count %d" % text.count(old))
with open(S + path, "w") as f:
    f.write(text.replace(old, new))
print("patched runs print")
