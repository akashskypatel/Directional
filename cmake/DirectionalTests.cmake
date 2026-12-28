enable_testing()
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(external/googletest EXCLUDE_FROM_ALL)

option(
  DIRECTIONAL_BUILD_HISTORICAL_TESTS
  "Build superseded milestone, diagnostic, and implementation-detail tests"
  OFF)
option(
  DIRECTIONAL_BUILD_LEGACY_INTEGRATION_TESTS
  "Build legacy integer-parametrization and pre-surface-cell tests"
  OFF)
option(
  DIRECTIONAL_BUILD_OPTIONAL_GUIDANCE_TESTS
  "Build optional relief-guidance tests"
  OFF)

function(directional_copy_manifest_fixture target_name)
  add_custom_command(
    TARGET ${target_name}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rm -rf
            "$<TARGET_FILE_DIR:${target_name}>/test-data/benchmarks/fixtures"
    COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:${target_name}>/test-data/benchmarks"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/benchmarks/fixtures"
            "$<TARGET_FILE_DIR:${target_name}>/test-data/benchmarks/fixtures"
    VERBATIM)
endfunction()

function(directional_configure_test_target target_name)
  target_link_libraries(
    ${target_name}
    PRIVATE Directional::directional GTest::gtest_main)
  target_compile_features(${target_name} PRIVATE cxx_std_20)
  target_include_directories(
    ${target_name}
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
  # The opt-in historical target does not compile yet. It stays outside the
  # project warning policy until it is repaired.
  if(NOT target_name STREQUAL "directional_surface_cell_historical_tests")
    directional_enable_warnings(${target_name})
  endif()
  # The contraction policy has no exclusion: it changes rounding, not diagnostics.
  directional_enable_fp_contraction_policy(${target_name})
  directional_enable_sanitizers(${target_name})
  if(MSVC)
    target_compile_options(${target_name} PRIVATE /bigobj)
  endif()
  if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(
      TARGET ${target_name}
      POST_BUILD
      COMMAND
        ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:${target_name}>
        $<TARGET_FILE_DIR:${target_name}>
      COMMAND_EXPAND_LISTS
      VERBATIM)
  endif()
endfunction()

add_executable(
  directional_compiled_api_tests
  tests/CompiledLibraryTests.cpp
  tests/CutGraphDisplayTests.cpp
  tests/DiagnosticSinkTests.cpp
  tests/FieldAlignedNetworkPolylinesTests.cpp
  tests/FieldStreamlinesTests.cpp
  tests/FloatingPointContractionTests.cpp
  tests/MaterializationDiagnosticsDisplayTests.cpp
  tests/ReliefExactClassificationTests.cpp
  tests/RequestStateTests.cpp
  tests/SourceCoordinateDecodeTests.cpp
  tests/SourceRegionDisplayTests.cpp
  tests/ExactCrossSweepTests.cpp
  tests/ExactCrossIndexTests.cpp
  tests/SourceCanonicalOrderTests.cpp
  tests/ExactCrossFieldImportTests.cpp
  tests/PrescribedFieldImportTests.cpp
  tests/StrictCrossFieldImportTests.cpp
  tests/FieldCombingTests.cpp
  tests/ExactTangentRayTests.cpp
  tests/ExactBarycentricDerivativeTests.cpp
  tests/ExactAngularComparatorTests.cpp
  tests/SurfaceArrangementOrderingTests.cpp
  tests/StrictRouteSolverTests.cpp
  tests/SurfaceCellTracingDisplayTests.cpp
  tests/TargetSizeDisplayTests.cpp
  tests/GuiRemeshMappingTests.cpp
  tests/GuiFieldSourceTests.cpp
  tests/RemeshDiagnosticsSidecarTests.cpp
  src/gui/RemeshRunMapping.cpp
  src/gui/GuiBackend.cpp
  src/gui/GuiField.cpp
  src/gui/GuiRemesh.cpp)
directional_configure_test_target(directional_compiled_api_tests)
target_compile_definitions(
  directional_compiled_api_tests
  PRIVATE DIRECTIONAL_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(
  directional_compiled_api_tests
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/gui" "${CMAKE_CURRENT_SOURCE_DIR}/src/cli")
target_link_libraries(
  directional_compiled_api_tests
  PRIVATE Directional::directional_cli_io)

# Default gate 1: tests that construct or directly accept/reject the intended
# source-attached surface paving. The acceptance matrix deliberately fails until
# plane, multi-face seam, close-sheet, and periodic-cylinder output succeeds
# without legacy fallback or source-grid recovery.
set(DIRECTIONAL_SURFACE_CELL_PRODUCER_TEST_SOURCES
  src/bench/BenchmarkCases.cpp
  src/bench/BenchmarkQuality.cpp
  tests/AdaptiveFeatureMapPhase11Tests.cpp
  tests/AdaptiveTargetSizePhase12Tests.cpp
  tests/BoundedMeshPreconditionerTests.cpp
  tests/CrossFieldTransferTests.cpp
  tests/FieldAlignedCurveNetworkTests.cpp
  tests/GlobalConformityBaselineTests.cpp
  tests/GlobalConformityPlanTests.cpp
  tests/InputConditionerTests.cpp
  tests/RegularizedCurvaturePhase1Tests.cpp
  tests/RemeshBoundedRetryTests.cpp
  tests/RemeshScaleInvarianceTests.cpp
  tests/support/SurfaceCellProductOracle.cpp
  tests/SourceGridRecoveryAuthorityTests.cpp
  tests/StageDigestTests.cpp
  tests/SurfaceCellDesignAcceptanceTests.cpp
  tests/SurfaceCellREPackageTests.cpp
  tests/SurfaceCellTransitionQuotientTests.cpp
  tests/SurfaceCellsPhase10Tests.cpp)

add_executable(
  directional_surface_cell_producer_tests
  ${DIRECTIONAL_SURFACE_CELL_PRODUCER_TEST_SOURCES})
directional_configure_test_target(directional_surface_cell_producer_tests)

function(directional_require_default_packaged_test_contract source_path identity)
  list(FIND DIRECTIONAL_SURFACE_CELL_PRODUCER_TEST_SOURCES "${source_path}"
       _directional_packaged_source_index)
  if(_directional_packaged_source_index EQUAL -1)
    message(FATAL_ERROR
      "Mandatory packaged test contract ${identity} is not owned by the default producer target: ${source_path}")
  endif()

  file(GLOB _directional_test_sources "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
  set(_directional_identity_count 0)
  set(_directional_identity_source "")
  foreach(_directional_test_source IN LISTS _directional_test_sources)
    file(READ "${_directional_test_source}" _directional_test_text)
    string(REGEX MATCHALL "${identity}" _directional_identity_matches
           "${_directional_test_text}")
    list(LENGTH _directional_identity_matches _directional_file_identity_count)
    if(_directional_file_identity_count GREATER 0)
      math(EXPR _directional_identity_count
           "${_directional_identity_count} + ${_directional_file_identity_count}")
      set(_directional_identity_source "${_directional_test_source}")
    endif()
  endforeach()

  if(NOT _directional_identity_count EQUAL 1)
    message(FATAL_ERROR
      "Mandatory packaged test contract ${identity} must have exactly one source definition; found ${_directional_identity_count}")
  endif()

  get_filename_component(_directional_expected_source
    "${CMAKE_CURRENT_SOURCE_DIR}/${source_path}" ABSOLUTE)
  if(NOT _directional_identity_source STREQUAL _directional_expected_source)
    message(FATAL_ERROR
      "Mandatory packaged test contract ${identity} is defined outside its packaged source: ${_directional_identity_source}")
  endif()
endfunction()

function(directional_require_absent_test_contract identity)
  file(GLOB _directional_test_sources "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
  set(_directional_identity_count 0)
  foreach(_directional_test_source IN LISTS _directional_test_sources)
    file(READ "${_directional_test_source}" _directional_test_text)
    string(REGEX MATCHALL "${identity}" _directional_identity_matches
           "${_directional_test_text}")
    list(LENGTH _directional_identity_matches _directional_file_identity_count)
    math(EXPR _directional_identity_count
         "${_directional_identity_count} + ${_directional_file_identity_count}")
  endforeach()
  if(NOT _directional_identity_count EQUAL 0)
    message(FATAL_ERROR
      "Retired test contract ${identity} must have zero source definitions; found ${_directional_identity_count}")
  endif()
endfunction()

directional_require_absent_test_contract(
  "LiveTracingConsumesAuthoritativeBoundaryAndHardFeatureRails")
directional_require_default_packaged_test_contract(
  "tests/SurfaceCellREPackageTests.cpp"
  "AuthoritativePhaseFrontPropagatesBoundaryAndHardFeatureRailsThroughFlowRepAndArrangement")
directional_require_default_packaged_test_contract(
  "tests/SurfaceCellREPackageTests.cpp"
  "InteriorHardRailSeedsBothIncidentFaceCharts")

directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "PublishesTypedSingularityPortsAndMandatoryGraph")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "RejectsInvalidSingularityPortOwnershipOrCount")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "RejectsMissingDuplicateOrForeignMandatoryEdges")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "PreservesBoundaryAndHardFeatureOwnersWithoutNumericAlias")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "IsInvariantToRailAndSourceFaceOrdering")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "DerivesRegionsAsFacesOfTheEmbeddedNetworkGraph")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "PublishesRotationSystemConsistentWithNetworkEvents")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "CoversEverySourceFaceExactlyOnce")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "PreservesMandatoryBoundaryAndHardFeatureEdges")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "RejectsForeignNetworkBindingOrTamperedRegionOwnership")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "RegionAuthorityIsInvariantToEnumerationOrderAndBranchRelabeling")
directional_require_default_packaged_test_contract(
  "tests/SurfaceCellREPackageTests.cpp"
  "ProductionConsumesTypedSkeletonWithoutRawSingularityProjection")


