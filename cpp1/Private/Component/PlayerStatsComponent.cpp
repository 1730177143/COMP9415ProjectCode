// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/PlayerStatsComponent.h"

// Sets default values for this component's properties
UPlayerStatsComponent::UPlayerStatsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	MovementSpeedMultiplier = 1.f;
	DamageMultiplier = 1.f;
}


// Called when the game starts
void UPlayerStatsComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void UPlayerStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UPlayerStatsComponent::UpdateMovementSpeedMultiplier(float MultiplierIncrease)
{
	MovementSpeedMultiplier += MultiplierIncrease;
	//广播委托，通知监听者数值已更新
	OnMovementSpeedMultiplierChanged.Broadcast(MovementSpeedMultiplier);
}

void UPlayerStatsComponent::SetMovementSpeedMultiplier(float NewMultiplier)
{
	MovementSpeedMultiplier = NewMultiplier;
	OnMovementSpeedMultiplierChanged.Broadcast(MovementSpeedMultiplier);
}

void UPlayerStatsComponent::UpdateDamageMultiplier(float MultiplierIncrease)
{
	DamageMultiplier += MultiplierIncrease;
}

void UPlayerStatsComponent::SetDamageMultiplier(float NewMultiplier)
{
	DamageMultiplier = NewMultiplier;
}
