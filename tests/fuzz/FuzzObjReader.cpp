// libFuzzer target for directional::readOBJ. Built only with DIRECTIONAL_BUILD_FUZZERS.
#include "support/FuzzInputOracles.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t *data, std::size_t size) {
  const std::string path =
      (std::filesystem::temp_directory_path() / "directional_fuzz_obj_input.obj").string();
  {
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    file.write(reinterpret_cast<const char *>(data), static_cast<std::streamsize>(size));
  }
  const std::string violation = directional::fuzz::check_obj_input(path);
  if (!violation.empty()) {
    std::fprintf(stderr, "fuzz property violated: %s\n", violation.c_str());
    std::abort();
  }
  return 0;
}