# M4-CP3 baseline parity semantics compile in CB2 and execute only in the
# immutable artifact-only successor TB. The source-level guard below ensures
# the family-free binder cannot dispatch to the retained framed CP1/CP2 solver.
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/src/geometry/GlobalConformityBaseline.cpp"
     _directional_m4_cp3_baseline_source)
foreach(_directional_forbidden_baseline_dispatch IN ITEMS
    "solve_exact_schedule"
    "make_known_feasible"
    "build_global_conformity_outcome"
    "ConformityFamily"
    "ConformitySign"
    "GlobalTopologyArcKind")
  string(FIND "${_directional_m4_cp3_baseline_source}"
              "${_directional_forbidden_baseline_dispatch}"
              _directional_forbidden_baseline_dispatch_index)
  if(NOT _directional_forbidden_baseline_dispatch_index EQUAL -1)
    message(FATAL_ERROR
      "M4-CP3 family-free baseline source must not reference retained framed semantics: ${_directional_forbidden_baseline_dispatch}")
  endif()
endforeach()

directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "MixedMandatoryTraceCutKindsUseFamilyFreeParitySemantics")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "RegionParityUsesBoundaryIncidenceMultiplicity")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "SameRegionDoubleIncidenceIsZeroEffectSelfLoop")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "OneEndedTerminalUsesComponentLocalExterior")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "MinimumCardinalityTJoinBeatsLocalGreedyChoice")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "CanonicalLexPrefixChoosesLeastCountVectorAcrossEqualTJoins")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "ParityFlipMapsOneToTwoAndLargerToPredecessor")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "IndependentTinyExhaustiveOracleMatchesParityOptimumAndLexTie")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "IndependentValidatorRejectsParityCertificateTamperMatrix")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "CanonicalPermutationAndReverseOrdinalConsumptionAreInvariant")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "AllEvenConstructiveWitnessHasNoBaselineInfeasibilityOutcome")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "ProductionBaselineBinderIsStructurallySeparateFromFramedSolver")

