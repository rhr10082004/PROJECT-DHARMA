#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PDGameMode.generated.h"

UCLASS()
class PROJECTDHARMA_API APDGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable) bool SavePlayerProgress(const FString& SlotName);
    UFUNCTION(BlueprintCallable) bool LoadPlayerProgress(const FString& SlotName);
    UFUNCTION(BlueprintCallable) void AdvanceChapter();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 CurrentChapter = 1;
};
