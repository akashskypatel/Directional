#include <directional/geometry/BarycentricSubdivision.h>

namespace directional {

void barycentric_subdivision(const Eigen::MatrixXd& V,
                                    const Eigen::MatrixXi& F,
                                    Eigen::MatrixXd& VFine,
                                    Eigen::MatrixXi& FFine)
{
    VFine.resize(V.rows()+F.rows(),3);
    VFine.block(0,0,V.rows(),3);
    for (int i=0;i<FFine.rows();i++)
        VFine.row(V.rows()+i) = (V.row(F(i,0))+V.row(F(i,1))+V.row(F(i,2)))/3.0;

    FFine.resize(3*F.rows(),3);
    for (int i=0;i<F.rows();i++){
        const int centroid = static_cast<int>(V.rows()+i);
        FFine.row(3*i)<<F(i,0), F(i,1), centroid;
        FFine.row(3*i+1)<<F(i,1), F(i,2), centroid;
        FFine.row(3*i+2)<<F(i,2), F(i,0), centroid;
    }

}

} // namespace directional
