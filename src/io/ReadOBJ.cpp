#include <directional/io/ReadOBJ.h>
#include <directional/util/DiagnosticSink.h>

#include <directional/core/TriMesh.h>

#include "MeshReadChecks.h"

#include <charconv>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include <vector>

namespace directional {

namespace {

// Parses the vertex index before the first '/' of a face corner. Only a plain
// positive decimal integer is accepted; the range check against the vertex count
// happens once the whole file has been read.
bool parse_face_index(const std::string& corner, int& index) {
    const std::string text = corner.substr(0, corner.find('/'));
    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, index);
    return result.ec == std::errc() && result.ptr == end && index >= 1;
}

} // namespace

bool readOBJ(const std::string objFileName,
                    directional::TriMesh& mesh) {
    Eigen::MatrixXd V;
    Eigen::MatrixXi F;
    std::ifstream file(objFileName);
    if (!file.is_open()) {
        directional::diagnostic_stderr() << "Failed to open file: " << objFileName << std::endl;
        return false;
    }

    std::string line;
    std::vector<Eigen::RowVector3d> vertexList;
    std::vector<Eigen::RowVector3i> faceList;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string type;
        ss >> type;

        if (type == "v") {
            Eigen::RowVector3d newVertex;
            ss >> newVertex(0) >> newVertex(1) >> newVertex(2);
            if (ss.fail() || !newVertex.allFinite())
                return false;
            vertexList.push_back(newVertex);
        } else if (type == "f") {
            Eigen::RowVector3i newFace;
            std::string corner;

            for (int i = 0; i < 3; ++i) {
                if (!(ss >> corner) || !parse_face_index(corner, newFace(i)))
                    return false;
            }
            // Only triangles are supported; a fourth corner is refused, not dropped.
            if (ss >> corner)
                return false;

            faceList.push_back(newFace);
        }
    }

    file.close();

    if (faceList.empty())
        return false;
    for (const Eigen::RowVector3i& face : faceList)
        for (int c = 0; c < 3; ++c)
            if (static_cast<std::size_t>(face(c)) > vertexList.size())
                return false;

    V.resize(vertexList.size(), 3);
    for (std::size_t i = 0; i < vertexList.size(); ++i)
        V.row(i) = vertexList[i];

    F.resize(faceList.size(), 3);
    for (std::size_t i = 0; i < faceList.size(); ++i)
        F.row(i) = faceList[i];

    // OBJ indices are 1-based; the mesh stores 0-based indices.
    F.array() -= 1;

    if (detail::has_zero_area_triangle(V, F) || !detail::has_representable_edge_scale(V, F))
        return false;

    // set_mesh throws when the mesh fails TriMesh's consistency check (for example an
    // isolated vertex or a non-manifold edge) and has already stored V and F by then.
    // Build into a temporary so a refused file leaves mesh unchanged.
    directional::TriMesh built;
    try {
        built.set_mesh(V, F);
    } catch (const std::runtime_error&) {
        return false;
    }
    mesh = built;
    return true;
}

} // namespace directional
