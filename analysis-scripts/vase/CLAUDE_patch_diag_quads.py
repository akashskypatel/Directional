#!/usr/bin/env python3
# CLAUDE_patch_diag_quads.py (scratch, round 17): print-only diagnostics of the lifted-quad check. Reads the pre-diagnostic
# backups in CLAUDE_diag_pre/ and writes the patched files into src/src/geometry/. With CLAUDE_TRIAL_QUAD_ALL=1 (and
# CLAUDE_TRIAL_CORNER_REPORT=1) every failing quad of every region is printed and the first failure is returned as before.
# With CLAUDE_TRIAL_SPAN_DUMP=1 the size field's metric and preferred count and the balanced count of each span are printed.
import os
import sys

ROOT = "/private/tmp/claude-501/s/404426591759/scratchpad/CLAUDE_vase_region"
BK = os.path.join(ROOT, "CLAUDE_diag_pre")
OUT = os.path.join(ROOT, "src", "src", "geometry")


def rep(text, old, new):
    assert text.count(old) == 1, ("anchor count", text.count(old), old[:80])
    return text.replace(old, new)


# ---------------- RegionQuadSupport.cpp ----------------
t = open(os.path.join(BK, "RegionQuadSupport.cpp")).read()
t = rep(t, "#include <set>\n#include <utility>\n",
        "#include <cstdlib>\n#include <set>\n#include <string>\n#include <utility>\n")

HEADER = '''  // SCRATCH PRINT-ONLY (round 17, CLAUDE_TRIAL_QUAD_ALL=1 with CLAUDE_TRIAL_CORNER_REPORT=1): report every failing quad
  // of the region, then return the first failure exactly as the unmodified check does. The rim dump uses its own work
  // budget, so the check's budget and outcome are unchanged.
  const bool printAll = region_trial::corner_report() && std::getenv("CLAUDE_TRIAL_QUAD_ALL") != nullptr;
  if (printAll) {
    WorkBudget diagBudget(workLimit);
    ArithmeticWork diagWork(diagBudget);
    std::cout << "CLAUDE_REGION_SIDES region=" << region.index() << " counts=";
    for (std::size_t k = 0U; k < 4U; ++k) {
      const std::size_t end = k == 3U ? disc.boundary.size() : disc.sideStarts[k + 1U];
      std::cout << (k == 0U ? "" : ",") << (end - disc.sideStarts[k]);
    }
    std::cout << "\\n";
    const auto oldPrecision = std::cout.precision(17);
    for (std::size_t j = 0U; j < disc.boundary.size(); ++j) {
      const std::size_t vertex = disc.boundary[j];
      if (vertex >= disc.vertexCount) continue;
      std::size_t side = 0U;
      for (std::size_t k = 0U; k < 4U; ++k) {
        if (j >= disc.sideStarts[k]) side = k;
      }
      const bool isCorner =
          std::find(disc.sideStarts.begin(), disc.sideStarts.end(), j) != disc.sideStarts.end();
      const auto position = evaluate_exact_source_point(sourceVertices, support.sourcePoints[vertex], diagWork);
      std::cout << "CLAUDE_RIM region=" << region.index() << " j=" << j << " vertex=" << vertex << " side=" << side
                << " corner=" << (isCorner ? 1 : 0);
      if (const auto *point = std::get_if<Eigen::Vector3d>(&position)) {
        std::cout << " pos=" << (*point)[0] << "," << (*point)[1] << "," << (*point)[2];
      } else {
        std::cout << " pos=unevaluated";
      }
      std::cout << "\\n";
    }
    std::cout.precision(oldPrecision);
  }
  const auto check_quad = [&](const std::size_t q) -> std::optional<QuadVertexSupportFailure> {
    std::array<Vector, 4> corner;
'''
t = rep(t, "  for (std::size_t q = 0U; q < disc.quads.size(); ++q) {\n    std::array<Vector, 4> corner;\n", HEADER)

t = rep(t, "    if (std::all_of(sign.begin(), sign.end(), [](const int s) { return s > 0; })) continue;\n",
        "    if (std::all_of(sign.begin(), sign.end(), [](const int s) { return s > 0; })) return std::nullopt;\n")

