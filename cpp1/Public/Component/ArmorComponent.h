// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArmorComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnArmorChanged, float, Armor);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnArmorDelta, int32, Delta);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CPP1_API UArmorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UArmorComponent();
	UPROPERTY(BlueprintAssignable, Category="Armor|Events")
	FOnArmorChanged OnArmorChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category="Armor|Events")
	FOnArmorDelta OnArmorDelta;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, Category="Armor")
	float Armor = 0.f;
	UPROPERTY(EditAnywhere, Category="Armor")
	float MaxArmor = 0.f;
	UPROPERTY(EditAnywhere, Category="Armor|Damage Reduction")
	float DamageReductionPercent = 0.2f; // 默认20%减伤

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// 处理伤害（核心方法）—— 返回“护甲无法抵消、需要扣血的伤害值”
	float ProcessIncomingDamage(float OriginalDamage);
	UFUNCTION()
	void OnArmorChanged();

	void LoseArmor(float Amount);
	void HealArmor(float Amount);

	/**
	 * @brief 升级最大护甲值
	 * @param Amount 增加的护甲值量
	 */
	void UpgradeMaxArmor(float Amount);

	FORCEINLINE float GetArmor() const { return Armor; }
	FORCEINLINE float GetMaxArmor() const { return MaxArmor; }
	void SetArmor(float Amount);
	void SetMaxArmor(float Amount);
	FORCEINLINE float GetArmorPercent() const { return MaxArmor <= 0.f ? 0.f : Armor / MaxArmor; }
};
