#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "KathmanduBotController.generated.h"

class ABlizzardZoneActor;

/**
 * Tactical AI Bot Controller for Kathmandu Battle Royale.
 * Rotates into the Himalayan Blizzard Safe Zone and engages nearby targets.
 */
UCLASS()
class KATHMANDUBR_API AKathmanduBotController : public AAIController
{
    GENERATED_BODY()

public:
    AKathmanduBotController();

    virtual void Tick(float DeltaTime) override;

protected:
    virtual void OnPossess(APawn* InPawn) override;

    UPROPERTY(EditDefaultsOnly, Category = "AI|Behavior")
    float DecisionIntervalSeconds = 1.5f;

private:
    void EvaluateTacticalMove();
    TWeakObjectPtr<ABlizzardZoneActor> CachedBlizzardZone;
    float TimeSinceLastDecision = 0.0f;
};