DETAIL = '''    if (printAll) {
      // SCRATCH PRINT-ONLY: exact turn data of this failing quad, printed in binary64.
      using Xyz = std::array<double, 3>;
      const auto sub = [](const Xyz &a, const Xyz &b) { return Xyz{a[0] - b[0], a[1] - b[1], a[2] - b[2]}; };
      const auto dotp = [](const Xyz &a, const Xyz &b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
      const auto crossp = [](const Xyz &a, const Xyz &b) {
        return Xyz{a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
      };
      const auto norm = [&](const Xyz &a) { return std::sqrt(dotp(a, a)); };
      const auto source_xyz = [&](const std::size_t index) {
        const auto row = static_cast<Eigen::Index>(index);
        return Xyz{sourceVertices(row, 0), sourceVertices(row, 1), sourceVertices(row, 2)};
      };
      std::array<Xyz, 4> P{};
      for (std::size_t c = 0U; c < 4U; ++c) {
        for (std::size_t k = 0U; k < 3U; ++k) P[c][k] = corner[c][k].get_d();
      }
      const Xyz n{normal[0].get_d(), normal[1].get_d(), normal[2].get_d()};
      const double nn = norm(n);
      const Xyz nhat = nn > 0.0 ? Xyz{n[0] / nn, n[1] / nn, n[2] / nn} : Xyz{0.0, 0.0, 0.0};
      std::array<double, 4> edge{};
      for (std::size_t c = 0U; c < 4U; ++c) edge[c] = norm(sub(P[(c + 1U) % 4U], P[c]));
      const double shortEdge = *std::min_element(edge.begin(), edge.end());
      const double lengthQ = std::max((edge[0] + edge[2]) / 2.0, (edge[1] + edge[3]) / 2.0);
      const double widthQ = std::min((edge[0] + edge[2]) / 2.0, (edge[1] + edge[3]) / 2.0);
      const auto oldPrecision = std::cout.precision(12);
      std::cout << "CLAUDE_QUAD_DETAIL region=" << region.index() << " quad=" << q << " signs=" << sign[0] << ","
                << sign[1] << "," << sign[2] << "," << sign[3] << " crossing=" << (crossing ? 1 : 0)
                << " normal=" << n[0] << "," << n[1] << "," << n[2] << " normalNorm=" << nn
                << " shortEdge=" << shortEdge << " length=" << lengthQ << " width=" << widthQ << " edges=" << edge[0]
                << "," << edge[1] << "," << edge[2] << "," << edge[3] << "\\n";
      for (std::size_t c = 0U; c < 4U; ++c) {
        const std::size_t prev = (c + 3U) % 4U;
        const std::size_t next = (c + 1U) % 4U;
        const Xyz in = sub(P[c], P[prev]);
        const Xyz out = sub(P[next], P[c]);
        const Xyz chord = sub(P[next], P[prev]);
        const double turnDeg =
            std::atan2(dotp(crossp(in, out), nhat), dotp(in, out)) * 180.0 / 3.14159265358979323846;
        const double offset = dotp(crossp(sub(P[c], P[prev]), chord), nhat) / std::max(norm(chord), 1e-300);
        const std::size_t vertex = disc.quads[q][c];
        std::string cls = "interior";
        const auto where = std::find(disc.boundary.begin(), disc.boundary.end(), vertex);
        if (where != disc.boundary.end()) {
          const auto j = static_cast<std::size_t>(where - disc.boundary.begin());
          std::size_t side = 0U;
          for (std::size_t k = 0U; k < 4U; ++k) {
            if (j >= disc.sideStarts[k]) side = k;
          }
          const bool isCorner =
              std::find(disc.sideStarts.begin(), disc.sideStarts.end(), j) != disc.sideStarts.end();
          cls = std::string(isCorner ? "corner" : "side") + std::to_string(side);
        }
        const authority::ExactSourcePoint &point = support.sourcePoints[vertex];
        const auto face_ids = [](const authority::SourceFaceTopologyKey &face) {
          return std::array<std::size_t, 3>{face.vertices()[0].index(), face.vertices()[1].index(),
                                            face.vertices()[2].index()};
        };
        std::string kind = "?";
        std::vector<std::array<std::size_t, 3>> under;
        if (const auto *vp = std::get_if<authority::SourceVertexId>(&point)) {
          kind = "V" + std::to_string(vp->index());
        } else if (const auto *ep = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
          kind = "E" + std::to_string(ep->edge.first().index()) + "-" + std::to_string(ep->edge.second().index());
        } else if (const auto *fp = std::get_if<authority::ExactSourceFacePoint>(&point)) {
          kind = "F";
          under.push_back(face_ids(fp->face));
        }
        if (fill != nullptr) {
          for (const RegionFillTriangle &triangle : fill->triangles) {
            bool touches = false;
            if (const auto *vp = std::get_if<authority::SourceVertexId>(&point)) {
              touches = std::any_of(triangle.face.vertices().begin(), triangle.face.vertices().end(),
                                    [&](const authority::SourceVertexId &w) { return w == *vp; });
            } else if (const auto *ep = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
              const auto &fv = triangle.face.vertices();
              const bool hasFirst = std::any_of(fv.begin(), fv.end(),
                                                [&](const authority::SourceVertexId &w) { return w == ep->edge.first(); });
              const bool hasSecond = std::any_of(fv.begin(), fv.end(),
                                                 [&](const authority::SourceVertexId &w) { return w == ep->edge.second(); });
              touches = hasFirst && hasSecond;
            }
            if (touches) {
              const auto ids = face_ids(triangle.face);
              if (std::find(under.begin(), under.end(), ids) == under.end()) under.push_back(ids);
            }
          }
        }
        double maxFaceAngle = 0.0;
        std::string faceList;
        for (const auto &ids : under) {
          const Xyz a = source_xyz(ids[0]);
          const Xyz b = source_xyz(ids[1]);
          const Xyz d = source_xyz(ids[2]);
          const Xyz fn = crossp(sub(b, a), sub(d, a));
          const double fnn = norm(fn);
          if (fnn > 0.0 && nn > 0.0) {
            const double cosine = std::max(-1.0, std::min(1.0, dotp(fn, nhat) / fnn));
            maxFaceAngle = std::max(maxFaceAngle, std::acos(cosine) * 180.0 / 3.14159265358979323846);
          }
          faceList += (faceList.empty() ? "" : ";") + std::to_string(ids[0]) + "-" + std::to_string(ids[1]) + "-" +
                      std::to_string(ids[2]);
        }
        std::cout << "  corner c=" << c << " vertex=" << vertex << " point=" << kind << " class=" << cls
                  << " pos=" << P[c][0] << "," << P[c][1] << "," << P[c][2] << " turnDeg=" << turnDeg
                  << " offset=" << offset << " offsetOverShort=" << (shortEdge > 0.0 ? offset / shortEdge : 0.0)
                  << " faceMaxAngleDeg=" << maxFaceAngle << " faces=" << faceList << "\\n";
      }
      std::cout.precision(oldPrecision);
    }
'''
t = rep(t, "    return refused_at(crossing ? Reason::LiftedQuadSelfIntersecting : Reason::LiftedQuadNotPositive,\n                      q);\n  }\n  return std::nullopt;\n}\n",
        DETAIL + "    return refused_at(crossing ? Reason::LiftedQuadSelfIntersecting : Reason::LiftedQuadNotPositive,\n                      q);\n  };\n"
        "  std::optional<QuadVertexSupportFailure> first;\n"
        "  for (std::size_t q = 0U; q < disc.quads.size(); ++q) {\n"
        "    const auto failure = check_quad(q);\n"
        "    if (!failure) continue;\n"
        "    if (!printAll) return failure;\n"
        "    std::cout << \"CLAUDE_QUAD_FAIL region=\" << region.index() << \" quad=\" << q << \" reason=\"\n"
        "              << quad_vertex_support_failure_reason_name(failure->reason) << \"\\n\";\n"
        "    if (!first) first = failure;\n"
        "  }\n"
        "  return first;\n}\n")
