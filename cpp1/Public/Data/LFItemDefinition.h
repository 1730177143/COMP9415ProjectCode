// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Data/LFItemData.h"
#include "LFItemDefinition.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, Blueprintable)
class CPP1_API ULFItemDefinition : public UDataAsset
{
	GENERATED_BODY()

public:
	ULFItemDefinition();

	UPROPERTY(EditAnywhere, Category="LFItemData")
	FName ID;
	UPROPERTY(EditAnywhere, Category="LFItemData")
	ELFItemType ItemType;
	UPROPERTY(EditAnywhere, Category="LFItemData")
	FLFItemText ItemText;
	UPROPERTY(EditAnywhere, Category="LFItemData")
	TSoftObjectPtr<UStaticMesh> WorldStaticMesh;


	// 始终显示的发光粒子模板（如光晕、环绕效果）
	UPROPERTY(EditAnywhere, Category="LFItemData|Visual")
	TSoftObjectPtr<UParticleSystem> GlowParticleTemplate;

	// 拾取时播放的瞬间特效模板（如闪光、消失粒子）
	UPROPERTY(EditAnywhere, Category="LFItemData|Effects")
	TSoftObjectPtr<UParticleSystem> PickupEffectTemplate;

	// 拾取时播放的音效
	UPROPERTY(EditAnywhere, Category="LFItemData|Effects")
	TSoftObjectPtr<USoundBase> PickupSound;

	// 【新增】物品自动旋转速度（每秒旋转角度，如绕Y轴90度）
	UPROPERTY(EditAnywhere, Category="LFItemData|Visual")
	FRotator RotationSpeed = FRotator(0.f, 90.f, 0.f);
	
	// Creates and returns a copy of the item.
	virtual ULFItemDefinition* CreateItemCopy() const;
};
