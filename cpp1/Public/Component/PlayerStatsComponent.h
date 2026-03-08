// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerStatsComponent.generated.h"

/**
 * @class UPlayerStatsComponent
 * @brief 管理玩家的额外可升级属性，如移动速度、伤害等
 */

// 声明一个委托，参数为新的移动速度乘数
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMovementSpeedMultiplierChanged, float, NewMultiplier);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CPP1_API UPlayerStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UPlayerStatsComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// 移动速度的基础乘数，默认为1.0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerStats")
	float MovementSpeedMultiplier = 1.f;

	// 伤害的基础乘数，默认为1.0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlayerStats")
	float DamageMultiplier = 1.f;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
	//移动速度
	UFUNCTION(BlueprintPure, Category = "PlayerStats")
	FORCEINLINE float GetMovementSpeedMultiplier() const { return MovementSpeedMultiplier; }

	UFUNCTION(BlueprintCallable, Category = "PlayerStats")
	void UpdateMovementSpeedMultiplier(float MultiplierIncrease);

	UFUNCTION(BlueprintCallable, Category = "PlayerStats")
	void SetMovementSpeedMultiplier(float NewMultiplier);

	// 将委托声明为可蓝图分配的属性，以便在其他地方绑定
	UPROPERTY(BlueprintAssignable, Category = "PlayerStats|Events")
	FOnMovementSpeedMultiplierChanged OnMovementSpeedMultiplierChanged;
	
	//伤害
	UFUNCTION(BlueprintPure, Category = "PlayerStats")
	FORCEINLINE float GetDamageMultiplier() const { return DamageMultiplier; }

	UFUNCTION(BlueprintCallable, Category = "PlayerStats")
	void UpdateDamageMultiplier(float MultiplierIncrease);

	UFUNCTION(BlueprintCallable, Category = "PlayerStats")
	void SetDamageMultiplier(float NewMultiplier);
};
