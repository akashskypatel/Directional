cmake_minimum_required(VERSION 3.22)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# VERSION is the single source of the project version. pyproject.toml and
# setup.py read the same file.
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" _directional_version_text)
string(STRIP "${_directional_version_text}" _directional_version_text)

project(
  Directional
  VERSION ${_directional_version_text}
  LANGUAGES CXX)

# The macOS file dialog is Objective-C++. Enable it here rather than only in the
# GUI block below: with CMake 4.3 and Ninja, enabling it there leaves the OBJCXX
# rule variables unset and generation fails.
if(APPLE AND DIRECTIONAL_BUILD_GUI)
  enable_language(OBJCXX)
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(BUILD_TUTORIALS "Build Directional tutorials" OFF)
option(BUILD_PYTHON "Build Python bindings" OFF)
option(DIRECTIONAL_BUILD_CLI
       "Build the optional native command line executable" OFF)
option(DIRECTIONAL_BUILD_GUI
       "Build the optional Polyscope desktop UI" OFF)
option(DIRECTIONAL_BUILD_BENCHMARKS "Build Directional benchmark tools" OFF)
option(DIRECTIONAL_BUILD_TESTS "Build Directional unit tests" OFF)
option(
  DIRECTIONAL_BUILD_FUZZERS
  "Build the libFuzzer input targets. Requires Clang with libFuzzer and DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED=ON"
  OFF)
option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(
  DIRECTIONAL_ENABLE_GMP
  "Required GMP exact arithmetic backend. OFF is rejected at configure time."
  ON)

set(_directional_pardiso_default OFF)
if(WIN32 AND MSVC)
  set(_directional_pardiso_default ON)
endif()

option(
  DIRECTIONAL_ENABLE_PARDISO
  "Enable Intel oneMKL PARDISO integration solver"
  ${_directional_pardiso_default})
option(
  DIRECTIONAL_ENABLE_CUDSS
  "Enable NVIDIA cuDSS integration solver"
  OFF)
option(
  DIRECTIONAL_ENABLE_SUITESPARSE
  "Enable SuiteSparse UMFPACK integration solver"
  OFF)
option(
  DIRECTIONAL_WARNINGS_AS_ERRORS
  "Treat compiler warnings in Directional project targets as errors"
  OFF)
option(
  DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED
  "Instrument Directional project targets and test executables with AddressSanitizer and UndefinedBehaviorSanitizer. UBSan findings abort. GCC and Clang only"
  OFF)
option(
  DIRECTIONAL_SANITIZE_THREAD
  "Instrument Directional project targets and test executables with ThreadSanitizer. GCC and Clang only"
  OFF)

if(DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED AND DIRECTIONAL_SANITIZE_THREAD)
  message(
    FATAL_ERROR
      "AddressSanitizer and ThreadSanitizer cannot be combined. Enable only one of DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED and DIRECTIONAL_SANITIZE_THREAD.")
endif()

# The project warning policy lives here. It is applied to each project target
# and never through CMAKE_CXX_FLAGS, so third-party targets keep their own
# warning settings.
function(directional_enable_warnings target_name)
  if(MSVC)
    set(_directional_warning_flags /W4)
    set(_directional_warnings_as_errors_flag /WX)
  else()
    set(_directional_warning_flags
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wno-sign-conversion)
    set(_directional_warnings_as_errors_flag -Werror)
  endif()

  if(DIRECTIONAL_WARNINGS_AS_ERRORS)
    list(APPEND _directional_warning_flags
         ${_directional_warnings_as_errors_flag})

    # Known false positives from code outside the project. GCC 15 reports
    # -Wmaybe-uninitialized from Eigen's 2x2 SelfAdjointEigenSolver path and
    # -Wfree-nonheap-object from a std::vector copy; they stay printed but are
    # not fatal. The per-class form also makes these classes non-fatal in
    # project code. MSVC reports C4750 and C4702 from Eigen's
    # Tridiagonalization.h and Jacobi.h during code generation, and has no
    # option that keeps them printed under /WX, so they are disabled. This also
    # disables C4702 in project code.
    if(MSVC)
      list(APPEND _directional_warning_flags /wd4702 /wd4750)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
      list(APPEND _directional_warning_flags
           -Wno-error=free-nonheap-object -Wno-error=maybe-uninitialized)
    endif()
  endif()

  target_compile_options(${target_name} PRIVATE ${_directional_warning_flags})
endfunction()

