#include "KathmanduMapBootstrapActor.h"

AKathmanduMapBootstrapActor::AKathmanduMapBootstrapActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // Pre-populate real Kathmandu Valley GPS landmarks relative to origin (27.7172 N, 85.3240 E)
    KathmanduPOIs = {
        { TEXT("thamel"),            FText::FromString(TEXT("Thamel Urban Core")),        27.7154, 85.3123, FVector(-115000.f,  -20000.f, 0.f) },
        { TEXT("durbar_square"),     FText::FromString(TEXT("Kathmandu Durbar Square")),  27.7042, 85.3075, FVector(-162000.f, -144000.f, 0.f) },
        { TEXT("swayambhunath"),     FText::FromString(TEXT("Swayambhunath Hill")),       27.7149, 85.2903, FVector(-332000.f,  -25000.f, 8500.f) },
        { TEXT("tribhuvan_airport"), FText::FromString(TEXT("Tribhuvan Airport")),        27.6966, 85.3591, FVector( 345000.f, -228000.f, 0.f) },
        { TEXT("boudhanath"),        FText::FromString(TEXT("Boudhanath Stupa Plaza")),   27.7215, 85.3620, FVector( 374000.f,   47000.f, 0.f) }
    };
}

void AKathmanduMapBootstrapActor::BeginPlay()
{
    Super::BeginPlay();
}

FVector AKathmanduMapBootstrapActor::GetRandomDropLocation() const
{
    if (KathmanduPOIs.Num() == 0)
    {
        return GetActorLocation() + FVector(0.f, 0.f, 45000.f);
    }

    const int32 Index = FMath::RandRange(0, KathmanduPOIs.Num() - 1);
    return GetActorLocation() + KathmanduPOIs[Index].RelativeWorldOffsetCm + FVector(0.f, 0.f, 45000.f);
}
