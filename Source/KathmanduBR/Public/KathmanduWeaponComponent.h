#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KathmanduWeaponComponent.generated.h"

USTRUCT(BlueprintType)
struct FBallisticWeaponStats
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName WeaponName = TEXT("M416 Tactical");

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float BaseDamage = 28.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float RoundsPerMinute = 680.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MuzzleVelocityCmPerSec = 88000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float VerticalRecoilPitch = 0.45f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float HorizontalRecoilYaw = 0.22f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 MagazineCapacity = 30;
};

/**
 * Realistic Ballistic Weapon & Recoil Component for Nepal Battle Royale: Kathmandu.
 * Supports server-authoritative hit validation, recoil accumulation, and magazine reload.
 */
UCLASS(ClassGroup=(Combat), meta=(BlueprintSpawnableComponent))
class KATHMANDUBR_API UKathmanduWeaponComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UKathmanduWeaponComponent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void StartFire();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void StopFire();

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void Reload();

    UFUNCTION(BlueprintPure, Category = "Weapon")
    int32 GetCurrentAmmo() const { return CurrentAmmo; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Config")
    FBallisticWeaponStats WeaponStats;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Weapon|State")
    int32 CurrentAmmo = 30;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Weapon|State")
    int32 ReserveAmmo = 120;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Weapon|State")
    bool bIsReloading = false;

    UFUNCTION(Server, Reliable)
    void ServerFireShot(const FVector_NetQuantize& TraceStart, const FVector_NetQuantizeNormal& ShootDir);

private:
    void HandleFireTick();
    void ApplyCameraRecoil();
    void CompleteReload();

    FTimerHandle FireTimerHandle;
    FTimerHandle ReloadTimerHandle;
};
