#pragma once

namespace DharmaGrove
{
enum class Event { Inspect, Defeat, Speak };
constexpr int Tree = 0;
constexpr int Fight = 1;
constexpr int Return = 2;
constexpr int Complete = 3;

// A remembered victory also repairs older checkpoints without a quest record.
constexpr int Next(int Step, Event Action, bool Victorious, bool Nearby)
{
    if (Step < Tree || Step >= Complete) return Step;
    if (Action == Event::Defeat && Victorious) return Return;
    if (!Nearby) return Step;
    if (Action == Event::Inspect && Step == Tree) return Fight;
    if (Action == Event::Speak && Step == Return && Victorious) return Complete;
    return Step;
}
constexpr bool BreakStonefall(bool Warning, bool Stonefall, bool Ranged, float Damage)
{
    return Warning && Stonefall && Ranged && Damage >= 60.f;
}
}
