#include "PDRouteHUD.h"
#include "PDGameMode.h"
#include "Engine/Canvas.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

void APDRouteHUD::DrawHUD()
{
    Super::DrawHUD();
    const auto* Mode = GetWorld()->GetAuthGameMode<APDGameMode>();
    if (!Canvas || !Mode || !Mode->bWalkthrough || !PlayerOwner) return;

    const float Scale = FMath::Clamp(Canvas->SizeX / 1280.f, 0.7f, 1.6f);
    const FLinearColor Gold(1.f, 0.72f, 0.27f);
    DrawRect(FLinearColor(0.025f, 0.045f, 0.06f, 0.92f), 20, 20, 420*Scale, 84*Scale);
    DrawRect(Gold, 20, 20, 4*Scale, 84*Scale);
    DrawText(FString::Printf(TEXT("RAMAYANA    /    Chapter %02d    /    %s"),
        Mode->CurrentChapter, *Mode->RouteTitle), Gold, 20+16*Scale, 20+12*Scale, nullptr, Scale);

    FString Objective = Mode->NextRouteMap.IsEmpty() ? TEXT("Journey complete") : TEXT("Next chapter unavailable");
    if (Mode->RouteStops.IsValidIndex(Mode->RouteIndex))
    {
        const AActor* Stop = Mode->RouteStops[Mode->RouteIndex].Get();
        const APawn* Pawn = PlayerOwner->GetPawn();
        if (!Stop || !Pawn || !Stop->Tags.IsValidIndex(1)) return;
        const FVector Delta = Stop->GetActorLocation() - Pawn->GetActorLocation();
        const float Bearing = FRotator::NormalizeAxis(Delta.Rotation().Yaw - PlayerOwner->GetControlRotation().Yaw);
        const TCHAR* Direction = FMath::Abs(Bearing) < 10 ? TEXT("Ahead") :
            (Bearing > 0 ? TEXT("Turn right") : TEXT("Turn left"));
        Objective = FString::Printf(TEXT("%d / %d    %s    %.0f m    %s"), Mode->RouteIndex + 1,
            Mode->RouteStops.Num(), *Stop->Tags[1].ToString(), Delta.Size2D()/100., Direction);
        FVector2D Screen;
        if (PlayerOwner->ProjectWorldLocationToScreen(Stop->GetActorLocation()+FVector(0,0,140), Screen, true))
        {
            DrawLine(Screen.X-10, Screen.Y-9, Screen.X, Screen.Y, Gold, 3);
            DrawLine(Screen.X+10, Screen.Y-9, Screen.X, Screen.Y, Gold, 3);
        }
    }
    DrawText(Objective, FLinearColor::White, 20+16*Scale, 20+45*Scale, nullptr, Scale);
}
