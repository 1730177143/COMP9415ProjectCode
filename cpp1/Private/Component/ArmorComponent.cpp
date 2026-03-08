// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/ArmorComponent.h"

#include "Core/LFGameStateBase.h"

// Sets default values for this component's properties
UArmorComponent::UArmorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UArmorComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	Armor = MaxArmor;
	OnArmorChanged();
}


// Called every frame
void UArmorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

float UArmorComponent::ProcessIncomingDamage(float OriginalDamage)
{
	if (Armor <= 0.f || MaxArmor <= 0.f)
	{
		// 无护甲/护甲最大值为0，直接返回全额伤害（不触发减伤）
		return OriginalDamage;
	}
	// 先计算百分比减伤后的伤害
	float DamagedAfterReduction = OriginalDamage * (1 - DamageReductionPercent);
	UE_LOG(LogTemp, Warning, TEXT("原始伤害：%f，减伤后：%f"), OriginalDamage, DamagedAfterReduction);

	// 优先消耗护甲
	float ArmorToLose = FMath::Min(DamagedAfterReduction, Armor); // 护甲最多消耗当前值
	LoseArmor(ArmorToLose); // 调用现有LoseArmor方法
	// 计算剩余需要扣血的伤害（减伤后伤害 - 消耗的护甲）
	float RemainingDamage = DamagedAfterReduction - ArmorToLose;
	return FMath::Max(RemainingDamage, 0.f); // 确保剩余伤害不为负
}

void UArmorComponent::OnArmorChanged()
{
	OnArmorChangedDelegate.Broadcast(GetArmorPercent());
}

void UArmorComponent::LoseArmor(float Amount)
{
	Armor = FMath::Max(Armor - Amount, 0.f);
	OnArmorChanged();
	const int32 Delta = FMath::RoundToInt(-Amount);
	OnArmorDelta.Broadcast(Delta);
	ALFGameStateBase::OnAnyArmorChanged.Broadcast(GetOwner(), Delta);
}

void UArmorComponent::HealArmor(float Amount)
{
	Armor = FMath::Min(Armor + Amount, MaxArmor);
	OnArmorChanged(); // 回血时也通知UI

	const int32 Delta = FMath::RoundToInt(Amount);
	OnArmorDelta.Broadcast(Delta);
	ALFGameStateBase::OnAnyArmorChanged.Broadcast(GetOwner(), Delta);
}

/**
 * @brief 升级最大护甲值
 * @param Amount 增加的护甲值量
 */
void UArmorComponent::UpgradeMaxArmor(float Amount)
{
	if (Amount > 0)
	{
		// 增加最大护甲值
		MaxArmor += Amount;
		// 同时恢复等量的当前护甲
		HealArmor(Amount);
	}
}

void UArmorComponent::SetArmor(float Amount)
{
	Armor = Amount > 0.f ? Amount : 0.f;
	Armor = FMath::Min(Armor, MaxArmor);
	OnArmorChanged();
}

void UArmorComponent::SetMaxArmor(float Amount)
{
	MaxArmor = Amount > 0.f ? Amount : 0.f;
	Armor = FMath::Min(Armor, MaxArmor);
	OnArmorChanged();
}
