// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/HealthComponent.h"

#include "Core/LFGameStateBase.h"
#include "Interface/HealthInterface.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	// 初始化UI——刚进入游戏时，主动同步一次当前健康值
	OnHealthChanged.Broadcast(GetHealthPercent());
}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthComponent::LoseHealth(float Amount)
{
	//  计算最新血量（不小于0）
	float NewHealth = FMath::Max(Health - Amount, 0.f);
	//  更新血量（确保Health是最新值）
	Health = NewHealth;
	//  触发委托：传递最新健康值百分比（UI依赖此更新）
	OnHealthChanged.Broadcast(GetHealthPercent());


	// 广播变化量委托（用于浮动文字）
	const int32 Delta = FMath::RoundToInt(-Amount);
	OnHealthDelta.Broadcast(Delta);
	ALFGameStateBase::OnAnyHealthChanged.Broadcast(GetOwner(), Delta);
	if (GetOwner()->Implements<UHealthInterface>())
	{
		IHealthInterface::Execute_OnDamage(GetOwner());
	}
	if (Health <= 0.f)
	{
		Health = 0.0f;
		if (GetOwner()->Implements<UHealthInterface>())
		{
			IHealthInterface::Execute_OnDeath(GetOwner());
		}
	}
}

void UHealthComponent::HealHealth(float Amount)
{
	//  计算最新血量（不超过MaxHealth）
	float NewHealth = FMath::Min(Health + Amount, MaxHealth);
	//  更新血量
	Health = NewHealth;
	if (Health > MaxHealth)
	{
		Health = MaxHealth;
	}
	//  触发委托：传递最新健康值百分比
	OnHealthChanged.Broadcast(GetHealthPercent());

	// 广播变化量委托（用于浮动文字）
	const int32 Delta = FMath::RoundToInt(Amount);
	OnHealthDelta.Broadcast(Delta);
	ALFGameStateBase::OnAnyHealthChanged.Broadcast(GetOwner(), Delta);
	if (GetOwner()->Implements<UHealthInterface>())
	{
		IHealthInterface::Execute_OnHeal(GetOwner());
	}
}

void UHealthComponent::SetHealth(float Amount)
{
	Health = Amount;
	if (Health > MaxHealth)
	{
		Health = MaxHealth;
	}
	OnHealthChanged.Broadcast(GetHealthPercent());
}

void UHealthComponent::SetMaxHealth(float Amount)
{
	MaxHealth = Amount;
	if (Health > MaxHealth)
	{
		Health = MaxHealth;
	}
	OnHealthChanged.Broadcast(GetHealthPercent());
}

/**
 * @brief 升级最大生命值
 * @param Amount 增加的生命值量
 */
void UHealthComponent::UpgradeMaxHealth(float Amount)
{
	if (Amount > 0)
	{
		// 增加最大生命值
		MaxHealth += Amount;
		// 同时恢复等量的当前生命值，让玩家有即时反馈
		HealHealth(Amount);
	}
}
