#include "KathmanduBotController.h"
#include "BlizzardZoneActor.h"
#include "Kismet/GameplayStatics.h"

AKathmanduBotController::AKathmanduBotController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AKathmanduBotController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    AActor* FoundZone = UGameplayStatics::GetActorOfClass(GetWorld(), ABlizzardZoneActor::StaticClass());
    CachedBlizzardZone = Cast<ABlizzardZoneActor>(FoundZone);
}

void AKathmanduBotController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    TimeSinceLastDecision += DeltaTime;
    if (TimeSinceLastDecision >= DecisionIntervalSeconds)
    {
        TimeSinceLastDecision = 0.0f;
        EvaluateTacticalMove();
    }
}

void AKathmanduBotController::EvaluateTacticalMove()
{
    APawn* ControlledPawn = GetPawn();
    if (!ControlledPawn || !CachedBlizzardZone.IsValid())
    {
        return;
    }

    // Prioritize rotating inside the Himalayan Blizzard Safe Zone
    if (!CachedBlizzardZone->IsLocationInsideSafeZone(ControlledPawn->GetActorLocation()))
    {
        MoveToLocation(CachedBlizzardZone->GetActorLocation(), 500.0f);
    }
}
