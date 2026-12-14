#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BlizzardZoneActor.generated.h"

USTRUCT(BlueprintType)
struct FBlizzardPhaseConfig
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float WaitDuration = 60.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float ShrinkDuration = 45.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float TargetRadiusMeters = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float HypothermiaDamagePerSec = 2.0f;
};

/**
 * Himalayan Blizzard Safe Zone Actor.
 * Shrinks across Kathmandu Valley in timed phases and applies hypothermia damage outside the ring.
 */
UCLASS()
class KATHMANDUBR_API ABlizzardZoneActor : public AActor
{
    GENERATED_BODY()

public:
    ABlizzardZoneActor();

    virtual void Tick(float DeltaTime) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintPure, Category = "BlizzardZone")
    bool IsLocationInsideSafeZone(const FVector& WorldLocation) const;

    UFUNCTION(BlueprintPure, Category = "BlizzardZone")
    float GetCurrentRadiusCm() const { return CurrentRadiusCm; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BlizzardZone")
    TArray<FBlizzardPhaseConfig> Phases;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "BlizzardZone")
    float CurrentRadiusCm = 150000.0f; // 1.5km initial radius

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "BlizzardZone")
    int32 CurrentPhaseIndex = 0;

private:
    float PhaseElapsed = 0.0f;
    float PhaseStartRadiusCm = 150000.0f;
    bool bIsShrinking = false;
};