# Sanitizers follow the warning policy: they are applied to each project target
# and never through CMAKE_CXX_FLAGS. googletest and the system GMP library are
# therefore not instrumented.
function(directional_enable_sanitizers target_name)
  if(NOT DIRECTIONAL_SANITIZE_ADDRESS_UNDEFINED AND NOT DIRECTIONAL_SANITIZE_THREAD)
    return()
  endif()
  if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    message(
      FATAL_ERROR
        "Directional sanitizers require GCC or Clang, not ${CMAKE_CXX_COMPILER_ID}.")
  endif()

  if(DIRECTIONAL_SANITIZE_THREAD)
    set(_directional_sanitizer_flags -fsanitize=thread)
  else()
    # -fno-sanitize-recover makes each undefined-behavior report abort the process.
    set(_directional_sanitizer_flags
        -fsanitize=address,undefined
        -fno-sanitize-recover=all)
  endif()
  target_compile_options(${target_name} PRIVATE -fno-omit-frame-pointer
                         ${_directional_sanitizer_flags})
  target_link_options(${target_name} PRIVATE ${_directional_sanitizer_flags})
  if(DIRECTIONAL_BUILD_FUZZERS)
    # libFuzzer guides its search with coverage counters in the code under test.
    target_compile_options(${target_name} PRIVATE -fsanitize=fuzzer-no-link)
  endif()
endfunction()

unset(_directional_pardiso_default)

set(CUDSS_ROOT
    ""
    CACHE PATH "Root directory of an NVIDIA cuDSS installation")

# Only one optional integration solver backend is selected. Eigen SparseLU
# remains the baseline fallback when SuiteSparse is not compiled.
set(_directional_requested_solver_backends "")

if(DIRECTIONAL_ENABLE_PARDISO)
  list(APPEND _directional_requested_solver_backends "PARDISO")
endif()

if(DIRECTIONAL_ENABLE_CUDSS)
  list(APPEND _directional_requested_solver_backends "CUDSS")
endif()

if(DIRECTIONAL_ENABLE_SUITESPARSE)
  list(APPEND _directional_requested_solver_backends "SUITESPARSE")
endif()

list(
  LENGTH _directional_requested_solver_backends
  _directional_requested_solver_backend_count)

if(_directional_requested_solver_backend_count GREATER 1)
  list(
    GET _directional_requested_solver_backends 0
    _directional_selected_solver_backend)

  string(
    JOIN ", "
    _directional_requested_solver_backend_list
    ${_directional_requested_solver_backends})

  message(
    WARNING
      "Multiple integration solver backends were requested: "
      "${_directional_requested_solver_backend_list}. Only "
      "${_directional_selected_solver_backend} will be enabled. "
      "Selection priority is PARDISO, CUDSS, SUITESPARSE.")

  set(
    DIRECTIONAL_ENABLE_PARDISO OFF
    CACHE BOOL "Enable Intel oneMKL PARDISO integration solver" FORCE)
  set(
    DIRECTIONAL_ENABLE_CUDSS OFF
    CACHE BOOL "Enable NVIDIA cuDSS integration solver" FORCE)
  set(
    DIRECTIONAL_ENABLE_SUITESPARSE OFF
    CACHE BOOL "Enable SuiteSparse UMFPACK integration solver" FORCE)

  if(_directional_selected_solver_backend STREQUAL "PARDISO")
    set(
      DIRECTIONAL_ENABLE_PARDISO ON
      CACHE BOOL "Enable Intel oneMKL PARDISO integration solver" FORCE)
  elseif(_directional_selected_solver_backend STREQUAL "CUDSS")
    set(
      DIRECTIONAL_ENABLE_CUDSS ON
      CACHE BOOL "Enable NVIDIA cuDSS integration solver" FORCE)
  elseif(_directional_selected_solver_backend STREQUAL "SUITESPARSE")
    set(
      DIRECTIONAL_ENABLE_SUITESPARSE ON
      CACHE BOOL "Enable SuiteSparse UMFPACK integration solver" FORCE)
  endif()
endif()

unset(_directional_requested_solver_backend_count)
unset(_directional_requested_solver_backend_list)
unset(_directional_requested_solver_backends)
unset(_directional_selected_solver_backend)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(DirectionalDependencyConfig)
include(DirectionalVcpkg)
include(DirectionalRuntime)
include(DirectionalDependenciesLemon)
include(DirectionalFloatingPoint)

if(DIRECTIONAL_ENABLE_SUITESPARSE)
  include(DirectionalDependenciesSuiteSparse)
endif()

