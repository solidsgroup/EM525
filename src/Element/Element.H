#ifndef ELEMENT_ELEMENT_H
#define ELEMENT_ELEMENT_H
#include "eigen3/Eigen/Core"
#include "eigen3/Eigen/LU"
#include <time.h>
#include "Util/Exception.H"
#include "Model/Model.H"

namespace Element
{
template<int D, int N, int Q, class MODEL>
class Element
{
public:

    Element()
    {}
                
    Element(std::vector<Set::Vector> &a_X0, std::array<int,N> a_id) :
        X0(&a_X0), id(a_id)
    {}

    Element(std::array<Set::Vector,N> &a_X0) 
    {
        X0 = new std::vector<Set::Vector>();
        for (int n = 0 ; n < N ; n++)
        {
            X0->push_back(a_X0[n]);
            id[n] = n;
        }
    }

    double W(std::array<Set::Vector,N> &u)
    {
        Set::Scalar ret = 0.0;

        const std::array<Set::Scalar,Q> &Qw = getQw();
        const std::array<Set::Vector,Q> &Qp = getQp();

        for (int q = 0; q < Q; q++)
        {
            Set::Vector Y = Qp[q];
            Set::Matrix J = Jacobian(Y);
            Set::Scalar detJ = J.determinant();
            Set::Matrix Jinv = J.inverse();

            Set::Matrix gradu = Set::Matrix::Zero();
            std::array<Set::Vector,N> dphi = Dphi(Y);
            for (int n = 0; n < N; n++)
                for (int i = 0; i < D; i++)
                    for (int k = 0; k < D; k++)
                        gradu(i, k) += u[n](i) * dphi[n](k);

            gradu = gradu * Jinv;

            ret += Qw[q] * model[q].W(gradu) * detJ;
        }

        return ret;
    }


    std::array<Set::Vector,N> DW(std::array<Set::Vector,N> &u)
    {
        std::array<Set::Vector,N> ret;
        for (int n = 0; n < N; n++) ret[n] = Set::Vector::Zero();

        const std::array<Set::Scalar,Q> &Qw = getQw();
        const std::array<Set::Vector,Q> &Qp = getQp();

        for (int q = 0; q < Q; q++)
        {
            Set::Vector Y = Qp[q];
            Set::Matrix J = Jacobian(Y);
            Set::Scalar detJ = J.determinant();
            Set::Matrix Jinv = J.inverse();

            Set::Matrix gradu = Set::Matrix::Zero();
            std::array<Set::Vector,N> dphi = Dphi(Y);
            for (int n = 0; n < N; n++)
                for (int i = 0; i < D; i++)
                    for (int k = 0; k < D; k++)
                        gradu(i, k) += u[n](i) * dphi[n](k);
            gradu = gradu * Jinv;

            Set::Matrix P = model[q].DW(gradu);
            Set::Matrix V = P * Jinv.transpose();

            for (int m = 0; m < N; m++)
                for (int i = 0; i < D; i++)
                {
                    Set::Scalar s = 0.0;
                    for (int k = 0; k < D; k++)
                        s += V(i, k) * dphi[m](k);
                    ret[m](i) += Qw[q] * detJ * s;
                }
        }

        return ret;
    }

    std::array<std::array<Set::Matrix,N>,N> DDW(std::array<Set::Vector,N> &u)
    {
        std::array<std::array<Set::Matrix,N>,N> ret;
        for (int n = 0; n < N; n++) for (int m = 0; m < N; m++) ret[n][m] = Set::Matrix::Zero();
        
        const std::array<Set::Scalar,Q> &Qw = getQw();
        const std::array<Set::Vector,Q> &Qp = getQp();

        for (int q = 0; q < Q; q++)
        {
            Set::Vector Y = Qp[q];
            Set::Matrix J = Jacobian(Y);
            Set::Scalar detJ = J.determinant();
            Set::Matrix Jinv = J.inverse();

            Set::Matrix gradu = Set::Matrix::Zero();
            std::array<Set::Vector,N> dphi = Dphi(Y);
            for (int n = 0; n < N; n++)
                for (int i = 0; i < D; i++)
                    for (int k = 0; k < D; k++)
                        gradu(i, k) += u[n](i) * dphi[n](k);
            gradu = gradu * Jinv;

            Set::Tensor4 C = model[q].DDW(gradu);

            std::array<std::array<Set::Scalar,D>,N> A;
            for (int m = 0; m < N; m++)
                for (int b = 0; b < D; b++)
                {
                    A[m][b] = 0.0;
                    for (int p = 0; p < D; p++)
                        A[m][b] += dphi[m](p) * Jinv(p, b);
                }

            for (int m = 0; m < N; m++)
                for (int n = 0; n < N; n++)
                    for (int i = 0; i < D; i++)
                        for (int j = 0; j < D; j++)
                        {
                            Set::Scalar s = 0.0;
                            for (int b = 0; b < D; b++)
                                for (int d = 0; d < D; d++)
                                    s += C(i, b, j, d) * A[m][b] * A[n][d];
                            ret[m][n](i, j) += Qw[q] * detJ * s;
                        }
        }

        return ret;
    }



    virtual std::array<double,N> phi(Set::Vector y) = 0;

    virtual std::array<Set::Vector,N> Dphi(Set::Vector y) = 0;

    Set::Matrix Jacobian(Set::Vector Y)
    {
        Set::Matrix jacobian = Set::Matrix::Zero();
        std::array<Set::Vector,N> dphi = Dphi(Y);

        for (int i = 0; i < D; i++)
            for (int j = 0; j < D; j++)
                for (int n = 0 ; n < N ; n++)
                    jacobian(i, j) += (*X0)[id[n]](i) * dphi[n](j);
        return jacobian;
    }

public:
    constexpr int getN() {return N;}
    virtual const std::array<Set::Vector,N> & getY0() = 0;
    virtual const std::array<Set::Vector,Q> & getQp() = 0;
    virtual const std::array<double,Q> & getQw() = 0;
    virtual const double getArea() = 0;
    virtual const std::array<int,N> & getid() {return id;};

    static const int _D = D;
    static const int _N = N;
    static const int _Q = Q;

private:
    std::vector<Set::Vector> *X0;
    std::array<int,N> id;
    std::array<MODEL,Q> model; 

public:

    static const int vtkid = 0;

};



}
#endif
