#include "GuiBackend.h"

#include <gtest/gtest.h>

#include <filesystem>

namespace {

using directional::gui::FieldFormat;
using directional::gui::FieldMethod;
using directional::gui::FieldOptions;

std::filesystem::path milestone_g_fixture(const char *name) {
  return std::filesystem::path(DIRECTIONAL_SOURCE_ROOT) / "benchmarks" / "fixtures" /
         "milestone-g" / name;
}

} // namespace

TEST(GuiFieldSource, RegularizedCurvatureFieldIsNamedAsAutoCalculated) {
  const directional::gui::MeshData mesh =
      directional::gui::load_mesh(milestone_g_fixture("plane.obj"));
  FieldOptions options;
  options.method = FieldMethod::RegularizedCurvature;

  const directional::gui::FieldData field =
      directional::gui::calculate_field(mesh, options);

  EXPECT_EQ(field.source, "auto-calculated (Regularized curvature)");
}

TEST(GuiFieldSource, SmoothFieldIsNamedAsAutoCalculated) {
  const directional::gui::MeshData mesh =
      directional::gui::load_mesh(milestone_g_fixture("plane.obj"));
  FieldOptions options;
  options.method = FieldMethod::Smooth;

  const directional::gui::FieldData field =
      directional::gui::calculate_field(mesh, options);

  EXPECT_EQ(field.source, "auto-calculated (Smooth power field)");
}

TEST(GuiFieldSource, UploadedFieldIsNamedByItsFileName) {
  const directional::gui::MeshData mesh =
      directional::gui::load_mesh(milestone_g_fixture("plane.obj"));

  const directional::gui::FieldData field = directional::gui::load_field(
      milestone_g_fixture("plane.rawfield"), FieldFormat::RawField, mesh);

  EXPECT_EQ(field.source, "uploaded, plane.rawfield");
}
