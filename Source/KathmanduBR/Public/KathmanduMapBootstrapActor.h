#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KathmanduMapBootstrapActor.generated.h"

USTRUCT(BlueprintType)
struct FKathmanduPOIData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName POIId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double Latitude = 27.7172;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double Longitude = 85.3240;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FVector RelativeWorldOffsetCm = FVector::ZeroVector;
};

/**
 * Bootstraps real-world Kathmandu Valley POIs, Cesium origin metadata,
 * and initial Blizzard Safe Zone center when loaded in Unreal Engine 5.
 */
UCLASS()
class KATHMANDUBR_API AKathmanduMapBootstrapActor : public AActor
{
    GENERATED_BODY()

public:
    AKathmanduMapBootstrapActor();

    UFUNCTION(BlueprintPure, Category = "KathmanduMap")
    const TArray<FKathmanduPOIData>& GetKathmanduPOIs() const { return KathmanduPOIs; }

    UFUNCTION(BlueprintPure, Category = "KathmanduMap")
    FVector GetRandomDropLocation() const;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "KathmanduMap|Cesium")
    double OriginLatitude = 27.7172;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "KathmanduMap|Cesium")
    double OriginLongitude = 85.3240;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "KathmanduMap|Cesium")
    double OriginHeightMeters = 1400.0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "KathmanduMap|POIs")
    TArray<FKathmanduPOIData> KathmanduPOIs;
};
