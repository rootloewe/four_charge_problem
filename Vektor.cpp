/**
 * @brief mathematische Hilsklasse für einen Vektor
 */


#include "Vektor.h"

Vektor::Vektor()
{
    Vektor(0.0, 0.0, 0.0);
}

double Vektor::norm() const
{
    return sqrt(x * x + y * y + z * z);
}

Vektor Vektor::operator+(const Vektor& rs) const
{
    return Vektor(x + rs.x, y + rs.y, z + rs.z);
}

Vektor Vektor::operator-(const Vektor& rs) const
{
    return Vektor(x - rs.x, y - rs.y, z - rs.z);
}

Vektor Vektor::operator*(double d) const 
{
    return Vektor(x * d, y * d, z * d);
}

bool Vektor::operator==(const Vektor& rs) const
{
    return x == rs.x
        && y == rs.y
        && z == rs.z;
}

std::istream& operator>>(std::istream& rein, Vektor& v)
{
    return rein >> v.x >> v.y >> v.z;
}

std::ostream& operator<<(std::ostream& raus, Vektor& v)
{
    int precision = raus.precision();
    int width = raus.width();
    raus << std::fixed << std::setw(width) << std::setprecision(precision) << v.x << "  ";
    raus << std::fixed << std::setw(width) << std::setprecision(precision) << v.y << "  ";
    raus << std::fixed << std::setw(width) << std::setprecision(precision) << v.z;
    return raus;
}