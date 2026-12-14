#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "KathmanduBRGameMode.generated.h"

UENUM(BlueprintType)
enum class EBRTeamMode : uint8
{
    Solo    UMETA(DisplayName = "Solo (1 Player)"),
    Duo     UMETA(DisplayName = "Duo (2 Players)"),
    Squad   UMETA(DisplayName = "Squad (4 Players)")
};

UENUM(BlueprintType)
enum class EBRMatchPhase : uint8
{
    WaitingForPlayers,
    BotBackfill,
    HelicopterDrop,
    InProgress,
    MatchEnded
};

class ABlizzardZoneActor;
class AKathmanduBotController;

/**
 * Core Battle Royale GameMode for Kathmandu Valley.
 * Handles Solo/Duo/Squad team sizing, dynamic AI bot backfill for day-one playability,
 * and Himalayan Blizzard Safe Zone progression.
 */
UCLASS()
class KATHMANDUBR_API AKathmanduBRGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AKathmanduBRGameMode();

    virtual void BeginPlay() override;
    virtual void PostLogin(APlayerController* NewPlayer) override;

    /** Starts the match and fills remaining slots with AI bots. */
    UFUNCTION(BlueprintCallable, Category = "BattleRoyale")
    void StartMatchWithBotBackfill();

    /** Returns how many combatants (real + AI) are currently alive. */
    UFUNCTION(BlueprintPure, Category = "BattleRoyale")
    int32 GetAliveCombatantCount() const { return AliveCombatants; }

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BattleRoyale|Config")
    EBRTeamMode TeamMode = EBRTeamMode::Squad;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BattleRoyale|Config")
    int32 TargetPlayerCount = 32;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BattleRoyale|Config")
    float LobbyWaitSeconds = 20.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BattleRoyale|AI")
    TSubclassOf<APawn> BotPawnClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BattleRoyale|AI")
    TSubclassOf<AKathmanduBotController> BotControllerClass;

    UPROPERTY(BlueprintReadOnly, Category = "BattleRoyale|State")
    EBRMatchPhase CurrentPhase = EBRMatchPhase::WaitingForPlayers;

    UPROPERTY(BlueprintReadOnly, Category = "BattleRoyale|State")
    int32 AliveCombatants = 0;

private:
    void SpawnAIBots(int32 NumBotsToSpawn);
    FTimerHandle LobbyTimerHandle;
};
