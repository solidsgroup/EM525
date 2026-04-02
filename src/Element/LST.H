#ifndef ELEMENT_LST_H
#define ELEMENT_LST_H

#include "Element.H"

namespace Element
{
template<class MODEL>
class LST : public Element<2,6,4,MODEL>
{
public:
    using Element<2,6,4,MODEL>::Element;

    std::array<double,6> phi(Set::Vector Y) override
    {
        double x = Y(0), y = Y(1);
        double L1 = 1.0 - x - y;
        double L2 = x;
        double L3 = y;
        return {
            L1 * (2.0 * L1 - 1.0),
            L2 * (2.0 * L2 - 1.0),
            L3 * (2.0 * L3 - 1.0),
            4.0 * L1 * L2,
            4.0 * L2 * L3,
            4.0 * L3 * L1
        };
    }

    std::array<Set::Vector,6> Dphi(Set::Vector Y) override
    {
        double x = Y(0), y = Y(1);
        double L1 = 1.0 - x - y;
        double L2 = x;
        double L3 = y;
        double d0x = (4.0 * L1 - 1.0) * (-1.0);
        double d0y = (4.0 * L1 - 1.0) * (-1.0);
        double d1x = 4.0 * L2 - 1.0;
        double d1y = 0.0;
        double d2x = 0.0;
        double d2y = 4.0 * L3 - 1.0;
        double d3x = 4.0 * (L1 - L2);
        double d3y = -4.0 * L2;
        double d4x = 4.0 * L3;
        double d4y = 4.0 * L2;
        double d5x = -4.0 * L3;
        double d5y = 4.0 * (L1 - L3);
        return {
            Set::Vector(d0x, d0y),
            Set::Vector(d1x, d1y),
            Set::Vector(d2x, d2y),
            Set::Vector(d3x, d3y),
            Set::Vector(d4x, d4y),
            Set::Vector(d5x, d5y)
        };
    }

public:
    virtual const std::array<Set::Vector,6> & getY0() {return Y0;}
    virtual const std::array<Set::Vector,4> & getQp() {return Qp;}
    virtual const std::array<double,4> & getQw() {return Qw;}
    virtual const double getArea() { return 0.5; }

private:

    const std::array<Set::Vector,6> Y0 = {
        Set::Vector(0.0,0.0),
        Set::Vector(1.0,0.0),
        Set::Vector(0.0,1.0),
        Set::Vector(0.5,0.0),
        Set::Vector(0.5,0.5),
        Set::Vector(0.0,0.5)
    };

    const std::array<Set::Vector,4> Qp = {
        Set::Vector(0.5, 0.0),
        Set::Vector(0.5, 0.5),
        Set::Vector(0.0, 0.5),
        Set::Vector(1.0 / 3.0, 1.0 / 3.0)
    };

    const std::array<double,4> Qw = {1.0 / 8.0, 1.0 / 8.0, 1.0 / 8.0, 1.0 / 8.0};

public:
    
    static const int vtkid = 22;
};

}
#endif
