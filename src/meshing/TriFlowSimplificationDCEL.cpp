#include <directional/meshing/TriFlowSimplificationDCEL.h>

#include <directional/authority/FieldTransportAtlas.h>

#include <stdexcept>

namespace directional::detail {

namespace {

ENumber exact_coordinate(const double value) {
  const auto decoded = authority::FieldExactRational::from_double_exact(value);
  if (!decoded) {
    throw std::invalid_argument("TriFlow position coordinate is not finite");
  }
  return ENumber(decoded->exact_numerator(), decoded->exact_denominator(), true);
}

} // namespace

EVector3 triflow_dcel_exact_from_double(const Eigen::RowVector3d &p) {
  return EVector3{exact_coordinate(p.x()), exact_coordinate(p.y()),
                  exact_coordinate(p.z())};
}

} // namespace directional::detail
