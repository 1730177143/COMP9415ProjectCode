// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/LFItemDefinition.h"
#include "LFEquipableWeaponDefinition.generated.h"

/**
 * 
 */

class UInputMappingContext;
class AEquipableWeaponBaseActor;

UCLASS(BlueprintType, Blueprintable)
class CPP1_API ULFEquipableWeaponDefinition : public ULFItemDefinition
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AEquipableWeaponBaseActor> WeaponAsset;
	UFUNCTION()
	virtual ULFEquipableWeaponDefinition* CreateItemCopy() const override;
};
