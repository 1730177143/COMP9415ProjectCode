// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/EquipableWeaponBaseActor.h"
#include "DartLauncher.generated.h"

class ALFProjectile;
/**
 * 
 */
UCLASS()
class CPP1_API ADartLauncher : public AEquipableWeaponBaseActor
{
	GENERATED_BODY()

public:
	ADartLauncher();
	// 停止使用武器（按键释放时调用）
	UFUNCTION()
	void StopWeaponUse();

	// 计时器句柄，用于管理射击冷却。
	FTimerHandle FireCooldownTimerHandle;

	// 当射击冷却结束后由计时器调用的函数。
	void OnFireCooldownFinished();

	virtual void UseWeapon() override;


	virtual void BindInputAction(const UInputAction* ActionToBind) override;
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Projectile class to spawn
	UPROPERTY(EditAnywhere, Category="Projectile")
	TSubclassOf<ALFProjectile> ProjectileClass;
};