open(os.path.join(OUT, "RegionQuadSupport.cpp"), "w").write(t)

# ---------------- RegionQuadMeshChain.cpp ----------------
t = open(os.path.join(BK, "RegionQuadMeshChain.cpp")).read()
t = rep(t, "  for (std::size_t r = 0U; r < products.triangulations.size(); ++r) {\n    auto support = locate_region_quad_vertices(",
        "  // SCRATCH PRINT-ONLY (CLAUDE_TRIAL_QUAD_ALL=1): keep going over the regions to report every failing one; the\n"
        "  // first failure is returned after the loop, as the unmodified loop returns it.\n"
        "  const bool printAllRegions = region_trial::corner_report() && std::getenv(\"CLAUDE_TRIAL_QUAD_ALL\") != nullptr;\n"
        "  std::optional<QuadVertexSupportFailure> firstLift;\n"
        "  for (std::size_t r = 0U; r < products.triangulations.size(); ++r) {\n"
        "    auto support = locate_region_quad_vertices(")
t = rep(t, "    if (const auto lift = certify_region_quad_lift(std::get<RegionQuadSupport>(support),\n"
           "                                                   sourceVertices, sourceFaces, sourceAuthority,\n"
           "                                                   kRegionQuadSupportWorkLimit, trialFill)) {\n"
           "      return run.failed(Stage::QuadSupports, quad_vertex_support_failure_reason_name(lift->reason),\n"
           "                        lift->region);\n"
           "    }\n"
           "    products.supports.push_back(std::get<RegionQuadSupport>(std::move(support)));\n"
           "  }\n"
           "  run.complete(Stage::QuadSupports);\n",
        "    if (printAllRegions && std::getenv(\"CLAUDE_TRIAL_SPAN_DUMP\") != nullptr) {\n"
        "      for (const auto &side : products.schedules[r].sides) {\n"
        "        std::cout << \"CLAUDE_SIDE region=\" << r << \" arc=\" << side.span.network_arc().index()\n"
        "                  << \" spanCount=\" << side.spanCount.to_string() << \" alongSpan=\" << (side.alongSpan ? 1 : 0)\n"
        "                  << \" chainOrdinal=\" << side.chainOrdinal << \"\\n\";\n"
        "      }\n"
        "    }\n"
        "    if (const auto lift = certify_region_quad_lift(std::get<RegionQuadSupport>(support),\n"
        "                                                   sourceVertices, sourceFaces, sourceAuthority,\n"
        "                                                   kRegionQuadSupportWorkLimit, trialFill)) {\n"
        "      if (!printAllRegions) {\n"
        "        return run.failed(Stage::QuadSupports, quad_vertex_support_failure_reason_name(lift->reason),\n"
        "                          lift->region);\n"
        "      }\n"
        "      std::cout << \"CLAUDE_REGION_FAIL region=\" << (lift->region ? static_cast<long long>(lift->region->index()) : -1LL) << \" reason=\"\n"
        "                << quad_vertex_support_failure_reason_name(lift->reason) << \"\\n\";\n"
        "      if (!firstLift) firstLift = lift;\n"
        "      continue;\n"
        "    }\n"
        "    products.supports.push_back(std::get<RegionQuadSupport>(std::move(support)));\n"
        "  }\n"
        "  if (firstLift) {\n"
        "    return run.failed(Stage::QuadSupports, quad_vertex_support_failure_reason_name(firstLift->reason),\n"
        "                      firstLift->region);\n"
        "  }\n"
        "  run.complete(Stage::QuadSupports);\n")
