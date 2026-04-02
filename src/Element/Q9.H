#ifndef ELEMENT_Q9_H
#define ELEMENT_Q9_H

#include "Element.H"

namespace Element
{
namespace {
inline double N1d(double t, int ix)
{
    if (ix == 0) return 0.5 * t * (t - 1.0);
    if (ix == 1) return 1.0 - t * t;
    return 0.5 * t * (t + 1.0);
}
inline double dN1d(double t, int ix)
{
    if (ix == 0) return t - 0.5;
    if (ix == 1) return -2.0 * t;
    return t + 0.5;
}
}

template<class MODEL>
class Q9 : public Element<2,9,16,MODEL>
{
public:
    using Element<2,9,16,MODEL>::Element;

    std::array<double,9> phi(Set::Vector Y) override
    {
        double x = Y(0), y = Y(1);
        const int ix[9] = {0, 2, 2, 0, 1, 2, 1, 0, 1};
        const int iy[9] = {0, 0, 2, 2, 0, 1, 2, 1, 1};
        std::array<double,9> p;
        for (int n = 0; n < 9; n++)
            p[n] = N1d(x, ix[n]) * N1d(y, iy[n]);
        return p;
    }

    std::array<Set::Vector,9> Dphi(Set::Vector Y) override
    {
        double x = Y(0), y = Y(1);
        const int ix[9] = {0, 2, 2, 0, 1, 2, 1, 0, 1};
        const int iy[9] = {0, 0, 2, 2, 0, 1, 2, 1, 1};
        std::array<Set::Vector,9> d;
        for (int n = 0; n < 9; n++)
        {
            double px = dN1d(x, ix[n]) * N1d(y, iy[n]);
            double py = N1d(x, ix[n]) * dN1d(y, iy[n]);
            d[n] = Set::Vector(px, py);
        }
        return d;
    }

public:
    virtual const std::array<Set::Vector,9> & getY0() {return Y0;}
    virtual const std::array<Set::Vector,16> & getQp() {return Qp;}
    virtual const std::array<double,16> & getQw() {return Qw;}
    virtual const double getArea() { return 4.0; }

private:

    const std::array<Set::Vector,9> Y0 = {
        Set::Vector(-1.0,-1.0),
        Set::Vector( 1.0,-1.0),
        Set::Vector( 1.0, 1.0),
        Set::Vector(-1.0, 1.0),
        Set::Vector( 0.0,-1.0),
        Set::Vector( 1.0, 0.0),
        Set::Vector( 0.0, 1.0),
        Set::Vector(-1.0, 0.0),
        Set::Vector( 0.0, 0.0)
    };

    static constexpr double g4[4] = {
        -0.8611363115940526,
        -0.3399810435848562,
         0.3399810435848562,
         0.8611363115940526
    };
    static constexpr double w4[4] = {
        0.3478548451374538,
        0.6521451548625461,
        0.6521451548625461,
        0.3478548451374538
    };

    const std::array<Set::Vector,16> Qp = {
        Set::Vector(g4[0], g4[0]), Set::Vector(g4[1], g4[0]), Set::Vector(g4[2], g4[0]), Set::Vector(g4[3], g4[0]),
        Set::Vector(g4[0], g4[1]), Set::Vector(g4[1], g4[1]), Set::Vector(g4[2], g4[1]), Set::Vector(g4[3], g4[1]),
        Set::Vector(g4[0], g4[2]), Set::Vector(g4[1], g4[2]), Set::Vector(g4[2], g4[2]), Set::Vector(g4[3], g4[2]),
        Set::Vector(g4[0], g4[3]), Set::Vector(g4[1], g4[3]), Set::Vector(g4[2], g4[3]), Set::Vector(g4[3], g4[3])
    };

    const std::array<double,16> Qw = {
        w4[0]*w4[0], w4[1]*w4[0], w4[2]*w4[0], w4[3]*w4[0],
        w4[0]*w4[1], w4[1]*w4[1], w4[2]*w4[1], w4[3]*w4[1],
        w4[0]*w4[2], w4[1]*w4[2], w4[2]*w4[2], w4[3]*w4[2],
        w4[0]*w4[3], w4[1]*w4[3], w4[2]*w4[3], w4[3]*w4[3]
    };

public:
    
    static const int vtkid = 28;
};

}
#endif
