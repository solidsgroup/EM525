#ifndef ELEMENT_CST_H
#define ELEMENT_CST_H

#include "Element.H"
#include <cmath>

namespace Element
{
template<class MODEL>
class CST : public Element<2,3,1,MODEL>
{
public:
    using Element<2,3,1,MODEL>::Element;

    std::array<double,3> phi(Set::Vector Y) override
    {
        double x = Y(0), y = Y(1);
        return {1.0 - x - y, x, y};
    }

    std::array<Set::Vector,3> Dphi(Set::Vector Y) override
    {
        (void)Y;
        return {
            Set::Vector(-1.0, -1.0),
            Set::Vector(1.0, 0.0),
            Set::Vector(0.0, 1.0)
        };
    }

public:
    virtual const std::array<Set::Vector,3> & getY0() {return Y0;}
    virtual const std::array<Set::Vector,1> & getQp() {return Qp;}
    virtual const std::array<double,1> & getQw() {return Qw;}
    virtual const double getArea() { return 0.5; }

private:

    const std::array<Set::Vector,3> Y0 = {
        Set::Vector(0.0,0.0),
        Set::Vector(1.0,0.0),
        Set::Vector(0.0,1.0)
    };

    const std::array<Set::Vector,1> Qp = {
        Set::Vector(1.0 / 3.0, 1.0 / 3.0)
    };

    const std::array<double,1> Qw = {0.5};

public:
    
    static const int vtkid = 5;
};

}
#endif
