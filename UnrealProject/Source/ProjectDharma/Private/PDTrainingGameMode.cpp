#include "PDTrainingGameMode.h"

#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Canvas.h"
#include "Engine/PointLight.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "PDCharacter.h"
#include "PDWeaponData.h"
#include "PDWorldSubsystem.h"

namespace
{
    const FVector ArenaCenter(0., 0., 30000.);
    const FVector PlayerStartOffset(-580., 0., 120.);
    const FVector OpponentStartOffset(450., 0., 120.);
    const FString PracticeSlot(TEXT("DharmaTraining"));

    void AddPracticeMesh(AActor& Actor, const TCHAR* AssetPath, const FVector& Scale)
    {
        UStaticMesh* Asset = LoadObject<UStaticMesh>(nullptr, AssetPath);
        if (!Asset) return;

        UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(&Actor);
        Actor.AddInstanceComponent(Mesh);
        Mesh->SetupAttachment(Actor.GetRootComponent());
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetStaticMesh(Asset);
        Mesh->SetRelativeScale3D(Scale);
        Mesh->RegisterComponent();
    }
}

void APDTrainingOpponent::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (AIState != EPDAIState::Pursuit) return;

    // The flat practice arena has no baked navigation data.
    const APlayerController* Player = GetWorld()->GetFirstPlayerController();
    if (const APawn* Pawn = Player ? Player->GetPawn() : nullptr)
        AddMovementInput((Pawn->GetActorLocation() - GetActorLocation()).GetSafeNormal2D(), 1.f, true);
}

APDTrainingGameMode::APDTrainingGameMode()
{
    HUDClass = APDTrainingHUD::StaticClass();
    PlayerControllerClass = APDTrainingController::StaticClass();
}

void APDTrainingGameMode::StartPlay()
{
    UWorld* World = GetWorld();
    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube)
    {
        const auto SpawnBlock = [World, Cube](const FVector& Offset, const FVector& Scale)
        {
            AStaticMeshActor* Block = World->SpawnActor<AStaticMeshActor>(ArenaCenter + Offset, FRotator::ZeroRotator);
            if (!Block) return;
            UStaticMeshComponent* Mesh = Block->GetStaticMeshComponent();
            Mesh->SetMobility(EComponentMobility::Movable);
            Mesh->SetStaticMesh(Cube);
            Mesh->SetCollisionProfileName(TEXT("BlockAll"));
            Block->SetActorScale3D(Scale);
        };
        SpawnBlock(FVector(0., 0., -25.), FVector(30., 23., .5));
        for (const double Side : {-1., 1.})
        {
            SpawnBlock(FVector(Side * 1450., 0., 50.), FVector(1., 23., 1.));
            SpawnBlock(FVector(0., Side * 1100., 50.), FVector(29., 1., 1.));
        }

        if (APointLight* Light = World->SpawnActor<APointLight>(
            ArenaCenter + FVector(0., 0., 700.), FRotator::ZeroRotator))
        {
            if (UPointLightComponent* Lamp = Cast<UPointLightComponent>(Light->GetLightComponent()))
            {
                Lamp->SetMobility(EComponentMobility::Movable);
                Lamp->SetAttenuationRadius(2800.f);
                Lamp->SetIntensity(250000.f);
            }
        }

        Opponent = World->SpawnActor<APDTrainingOpponent>(
            ArenaCenter + OpponentStartOffset, FRotator(0., 180., 0.));
        if (Opponent)
        {
            AddPracticeMesh(*Opponent, TEXT("/Engine/BasicShapes/Cone.Cone"), FVector(.8, .8, 1.7));
            Opponent->GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
            Opponent->DetectionRadius = 1600.f;
            Opponent->AttackWindup = .85f;
        }

        if (UPDWorldSubsystem* Checkpoints = World->GetSubsystem<UPDWorldSubsystem>())
            Checkpoints->RegisterCheckpoint(ArenaCenter + PlayerStartOffset, FRotator::ZeroRotator);
    }

    Super::StartPlay();
}

