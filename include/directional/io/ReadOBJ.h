// This file is part of Directional, a library for directional field processing.
// Copyright (C) 2022 Amir Vaxman <avaxman@gmail.com>
//
// This Source Code Form is subject to the terms of the Mozilla Public License
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at http://mozilla.org/MPL/2.0/.

#ifndef DIRECTIONAL_READ_OBJ_H
#define DIRECTIONAL_READ_OBJ_H
#include <string>


namespace directional
{

class TriMesh;

// Reads a triangle OBJ file into a surface TriMesh with 0-based face indices.
// Returns false, leaving mesh unchanged, unless every vertex line has three numbers,
// every face line has exactly three corners, every corner is a 1-based index naming
// an existing vertex, there is at least one face, and the mesh passes the TriMesh
// consistency check (so no isolated vertices and no non-manifold edges).
bool readOBJ(const std::string objFileName,
                    directional::TriMesh& mesh);
}

#endif
