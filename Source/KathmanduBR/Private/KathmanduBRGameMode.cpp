#include "KathmanduBRGameMode.h"
#include "KathmanduBotController.h"
#include "Engine/World.h"
#include "TimerManager.h"

AKathmanduBRGameMode::AKathmanduBRGameMode()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AKathmanduBRGameMode::BeginPlay()
{
    Super::BeginPlay();

    CurrentPhase = EBRMatchPhase::WaitingForPlayers;

    // Automatically start match with AI bot backfill after lobby countdown
    GetWorldTimerManager().SetTimer(
        LobbyTimerHandle,
        this,
        &AKathmanduBRGameMode::StartMatchWithBotBackfill,
        LobbyWaitSeconds,
        false
    );
}

void AKathmanduBRGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);
    AliveCombatants = GetNumPlayers();
}

void AKathmanduBRGameMode::StartMatchWithBotBackfill()
{
    if (CurrentPhase != EBRMatchPhase::WaitingForPlayers)
    {
        return;
    }

    CurrentPhase = EBRMatchPhase::BotBackfill;

    const int32 RealPlayers = GetNumPlayers();
    const int32 BotsNeeded = FMath::Max(0, TargetPlayerCount - RealPlayers);

    SpawnAIBots(BotsNeeded);

    AliveCombatants = RealPlayers + BotsNeeded;
    CurrentPhase = EBRMatchPhase::HelicopterDrop;
}

void AKathmanduBRGameMode::SpawnAIBots(int32 NumBotsToSpawn)
{
    if (!BotPawnClass || !BotControllerClass || NumBotsToSpawn <= 0)
    {
        return;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    for (int32 i = 0; i < NumBotsToSpawn; ++i)
    {
        // Distribute initial bot spawns across Kathmandu Valley MVP zone (2km x 2km)
        const FVector SpawnLoc(
            FMath::FRandRange(-90000.0f, 90000.0f),
            FMath::FRandRange(-90000.0f, 90000.0f),
            500.0f
        );
        const FRotator SpawnRot(0.0f, FMath::FRandRange(0.0f, 360.0f), 0.0f);

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride =
            ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        APawn* BotPawn = World->SpawnActor<APawn>(BotPawnClass, SpawnLoc, SpawnRot, SpawnParams);
        if (BotPawn)
        {
            AKathmanduBotController* BotController =
                World->SpawnActor<AKathmanduBotController>(BotControllerClass, SpawnLoc, SpawnRot, SpawnParams);
            if (BotController)
            {
                BotController->Possess(BotPawn);
            }
        }
    }
}
