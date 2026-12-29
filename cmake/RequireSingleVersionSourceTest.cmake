# Checks that the VERSION file is the only statement of the project version.
# CTest runs this in script mode:
#   cmake -DSOURCE_DIR=<project source root> -DPYTHON=<Python interpreter>
#         -DPROJECT_VERSION_VALUE=<CMAKE_PROJECT_VERSION> -DWORK_DIR=<scratch root>
#         -P RequireSingleVersionSourceTest.cmake
# It compares VERSION with the CMake project version and with the version in the
# Python package metadata, and rejects build files that state a version literal.

cmake_minimum_required(VERSION 3.22)

foreach(_required IN ITEMS SOURCE_DIR PYTHON PROJECT_VERSION_VALUE WORK_DIR)
  if(NOT DEFINED ${_required})
    message(FATAL_ERROR "${_required} must be defined")
  endif()
endforeach()

file(READ "${SOURCE_DIR}/VERSION" _owner_text)
string(STRIP "${_owner_text}" _owner_version)
if(NOT _owner_version MATCHES "^[0-9]+\\.[0-9]+\\.[0-9]+$")
  message(FATAL_ERROR "VERSION must hold major.minor.patch, found '${_owner_version}'")
endif()

set(_failures)

if(NOT PROJECT_VERSION_VALUE STREQUAL _owner_version)
  list(APPEND _failures
       "CMake project version is ${PROJECT_VERSION_VALUE}, VERSION holds ${_owner_version}")
endif()

foreach(_consumer IN ITEMS CMakeLists.txt pyproject.toml setup.py
                           directional_build_backend.py
                           python/directional/__init__.py
                           src/cli/InfoCommand.cpp)
  file(READ "${SOURCE_DIR}/${_consumer}" _consumer_text)
  string(REGEX MATCHALL "[0-9]+\\.[0-9]+\\.[0-9]+" _literals "${_consumer_text}")
  if(_literals)
    list(APPEND _failures "${_consumer} states a version literal: ${_literals}")
  endif()
endforeach()

# Build the package metadata from a copy of the packaging inputs, so that the
# source tree is not changed by setuptools.
set(_packaging_dir "${WORK_DIR}/packaging")
set(_metadata_dir "${WORK_DIR}/metadata")
file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${_packaging_dir}" "${_metadata_dir}")
foreach(_input IN ITEMS VERSION pyproject.toml setup.py
                        directional_build_backend.py README.md)
  file(COPY "${SOURCE_DIR}/${_input}" DESTINATION "${_packaging_dir}")
endforeach()
file(COPY "${SOURCE_DIR}/python" DESTINATION "${_packaging_dir}")

execute_process(
  COMMAND
    "${PYTHON}" -c
    "import sys; sys.path.insert(0, sys.argv[1]); import directional_build_backend as backend; print(backend.prepare_metadata_for_build_wheel(sys.argv[2]))"
    "${_packaging_dir}" "${_metadata_dir}"
  WORKING_DIRECTORY "${_packaging_dir}"
  OUTPUT_VARIABLE _dist_info_name
  ERROR_VARIABLE _backend_error
  RESULT_VARIABLE _backend_result
  OUTPUT_STRIP_TRAILING_WHITESPACE)
if(NOT _backend_result EQUAL 0)
  message(FATAL_ERROR "Build backend metadata hook failed:\n${_backend_error}")
endif()
# setuptools logs to stdout before the hook prints the dist-info name last.
string(REGEX REPLACE "^.*\n" "" _dist_info_name "${_dist_info_name}")

file(READ "${_metadata_dir}/${_dist_info_name}/METADATA" _metadata_text)
string(REGEX MATCH "(^|\n)Version: ([^\r\n]+)" _unused "${_metadata_text}")
if(NOT CMAKE_MATCH_2 STREQUAL _owner_version)
  list(APPEND _failures
       "Python package metadata version is ${CMAKE_MATCH_2}, VERSION holds ${_owner_version}")
endif()

if(_failures)
  list(JOIN _failures "\n  " _report)
  message(FATAL_ERROR "Version sources disagree:\n  ${_report}")
endif()
message(STATUS "Version ${_owner_version} agrees across VERSION, CMake and Python metadata")
