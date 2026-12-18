# Scratch-configures the Directional project for one GMP case and checks that
# the outcome matches the GMP requirement. CTest runs this in script mode with
# the GMP files that the parent configure actually found (see DirectionalTests.cmake):
#   cmake -DCASE=<present|absent|disabled|gmpxx-missing>
#         -DSOURCE_DIR=<project source root> -DBINARY_DIR=<scratch root>
#         -DGENERATOR=<generator> -DCXX_COMPILER=<C++ compiler>
#         -DGMP_HEADER=<gmp.h path> -DGMP_LIBRARY=<libgmp path>
#         -DGMP_FILES=<every GMP file, separated by |>
#         -DGMP_SEARCH_DIRS=<library search directories, separated by |>
#         -DDIRECTIONAL_ENABLE_PARDISO=<ON|OFF as the parent configure set it>
#         -P RequireGmpConfigureTest.cmake

cmake_minimum_required(VERSION 3.22)

foreach(_required IN ITEMS CASE SOURCE_DIR BINARY_DIR GENERATOR CXX_COMPILER
                           GMP_HEADER GMP_LIBRARY GMP_FILES GMP_SEARCH_DIRS
                           DIRECTIONAL_ENABLE_PARDISO)
  if(NOT DEFINED ${_required})
    message(FATAL_ERROR "${_required} must be defined")
  endif()
endforeach()

# The scratch configure must match the parent's optional-backend choices. Its
# own PARDISO default is ON on MSVC, which would otherwise require oneMKL.
set(_configure_args "-DCMAKE_CXX_COMPILER=${CXX_COMPILER}"
                    "-DDIRECTIONAL_ENABLE_PARDISO=${DIRECTIONAL_ENABLE_PARDISO}")
set(_expect_success FALSE)
set(_expected_output "")

# Hide the directories holding the GMP files the parent configure found, so
# that no other copy of GMP on the machine is consulted.
string(REPLACE "|" ";" _gmp_file_list "${GMP_FILES}")
set(_hidden_dirs "")
foreach(_gmp_file IN LISTS _gmp_file_list GMP_HEADER)
  get_filename_component(_dir "${_gmp_file}" DIRECTORY)
  list(APPEND _hidden_dirs "${_dir}")
endforeach()
list(REMOVE_DUPLICATES _hidden_dirs)

# CMAKE_IGNORE_PATH matches path strings, not files, so a search directory that
# reaches a hidden directory through a symlink (for example /lib/<arch> for
# /usr/lib/<arch> on usrmerge Linux) must be hidden under its own spelling too.
set(_hidden_real_dirs "")
foreach(_dir IN LISTS _hidden_dirs)
  get_filename_component(_real_dir "${_dir}" REALPATH)
  list(APPEND _hidden_real_dirs "${_real_dir}")
endforeach()
# A search directory can also reach a GMP file through a link inside it, for
# example Homebrew's /opt/homebrew/lib/libgmpxx.dylib -> ../Cellar/..., so every
# search directory that holds a GMP-named entry resolving to one of the hidden
# files is hidden under its own spelling too. Every GMP file name contains "gmp".
set(_hidden_real_files "")
foreach(_gmp_file IN LISTS _gmp_file_list GMP_HEADER)
  get_filename_component(_real_file "${_gmp_file}" REALPATH)
  list(APPEND _hidden_real_files "${_real_file}")
endforeach()
string(REPLACE "|" ";" _search_dir_list "${GMP_SEARCH_DIRS}")
foreach(_dir IN LISTS _search_dir_list)
  get_filename_component(_real_dir "${_dir}" REALPATH)
  file(GLOB _gmp_entries LIST_DIRECTORIES FALSE "${_dir}/*gmp*")
  set(_reaches_gmp_file FALSE)
  foreach(_entry IN LISTS _gmp_entries)
    get_filename_component(_real_entry "${_entry}" REALPATH)
    if(_real_entry IN_LIST _hidden_real_files)
      set(_reaches_gmp_file TRUE)
    endif()
  endforeach()
  if(_real_dir IN_LIST _hidden_real_dirs OR _reaches_gmp_file)
    list(APPEND _hidden_dirs "${_dir}")
  endif()
endforeach()
list(REMOVE_DUPLICATES _hidden_dirs)

# Placeholder that hides nothing, used when a case must not hide directories.
set(_ignored_dirs "${BINARY_DIR}/no-ignored-directories")

if(CASE STREQUAL "present")
  set(_expect_success TRUE)
elseif(CASE STREQUAL "disabled")
  list(APPEND _configure_args "-DDIRECTIONAL_ENABLE_GMP=OFF")
  set(_expected_output "DIRECTIONAL_ENABLE_GMP=OFF is not supported")
elseif(CASE STREQUAL "absent")
  set(_ignored_dirs "${_hidden_dirs}")
  set(_expected_output "Could NOT find GMP|requires both the GMP")
elseif(CASE STREQUAL "gmpxx-missing")
  # Provide only libgmp through GMP_ROOT, by symlinking the real files, and
  # hide the directories of the real GMP files so libgmpxx cannot be found.
  set(_fake_root "${BINARY_DIR}/gmp-without-gmpxx")
  file(MAKE_DIRECTORY "${_fake_root}/include" "${_fake_root}/lib")
  file(CREATE_LINK "${GMP_HEADER}" "${_fake_root}/include/gmp.h" SYMBOLIC)
  get_filename_component(_gmp_library_name "${GMP_LIBRARY}" NAME)
  file(CREATE_LINK "${GMP_LIBRARY}" "${_fake_root}/lib/${_gmp_library_name}"
       SYMBOLIC)
  list(APPEND _configure_args "-DGMP_ROOT=${_fake_root}")
  set(_ignored_dirs "${_hidden_dirs}")
  set(_expected_output "requires both the GMP")
else()
  message(FATAL_ERROR "Unknown CASE: ${CASE}")
endif()

set(_scratch_dir "${BINARY_DIR}/${CASE}")
file(REMOVE_RECURSE "${_scratch_dir}")
execute_process(
  COMMAND "${CMAKE_COMMAND}" -S "${SOURCE_DIR}" -B "${_scratch_dir}"
          -G "${GENERATOR}" ${_configure_args}
          "-DCMAKE_IGNORE_PATH=${_ignored_dirs}"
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
