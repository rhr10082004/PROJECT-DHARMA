#include "PDArchery.h"
#include <cstdio>

// Standalone regression test. Keep main outside the Unreal game module.
int main()
{
    using DharmaArchery::FlightTime;
    int Cases = 0;
    for (int Distance = 50; Distance <= 5000; Distance += 50)
    for (int Height = -500; Height <= 500; Height += 50)
    for (int Speed = 3200; Speed <= 4300; Speed += 100)
    {
        constexpr double Gravity = 176.4;
        const double T = FlightTime(Distance, Height, Speed, Gravity);
        if (T <= 0. || !std::isfinite(T)) return 1;
        const double Pitch = std::atan2(Height+.5*Gravity*T*T, Distance);
        const double Time = Distance/(Speed*std::cos(Pitch));
        const double VerticalMiss = Speed*std::sin(Pitch)*Time - .5*Gravity*Time*Time - Height;
        if (std::abs(VerticalMiss) > .001) return 2;
        ++Cases;
    }
    if (FlightTime(1000.,0.,100.,980.) != 0. || FlightTime(0.,0.,0.,0.) != 0.) return 3;
    if (FlightTime(300.,400.,500.,0.) != 1.) return 4;
    std::printf("%d trajectory checks passed plus three boundary cases\n",Cases);
    return 0;
}
