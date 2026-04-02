#ifndef ELEMENT_Q4_H
#define ELEMENT_Q4_H

#include "Element.H"

namespace Element
{
template<class MODEL>
class Q4 : public Element<2,4,4,MODEL>
{
public:
    using Element<2,4,4,MODEL>::Element;

    std::array<double,4> phi(Set::Vector Y) override
    {
        double x = Y(0), y = Y(1);
        double n0 = 0.25 * (1.0 - x) * (1.0 - y);
        double n1 = 0.25 * (1.0 + x) * (1.0 - y);
        double n2 = 0.25 * (1.0 + x) * (1.0 + y);
        double n3 = 0.25 * (1.0 - x) * (1.0 + y);
        return {n0, n1, n2, n3};
    }

    std::array<Set::Vector,4> Dphi(Set::Vector Y) override
    {
        double x = Y(0), y = Y(1);
        return {
            Set::Vector(-0.25 * (1.0 - y), -0.25 * (1.0 - x)),
            Set::Vector(0.25 * (1.0 - y), -0.25 * (1.0 + x)),
            Set::Vector(0.25 * (1.0 + y), 0.25 * (1.0 + x)),
            Set::Vector(-0.25 * (1.0 + y), 0.25 * (1.0 - x))
        };
    }

public:
    virtual const std::array<Set::Vector,4> & getY0() {return Y0;}
    virtual const std::array<Set::Vector,4> & getQp() {return Qp;}
    virtual const std::array<double,4> & getQw() {return Qw;}
    virtual const double getArea() { return 4.0; }

private:

    const std::array<Set::Vector,4> Y0 = {
        Set::Vector(-1.0,-1.0),
        Set::Vector(1.0,-1.0),
        Set::Vector(1.0,1.0),
        Set::Vector(-1.0,1.0)
    };

    const std::array<Set::Vector,4> Qp = {
        Set::Vector(-0.5773502691896258, -0.5773502691896258),
        Set::Vector( 0.5773502691896258, -0.5773502691896258),
        Set::Vector( 0.5773502691896258,  0.5773502691896258),
        Set::Vector(-0.5773502691896258,  0.5773502691896258)
    };

    const std::array<double,4> Qw = {1.0, 1.0, 1.0, 1.0};

public:
    
    static const int vtkid = 9;
};

}
#endif
