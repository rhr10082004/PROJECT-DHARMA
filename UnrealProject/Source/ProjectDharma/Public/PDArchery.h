#pragma once
#include <cmath>

namespace DharmaArchery
{
// Solve for the shorter flight time at fixed launch speed. Rationalizing the
// smaller quadratic root avoids cancellation near the bow. Units are cm and s.
inline double FlightTime(double Horizontal, double Height, double Speed, double Gravity)
{
    if (Horizontal < 0. || Speed <= 0. || Gravity < 0.) return 0.;
    const double RangeSquared = Horizontal*Horizontal + Height*Height;
    const double B = Speed*Speed - Gravity*Height;
    const double Discriminant = B*B - Gravity*Gravity*RangeSquared;
    if (B <= 0. || Discriminant < 0.) return 0.;
    return std::sqrt(2.*RangeSquared / (B + std::sqrt(Discriminant)));
}
}
