#include "KathmanduWeaponComponent.h"
#include "KathmanduHealthComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Controller.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "Engine/World.h"

UKathmanduWeaponComponent::UKathmanduWeaponComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void UKathmanduWeaponComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentAmmo = WeaponStats.MagazineCapacity;
}

void UKathmanduWeaponComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UKathmanduWeaponComponent, CurrentAmmo);
    DOREPLIFETIME(UKathmanduWeaponComponent, ReserveAmmo);
    DOREPLIFETIME(UKathmanduWeaponComponent, bIsReloading);
}

void UKathmanduWeaponComponent::StartFire()
{
    if (bIsReloading || CurrentAmmo <= 0)
    {
        return;
    }

    const float FireInterval = 60.0f / FMath::Max(WeaponStats.RoundsPerMinute, 60.0f);
    GetWorld()->GetTimerManager().SetTimer(
        FireTimerHandle,
        this,
        &UKathmanduWeaponComponent::HandleFireTick,
        FireInterval,
        true,
        0.0f
    );
}

void UKathmanduWeaponComponent::StopFire()
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(FireTimerHandle);
    }
}

void UKathmanduWeaponComponent::HandleFireTick()
{
    if (bIsReloading || CurrentAmmo <= 0)
    {
        StopFire();
        return;
    }

    APawn* OwnerPawn = Cast<APawn>(GetOwner());
    if (!OwnerPawn)
    {
        return;
    }

    FVector EyeLocation;
    FRotator EyeRotation;
    OwnerPawn->GetActorEyesViewPoint(EyeLocation, EyeRotation);

    ServerFireShot(EyeLocation, EyeRotation.Vector());
    ApplyCameraRecoil();
}

void UKathmanduWeaponComponent::ServerFireShot_Implementation(
    const FVector_NetQuantize& TraceStart,
    const FVector_NetQuantizeNormal& ShootDir)
{
    if (bIsReloading || CurrentAmmo <= 0)
    {
        return;
    }

    --CurrentAmmo;

    const FVector TraceEnd = TraceStart + (FVector(ShootDir) * 35000.0f); // 350m effective trace
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(GetOwner());
    QueryParams.bReturnPhysicalMaterial = true;

    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            if (UKathmanduHealthComponent* HealthComp = HitActor->FindComponentByClass<UKathmanduHealthComponent>())
            {
                const float DistanceMeters = Hit.Distance / 100.0f;
                const float Falloff = FMath::Clamp(1.0f - (DistanceMeters / 450.0f) * 0.35f, 0.5f, 1.0f);
                HealthComp->ApplyCombatDamage(WeaponStats.BaseDamage * Falloff, GetOwner());
            }
        }
    }
}

void UKathmanduWeaponComponent::ApplyCameraRecoil()
{
    APawn* OwnerPawn = Cast<APawn>(GetOwner());
    if (!OwnerPawn || !OwnerPawn->IsLocallyControlled())
    {
        return;
    }

    const float YawKick = FMath::FRandRange(-WeaponStats.HorizontalRecoilYaw, WeaponStats.HorizontalRecoilYaw);
    OwnerPawn->AddControllerPitchInput(-WeaponStats.VerticalRecoilPitch);
    OwnerPawn->AddControllerYawInput(YawKick);
}

void UKathmanduWeaponComponent::Reload()
{
    if (bIsReloading || ReserveAmmo <= 0 || CurrentAmmo >= WeaponStats.MagazineCapacity)
    {
        return;
    }

    StopFire();
    bIsReloading = true;
    GetWorld()->GetTimerManager().SetTimer(
        ReloadTimerHandle,
        this,
        &UKathmanduWeaponComponent::CompleteReload,
        1.85f,
        false
    );
}

void UKathmanduWeaponComponent::CompleteReload()
{
    const int32 Needed = WeaponStats.MagazineCapacity - CurrentAmmo;
    const int32 Loaded = FMath::Min(Needed, ReserveAmmo);
    CurrentAmmo += Loaded;
    ReserveAmmo -= Loaded;
    bIsReloading = false;
}