# M4-CP3 CB4-R1 exact A2b support publication and production baseline A3
# cutover regressions. Runtime execution is deferred to artifact-only TB2.
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "ExactSourcePathsAreCanonicalForEveryPublishedArcKind")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "SplitMandatoryAndCutArcsPublishExactStrictSubintervalSupport")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "MultiSegmentTracePublishesOrderedCanonicalFaceSupport")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "ReverseIncidenceReversesExactSourcePathWithoutMutatingCanonicalArc")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "IndependentValidationRejectsExactSourcePathTamperMatrix")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "TerminalContactCanonicalBarycentricsRemapToOrientedSourceFaceForVertexRayRanking")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "ProductionBinderCopiesExactA2bSupportOneToOneWithoutFamilyOrSign")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityBaselineTests.cpp"
  "IndependentValidatorRejectsNonCanonicalRedundantExactPointEncoding")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "PublishesOneValidatedGlobalConformityBaselineImmediatelyAfterA2b")

# M4-CP3 CB5 production A3->A4 shared-boundary cutover regressions. Runtime
# execution remains deferred to the immutable artifact-only successor TB.
directional_require_default_packaged_test_contract(
  "tests/SurfaceCellsPhase10Tests.cpp"
  "ProductionA4PublishesAcceptedA2bA3ConformityReceipt")
directional_require_default_packaged_test_contract(
  "tests/SurfaceCellsPhase10Tests.cpp"
  "FixedConformityPlanTargetPerturbationPreservesSharedBoundaryIntervals")
directional_require_default_packaged_test_contract(
  "tests/SurfaceCellsPhase10Tests.cpp"
  "ExactSharedBoundaryIntervalRejectsMissingOrTamperedIdentityWithoutFallback")
directional_require_default_packaged_test_contract(
  "tests/SurfaceCellsPhase10Tests.cpp"
  "A3SharedBoundaryCutoverPreservesA4LocalFamilyAndAdvanceSign")
directional_require_default_packaged_test_contract(
  "tests/FieldAlignedCurveNetworkTests.cpp"
  "ExactA3ToA4TorusProductionPathPublishesTypedSharedBoundaryIdentity")

# M4-CP1 exact schedule authority is compiled now and executed only by the later
# artifact-only TB turn. These identities are intentionally part of the default
# packaged producer target so selector365 can be extended append-only.
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "MultiPieceCompactOrdinalsAndReverseIncidenceSymmetry")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "PreservesSameRowBidirectedMultiplicityPositivityAndParity")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "ExactBinary64IngressCanonicalizesSignedZeroAndSubnormal")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "HugeExactCapRadixAndLexObjectiveNeverNarrow")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "FixedM2RefinementMatchesSeparateTinyExhaustiveOracle")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "GenuinelyBidirectedLoopPermutationAndReversalAreDeterministic")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "IndependentValidatorRejectsTamperMatrix")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "ExactValuesExceedLibSatsumaAndBlossomScalarWidths")

