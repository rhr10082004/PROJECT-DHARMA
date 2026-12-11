#include "PDProgressionComponent.h"

UPDProgressionComponent::UPDProgressionComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UPDProgressionComponent::InitializeSkillTree(EPDCharacterIdentity Identity)
{
    if (!SkillNodes.IsEmpty()) return;

    auto AddNode = [this](const TCHAR* Id, const TCHAR* Title, const TCHAR* Desc,
        EPDSkillBranch Branch, int32 Cost, const TCHAR* Prereq, int32 ReqChapter)
    {
        FPDSkillNode Node;
        Node.SkillId = FName(Id);
        Node.Title = FText::FromString(Title);
        Node.Description = FText::FromString(Desc);
        Node.Branch = Branch;
        Node.Cost = Cost;
        Node.PrerequisiteSkillId = FName(Prereq);
        Node.RequiredChapter = ReqChapter;
        SkillNodes.Add(Node);
    };

    if (Identity == EPDCharacterIdentity::Hanuman)
    {
        AddNode(TEXT("vajra_grip"), TEXT("Vajra Grip"), TEXT("Increases golden gada poise and guard-break force."), EPDSkillBranch::BladeAndGada, 1, TEXT(""), 6);
        AddNode(TEXT("maruti_leap"), TEXT("Maruti Leap"), TEXT("Empowers superhuman vertical jump and aerial slam."), EPDSkillBranch::TraversalAndPrana, 1, TEXT("vajra_grip"), 7);
        AddNode(TEXT("kapi_form"), TEXT("Vayu Transformation"), TEXT("Unlocks contextual size shift and extended flight."), EPDSkillBranch::TraversalAndPrana, 2, TEXT("maruti_leap"), 7);
        AddNode(TEXT("bhakti_resolve"), TEXT("Bhakti Resolve"), TEXT("Restores divine energy on perfect dodges and heavy impacts."), EPDSkillBranch::DharmaAndResolve, 1, TEXT(""), 6);
        return;
    }

    AddNode(TEXT("steady_draw"), TEXT("Steady Draw"), TEXT("Faster bow draw and +15% charged arrow precision damage."), EPDSkillBranch::Archery, 1, TEXT(""), 1);
    AddNode(TEXT("celestial_focus"), TEXT("Celestial Focus"), TEXT("Reduces divine energy cost when invoking Astras."), EPDSkillBranch::Archery, 2, TEXT("steady_draw"), 2);
    AddNode(TEXT("sun_blade_chain"), TEXT("Ayodhya Blade Mastery"), TEXT("Unlocks 3-hit sword combo speed and +15% melee poise damage."), EPDSkillBranch::BladeAndGada, 1, TEXT(""), 1);
    AddNode(TEXT("dharma_parry"), TEXT("Dharma Reflection"), TEXT("Widens perfect parry timing and boosts riposte damage."), EPDSkillBranch::DharmaAndResolve, 1, TEXT(""), 1);
    AddNode(TEXT("swift_step"), TEXT("Vayu Step"), TEXT("Extends dodge invulnerability and reduces sprint stamina drain."), EPDSkillBranch::TraversalAndPrana, 1, TEXT(""), 2);
}

int32 UPDProgressionComponent::GetXpToNextLevel() const
{
    return 100 + (Level - 1) * 75;
}

void UPDProgressionComponent::AddExperience(int32 Amount)
{
    if (Amount <= 0) return;
    Experience += Amount;
    while (Experience >= GetXpToNextLevel())
    {
        Experience -= GetXpToNextLevel();
        ++Level;
        ++SkillPoints;
        OnLeveledUp.Broadcast(Level, SkillPoints);
    }
}

bool UPDProgressionComponent::HasSkill(FName SkillId) const
{
    for (const FPDSkillNode& Node : SkillNodes)
    {
        if (Node.SkillId == SkillId)
        {
            return Node.bUnlocked;
        }
    }
    return false;
}

bool UPDProgressionComponent::UnlockSkill(FName SkillId, int32 CurrentChapter)
{
    for (FPDSkillNode& Node : SkillNodes)
    {
        if (Node.SkillId != SkillId || Node.bUnlocked) continue;
        if (SkillPoints < Node.Cost || CurrentChapter < Node.RequiredChapter) return false;
        if (!Node.PrerequisiteSkillId.IsNone() && !HasSkill(Node.PrerequisiteSkillId)) return false;

        SkillPoints -= Node.Cost;
        Node.bUnlocked = true;

        if (SkillId == TEXT("steady_draw")) BowMasteryMultiplier += 0.15f;
        else if (SkillId == TEXT("sun_blade_chain")) MeleeMasteryMultiplier += 0.15f;
        else if (SkillId == TEXT("dharma_parry")) ParryWindowBonusSeconds += 0.08f;

        return true;
    }
    return false;
}

TArray<FName> UPDProgressionComponent::GetUnlockedSkillIds() const
{
    TArray<FName> Result;
    for (const FPDSkillNode& Node : SkillNodes)
    {
        if (Node.bUnlocked) Result.Add(Node.SkillId);
    }
    return Result;
}

void UPDProgressionComponent::RestoreUnlockedSkills(const TArray<FName>& SkillIds)
{
    BowMasteryMultiplier = 1.f;
    MeleeMasteryMultiplier = 1.f;
    ParryWindowBonusSeconds = 0.f;

    for (FPDSkillNode& Node : SkillNodes)
    {
        Node.bUnlocked = SkillIds.Contains(Node.SkillId);
        if (Node.bUnlocked)
        {
            if (Node.SkillId == TEXT("steady_draw")) BowMasteryMultiplier += 0.15f;
            else if (Node.SkillId == TEXT("sun_blade_chain")) MeleeMasteryMultiplier += 0.15f;
            else if (Node.SkillId == TEXT("dharma_parry")) ParryWindowBonusSeconds += 0.08f;
        }
    }
}
