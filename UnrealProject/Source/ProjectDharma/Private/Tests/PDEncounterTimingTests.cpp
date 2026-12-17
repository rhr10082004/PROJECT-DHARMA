#include "PDEncounterTiming.h"

namespace DharmaForest
{
static_assert(Choose(1,0,true).Action == Move::Sweep);
static_assert(Choose(1,0,false).Action == Move::Stonefall);
static_assert(Choose(2,0,true).Action == Move::DustVeil);
static_assert(Choose(3,2,false).Action == Move::Echo);
static_assert(!Connects(Move::Sweep,100,320,-1,true));
static_assert(!Connects(Move::DustVeil,80,560,1,true));
static_assert(Connects(Move::DustVeil,330,560,1,true));
static_assert(!Connects(Move::Stonefall,0,195,1,false));
static_assert(!Connects(Move::Stonefall,196,195,1,true));
static_assert(Connects(Move::Echo,230,230,0,true));
constexpr bool TimingRegression()
{
    Cycle C;
    if (C.Begin(0,1,true)) return false;
    C.State = Stage::Ready;
    if (!C.Begin(0,1,true) || C.Resolve(.5) || !C.Resolve(.8) || C.Resolve(.9)) return false;
    C.Recover(1);
    if (C.Begin(1,2,false)) return false;
    C.Recover(2);
    if (!C.Begin(2,2,false)) return false;
    C.Interrupt(2.2);
    if (C.Resolve(4)) return false;
    C.State = Stage::Finished;
    C.Recover(5);
    return !C.Begin(6,3,false);
}
static_assert(TimingRegression());
}
