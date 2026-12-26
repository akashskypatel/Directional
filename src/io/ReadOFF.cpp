#include <directional/io/ReadOFF.h>
#include <directional/util/DiagnosticSink.h>

#include <directional/core/TriMesh.h>

#include "MeshReadChecks.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace directional {

bool readOFF(const std::string off_file_name,
                    directional::TriMesh& mesh){
    Eigen::MatrixXd V;
    Eigen::MatrixXi F;
    std::ifstream file(off_file_name);
    if (!file.is_open()) {
        directional::diagnostic_stderr() << "Failed to open OFF file" << std::endl;
        return false;
    }

    // The header keyword is skipped without being checked. Counts are used only as
    // loop bounds; storage grows with the data actually read, so a declared count
    // larger than the file cannot allocate memory.
    std::string keyword;
    long long numVertices = 0, numFaces = 0;
    file >> keyword >> numVertices >> numFaces;
    if (!file || numVertices < 0 || numFaces < 0)
        return false;
    std::string headerRemainder;
    std::getline(file, headerRemainder); // Skip remaining characters on the header line

    std::vector<Eigen::RowVector3d> vertexList;
    for (long long i = 0; i < numVertices; ++i) {
        Eigen::RowVector3d vertex;
        file >> vertex(0) >> vertex(1) >> vertex(2);
        if (!file || !vertex.allFinite())
            return false;
        vertexList.push_back(vertex);
    }

    std::vector<Eigen::RowVector3i> faceList;
    for (long long i = 0; i < numFaces; ++i) {
        int numVerticesPerFace = 0;
        file >> numVerticesPerFace;
        if (!file || numVerticesPerFace != 3)
            return false;
        Eigen::RowVector3i face;
        file >> face(0) >> face(1) >> face(2);
        if (!file)
            return false;
        // OFF indices are 0-based and must name a vertex that was read.
        for (int c = 0; c < 3; ++c)
            if (face(c) < 0 || static_cast<std::size_t>(face(c)) >= vertexList.size())
                return false;
        faceList.push_back(face);
    }

    V.resize(vertexList.size(), 3);
    for (std::size_t i = 0; i < vertexList.size(); ++i)
        V.row(i) = vertexList[i];

    F.resize(faceList.size(), 3);
    for (std::size_t i = 0; i < faceList.size(); ++i)
        F.row(i) = faceList[i];

    if (faceList.empty())
        return false;
    if (detail::has_zero_area_triangle(V, F) || !detail::has_representable_edge_scale(V, F))
        return false;

    // set_mesh throws when the mesh fails TriMesh's consistency check, after it has
    // stored V and F. Build into a temporary so a refused file leaves mesh unchanged.
    directional::TriMesh built;
    try {
        built.set_mesh(V,F);
    } catch (const std::runtime_error&) {
        return false;
    }
    mesh = built;
    return true;
}

} // namespace directional
