import re
hdr = "src/geometry/ExactTraceSegmentPieces.h"
cpp = "src/geometry/EmbeddedGraphTopology.cpp"
helper = '''/** The support of the exact chord between two points of one face. A chord
 * whose two ends lie on a common edge of the face is a piece of that edge, so
 * it is carried by SourceEdgeSupport and both faces of the edge see it. Any
 * other chord is a face-interior piece. SCRATCH TRIAL: active only with
 * CLAUDE_TRIAL_EDGE_CHORD set. */
inline authority::ExactSourceSupportPiece exact_face_chord_piece(
    const authority::SourceFaceTopologyKey &face,
    const authority::ExactSourcePoint &first,
    const authority::ExactSourcePoint &second) {
  const authority::ExactSourceSupportPiece interior{
      authority::SourceFaceInteriorSupport{face}, first, second};
  if (std::getenv("CLAUDE_TRIAL_EDGE_CHORD") == nullptr) return interior;
  const auto parameterOn = [](const authority::ExactSourcePoint &point,
                              const authority::SourceEdgeTopologyKey &edge)
      -> std::optional<authority::FieldExactRational> {
    if (const auto *vertex = std::get_if<authority::SourceVertexId>(&point)) {
      if (*vertex == edge.first()) return authority::FieldExactRational::from_integer(0);
      if (*vertex == edge.second()) return authority::FieldExactRational::from_integer(1);
      return std::nullopt;
    }
    if (const auto *edgePoint = std::get_if<authority::ExactSourceEdgePoint>(&point)) {
      if (edgePoint->edge == edge) return edgePoint->parameter;
    }
    return std::nullopt;
  };
  const auto vertices = face.vertices();
  for (std::size_t a = 0U; a < vertices.size(); ++a) {
    for (std::size_t b = a + 1U; b < vertices.size(); ++b) {
      const auto edge = authority::SourceEdgeTopologyKey::make(vertices[a], vertices[b]);
      if (!edge) continue;
      const auto t1 = parameterOn(first, edge.value());
      const auto t2 = parameterOn(second, edge.value());
      if (!t1 || !t2 || *t1 == *t2) continue;
      const auto p1 = authority::canonical_exact_source_edge_point(edge.value(), *t1);
      const auto p2 = authority::canonical_exact_source_edge_point(edge.value(), *t2);
      if (!p1 || !p2) continue;
      return authority::ExactSourceSupportPiece{
          authority::SourceEdgeSupport{edge.value()}, p1.value(), p2.value()};
    }
  }
  return interior;
}

'''
pat = re.compile(r'authority::ExactSourceSupportPiece\{\s*authority::SourceFaceInteriorSupport\{segment\.sourceFace\},\s*\*(\w+),\s*\*(\w+)\}')
s = open(hdr).read()
s, n1 = pat.subn(r'exact_face_chord_piece(segment.sourceFace, *\1, *\2)', s)
marker = "/** Exact barycentric coordinates, in `face`'s corner order"
assert s.count(marker) == 1
s = s.replace(marker, helper + marker)
s = s.replace("#include <cstddef>\n", "#include <cstddef>\n#include <cstdlib>\n#include <variant>\n", 1)
open(hdr, "w").write(s)
c = open(cpp).read()
c, n2 = pat.subn(r'exact_trace_segment_detail::exact_face_chord_piece(segment.sourceFace, *\1, *\2)', c)
open(cpp, "w").write(c)
print("header sites", n1, "cpp sites", n2)
