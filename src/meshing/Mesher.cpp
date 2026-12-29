#include <directional/meshing/Mesher.h>
#include <directional/util/DiagnosticSink.h>

#include <chrono>
#include <iostream>

#include <directional/core/TriMesh.h>
#include <directional/meshing/MesherData.h>
#include <directional/meshing/NFunctionMesher.h>

namespace directional {

bool mesher(const TriMesh &origMesh, MesherData &mData,
            Eigen::MatrixXd &VOutput, Eigen::VectorXi &DOutput,
            Eigen::MatrixXi &FOutput) {
  using Clock = std::chrono::high_resolution_clock;
  const auto mesherStart = Clock::now();
  mData.diagnostics = MesherDiagnostics{};

  report_progress(mData.progress, 2, 100, "Initializing mesh generator");
  NFunctionMesher functionMesher(origMesh, mData);
  functionMesher.init();
  report_progress(mData.progress, 8, 100,
                  "Mesh generator initialization complete");

  if (mData.verbose) {
    directional::diagnostic_stdout() << "[Directional::mesher()]: Generating mesh" << std::endl;
  }

  report_progress(mData.progress, 10, 100, "Generating mesh topology");
  const auto generateStart = Clock::now();
  try {
    functionMesher.generate_mesh();
  } catch (const LocalArrangementRefusal &refusal) {
    directional::diagnostic_stderr()
        << "[Directional::mesher()]: refused: " << refusal.what() << '\n';
    return false;
  }
  mData.diagnostics.generateArrangementSeconds =
      static_cast<double>(
          std::chrono::duration_cast<std::chrono::microseconds>(
              Clock::now() - generateStart)
              .count()) /
      1.0e6;
  if (mData.verbose) {
    directional::diagnostic_stdout() << "[Directional::mesher()]: Done generating!" << std::endl;
  }

  Eigen::VectorXi genInnerEdges, genTF;
  Eigen::MatrixXi genEV, genEFi, genEF, genFE, genTEdges;
  Eigen::MatrixXd genFEs, genCEdges, genVEdges;

  report_progress(mData.progress, 82, 100, "Simplifying generated mesh");
  bool success = false;
  /*
   * The component prune refuses exact ties from inside simplify_mesh(), so the
   * refusal is caught here as well as in generate_mesh().
   */
  try {
    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::mesher()]: Cleaning Mesh" << std::endl;
      const auto start = Clock::now();
      success = functionMesher.simplify_mesh();
      const auto duration =
          std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() -
                                                                start);
      directional::diagnostic_stdout() << "[Directional::mesher()]: Mesh simplification time: "
                << static_cast<double>(duration.count()) / 1e6 << " seconds" << std::endl;
    } else {
      success = functionMesher.simplify_mesh();
    }
  } catch (const LocalArrangementRefusal &refusal) {
    directional::diagnostic_stderr()
        << "[Directional::mesher()]: refused: " << refusal.what() << '\n';
    return false;
  }

  if (success) {
    if (mData.verbose) {
      directional::diagnostic_stdout() << "[Directional::mesher()]: Cleaning succeeded!"
                << std::endl;
    }
    report_progress(mData.progress, 96, 100, "Assembling polygonal output");
    functionMesher.to_polygonal(VOutput, DOutput, FOutput);
    report_progress(mData.progress, 100, 100, "Output mesh generated");
  } else if (mData.verbose) {
    directional::diagnostic_stdout() << "[Directional::mesher()]: Cleaning failed!" << std::endl;
  }

  mData.diagnostics.totalMesherSeconds =
      static_cast<double>(
          std::chrono::duration_cast<std::chrono::microseconds>(
              Clock::now() - mesherStart)
              .count()) /
      1.0e6;
  return success;
}

} // namespace directional