# M4-CP2 certificate/outcome and strengthened exact-oracle identities. They are
# compiled in CB1 and executed only by the artifact-only successor TB turn.
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "MultiCoordinateBidirectedM2MatchesExhaustiveOracle")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "CarriesBindingPositivityParityObjectiveAndTerminalWitness")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "IndependentVerifierRejectsTerminalWitnessTamper")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "FeasibleCP2PathPreservesCP1ScheduleExactly")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "InfeasibleComponentReturnsTypedSubsetInsteadOfFatalError")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "InfeasibleSubsetIsCanonicalAndVerifierRejectsWitnessTamper")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "MixedComponentsCoverEveryIncidenceExactlyOnce")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "IndependentVerifierRejectsWorkLedgerBoundHistoryAndAssuranceTamper")
directional_require_default_packaged_test_contract(
  "tests/GlobalConformityPlanTests.cpp"
  "SemanticDigestBindsFullCP2Outcome")

# M4-CP-COND-CB5 promotes the independently derived boundary-truncation raw
# precondition into the cumulative selector. Keep its packaged owner explicit.
directional_require_default_packaged_test_contract(
  "tests/InputConditionerTests.cpp"
  "BoundaryTruncatedSeparatrixRawPreconditionIsIndependentAndPreserved")

function(directional_require_cp2_typed_network_cutover)
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/src/pipeline/RemeshPipeline.cpp"
       _directional_cp2_pipeline_text)
  foreach(_directional_forbidden_cp2_marker IN ITEMS
      "tracingOptions.singularityVertices"
      "tracingOptions.singularityIndexNumerators")
    string(FIND "${_directional_cp2_pipeline_text}"
                "${_directional_forbidden_cp2_marker}"
                _directional_forbidden_cp2_index)
    if(NOT _directional_forbidden_cp2_index EQUAL -1)
      message(FATAL_ERROR
        "M3 CP2 production pipeline still reconstructs raw singularity authority: ${_directional_forbidden_cp2_marker}")
    endif()
  endforeach()
  string(FIND "${_directional_cp2_pipeline_text}"
              "tracingOptions.fieldAlignedNetwork = &*fieldAlignedNetworkProduct"
              _directional_cp2_typed_marker)
  if(_directional_cp2_typed_marker EQUAL -1)
    message(FATAL_ERROR
      "M3 CP2 production pipeline lost typed FieldAlignedCurveNetwork ingress")
  endif()
endfunction()

directional_require_cp2_typed_network_cutover()

