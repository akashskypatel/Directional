# libFuzzer input targets. Included only when DIRECTIONAL_BUILD_FUZZERS is ON.
# They need Clang with the libFuzzer runtime and an AddressSanitizer and
# UndefinedBehaviorSanitizer build. The fuzz commands are in docs/ARCHITECTURE.md.
# The targets do not link GoogleTest: libFuzzer supplies main.

if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  message(FATAL_ERROR
    "DIRECTIONAL_BUILD_FUZZERS requires Clang with libFuzzer, not ${CMAKE_CXX_COMPILER_ID}.")
endif()
if(NOT DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED)
  message(FATAL_ERROR
    "DIRECTIONAL_BUILD_FUZZERS requires DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED=ON.")
endif()

include(CheckCXXSourceCompiles)
set(CMAKE_REQUIRED_FLAGS "-fsanitize=fuzzer")
set(CMAKE_REQUIRED_LINK_OPTIONS "-fsanitize=fuzzer")
check_cxx_source_compiles("
#include <cstddef>
#include <cstdint>
extern \"C\" int LLVMFuzzerTestOneInput(const std::uint8_t *, std::size_t) { return 0; }
" DIRECTIONAL_HAS_LIBFUZZER)
unset(CMAKE_REQUIRED_FLAGS)
unset(CMAKE_REQUIRED_LINK_OPTIONS)
if(NOT DIRECTIONAL_HAS_LIBFUZZER)
  message(FATAL_ERROR
    "DIRECTIONAL_BUILD_FUZZERS: ${CMAKE_CXX_COMPILER} cannot link -fsanitize=fuzzer. Use a Clang that ships libFuzzer, such as Homebrew LLVM on macOS.")
endif()

function(directional_add_fuzz_target target_name source_path)
  add_executable(${target_name} ${source_path} tests/support/FuzzInputOracles.cpp)
  target_link_libraries(${target_name} PRIVATE Directional::directional)
  target_include_directories(${target_name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
  target_compile_features(${target_name} PRIVATE cxx_std_20)
  directional_enable_warnings(${target_name})
  directional_enable_fp_contraction_policy(${target_name})
  directional_enable_sanitizers(${target_name})
  # The fuzzer runtime instrumentation goes on the harness source only.
  set_source_files_properties(${source_path} PROPERTIES COMPILE_OPTIONS "-fsanitize=fuzzer")
  target_link_options(${target_name} PRIVATE -fsanitize=fuzzer)
endfunction()

directional_add_fuzz_target(directional_fuzz_obj_reader tests/fuzz/FuzzObjReader.cpp)
directional_add_fuzz_target(directional_fuzz_off_reader tests/fuzz/FuzzOffReader.cpp)
directional_add_fuzz_target(directional_fuzz_input_conditioner tests/fuzz/FuzzInputConditioner.cpp)
