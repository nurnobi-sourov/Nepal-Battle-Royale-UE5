#include "KathmanduHealthComponent.h"
#include "Net/UnrealNetwork.h"

UKathmanduHealthComponent::UKathmanduHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void UKathmanduHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UKathmanduHealthComponent, CurrentHealth);
    DOREPLIFETIME(UKathmanduHealthComponent, CurrentArmor);
}

void UKathmanduHealthComponent::ApplyCombatDamage(float RawDamage, AActor* DamageCauser)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || RawDamage <= 0.0f || CurrentHealth <= 0.0f)
    {
        return;
    }

    // Kevlar armor absorbs 55% of bullet damage while intact
    float RemainingDamage = RawDamage;
    if (CurrentArmor > 0.0f)
    {
        const float ArmorAbsorb = FMath::Min(CurrentArmor, RemainingDamage * 0.55f);
        CurrentArmor -= ArmorAbsorb;
        RemainingDamage -= ArmorAbsorb;
    }

    CurrentHealth = FMath::Clamp(CurrentHealth - RemainingDamage, 0.0f, MaxHealth);
    if (CurrentHealth <= 0.0f)
    {
        OnEliminated.Broadcast(GetOwner(), DamageCauser);
    }
}

void UKathmanduHealthComponent::ApplyBlizzardHypothermia(float ColdDamage)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || ColdDamage <= 0.0f || CurrentHealth <= 0.0f)
    {
        return;
    }

    // Himalayan blizzard cold bypasses Kevlar armor directly
    CurrentHealth = FMath::Clamp(CurrentHealth - ColdDamage, 0.0f, MaxHealth);
    if (CurrentHealth <= 0.0f)
    {
        OnEliminated.Broadcast(GetOwner(), nullptr);
    }
}

void UKathmanduHealthComponent::HealWithMomo(float HealAmount)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || CurrentHealth <= 0.0f)
    {
        return;
    }

    CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaxHealth);
}
