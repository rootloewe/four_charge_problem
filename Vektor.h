#include <iostream>
#include <math.h>
#include <iomanip>

#ifndef VEKTOR_H_
#define VEKTOR_H_

class Vektor 
{
private:
    double x, y, z;

public:
    Vektor() = delete;
    Vektor(double _x, double _y, double _z) : x{ _x }, y{ _y }, z{ _z } {}

    double norm() const;
    
    Vektor operator+(const Vektor& rs) const;
    Vektor operator-(const Vektor& rs) const;
    Vektor operator*(double d) const;
    bool operator==(const Vektor& rs) const;

    friend std::istream& operator>>(std::istream&, Vektor&);
    friend std::ostream& operator<<(std::ostream&, Vektor&);
};

std::istream& operator>>(std::istream& rein, Vektor& v);
std::ostream& operator<<(std::ostream& raus, Vektor& v);

#endif