void APDTrainingGameMode::RestartPlayer(AController* NewPlayer)
{
    if (!IsValid(NewPlayer)) return;
    RestartPlayerAtTransform(NewPlayer, FTransform(FRotator::ZeroRotator, ArenaCenter + PlayerStartOffset));

    if (APawn* Pawn = NewPlayer->GetPawn())
    {
        if (!Pawn->FindComponentByClass<UStaticMeshComponent>())
            AddPracticeMesh(*Pawn, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), FVector(.65, .65, 1.7));
    }
}

void APDTrainingController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (!InputComponent) return;
    InputComponent->BindKey(EKeys::F5, IE_Pressed, this, &APDTrainingController::SavePracticeProgress);
    InputComponent->BindKey(EKeys::F9, IE_Pressed, this, &APDTrainingController::LoadPracticeProgress);
}

void APDTrainingController::SavePracticeProgress()
{
    const APDCharacter* Player = Cast<APDCharacter>(GetPawn());
    APDTrainingGameMode* Mode = GetWorld()->GetAuthGameMode<APDTrainingGameMode>();
    const bool bSaved = Mode && Player && Player->Health > 0.f && Mode->SavePlayerProgress(PracticeSlot);
    ClientMessage(bSaved ? TEXT("Practice player saved") : TEXT("Practice save failed"));
}

void APDTrainingController::LoadPracticeProgress()
{
    const APDCharacter* Player = Cast<APDCharacter>(GetPawn());
    APDTrainingGameMode* Mode = GetWorld()->GetAuthGameMode<APDTrainingGameMode>();
    const bool bLoaded = Mode && Player && Player->Health > 0.f && Mode->LoadPlayerProgress(PracticeSlot);
    ClientMessage(bLoaded ? TEXT("Practice player restored") : TEXT("Practice load failed"));
}

void APDTrainingHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;

    const APDCharacter* Player = Cast<APDCharacter>(GetOwningPawn());
    if (!Player) return;

    const FLinearColor White = FLinearColor::White;
    DrawText(TEXT("AYODHYA  |  ROYAL TRAINING"), White, 32.f, 28.f, nullptr, 1.4f);
    const FText Weapon = Player->EquippedWeapon
        ? Player->EquippedWeapon->DisplayName
        : FText::GetEmpty();
    DrawText(FString::Printf(TEXT("%s   Health %.0f   Stamina %.0f   Arrows %d"),
        *Weapon.ToString(), Player->Health, Player->Stamina, Player->RangedAmmo), White, 32.f, 60.f);
    DrawText(TEXT("WASD Move  |  RMB Aim  |  LMB Attack  |  Wheel Swap weapon  |  Ctrl Dodge"),
        White, 32.f, Canvas->ClipY - 70.f);
    DrawText(TEXT("R Reload  |  H Heal  |  F5 Save player  |  F9 Load player"),
        White, 32.f, Canvas->ClipY - 45.f);
    const float X = Canvas->ClipX * .5f;
    const float Y = Canvas->ClipY * .5f;
    DrawLine(X - 7.f, Y, X + 7.f, Y, White);
    DrawLine(X, Y - 7.f, X, Y + 7.f, White);

    const APDTrainingGameMode* Mode = GetWorld()->GetAuthGameMode<APDTrainingGameMode>();
    if (const APDTrainingOpponent* Rival = Mode ? Mode->GetOpponent() : nullptr)
    {
        if (Rival->EnemyHealth <= 0.f)
            DrawText(TEXT("Sparring complete"), FLinearColor::Green, 32.f, 88.f);
        else if (Rival->bAttackTelegraphing)
            DrawText(TEXT("Incoming strike"), FLinearColor::Yellow, 32.f, 88.f);
        else
            DrawText(FString::Printf(TEXT("Sparring partner %.0f HP"), Rival->EnemyHealth), White, 32.f, 88.f);
    }
}
