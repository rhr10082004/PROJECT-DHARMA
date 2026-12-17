#include "PDRouteHUD.h"
#include "PDGameMode.h"
#include "PDTataka.h"
#include "PDCharacter.h"
#include "PDWeaponData.h"
#include "Engine/Canvas.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

void APDRouteHUD::DrawHUD()
{
    Super::DrawHUD();
    const auto* Mode = GetWorld()->GetAuthGameMode<APDGameMode>();
    if (!Canvas || !Mode || !PlayerOwner) return;
    if (!Mode->bWalkthrough && Mode->CurrentChapter == 2)
    {
        const auto* Hero = Cast<APDCharacter>(PlayerOwner->GetPawn());
        if (!Hero) return;
        const float X = Canvas->SizeX*.5f, Y = Canvas->SizeY*.5f;
        const FLinearColor Ivory(1.f,.86f,.57f);
        const FLinearColor Ink(.014f,.018f,.016f,.87f);
        const float W = FMath::Clamp(X*.34f,120.f,320.f);
        auto Bar = [&](float Left, float Top, float Width, float Value, float Max, FLinearColor Color)
        {
            DrawRect(Ink,Left-2,Top-2,Width+4,9);
            DrawRect(Color,Left,Top,Width*FMath::Clamp(Value/FMath::Max(1.f,Max),0.f,1.f),5);
        };
        Bar(30,2*Y-70,W,Hero->Health,Hero->MaxHealth,FLinearColor(.85f,.27f,.12f));
        Bar(30,2*Y-57,W,Hero->Stamina,Hero->MaxStamina,FLinearColor(.32f,.67f,.42f));
        Bar(30,2*Y-44,W,Hero->DivineEnergy,Hero->MaxDivineEnergy,FLinearColor(.24f,.53f,.98f));
        if (Hero->EquippedWeapon)
        {
            FString Label = Hero->EquippedWeapon->DisplayName.ToString();
            if (Hero->EquippedWeapon->WeaponClass == EPDWeaponClass::Bow)
            {
                const FString Arrow = StaticEnum<EPDArrowType>()->GetNameStringByValue(static_cast<int64>(Hero->SelectedArrowType));
                Label += FString::Printf(TEXT("    %s  %d"), *Arrow, Hero->RangedAmmo);
            }
            DrawText(Label,Ivory,30,2*Y-98);
        }
        if (Hero->bAiming)
        {
            DrawLine(X-9,Y,X-3,Y,Ivory,2);
            DrawLine(X+3,Y,X+9,Y,Ivory,2);
            DrawLine(X,Y-9,X,Y-3,Ivory,2);
            DrawLine(X,Y+3,X,Y+9,Ivory,2);
        }
        if (!Mode->ForestObjective.IsEmpty())
        {
            float Width = 0.f, Height = 0.f;
            GetTextSize(Mode->ForestObjective,Width,Height);
            const float Scale = FMath::Min(1.3f,X*1.7f/FMath::Max(Width,1.f));
            DrawRect(Ink,18,24,Width*Scale+24,Height*Scale+22);
            DrawText(Mode->ForestObjective,Ivory,30,34,nullptr,Scale);
            FVector2D Pixel;
            if (const AActor* Goal = Mode->GroveGoal.Get())
            {
                if (PlayerOwner->ProjectWorldLocationToScreen(Goal->GetActorLocation()+FVector(0,0,135),Pixel,true))
                {
                    DrawLine(Pixel.X-6,Pixel.Y-6,Pixel.X,Pixel.Y,Ivory,2.f);
                    DrawLine(Pixel.X+6,Pixel.Y-6,Pixel.X,Pixel.Y,Ivory,2.f);
                }
            }
        }
        if (!Mode->ForestCaption.IsEmpty())
        {
            float Width = 0.f, Height = 0.f;
            GetTextSize(Mode->ForestCaption,Width,Height);
            const float Size = FMath::Min(1.45f, X*1.7f/FMath::Max(1.f,Width));
            const float Left = X - Width*Size*.5f;
            const float Top = 2*Y - 148.f;
            DrawRect(Ink,Left-12,Top-8,Width*Size+24,Height*Size+16);
            DrawText(Mode->ForestCaption,Ivory,Left,Top,nullptr,Size);
        }
        const auto* Boss = Mode->ForestBoss.Get();
        if (Boss && Boss->bEncounterActive)
        {
            const FString Title = Boss->EnemyDisplayName.ToString() + TEXT("    ") + Boss->WarningText();
            float TW = 0.f, TH = 0.f;
            GetTextSize(Title,TW,TH);
            DrawRect(Ink,X-W,22,2*W,TH+18);
            DrawText(Title,Ivory,X-TW*.5f,28);
            Bar(X-W,TH+40,2*W,Boss->EnemyHealth,Boss->BossMaxHealth,Ivory);
            FVector Point;
            FVector2D Screen;
            for (int32 Index = 0; Boss->WarningFocus(Point, Index); ++Index)
            {
                if (!PlayerOwner->ProjectWorldLocationToScreen(Point,Screen,true)) continue;
                DrawLine(Screen.X-8,Screen.Y-26,Screen.X,Screen.Y-18,Ivory,2);
                DrawLine(Screen.X+8,Screen.Y-26,Screen.X,Screen.Y-18,Ivory,2);
            }
        }
        return;
    }
    if (Mode->bRoyalEducation)
    {
        const FString Caption = Mode->GetRoyalCaption();
        if (Caption.IsEmpty()) return;
        float Width = 0.f, Height = 0.f;
        GetTextSize(Caption, Width, Height);
        const float FontScale = FMath::Min(1.5f, Canvas->SizeX * .9f / FMath::Max(1.f, Width));
        const float X = (Canvas->SizeX - Width * FontScale) * .5f;
        const float Y = Canvas->SizeY * .86f;
        DrawRect(FLinearColor(.02f,.012f,.004f,.85f), X-12,Y-10,Width*FontScale+24,Height*FontScale+20);
        DrawText(Caption, FLinearColor(1.f,.84f,.58f), X,Y,nullptr,FontScale);
        return;
    }
    if (!Mode->bWalkthrough) return;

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