# A Windows DLL exports at most 65,535 symbols, and exporting every symbol of
# directional_core exceeds that (LNK1189). On Windows the Directional libraries
# are therefore static; executables and the Python extension link them in.
set(DIRECTIONAL_LIBRARY_TYPE STATIC)
if(BUILD_SHARED_LIBS AND NOT WIN32)
  set(DIRECTIONAL_LIBRARY_TYPE SHARED)
elseif(BUILD_SHARED_LIBS)
  message(STATUS
    "Directional: building static libraries on Windows; a shared "
    "directional_core would exceed the 65,535-export DLL limit")
endif()

add_library(
  directional_core ${DIRECTIONAL_LIBRARY_TYPE}
  src/authority/AuthorityKernel.cpp
  src/authority/ExactCrossSweep.cpp
  src/authority/ExactCrossIndex.cpp
  src/authority/ExactCrossFieldImport.cpp
  src/authority/PrescribedFieldImport.cpp
  src/authority/ExactTangentRays.cpp
  src/authority/FieldExactSquareRoots.cpp
  src/authority/FieldTransportAtlas.cpp
  src/authority/SourceCanonicalOrder.cpp
  src/core/Library.cpp
  src/diagnostics/RemeshDiagnostics.cpp
  src/fields/CompareCrossFields.cpp
  src/fields/CrossField.cpp
  src/fields/CurlMatching.cpp
  src/fields/FieldCombing.cpp
  src/fields/FieldMatching.cpp
  src/fields/FieldOperators.cpp
  src/fields/IndexPrescription.cpp
  src/fields/PointSampledCrossField.cpp
  src/fields/PointwiseVectors.cpp
  src/fields/PolyVectorField.cpp
  src/fields/PolyVectorIteration.cpp
  src/fields/PolyVectorToRaw.cpp
  src/fields/PowerField.cpp
  src/fields/PowerToRaw.cpp
  src/fields/ProjectCurl.cpp
  src/fields/RawToPolyVector.cpp
  src/fields/RegularizedCurvatureCrossField.cpp
  src/fields/RotationToRaw.cpp
  src/fields/ShapeOperatorAlignment.cpp
  src/geometry/AdaptiveFeatureMap.cpp
  src/geometry/AdaptiveFeatureMapVisualizer.cpp
  src/geometry/AdaptiveTargetSize.cpp
  src/geometry/BarycentricCoordinates.cpp
  src/geometry/BarycentricSubdivision.cpp
  src/geometry/BoundedMeshPreconditioner.cpp
  src/geometry/BranchedIsolines.cpp
  src/geometry/Curvature.cpp
  src/geometry/CutMesh.cpp
  src/geometry/FaceCurvature.cpp
  src/geometry/FlowRepStrands.cpp
  src/geometry/EmbeddedGraphTopology.cpp
  src/geometry/GlobalTopologyPlan.cpp
  src/geometry/GlobalConformityBaseline.cpp
  src/geometry/GlobalConformityBaselineSupport.cpp
  src/geometry/GlobalConformityBaselineValidator.cpp
  src/geometry/RegionCornerSides.cpp
  src/geometry/RegionFillFragments.cpp
  src/geometry/RegionFillTriangulation.cpp
  src/geometry/RegionSquareMap.cpp
  src/geometry/RegionQuadSupport.cpp
  src/geometry/SeamReciprocityCertificate.cpp
  src/geometry/CertifiedQuadComplexAssembly.cpp
  src/geometry/AssembledQuadMeshGeometry.cpp
  src/geometry/QuadAssemblyResourceAdmission.cpp
  src/geometry/RegionQuadMeshChain.cpp
  src/geometry/GlobalConformityParityGraph.cpp
  src/geometry/GlobalConformityExactSolver.cpp
  src/geometry/GlobalConformityCP2.cpp
  src/geometry/GlobalConformityCP2Validator.cpp
  src/geometry/GlobalConformityPlan.cpp
  src/geometry/GlobalConformityValidator.cpp
  src/geometry/SurfaceCutGraph.cpp
  src/geometry/GeneralGraphMatching.cpp
  src/geometry/MeshComponents.cpp
  src/geometry/MeshTopology.cpp
  src/geometry/PatchDescriptor.cpp
  src/geometry/PolyToConstantSubdivision.cpp
  src/geometry/PureQuadCompletion.cpp
  src/geometry/FourSidedDiscQuadrangulation.cpp
  src/geometry/RegularizedProxyMesh.cpp
  src/geometry/ReliefTopology.cpp
  src/geometry/Streamlines.cpp
  src/geometry/SurfaceArrangement.cpp
  src/geometry/SurfaceCellTracing.cpp
  src/geometry/SurfaceCellFeasibilityRepair.cpp
  src/geometry/SurfaceComplexSimplification.cpp
  src/geometry/SurfaceMeshOptimizer.cpp
  src/geometry/SurfaceOptimizationRailConstraints.cpp
  src/geometry/SurfacePoint.cpp
  src/geometry/TensorCurvatureTarget.cpp
  src/integration/Integrate.cpp
  src/integration/IntegerTransitionBasis.cpp
  src/integration/ParametrizationQuality.cpp
  src/integration/SetupIntegration.cpp
  src/io/PolygonalWriteOFF.cpp
  src/io/ReadMatching.cpp
  src/io/ReadOBJ.cpp
  src/io/ReadOFF.cpp
  src/io/ReadRawField.cpp
  src/io/ReadSingularities.cpp
  src/io/WriteMatching.cpp
  src/io/WriteOBJ.cpp
  src/io/WriteRawField.cpp
  src/io/WriteSingularities.cpp
  src/validation/MeshValidator.cpp
  src/validation/SourceAuthoritativeMeshValidator.cpp
  src/validation/ValidationVisualizer.cpp
  src/util/GraphUtils.cpp
  src/util/DiagnosticSink.cpp
  src/util/IsOrderPreserving.cpp
  src/util/Progress.cpp)
