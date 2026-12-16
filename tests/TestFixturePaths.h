#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#elif !defined(_WIN32)
#include <unistd.h>
#endif

namespace directional::tests {

inline std::filesystem::path test_executable_directory() {
#if defined(_WIN32)
  // The CRT reports the executable path. windows.h is deliberately not included
  // here: its macros (small, far, interface, min, max) would leak into every
  // test translation unit that includes this header.
  wchar_t *executablePath = nullptr;
  if (_get_wpgmptr(&executablePath) != 0 || executablePath == nullptr) {
    return {};
  }
  return std::filesystem::path(executablePath).parent_path();
#elif defined(__APPLE__)
  std::uint32_t size = 0;
  _NSGetExecutablePath(nullptr, &size);
  std::vector<char> buffer(size);
  if (_NSGetExecutablePath(buffer.data(), &size) != 0) {
    return {};
  }
  return std::filesystem::weakly_canonical(buffer.data()).parent_path();
#else
  std::vector<char> buffer(4096);
  const ssize_t length =
      readlink("/proc/self/exe", buffer.data(), buffer.size());
  if (length <= 0 || static_cast<std::size_t>(length) == buffer.size()) {
    return {};
  }
  buffer.resize(static_cast<std::size_t>(length));
  return std::filesystem::path(
      std::string(buffer.begin(), buffer.end())).parent_path();
#endif
}

inline std::optional<std::filesystem::path> find_test_data_root(
    const std::filesystem::path &executableDirectory) {
  if (executableDirectory.empty()) return std::nullopt;
  const std::filesystem::path siblingPackage =
      executableDirectory.parent_path() / "test-data";
  if (std::filesystem::exists(siblingPackage / "benchmarks" / "fixtures")) {
    return siblingPackage;
  }
  const std::filesystem::path legacyPackage = executableDirectory / "test-data";
  if (std::filesystem::exists(legacyPackage / "benchmarks" / "fixtures")) {
    return legacyPackage;
  }
  return std::nullopt;
}

inline std::filesystem::path require_test_data_root(
    const std::filesystem::path &executableDirectory) {
  const auto resolved = find_test_data_root(executableDirectory);
  if (!resolved.has_value()) {
    throw std::runtime_error(
        "Directional test-data package not found adjacent to test executable: " +
        executableDirectory.string());
  }
  return *resolved;
}

inline std::filesystem::path test_data_root() {
  return require_test_data_root(test_executable_directory());
}

inline std::filesystem::path benchmark_fixture_path(
    const std::string_view relativePath) {
  return test_data_root() / "benchmarks" / "fixtures" /
         std::filesystem::path(relativePath);
}

} // namespace directional::tests
