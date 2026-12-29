import sys
S = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_inward_trial/"

def patch(path, old, new, count=1):
    with open(S + path) as f:
        text = f.read()
    n = text.count(old)
    if n != count:
        sys.exit("ANCHOR COUNT %d (want %d) in %s: %r" % (n, count, path, old[:90]))
    with open(S + path, "w") as f:
        f.write(text.replace(old, new))
    print("patched", path, n)

# (a) pass the rail facts at both chain-domain calls in the pipeline
patch("src/pipeline/RemeshPipeline.cpp",
'''        geometry::inside_region_quad_chain_domain(*globalTopologyPlanProduct,
                                                  *fieldAlignedNetworkProduct,
                                                  *globalConformityBaselineProduct);''',
'''        geometry::inside_region_quad_chain_domain(*globalTopologyPlanProduct,
                                                  *fieldAlignedNetworkProduct,
                                                  *globalConformityBaselineProduct,
                                                  railCorners);''')
patch("src/pipeline/RemeshPipeline.cpp",
'''               geometry::inside_region_quad_chain_domain(*globalTopologyPlanProduct,
                                                         *fieldAlignedNetworkProduct,
                                                         *globalConformityBaselineProduct))''',
'''               geometry::inside_region_quad_chain_domain(*globalTopologyPlanProduct,
                                                         *fieldAlignedNetworkProduct,
                                                         *globalConformityBaselineProduct,
                                                         railCorners))''')

# (b) the sharp-edge stop only with the trial switch on
patch("src/geometry/SurfaceCellTracing.cpp",
'''      if (railStop.has_value()) {
        FieldVertexTransitDecision stop(currentFace, currentBranch, *audit);''',
'''      if (railStop.has_value() && authority::trial_inward_launch_enabled()) {
        FieldVertexTransitDecision stop(currentFace, currentBranch, *audit);''')

# (e) branch printed as a number, not a raw byte
patch("src/geometry/SurfaceCellTracing.cpp",
'''                    << " branch=" << attachment.branch.value()''',
'''                    << " branch=" << static_cast<int>(attachment.branch.value())''')

# (d) condition 17: do the two paths share exact points at the contact
patch("src/geometry/SurfaceCellTracing.cpp",
'''                  << " struckClaimedBy="
                  << (claim == claimants.end() ? std::string("none")
                                               : std::to_string(claim->second.index()))
                  << "\\n";
      }''',
'''                  << " struckClaimedBy="
                  << (claim == claimants.end() ? std::string("none")
                                               : std::to_string(claim->second.index()))
                  << " contactSegment=" << trace.terminalContact->struckSegmentIndex
                  << " contactBary="
                  << trace.terminalContact->barycentric[0].to_double() << ","
                  << trace.terminalContact->barycentric[1].to_double() << ","
                  << trace.terminalContact->barycentric[2].to_double() << "\\n";
        if (claim != claimants.end()) {
          const auto points = [](const FieldAlignedCandidateTrace &value) {
            std::vector<authority::ExactSourcePoint> list;
            for (std::size_t segment = 0U; segment < value.segments.size(); ++segment) {
              const auto pieces =
                  exact_trace_segment_detail::exact_trace_segment_pieces(value, segment);
              if (!pieces) continue;
              for (const auto &piece : *pieces) {
                list.push_back(piece.first);
                list.push_back(piece.second);
              }
            }
            return list;
          };
          const auto arriving = trace_for(claim->second);
          const auto struckPoints = points(*struck);
          const auto arrivingPoints = points(*arriving);
          std::size_t shared = 0U;
          for (const auto &point : struckPoints) {
            if (std::find(arrivingPoints.begin(), arrivingPoints.end(), point) !=
                arrivingPoints.end()) {
              ++shared;
            }
          }
          std::cerr << "CLAUDE_TRIAL_CO17_PATHS struckPoints=" << struckPoints.size()
                    << " arrivingTrace=" << arriving->id.index()
                    << " arrivingPoints=" << arrivingPoints.size()
                    << " struckPointsOnArriving=" << shared << "\\n";
        }
      }''')
