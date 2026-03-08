// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CPP1_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UHealthComponent();

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, HealthPercent);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthDelta, int32, Delta);

	UPROPERTY(BlueprintAssignable, Category="Health|Events")
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category="Health|Events")
	FOnHealthDelta OnHealthDelta;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, Category="Health")
	float Health = 100.f;
	UPROPERTY(EditAnywhere, Category="Health")
	float MaxHealth = 100.f;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void LoseHealth(float Amount);
	void HealHealth(float Amount);
	void SetHealth(float Amount);
	void SetMaxHealth(float Amount);
	/**
		 * @brief 升级最大生命值
		 * @param Amount 增加的生命值量
		 */
	void UpgradeMaxHealth(float Amount);

	UFUNCTION(BlueprintPure, Category="Health")
	FORCEINLINE float GetHealth() const { return Health; }

	UFUNCTION(BlueprintPure, Category="Health")
	FORCEINLINE float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category="Health")
	FORCEINLINE float GetHealthPercent() const { return MaxHealth <= 0.f ? 0.f : Health / MaxHealth; }
};