function(directional_require_re_authority_split source_path)
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/${source_path}"
       _directional_re_authority_text)
  string(FIND "${_directional_re_authority_text}"
              "AuthoritativePhaseFrontPropagatesBoundaryAndHardFeatureRailsThroughFlowRepAndArrangement"
              _directional_full_pipeline_start)
  string(FIND "${_directional_re_authority_text}"
              "InteriorHardRailSeedsBothIncidentFaceCharts"
              _directional_direct_seed_start)
  if(_directional_full_pipeline_start EQUAL -1 OR
     _directional_direct_seed_start EQUAL -1 OR
     _directional_full_pipeline_start GREATER_EQUAL _directional_direct_seed_start)
    message(FATAL_ERROR
      "R-E packaged authority split identities are missing or ordered unexpectedly")
  endif()
  math(EXPR _directional_full_pipeline_length
       "${_directional_direct_seed_start} - ${_directional_full_pipeline_start}")
  string(SUBSTRING "${_directional_re_authority_text}"
         ${_directional_full_pipeline_start}
         ${_directional_full_pipeline_length}
         _directional_full_pipeline_body)
  string(SUBSTRING "${_directional_re_authority_text}"
         ${_directional_direct_seed_start} -1
         _directional_direct_seed_body)

  set(_directional_full_pipeline_markers
    "make_rectangular_internal_hard_feature_grid"
    "userHardEdges.insert({1, 4})"
    "userHardEdges.insert({4, 7})"
    "ASSERT_TRUE(context.productSnapshots.traceNetwork.phaseFront.is_produced())"
    "EXPECT_FALSE(context.productSnapshots.traceNetwork.phaseFront.product().cells().empty())"
    "EXPECT_EQ(1U, railIds.count(*arc.railId))"
    "EXPECT_TRUE(arc.mandatoryRail)"
    "EXPECT_TRUE(sawHardFlowRepRail)"
    "EXPECT_TRUE(sawBoundaryFlowRepRail)"
    "EXPECT_EQ(\"arrangement\", result.diagnostics.terminalFailureStage)"
    "EXPECT_TRUE(sawArrangementRail)"
    "EXPECT_EQ(1U, railIds.count(*halfedge.railId))"
    "EXPECT_GT(context.tracingCurrentOwnedBytes, 0U)"
    "EXPECT_GT(context.flowRepCurrentOwnedBytes, 0U)"
    "EXPECT_GT(context.arrangementCurrentOwnedBytes, 0U)"
    "find_stage_lineage(result.diagnostics, \"tracing\")"
    "EXPECT_TRUE(tracing->consumedByNextStage)"
    "tracing->outputObject.structuralHash")
  foreach(_directional_full_pipeline_marker IN LISTS _directional_full_pipeline_markers)
    string(FIND "${_directional_full_pipeline_body}"
                "${_directional_full_pipeline_marker}"
                _directional_full_pipeline_marker_index)
    if(_directional_full_pipeline_marker_index EQUAL -1)
      message(FATAL_ERROR
        "R-E full-pipeline authority contract lost required marker: ${_directional_full_pipeline_marker}")
    endif()
  endforeach()

  set(_directional_full_pipeline_forbidden_markers
    "traceNetwork.seeds"
    "sawRailSeed"
    "SurfaceSeedProvenance::Boundary"
    "SurfaceSeedProvenance::Feature")
  foreach(_directional_forbidden_marker IN LISTS _directional_full_pipeline_forbidden_markers)
    string(FIND "${_directional_full_pipeline_body}"
                "${_directional_forbidden_marker}"
                _directional_forbidden_marker_index)
    if(NOT _directional_forbidden_marker_index EQUAL -1)
      message(FATAL_ERROR
        "R-E full-pipeline authority contract illegally reclaims live-seed responsibility: ${_directional_forbidden_marker}")
    endif()
  endforeach()

  set(_directional_direct_seed_markers
    "generate_deterministic_surface_seeds"
    "ASSERT_EQ(4U, seeds.size())"
    "SurfaceSeedProvenance::Feature"
    "ASSERT_TRUE(seed.hardRailId.has_value())"
    "EXPECT_EQ(rail.id, *seed.hardRailId)"
    "EXPECT_EQ(-1, seed.sourceId)"
    "{0, 0}, {0, 1}, {3, 0}, {3, 1}")
  foreach(_directional_direct_seed_marker IN LISTS _directional_direct_seed_markers)
    string(FIND "${_directional_direct_seed_body}"
                "${_directional_direct_seed_marker}"
                _directional_direct_seed_marker_index)
    if(_directional_direct_seed_marker_index EQUAL -1)
      message(FATAL_ERROR
        "R-E direct typed-seed contract lost required marker: ${_directional_direct_seed_marker}")
    endif()
  endforeach()
endfunction()

directional_require_re_authority_split(
  "tests/SurfaceCellREPackageTests.cpp")

