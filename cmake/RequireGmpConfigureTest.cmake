# Scratch-configures the Directional project for one GMP case and checks that
# the outcome matches the GMP requirement. CTest runs this in script mode:
#   cmake -DCASE=<present|absent|disabled|gmpxx-missing>
#         -DSOURCE_DIR=<project source root> -DBINARY_DIR=<scratch root>
#         -DGENERATOR=<generator> -DCXX_COMPILER=<C++ compiler>
#         -P RequireGmpConfigureTest.cmake

cmake_minimum_required(VERSION 3.21)

foreach(_required IN ITEMS CASE SOURCE_DIR BINARY_DIR GENERATOR CXX_COMPILER)
  if(NOT DEFINED ${_required})
    message(FATAL_ERROR "${_required} must be defined")
  endif()
endforeach()

set(_configure_args "-DCMAKE_CXX_COMPILER=${CXX_COMPILER}")
# Directories that the configure must not search. The placeholder hides nothing.
set(_ignored_dirs "${BINARY_DIR}/no-ignored-directories")
set(_expect_success FALSE)
set(_expected_output "")

# Directories that the GMP lookup searches (see cmake/DirectionalDependenciesGMP.cmake).
set(_gmp_search_dirs
    /usr/include /usr/local/include /opt/homebrew/include /usr/lib
    /usr/local/lib /opt/homebrew/lib)

if(CASE STREQUAL "present")
  set(_expect_success TRUE)
elseif(CASE STREQUAL "disabled")
  list(APPEND _configure_args "-DDIRECTIONAL_ENABLE_GMP=OFF")
  set(_expected_output "DIRECTIONAL_ENABLE_GMP=OFF is not supported")
elseif(CASE STREQUAL "absent")
  # Hiding every search directory makes the GMP lookup find nothing.
  set(_ignored_dirs "${_gmp_search_dirs}")
  set(_expected_output "Could NOT find GMP|requires both the GMP")
elseif(CASE STREQUAL "gmpxx-missing")
  # Provide only libgmp through GMP_ROOT, by symlinking the real files, and
  # hide the search directories so libgmpxx cannot be found.
  find_file(_gmp_header gmp.h PATHS ${_gmp_search_dirs} NO_DEFAULT_PATH)
  find_library(_gmp_library NAMES gmp PATHS ${_gmp_search_dirs} NO_DEFAULT_PATH)
  if(NOT _gmp_header OR NOT _gmp_library)
    message(FATAL_ERROR "gmpxx-missing needs gmp.h and libgmp in a search directory")
  endif()
  set(_fake_root "${BINARY_DIR}/gmp-without-gmpxx")
  file(MAKE_DIRECTORY "${_fake_root}/include" "${_fake_root}/lib")
  file(CREATE_LINK "${_gmp_header}" "${_fake_root}/include/gmp.h" SYMBOLIC)
  get_filename_component(_gmp_library_name "${_gmp_library}" NAME)
  file(CREATE_LINK "${_gmp_library}" "${_fake_root}/lib/${_gmp_library_name}"
       SYMBOLIC)
  list(APPEND _configure_args "-DGMP_ROOT=${_fake_root}")
  set(_ignored_dirs "${_gmp_search_dirs}")
  set(_expected_output "requires both the GMP")
else()
  message(FATAL_ERROR "Unknown CASE: ${CASE}")
endif()

set(_scratch_dir "${BINARY_DIR}/${CASE}")
file(REMOVE_RECURSE "${_scratch_dir}")
execute_process(
  COMMAND "${CMAKE_COMMAND}" -S "${SOURCE_DIR}" -B "${_scratch_dir}"
          -G "${GENERATOR}" ${_configure_args} "-DCMAKE_IGNORE_PATH=${_ignored_dirs}"
  RESULT_VARIABLE _result
  OUTPUT_VARIABLE _stdout
  ERROR_VARIABLE _stderr)
set(_output "${_stdout}${_stderr}")

if(_expect_success)
  if(NOT _result EQUAL 0)
    message(FATAL_ERROR "Case ${CASE}: configure failed but GMP is present.\n${_output}")
  endif()
else()
  if(_result EQUAL 0)
    message(FATAL_ERROR
            "Case ${CASE}: configure succeeded without the required GMP backend.\n${_output}")
  endif()
  if(NOT _output MATCHES "${_expected_output}")
    message(FATAL_ERROR
            "Case ${CASE}: configure failed without a message matching "
            "\"${_expected_output}\".\n${_output}")
  endif()
endif()

message(STATUS "Case ${CASE}: outcome matches the GMP requirement")
