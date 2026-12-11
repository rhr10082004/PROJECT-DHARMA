#include "PDAttributes.h"

float UPDAttributes::GetMaxHealth() const
{
    return 80.f + Vitality * 8.f;
}

float UPDAttributes::GetMaxStamina() const
{
    return 70.f + Endurance * 3.f;
}