directional_copy_manifest_fixture(directional_surface_cell_producer_tests)
target_include_directories(
  directional_surface_cell_producer_tests
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/bench")
if(WIN32)
  target_link_libraries(directional_surface_cell_producer_tests PRIVATE Psapi)
endif()

# Independent public input/output authority. This target is intentionally
# separate from production validators and benchmark-quality decisions.
add_executable(
  directional_surface_cell_oracle_tests
  tests/support/SurfaceCellProductOracle.cpp
  tests/SurfaceCellProductOracleTests.cpp)
directional_configure_test_target(directional_surface_cell_oracle_tests)

# M1 authority-domain kernel contracts. This target validates semantic IDs,
# exact Z4/lattice transport algebra, route canonicalization, and checked
# legacy conversion without migrating existing production consumers.
add_executable(
  directional_surface_cell_authority_kernel_tests
  tests/ExactPointBindingTests.cpp
  tests/ExactSourceSupportTests.cpp
  tests/FieldTransportAtlasTests.cpp
  tests/GridAutomorphismRangeTests.cpp
  tests/SurfaceCellAuthorityKernelTests.cpp)
directional_configure_test_target(directional_surface_cell_authority_kernel_tests)

# Default gate 2: downstream topology contracts that remain relevant only after
# the producer supplies a coherent embedded complex.
add_executable(
  directional_surface_cell_completion_tests
  tests/FlowRepCoverageTrackerTests.cpp
  tests/FlowRepStrandsPhase15Tests.cpp
  tests/FourSidedDiscQuadrangulationTests.cpp
  tests/PatchDescriptorMilestoneETests.cpp
  tests/PureQuadCompletionPhase18Tests.cpp
  tests/SurfaceArrangementRowIdentityTests.cpp
  tests/SurfaceComplexSimplificationPhase17Tests.cpp)
directional_configure_test_target(directional_surface_cell_completion_tests)

# Default gate 3: source-constrained optimization and authoritative validation.
add_executable(
  directional_surface_cell_validation_tests
  tests/CertifiedSignFilterTests.cpp
  tests/SourceAuthoritativeMeshValidatorPhase22Tests.cpp
  tests/SurfaceMeshOptimizerPhase19Tests.cpp
  tests/SurfaceMeshOptimizerPhase20Tests.cpp
  tests/SurfaceMeshOptimizerPhase21Tests.cpp
  tests/SurfaceMeshOptimizerPhase22Tests.cpp)
directional_configure_test_target(directional_surface_cell_validation_tests)

if(DIRECTIONAL_BUILD_OPTIONAL_GUIDANCE_TESTS)
  add_executable(
    directional_surface_cell_guidance_tests
    tests/ReliefTopologyPhase13Tests.cpp)
  directional_configure_test_target(directional_surface_cell_guidance_tests)
endif()

if(DIRECTIONAL_BUILD_LEGACY_INTEGRATION_TESTS)
  add_executable(
    directional_legacy_integration_tests
    src/bench/BenchmarkCases.cpp
    tests/AdaptiveIntegrationSolverTests.cpp
    tests/FunctionSkeletonTests.cpp
    tests/IntegerBatchSelectorTests.cpp
    tests/IntegerTransitionBasisTests.cpp
    tests/LocalPatchValidatorTests.cpp
    tests/ParametrizationQualityTests.cpp
    tests/PatchQuadrangulatorTests.cpp
    tests/RemeshRegressionTests.cpp
    tests/TargetedStiffeningTests.cpp)
  directional_configure_test_target(directional_legacy_integration_tests)
  directional_copy_manifest_fixture(directional_legacy_integration_tests)
  target_include_directories(
    directional_legacy_integration_tests
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/bench")
  if(WIN32)
    target_link_libraries(directional_legacy_integration_tests PRIVATE Psapi)
  endif()
endif()

if(DIRECTIONAL_BUILD_HISTORICAL_TESTS)
  add_executable(
    directional_surface_cell_historical_tests
    src/bench/BenchmarkCases.cpp
    src/bench/BenchmarkQuality.cpp
    tests/ComponentParallelismTests.cpp
    tests/DiagnosticsTests.cpp
    tests/MilestoneBClosureTests.cpp
    tests/MilestoneCClosureTests.cpp
    tests/MilestoneDClosureTests.cpp
    tests/MilestoneFP19IntegrationTests.cpp
    tests/MilestoneGP23Tests.cpp
    tests/MilestoneGP24Tests.cpp
    tests/MilestoneGP25Tests.cpp
    tests/MilestoneGP26Tests.cpp
    tests/MilestoneGP27Tests.cpp
    tests/SurfaceArrangementPhase16Tests.cpp
    tests/SurfaceCellPipelinePhase20Tests.cpp
    tests/SurfaceCellTracingPhase14Tests.cpp)
  directional_configure_test_target(directional_surface_cell_historical_tests)
  directional_copy_manifest_fixture(directional_surface_cell_historical_tests)
  target_include_directories(
    directional_surface_cell_historical_tests
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/bench")
  if(WIN32)
    target_link_libraries(directional_surface_cell_historical_tests PRIVATE Psapi)
  endif()
endif()

# Saved fuzzer inputs replayed as ordinary tests. They need no fuzzing engine.
add_executable(
  directional_fuzz_replay_tests
  tests/FuzzReplayTests.cpp
  tests/support/FuzzInputOracles.cpp)
directional_configure_test_target(directional_fuzz_replay_tests)
target_include_directories(
  directional_fuzz_replay_tests
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
target_compile_definitions(
  directional_fuzz_replay_tests
  PRIVATE DIRECTIONAL_FUZZ_REPLAY_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/fuzz/replay")

include(GoogleTest)

# Test roles (TESTING_STRATEGY §11.2). Each row of cmake/test-roles.txt is
# "<executable> <role> <gtest filter>". A filter selects tests by gtest's own
# syntax, "positive[-negative]". Rows of one executable must select disjoint
# tests. Discovery registers one CTest group per role. A test that no row
# selects gets the label `unclassified`, and the foundation labels check fails.
set(DIRECTIONAL_TEST_ROLES
    intent-smoke
    contract-required
    oracle-mutation
    metamorphic
    fuzz-replay
    quality-benchmark
    corpus-nightly
    historical-diagnostic)
set(DIRECTIONAL_TEST_ROLE_ROWS)
file(STRINGS "${PROJECT_SOURCE_DIR}/cmake/test-roles.txt"
     _directional_role_lines)
foreach(_directional_role_line IN LISTS _directional_role_lines)
  string(REGEX REPLACE "#.*$" "" _directional_role_line
         "${_directional_role_line}")
  separate_arguments(_directional_role_fields UNIX_COMMAND
                     "${_directional_role_line}")
  if(_directional_role_fields)
    list(LENGTH _directional_role_fields _directional_role_count)
    if(NOT _directional_role_count EQUAL 3)
      message(FATAL_ERROR
        "cmake/test-roles.txt: a row needs <executable> <role> <gtest filter>: ${_directional_role_line}")
    endif()
    list(JOIN _directional_role_fields "|" _directional_role_row)
    list(APPEND DIRECTIONAL_TEST_ROLE_ROWS "${_directional_role_row}")
  endif()
endforeach()

function(directional_register_test_roles target_name)
  cmake_parse_arguments(arg "" "PREFIX" "" ${ARGN})
  set(prefix_args)
  if(arg_PREFIX)
    set(prefix_args TEST_PREFIX "${arg_PREFIX}")
  endif()

  set(target_rows)
  set(positives)
  foreach(row IN LISTS DIRECTIONAL_TEST_ROLE_ROWS)
    string(REPLACE "|" ";" fields "${row}")
    list(GET fields 0 row_target)
    if(NOT row_target STREQUAL target_name)
      continue()
    endif()
    list(GET fields 1 row_role)
    list(GET fields 2 row_filter)
    if(NOT row_role IN_LIST DIRECTIONAL_TEST_ROLES)
      message(FATAL_ERROR
        "cmake/test-roles.txt: unknown role '${row_role}' for ${target_name}")
    endif()
    list(APPEND target_rows "${row_role}|${row_filter}")
    string(FIND "${row_filter}" "-" dash_index)
    if(dash_index EQUAL -1)
      list(APPEND positives "${row_filter}")
    else()
      string(SUBSTRING "${row_filter}" 0 ${dash_index} row_positive)
      list(APPEND positives "${row_positive}")
    endif()
  endforeach()

  # A bare "*" row is the residual of an optional target: every test that no
  # other row selects. Rows with a negative part, and rows that are not bare
  # "*", register on their own. Other positive rows of one role share one call.
  set(residual_exclusions ${positives})
  list(REMOVE_ITEM residual_exclusions "*")
  list(JOIN residual_exclusions ":" residual_exclusion_text)

  set(roles)
  foreach(entry IN LISTS target_rows)
    string(REPLACE "|" ";" fields "${entry}")
    list(GET fields 0 entry_role)
    list(APPEND roles "${entry_role}")
  endforeach()
  list(REMOVE_DUPLICATES roles)

  set(calls)
  foreach(role IN LISTS roles)
    set(merged)
    foreach(entry IN LISTS target_rows)
      string(REPLACE "|" ";" fields "${entry}")
      list(GET fields 0 entry_role)
      list(GET fields 1 entry_filter)
      if(NOT entry_role STREQUAL role)
        continue()
      endif()
      if(entry_filter STREQUAL "*")
        if(residual_exclusion_text STREQUAL "")
          list(APPEND calls "${role}|*")
        else()
          list(APPEND calls "${role}|*-${residual_exclusion_text}")
        endif()
      elseif(entry_filter MATCHES "-")
        list(APPEND calls "${role}|${entry_filter}")
      else()
        list(APPEND merged "${entry_filter}")
      endif()
    endforeach()
    if(merged)
      list(JOIN merged ":" merged_filter)
      list(APPEND calls "${role}|${merged_filter}")
    endif()
  endforeach()

  # Every test no row selects. A residual row leaves nothing for this call.
  if(positives)
    list(JOIN positives ":" all_positive_text)
    list(APPEND calls "unclassified|*-${all_positive_text}")
  else()
    list(APPEND calls "unclassified|*")
  endif()

  foreach(call IN LISTS calls)
    string(REPLACE "|" ";" fields "${call}")
    list(GET fields 0 call_role)
    list(GET fields 1 call_filter)
    gtest_discover_tests(${target_name} ${prefix_args}
      TEST_FILTER "${call_filter}"
      PROPERTIES LABELS "${call_role}")
  endforeach()
endfunction()

directional_register_test_roles(directional_compiled_api_tests)
directional_register_test_roles(directional_surface_cell_producer_tests
  PREFIX "Producer.")
directional_register_test_roles(directional_surface_cell_oracle_tests
  PREFIX "Oracle.")
directional_register_test_roles(directional_surface_cell_authority_kernel_tests
  PREFIX "AuthorityKernel.")
directional_register_test_roles(directional_surface_cell_completion_tests
  PREFIX "Completion.")
directional_register_test_roles(directional_surface_cell_validation_tests
  PREFIX "Validation.")
directional_register_test_roles(directional_fuzz_replay_tests)

if(DIRECTIONAL_BUILD_OPTIONAL_GUIDANCE_TESTS)
  directional_register_test_roles(directional_surface_cell_guidance_tests
    PREFIX "Guidance.")
endif()

if(DIRECTIONAL_BUILD_LEGACY_INTEGRATION_TESTS)
  directional_register_test_roles(directional_legacy_integration_tests
    PREFIX "Legacy.")
endif()

if(DIRECTIONAL_BUILD_HISTORICAL_TESTS)
  directional_register_test_roles(directional_surface_cell_historical_tests
    PREFIX "Historical.")
endif()

# GMP configure checks. Each case scratch-configures this project with GMP
# hidden or disabled, using the GMP files that the parent configure found, so
# the checks hold on any platform where GMP is found.
function(_directional_gmp_target_files target_name out_var)
  set(_files)
  foreach(_property IN ITEMS IMPORTED_LOCATION IMPORTED_LOCATION_RELEASE
                             IMPORTED_IMPLIB_RELEASE)
    get_target_property(_value ${target_name} ${_property})
    if(_value)
      list(APPEND _files "${_value}")
    endif()
  endforeach()
  set(${out_var}
      "${_files}"
      PARENT_SCOPE)
endfunction()

_directional_gmp_target_files(GMP::GMP _directional_gmp_files)
_directional_gmp_target_files(GMP::GMPXX _directional_gmpxx_files)
list(APPEND _directional_gmp_files ${_directional_gmpxx_files})
list(GET _directional_gmp_files 0 _directional_gmp_library)
get_target_property(_directional_gmp_include_dirs GMP::GMP
                    INTERFACE_INCLUDE_DIRECTORIES)
list(GET _directional_gmp_include_dirs 0 _directional_gmp_include_dir)
get_filename_component(_directional_gmp_header
                       "${_directional_gmp_include_dir}/gmp.h" ABSOLUTE)
string(REPLACE ";" "|" _directional_gmp_files_joined
               "${_directional_gmp_files}")

# Library directories that find_library reaches from each prefix. Each prefix
# contributes lib, lib64, and the multiarch lib directory, so that the GMP case
# can hide the same directory under every spelling the search may use.
set(_directional_gmp_search_dirs ${CMAKE_SYSTEM_LIBRARY_PATH}
                                 ${CMAKE_CXX_IMPLICIT_LINK_DIRECTORIES})
foreach(_directional_gmp_prefix IN LISTS CMAKE_SYSTEM_PREFIX_PATH)
  list(APPEND _directional_gmp_search_dirs
       "${_directional_gmp_prefix}/lib"
       "${_directional_gmp_prefix}/lib64"
       "${_directional_gmp_prefix}/lib/${CMAKE_LIBRARY_ARCHITECTURE}"
       "${_directional_gmp_prefix}/include")
endforeach()
string(REPLACE ";" "|" _directional_gmp_search_dirs_joined
               "${_directional_gmp_search_dirs}")

foreach(_directional_gmp_case IN ITEMS present absent disabled gmpxx-missing)
  set(_directional_gmp_test directional_configure_gmp_${_directional_gmp_case})
  if(_directional_gmp_case STREQUAL "gmpxx-missing" AND MSVC)
    # The MSVC GMP lookup does not read GMP_ROOT, so this case cannot run.
    add_test(
      NAME ${_directional_gmp_test}
      COMMAND
        ${CMAKE_COMMAND} -E echo
        "Skipped: gmpxx-missing cannot run on MSVC because GMP_ROOT is not read")
    set_tests_properties(
      ${_directional_gmp_test}
      PROPERTIES SKIP_REGULAR_EXPRESSION "Skipped: gmpxx-missing")
  else()
    add_test(
      NAME ${_directional_gmp_test}
      COMMAND
        ${CMAKE_COMMAND}
        "-DCASE=${_directional_gmp_case}"
        "-DSOURCE_DIR=${PROJECT_SOURCE_DIR}"
        "-DBINARY_DIR=${PROJECT_BINARY_DIR}/gmp-configure-tests"
        "-DGENERATOR=${CMAKE_GENERATOR}"
        "-DCXX_COMPILER=${CMAKE_CXX_COMPILER}"
        "-DGMP_HEADER=${_directional_gmp_header}"
        "-DGMP_LIBRARY=${_directional_gmp_library}"
        "-DGMP_FILES=${_directional_gmp_files_joined}"
        "-DGMP_SEARCH_DIRS=${_directional_gmp_search_dirs_joined}"
        "-DDIRECTIONAL_ENABLE_PARDISO=${DIRECTIONAL_ENABLE_PARDISO}"
        -P "${PROJECT_SOURCE_DIR}/cmake/RequireGmpConfigureTest.cmake")
  endif()
endforeach()

# Version source check: VERSION must agree with the CMake project version and the
# Python package metadata, and no build file may state a version literal.
find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_test(
  NAME directional_version_single_source
  COMMAND
    ${CMAKE_COMMAND}
    "-DSOURCE_DIR=${PROJECT_SOURCE_DIR}"
    "-DPYTHON=${Python3_EXECUTABLE}"
    "-DPROJECT_VERSION_VALUE=${CMAKE_PROJECT_VERSION}"
    "-DWORK_DIR=${PROJECT_BINARY_DIR}/version-source-test"
    -P "${PROJECT_SOURCE_DIR}/cmake/RequireSingleVersionSourceTest.cmake")
