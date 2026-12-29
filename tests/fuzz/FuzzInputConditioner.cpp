// libFuzzer target for pipeline::condition_surface_cell_input. Built only with DIRECTIONAL_BUILD_FUZZERS.
#include "support/FuzzInputOracles.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t *data, std::size_t size) {
  const std::vector<std::uint8_t> bytes(data, data + size);
  const std::string violation = directional::fuzz::check_input_conditioner_bytes(bytes);
  if (!violation.empty()) {
    std::fprintf(stderr, "fuzz property violated: %s\n", violation.c_str());
    std::abort();
  }
  return 0;
}