add_library(Directional::core ALIAS directional_core)

set_target_properties(
  directional_core
  PROPERTIES OUTPUT_NAME directional_core
             EXPORT_NAME core
             VERSION ${PROJECT_VERSION}
             SOVERSION ${PROJECT_VERSION_MAJOR})
target_compile_definitions(
  directional_core
  PRIVATE DIRECTIONAL_BUILDING_LIBRARY
  PUBLIC DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}"
         $<$<STREQUAL:${DIRECTIONAL_LIBRARY_TYPE},SHARED>:DIRECTIONAL_SHARED>)
target_include_directories(
  directional_core
  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
         $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
# Eigen is a SYSTEM include so its warnings do not reach project targets. The
# install interface stays non-system: Eigen is installed into the same include
# directory as the Directional headers.
target_include_directories(
  directional_core SYSTEM
  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/external/eigen>)
target_include_directories(
  directional_core SYSTEM PRIVATE "${directional_lemon_SOURCE_DIR}/include")

target_compile_features(directional_core PUBLIC cxx_std_20)
directional_enable_warnings(directional_core)
directional_enable_fp_contraction_policy(directional_core)
directional_enable_sanitizers(directional_core)
if(MSVC)
  # Debug and RelWithDebInfo builds add /Zi, which overflows the object section count.
  target_compile_options(directional_core PRIVATE /bigobj)
endif()

add_library(
  directional_pipeline ${DIRECTIONAL_LIBRARY_TYPE}
  src/meshing/GenerateMesh.cpp
  src/meshing/Mesher.cpp
  src/meshing/PatchRegion.cpp
  src/meshing/SetupMesher.cpp
  src/meshing/TriFlowSimplification.cpp
  src/meshing/TriFlowSimplificationDCEL.cpp
  src/pipeline/InputConditioner.cpp
  src/pipeline/ParallelRemeshPipeline.cpp
  src/pipeline/RemeshPipeline.cpp
  src/pipeline/StageDigest.cpp
  src/visualization/CutGraphDisplay.cpp
  src/visualization/FieldAlignedNetworkPolylines.cpp
  src/visualization/FieldStreamlines.cpp
  src/visualization/MaterializationDiagnosticsDisplay.cpp
  src/visualization/SourceRegionDisplay.cpp
  src/visualization/SurfaceCellTracingDisplay.cpp
  src/visualization/TargetSizeDisplay.cpp)
add_library(Directional::pipeline ALIAS directional_pipeline)
set_target_properties(
  directional_pipeline
  PROPERTIES OUTPUT_NAME directional_pipeline
             EXPORT_NAME pipeline
             VERSION ${PROJECT_VERSION}
             SOVERSION ${PROJECT_VERSION_MAJOR})
target_compile_definitions(
  directional_pipeline
  PRIVATE DIRECTIONAL_BUILDING_PIPELINE
  PUBLIC DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}"
         $<$<STREQUAL:${DIRECTIONAL_LIBRARY_TYPE},SHARED>:DIRECTIONAL_SHARED>)
