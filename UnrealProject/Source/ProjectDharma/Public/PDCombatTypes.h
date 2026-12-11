#pragma once
#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EPDCombatResult : uint8
{
    Miss,
    Block,
    PerfectDodge,
    PerfectParry,
    Hit,
    Stagger,
    Death
};
