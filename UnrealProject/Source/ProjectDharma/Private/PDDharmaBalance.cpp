#include "PDDharmaBalance.h"

void UPDDharmaBalance::RecordDharmaAction(float Weight, const FString& Context)
{
    Balance = FMath::Clamp(Balance + FMath::Abs(Weight), -100.f, 100.f);
    RecordedConsequences.Add(Context);
}

void UPDDharmaBalance::RecordAdharmaAction(float Weight, const FString& Context)
{
    Balance = FMath::Clamp(Balance - FMath::Abs(Weight), -100.f, 100.f);
    RecordedConsequences.Add(Context);
}

EPDAlignmentPath UPDDharmaBalance::GetAlignmentPath() const
{
    if (Balance >= 60.f) return EPDAlignmentPath::Guardian;
    if (Balance <= -60.f) return EPDAlignmentPath::Renunciant;
    if (FMath::Abs(Balance) < 15.f) return EPDAlignmentPath::Unresolved;
    return EPDAlignmentPath::Seeker;
}
