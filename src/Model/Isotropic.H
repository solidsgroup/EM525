#ifndef MODEL_ISOTROPIC_H
#define MODEL_ISOTROPIC_H

#include "eigen3/Eigen/Core"

#include "Model/Model.H"

namespace Model
{
class Isotropic : public Model<2>
{
public:

    virtual Set::Scalar  W(Set::Matrix gradu)
    {
        Set::Matrix eps = 0.5 * (gradu + gradu.transpose());
        Set::Scalar tr = eps.trace();
        Set::Scalar e2 = eps.squaredNorm();
        return mu * e2 + 0.5 * lambda * tr * tr;
    }
    virtual Set::Matrix  DW(Set::Matrix gradu)
    {
        Set::Matrix eps = 0.5 * (gradu + gradu.transpose());
        Set::Scalar tr = eps.trace();
        return lambda * tr * Set::Matrix::Identity() + 2.0 * mu * eps;
    }
    virtual Set::Tensor4 DDW(Set::Matrix)
    {
        Set::Tensor4 ret = Set::Tensor4::Zero();
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                for (int k = 0; k < 2; k++)
                    for (int l = 0; l < 2; l++)
                    {
                        Set::Scalar s = 0.0;
                        for (int m = 0; m < 2; m++)
                            for (int n = 0; n < 2; n++)
                            {
                                Set::Scalar ds_de = lambda * ((i == j) ? 1.0 : 0.0) * ((m == n) ? 1.0 : 0.0)
                                    + mu * (((i == m && j == n) ? 1.0 : 0.0) + ((i == n && j == m) ? 1.0 : 0.0));
                                Set::Scalar de_db = 0.5 * (((m == k && n == l) ? 1.0 : 0.0) + ((m == l && n == k) ? 1.0 : 0.0));
                                s += ds_de * de_db;
                            }
                        ret(i, j, k, l) = s;
                    }
        return ret;
    }
private:
    double mu = 1.0, lambda = 1.0;
};
}
#endif