target_include_directories(
  directional_pipeline
  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
         $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories(
  directional_pipeline SYSTEM
  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/external/eigen>)
target_compile_features(directional_pipeline PUBLIC cxx_std_20)
directional_enable_warnings(directional_pipeline)
directional_enable_fp_contraction_policy(directional_pipeline)
directional_enable_sanitizers(directional_pipeline)
target_link_libraries(directional_pipeline PUBLIC Directional::core)

# Preserve the original full-library target for downstream consumers while
# exposing the new Core/Pipeline boundary to applications that want it.
add_library(directional INTERFACE)
add_library(Directional::directional ALIAS directional)
target_link_libraries(directional INTERFACE Directional::pipeline)

if(MSVC)
  set_source_files_properties(
    src/integration/Integrate.cpp
    src/meshing/GenerateMesh.cpp
    src/meshing/Mesher.cpp
    src/meshing/TriFlowSimplification.cpp
    src/pipeline/RemeshPipeline.cpp
    PROPERTIES COMPILE_OPTIONS "/bigobj")
endif()

if(DIRECTIONAL_ENABLE_PARDISO)
  include(DirectionalDependenciesPARDISO)
  _directional_find_PARDISO()
  if(NOT TARGET MKL::MKL)
    _directional_try_autoinstall_PARDISO()
    _directional_find_PARDISO()
  endif()
  if(NOT TARGET MKL::MKL)
    message(FATAL_ERROR "Intel MKL PARDISO not found")
  endif()
  
  target_compile_definitions(directional_core PUBLIC DIRECTIONAL_HAS_PARDISO)
  target_link_libraries(directional_core PUBLIC MKL::MKL)
  target_sources(
    directional_core PRIVATE src/integration/solvers/PardisoSolver.cpp)
  _directional_collect_pardiso_runtime_files(
    DIRECTIONAL_PARDISO_RUNTIME_FILES)
elseif(DIRECTIONAL_ENABLE_CUDSS)
  find_package(CUDSS REQUIRED)
  if(NOT TARGET CUDSS::cudss)
    message(FATAL_ERROR "DIRECTIONAL_ENABLE_CUDSS requires CUDSS::cudss")
  endif()
  target_compile_definitions(directional_core PUBLIC DIRECTIONAL_HAS_CUDSS)
  target_link_libraries(directional_core PUBLIC CUDSS::cudss)
elseif(DIRECTIONAL_ENABLE_SUITESPARSE)
  message(STATUS "Attempting to find SuiteSparse for Directional core...")

  _directional_find_suitesparse()

  if(NOT DIRECTIONAL_SUITESPARSE_CONFIG_FOUND)
    if(NOT SUITESPARSE_TARGETS)
      _directional_try_autoinstall_suitesparse()
      _directional_find_suitesparse()
    endif()
  endif()

  if(SUITESPARSE_TARGETS OR SuiteSparse_FOUND)
    target_compile_definitions(
      directional_core
      PUBLIC DIRECTIONAL_ENABLE_SUITESPARSE USE_SUITESPARSE
                USE_SUITESPARSE_ENABLED SUITESPARSE_ENABLED ENABLE_SUITESPARSE)
    foreach(_target IN LISTS SUITESPARSE_TARGETS)
      if(TARGET ${_target})
        message(
          STATUS
          "SuiteSparse target found for Directional core: ${_target}")
        target_link_libraries(directional_core PUBLIC ${_target})
      endif()
    endforeach()
  else()
    message(FATAL_ERROR "SuiteSparse not found for Directional core."
                        "Please install SuiteSparse or disable "
                        "DIRECTIONAL_ENABLE_SUITESPARSE.")
  endif()
endif()

if(NOT DIRECTIONAL_ENABLE_GMP)
  message(
    FATAL_ERROR
      "Directional requires GMP exact arithmetic (exactArithmeticBackend=GMP). "
      "DIRECTIONAL_ENABLE_GMP=OFF is not supported; configure with "
      "-DDIRECTIONAL_ENABLE_GMP=ON.")
endif()

include(DirectionalDependenciesGMP)
message(STATUS "Attempting to find GMP for Directional core...")

_directional_find_gmp()

if(NOT TARGET GMP::GMP OR NOT TARGET GMP::GMPXX)
  message(
    FATAL_ERROR
      "Directional requires both the GMP (gmp) and GMPXX (gmpxx) libraries "
      "for exact arithmetic, and at least one was not found. Install GMP or "
      "set GMP_ROOT to its install prefix.")
endif()

message(STATUS "GMP found for Directional core")

target_compile_definitions(
  directional_core
  PUBLIC DIRECTIONAL_ENABLE_GMP USE_GMP USE_GMP_ENABLED GMP_ENABLED ENABLE_GMP)

target_link_libraries(directional_core PUBLIC GMP::GMP)
target_link_libraries(directional_core PUBLIC GMP::GMPXX)

target_sources(directional_core PRIVATE src/numerics/ExactGeometry.cpp)
if(DIRECTIONAL_ENABLE_GMP)
  target_sources(directional_core PRIVATE src/numerics/ENumberGMP.cpp)
else()
  target_sources(
    directional_core
    PRIVATE src/numerics/BigInteger.cpp src/numerics/ExactNumber.cpp)
endif()

if(BUILD_TUTORIALS)
  add_subdirectory(tutorial)
endif()

if(DIRECTIONAL_BUILD_TESTS)
  include(cmake/DirectionalTests.cmake)
endif()

if(DIRECTIONAL_BUILD_FUZZERS)
  include(cmake/DirectionalFuzzers.cmake)
endif()

if(DIRECTIONAL_BUILD_CLI OR BUILD_PYTHON OR DIRECTIONAL_BUILD_GUI OR DIRECTIONAL_BUILD_TESTS)
  add_library(
    directional_cli_io STATIC
    src/cli/ProgressDisplay.cpp
    src/cli/MeshIO.cpp
    src/cli/MatrixIO.cpp
    src/cli/CrossFieldOutput.cpp
    src/cli/FieldConversion.cpp
    src/cli/RemeshOutput.cpp)
  add_library(Directional::directional_cli_io ALIAS directional_cli_io)
  set_target_properties(directional_cli_io PROPERTIES POSITION_INDEPENDENT_CODE ON)
  target_link_libraries(directional_cli_io PUBLIC Directional::directional)
  target_compile_features(directional_cli_io PUBLIC cxx_std_20)
  directional_enable_warnings(directional_cli_io)
  directional_enable_fp_contraction_policy(directional_cli_io)
  directional_enable_sanitizers(directional_cli_io)
  target_compile_definitions(
    directional_cli_io
    INTERFACE DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}")
  if(DIRECTIONAL_BUILD_CLI OR BUILD_PYTHON)
    add_library(
      directional_cli_backend STATIC
      src/cli/CliBackend.cpp
      src/cli/Usage.cpp
      src/cli/InfoCommand.cpp
      src/cli/CrossFieldCommand.cpp
      src/cli/SimplifyCommand.cpp
      src/cli/RemeshCommand.cpp)
    add_library(Directional::directional_cli_backend ALIAS directional_cli_backend)
    set_target_properties(
      directional_cli_backend PROPERTIES POSITION_INDEPENDENT_CODE ON)
    target_link_libraries(
      directional_cli_backend
      PUBLIC Directional::directional_cli_io)
    target_compile_features(directional_cli_backend PUBLIC cxx_std_20)
    directional_enable_warnings(directional_cli_backend)
    directional_enable_fp_contraction_policy(directional_cli_backend)
    directional_enable_sanitizers(directional_cli_backend)
    target_compile_definitions(
      directional_cli_backend
      PRIVATE DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}")

    # Keep MSVC's expanded COFF section limit scoped to the two translation
    # units that instantiate Directional's template-heavy field and pipeline
    # APIs.
    if(MSVC)
      set_source_files_properties(
        src/cli/CliBackend.cpp
        src/cli/CrossFieldCommand.cpp
        src/cli/SimplifyCommand.cpp
        src/cli/RemeshCommand.cpp
        PROPERTIES COMPILE_OPTIONS "/bigobj")
    endif()
  endif()
endif()

if(DIRECTIONAL_ENABLE_PARDISO)
  _directional_copy_pardiso_runtime_to_target(directional_core)
  _directional_copy_pardiso_runtime_to_target(directional_pipeline)
endif()

if(DIRECTIONAL_BUILD_BENCHMARKS)
  add_executable(
    directional_benchmarks
    src/bench/BenchmarkCases.cpp
    src/bench/BenchmarkQuality.cpp
    src/bench/DirectionalBenchmark.cpp)
  target_link_libraries(directional_benchmarks PRIVATE Directional::directional)
  target_compile_features(directional_benchmarks PRIVATE cxx_std_20)
  directional_enable_warnings(directional_benchmarks)
  directional_enable_fp_contraction_policy(directional_benchmarks)
  directional_enable_sanitizers(directional_benchmarks)
  target_compile_definitions(
    directional_benchmarks
    PRIVATE DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}")
  if(MSVC)
    target_compile_options(directional_benchmarks PRIVATE /bigobj)
  endif()
  if(WIN32)
    target_link_libraries(directional_benchmarks PRIVATE Psapi)
  endif()
endif()

if(DIRECTIONAL_BUILD_CLI)
  add_executable(directional_cli src/cli/Main.cpp)
  add_executable(Directional::directional_cli ALIAS directional_cli)
  set_target_properties(directional_cli PROPERTIES OUTPUT_NAME directional)
  target_link_libraries(
    directional_cli PRIVATE Directional::directional_cli_backend)
  target_compile_features(directional_cli PRIVATE cxx_std_20)
  directional_enable_warnings(directional_cli)
  directional_enable_fp_contraction_policy(directional_cli)
  directional_enable_sanitizers(directional_cli)
  target_compile_definitions(
    directional_cli
    PRIVATE DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}")
  if(DIRECTIONAL_ENABLE_PARDISO)
    _directional_copy_pardiso_runtime_to_target(directional_cli)
  endif()
endif()

if(DIRECTIONAL_BUILD_GUI)
  if(NOT TARGET polyscope)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/polyscope/CMakeLists.txt")
      set(_directional_saved_build_shared_libs "${BUILD_SHARED_LIBS}")
      set(BUILD_SHARED_LIBS OFF)
      add_subdirectory(
        "${CMAKE_CURRENT_SOURCE_DIR}/external/polyscope"
        "${CMAKE_BINARY_DIR}/polyscope")

      set(BUILD_SHARED_LIBS "${_directional_saved_build_shared_libs}")
      unset(_directional_saved_build_shared_libs)
    else()
      find_package(polyscope CONFIG REQUIRED)
    endif()
  endif()

  if(TARGET imgui)
    add_dependencies(polyscope imgui)
  endif()

  set(_directional_gui_sources
      src/gui/Main.cpp
      src/gui/FilePicker.cpp
      src/gui/GuiBackend.cpp
      src/gui/GuiSimplify.cpp
      src/gui/SessionLog.cpp
      src/gui/GuiField.cpp
      src/gui/GuiRemesh.cpp
      src/gui/RemeshRunMapping.cpp)

  if(WIN32)
    list(APPEND _directional_gui_sources src/gui/FileDialogWindows.cpp)
  elseif(APPLE)
    enable_language(OBJCXX)
    list(APPEND _directional_gui_sources src/gui/FileDialogMac.mm)
  elseif(UNIX)
    list(APPEND _directional_gui_sources src/gui/FileDialogLinux.cpp)
  endif()

  add_executable(directional_gui ${_directional_gui_sources})
  unset(_directional_gui_sources)
  add_executable(Directional::directional_gui ALIAS directional_gui)
  set_target_properties(directional_gui PROPERTIES OUTPUT_NAME directional-ui)
  target_compile_definitions(
    directional_gui
    PRIVATE DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}")
  target_link_libraries(
    directional_gui
    PRIVATE Directional::directional_cli_io polyscope)

  if(WIN32)
    target_link_libraries(directional_gui PRIVATE ole32 shell32 uuid)
  elseif(APPLE)
    find_library(DIRECTIONAL_APPKIT_FRAMEWORK AppKit REQUIRED)
    find_library(
      DIRECTIONAL_UTTYPE_FRAMEWORK UniformTypeIdentifiers REQUIRED)
    target_link_libraries(
      directional_gui
      PRIVATE ${DIRECTIONAL_APPKIT_FRAMEWORK}
              ${DIRECTIONAL_UTTYPE_FRAMEWORK})
  elseif(UNIX)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
      pkg_check_modules(DIRECTIONAL_GIO QUIET IMPORTED_TARGET gio-2.0)
    endif()

    if(TARGET PkgConfig::DIRECTIONAL_GIO)
      target_compile_definitions(
        directional_gui PRIVATE DIRECTIONAL_GUI_HAS_GIO=1)
      target_link_libraries(
        directional_gui PRIVATE PkgConfig::DIRECTIONAL_GIO)
    else()
      message(
        WARNING
        "GIO/GDBus was not found. directional-ui will use its ImGui file "
        "picker instead of the XDG Desktop Portal on Linux.")
    endif()
  endif()
  target_include_directories(
    directional_gui
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/cli")
  target_compile_features(directional_gui PRIVATE cxx_std_20)
  directional_enable_warnings(directional_gui)
  directional_enable_fp_contraction_policy(directional_gui)
  directional_enable_sanitizers(directional_gui)
  if(APPLE)
    set_target_properties(
      directional_gui
      PROPERTIES OBJCXX_STANDARD 20 OBJCXX_STANDARD_REQUIRED YES
                 OBJCXX_EXTENSIONS NO)
  endif()
  if(MSVC)
    target_compile_options(directional_gui PRIVATE /bigobj)
  endif()
  if(WIN32)
    add_custom_command(
      TARGET directional_gui
      POST_BUILD
      COMMAND
        ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:directional_gui>
        $<TARGET_FILE_DIR:directional_gui>
      COMMAND_EXPAND_LISTS
      VERBATIM)
  endif()
  if(DIRECTIONAL_ENABLE_PARDISO)
    _directional_copy_pardiso_runtime_to_target(directional_gui)
  endif()

  install(TARGETS directional_gui RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(BUILD_PYTHON)
  find_package(Python REQUIRED COMPONENTS Interpreter Development.Module)
  find_package(pybind11 CONFIG REQUIRED)

  pybind11_add_module(_directional MODULE python/src/bindings.cpp)
  target_link_libraries(
    _directional
    PRIVATE Directional::directional Directional::directional_cli_backend)
  target_compile_features(_directional PRIVATE cxx_std_20)
  directional_enable_warnings(_directional)
  directional_enable_fp_contraction_policy(_directional)
  directional_enable_sanitizers(_directional)
  target_compile_definitions(
    _directional
    INTERFACE DIRECTIONAL_VERSION="${CMAKE_PROJECT_VERSION}")
  if(DIRECTIONAL_ENABLE_PARDISO)
    _directional_copy_pardiso_runtime_to_target(_directional)
  endif()

  install(
    TARGETS _directional
    LIBRARY DESTINATION directional
    RUNTIME DESTINATION directional)

  install(
    FILES ${CMAKE_CURRENT_SOURCE_DIR}/python/directional/__init__.py
    DESTINATION directional)
endif()

install(
  TARGETS directional_core directional_pipeline directional
  EXPORT DirectionalTargets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

if(DIRECTIONAL_BUILD_CLI)
  install(TARGETS directional_cli RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(DIRECTIONAL_ENABLE_PARDISO)
  # Native library and CLI load from the regular binary directory.
  _directional_install_pardiso_runtime("${CMAKE_INSTALL_BINDIR}")

  # Python 3.8+ uses restricted DLL search paths. Keep the complete oneMKL
  # runtime beside the extension module as well as in bin.
  if(BUILD_PYTHON)
    _directional_install_pardiso_runtime("directional")
  endif()
endif()

if(WIN32)
  if(DIRECTIONAL_BUILD_CLI)
    install(
      FILES $<TARGET_RUNTIME_DLLS:directional_cli>
      DESTINATION "${CMAKE_INSTALL_BINDIR}")
  endif()
  if(DIRECTIONAL_BUILD_GUI)
    install(
      FILES $<TARGET_RUNTIME_DLLS:directional_gui>
      DESTINATION "${CMAKE_INSTALL_BINDIR}")
  endif()
  if(BUILD_PYTHON)
    # Keep ordinary linked DLLs, such as GMP and mkl_rt, next
    # to the Python extension. Explicit PARDISO deployment above adds the
    # oneMKL modules that mkl_rt loads dynamically.
    install(
      FILES $<TARGET_RUNTIME_DLLS:_directional>
      DESTINATION directional)
  endif()
endif()

install(
  DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

# Directional exposes Eigen types throughout its public API and uses the
# vendored Eigen checkout directly in the build tree. Install the matching
# header set so the exported target remains self-contained and ABI-consistent.
install(
  DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/Eigen
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(
  FILES ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/unsupported/Eigen/Polynomials
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/unsupported/Eigen)
install(
  DIRECTORY
    ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/unsupported/Eigen/src/Polynomials
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/unsupported/Eigen/src)
install(
  FILES ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/COPYING.APACHE
        ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/COPYING.BSD
        ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/COPYING.MINPACK
        ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/COPYING.MPL2
        ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/COPYING.README
        ${CMAKE_CURRENT_SOURCE_DIR}/external/eigen/LICENSE
  DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/Directional/eigen)

install(
  EXPORT DirectionalTargets
  FILE DirectionalTargets.cmake
  NAMESPACE Directional::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Directional)

configure_package_config_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/cmake/DirectionalConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/DirectionalConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Directional)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/DirectionalConfigVersion.cmake
  VERSION ${CMAKE_PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion)

install(
  FILES ${CMAKE_CURRENT_BINARY_DIR}/DirectionalConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/DirectionalConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Directional)

install(
  FILES ${CMAKE_CURRENT_SOURCE_DIR}/cmake/FindCUDSS.cmake
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/FindGMP.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Directional)