open(os.path.join(OUT, "RegionQuadMeshChain.cpp"), "w").write(t)

# ---------------- GlobalConformityBaseline.cpp ----------------
t = open(os.path.join(BK, "GlobalConformityBaseline.cpp")).read()
t = rep(t, "                              \"baseline exact preferred-count derivation failed\");\n"
           "      error.span = out.spans[index].id;\n"
           "      return error;\n"
           "    }\n",
        "                              \"baseline exact preferred-count derivation failed\");\n"
        "      error.span = out.spans[index].id;\n"
        "      return error;\n"
        "    }\n"
        "    if (region_trial::corner_report() && std::getenv(\"CLAUDE_TRIAL_SPAN_DUMP\") != nullptr) {\n"
        "      // SCRATCH PRINT-ONLY: the size field's request for this span (metric) and its rounded preferred count.\n"
        "      double metric = 0.0;\n"
        "      for (const auto &run : *runs) metric += static_cast<double>(run.squaredMetric.to_double());\n"
        "      std::fprintf(stderr, \"CLAUDE_SPAN_PREF arc=%zu metric=%.12g preferred=%s\\n\",\n"
        "                   out.spans[index].id.network_arc().index(), metric, preferred->to_string().c_str());\n"
        "    }\n")
t = rep(t, "    if (region_trial::corner_report()) {\n      std::fprintf(stderr, \"PROBE_RECEIPT outcome=%d",
        "    if (region_trial::corner_report() && std::getenv(\"CLAUDE_TRIAL_SPAN_DUMP\") != nullptr) {\n"
        "      // SCRATCH PRINT-ONLY: the balanced count of each span beside its preferred count.\n"
        "      for (std::size_t i = 0U; i < spans.size(); ++i) {\n"
        "        std::fprintf(stderr, \"CLAUDE_SPAN_COUNT arc=%zu preferred=%s count=%s outcome=%d\\n\",\n"
        "                     problem.spans[spans[i]].id.network_arc().index(),\n"
        "                     problem.preferred[spans[i]].to_string().c_str(), counts[spans[i]].to_string().c_str(),\n"
        "                     static_cast<int>(receipt.outcome));\n"
        "      }\n"
        "    }\n"
        "    if (region_trial::corner_report()) {\n      std::fprintf(stderr, \"PROBE_RECEIPT outcome=%d")
open(os.path.join(OUT, "GlobalConformityBaseline.cpp"), "w").write(t)
print("CLAUDE_DIAG_PATCH_OK")
