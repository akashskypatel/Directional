# Static check of the contraction flags that cmake/DirectionalFloatingPoint.cmake
# selects per compiler family. It needs no compiler, so it runs on any host,
# including the MSVC branch on Linux and macOS. Run it from the repository root:
#   cmake -P cmake/DirectionalFloatingPointTest.cmake
# A mismatch stops the script with a fatal error and a nonzero exit status.

cmake_minimum_required(VERSION 3.22)

include("${CMAKE_CURRENT_LIST_DIR}/DirectionalFloatingPoint.cmake")

function(_directional_check_fp_flags compiler_id is_msvc expected)
  set(MSVC ${is_msvc})
  set(CMAKE_CXX_COMPILER_ID ${compiler_id})
  directional_fp_contraction_flags(_directional_flags)
  if(NOT _directional_flags STREQUAL expected)
    message(
      FATAL_ERROR
        "${compiler_id} (MSVC=${is_msvc}): expected '${expected}', got '${_directional_flags}'")
  endif()
  message(STATUS "${compiler_id} (MSVC=${is_msvc}): ${_directional_flags}")
endfunction()

_directional_check_fp_flags(GNU OFF "-ffp-contract=off")
_directional_check_fp_flags(Clang OFF "-ffp-contract=off")
_directional_check_fp_flags(AppleClang OFF "-ffp-contract=off")
_directional_check_fp_flags(MSVC ON "/fp:precise")
