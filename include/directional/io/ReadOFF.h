// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2022 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#ifndef DIRECTIONAL_READ_OFF_H
#define DIRECTIONAL_READ_OFF_H
#include <string>

namespace directional
{

class TriMesh;
// Reads an OFF file into a TriMesh with 0-based face indices. Returns false, leaving
// mesh unchanged, unless the counts are non-negative, the data is complete with finite
// coordinates, there is at least one face, every face is a triangle, every face index
// names a vertex in the file, no triangle has coincident or collinear corners, and the
// mesh passes the TriMesh consistency check (so no isolated vertices and no non-manifold
// edges). The edge lengths must also keep TriMesh's curvature finite: the fourth power
// of the longest edge, times the face count, must not overflow, and the fourth power of
// the shortest nonzero edge must stay normal. Coordinates are otherwise unrestricted.
bool readOFF(const std::string off_file_name,
                    directional::TriMesh& mesh);
}

#endif
