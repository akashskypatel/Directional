#include <directional/core/Library.h>

extern "C" const char *directional_build_info() {
#if defined(DIRECTIONAL_SHARED)
  return "Directional shared library core; exactArithmeticBackend=GMP";
#else
  return "Directional static library core; exactArithmeticBackend=GMP";
#endif
}
