#pragma once

// Engine-independent decisions, shared by the UE actor and compile-time regression checks.
namespace DharmaForest
{
enum class Move { Sweep, Stonefall, DustVeil, Echo };
struct Pattern
{
    Move Action;
    float Warning;
    float Recovery;
    float Radius;
    float Power;
};

constexpr Pattern Choose(int Phase, int Turn, bool Close)
{
    if (Phase >= 3 && Turn % 3 == 2) return {Move::Echo, 1.45f, 2.1f, 230.f, 30.f};
    if (Phase >= 2 && Close && Turn % 3 == 0) return {Move::DustVeil, 1.15f, 1.4f, 560.f, 16.f};
    if (Close && Turn % 2 == 0) return {Move::Sweep, .78f, 1.1f, 320.f, 22.f};
    return {Move::Stonefall, 1.32f, 1.55f, 195.f, 27.f};
}

// Snapshot the destination on warning. Moving away or finding cover must remain valid.
constexpr bool Connects(Move Action, float Distance, float Radius, float Facing, bool Visible)
{
    if (!Visible || Distance > Radius) return false;
    if (Action == Move::Sweep) return Facing >= .25f;
    if (Action == Move::DustVeil) return Distance >= Radius*.42f;
    return true;
}

enum class Stage { Waiting, Intro, Ready, Warning, Recovery, Finished };
struct Cycle
{
    Stage State = Stage::Waiting;
    int Turn = 0;
    double Deadline = 0;
    Pattern Current = Choose(1,0,false);

    constexpr bool Begin(double Now, int Phase, bool Close)
    {
        if (State != Stage::Ready || Now < Deadline) return false;
        Current = Choose(Phase,Turn++,Close);
        State = Stage::Warning;
        Deadline = Now + Current.Warning;
        return true;
    }
    constexpr bool Resolve(double Now)
    {
        if (State != Stage::Warning || Now < Deadline) return false;
        State = Stage::Recovery;
        Deadline = Now + Current.Recovery;
        return true;
    }
    constexpr void Recover(double Now)
    {
        if (State == Stage::Recovery && Now >= Deadline) State = Stage::Ready;
    }
    constexpr void Interrupt(double Now)
    {
        if (State == Stage::Warning || State == Stage::Ready)
        {
            State = Stage::Recovery;
            Deadline = Now + 1.25;
        }
    }
};
}
