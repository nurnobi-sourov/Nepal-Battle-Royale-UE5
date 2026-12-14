#include "BlizzardZoneActor.h"
#include "Net/UnrealNetwork.h"

ABlizzardZoneActor::ABlizzardZoneActor()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    bAlwaysRelevant = true;

    // Default 4-phase Himalayan Blizzard progression
    Phases = {
        { 60.0f, 45.0f, 1000.0f, 1.5f },
        { 45.0f, 40.0f,  500.0f, 3.0f },
        { 35.0f, 35.0f,  200.0f, 6.0f },
        { 25.0f, 30.0f,   25.0f, 12.0f }
    };
}

void ABlizzardZoneActor::BeginPlay()
{
    Super::BeginPlay();
    PhaseStartRadiusCm = CurrentRadiusCm;
}

void ABlizzardZoneActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ABlizzardZoneActor, CurrentRadiusCm);
    DOREPLIFETIME(ABlizzardZoneActor, CurrentPhaseIndex);
}

void ABlizzardZoneActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!HasAuthority() || !Phases.IsValidIndex(CurrentPhaseIndex))
    {
        return;
    }

    const FBlizzardPhaseConfig& Phase = Phases[CurrentPhaseIndex];
    PhaseElapsed += DeltaTime;

    if (!bIsShrinking)
    {
        if (PhaseElapsed >= Phase.WaitDuration)
        {
            bIsShrinking = true;
            PhaseElapsed = 0.0f;
            PhaseStartRadiusCm = CurrentRadiusCm;
        }
    }
    else
    {
        const float Alpha = FMath::Clamp(PhaseElapsed / FMath::Max(Phase.ShrinkDuration, 1.0f), 0.0f, 1.0f);
        const float TargetRadiusCm = Phase.TargetRadiusMeters * 100.0f;
        CurrentRadiusCm = FMath::Lerp(PhaseStartRadiusCm, TargetRadiusCm, Alpha);

        if (Alpha >= 1.0f)
        {
            bIsShrinking = false;
            PhaseElapsed = 0.0f;
            ++CurrentPhaseIndex;
        }
    }
}

bool ABlizzardZoneActor::IsLocationInsideSafeZone(const FVector& WorldLocation) const
{
    const float Dist2D = FVector::Dist2D(GetActorLocation(), WorldLocation);
    return Dist2D <= CurrentRadiusCm;
}
