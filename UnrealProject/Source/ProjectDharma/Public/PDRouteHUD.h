#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PDRouteHUD.generated.h"

UCLASS()
class PROJECTDHARMA_API APDRouteHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
