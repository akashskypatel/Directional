#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace directional::fuzz {

// Input properties shared by the fuzz targets and the fuzz-replay tests. Each
// check returns an empty string when the input satisfies the reader contract and
// a description of the violated property otherwise. A crash, abort, or escaping
// exception is also a failure; the checks do not catch them.

// OBJ reader contract: triangle faces with positive 1-based vertex indices that
// name existing vertices. A refusal returns false and leaves the mesh empty.
std::string check_obj_input(const std::string &path);

// OFF reader contract: triangle faces with 0-based indices that name existing
// vertices. A refusal returns false and leaves the mesh empty.
std::string check_off_input(const std::string &path);

// InputConditioner contract: every outcome is either a product that the
// independent product oracle accepts or a refusal the independent failure oracle
// derives, and two runs of the same input agree.
std::string check_input_conditioner_bytes(const std::vector<std::uint8_t> &bytes);

} // namespace directional::fuzz
