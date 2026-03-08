// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryActorComponent.generated.h"

class ULFEquipableWeaponDefinition;
class AEquipableWeaponBaseActor;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CPP1_API UInventoryActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInventoryActorComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapons")
	TArray<ULFEquipableWeaponDefinition*> WeaponInventory;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
