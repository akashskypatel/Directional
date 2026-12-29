#include "CliCommands.h"

#include <ostream>

extern "C" const char *directional_build_info();

namespace directional::cli {

void print_version(std::ostream &stream) {
  stream << "directional-cli " << DIRECTIONAL_VERSION << '\n';
}

int run_info(std::ostream &stream) {
  print_version(stream);
  stream << "native library: " << directional_build_info() << '\n';
  return 0;
}

} // namespace directional::cli
