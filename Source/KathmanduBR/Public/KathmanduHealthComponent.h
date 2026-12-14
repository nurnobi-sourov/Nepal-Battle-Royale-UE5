#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KathmanduHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCombatantEliminated, AActor*, Victim, AActor*, Killer);

/**
 * Replicated Health, Kevlar Armor, and Himalayan Hypothermia Component.
 */
UCLASS(ClassGroup=(Combat), meta=(BlueprintSpawnableComponent))
class KATHMANDUBR_API UKathmanduHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UKathmanduHealthComponent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category = "Health")
    void ApplyCombatDamage(float RawDamage, AActor* DamageCauser);

    UFUNCTION(BlueprintCallable, Category = "Health")
    void ApplyBlizzardHypothermia(float ColdDamage);

    UFUNCTION(BlueprintCallable, Category = "Health")
    void HealWithMomo(float HealAmount);

    UFUNCTION(BlueprintPure, Category = "Health")
    bool IsAlive() const { return CurrentHealth > 0.0f; }

    UPROPERTY(BlueprintAssignable, Category = "Health")
    FOnCombatantEliminated OnEliminated;

protected:
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Health")
    float CurrentHealth = 100.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Health")
    float MaxHealth = 100.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Armor")
    float CurrentArmor = 50.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Armor")
    float MaxArmor = 100.0f;
};
