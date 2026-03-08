// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerStatsWidget.generated.h"
// 定义一个结构体，用于聚合所有玩家属性信息
USTRUCT(BlueprintType)
struct FPlayerStatsUIData
{
	GENERATED_BODY()

	// 货币 
	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	int32 InGameCurrency = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	int32 MetaCurrency = 0;

	//  临时属性 (局内) 
	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float TempMaxHealth = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float TempMaxArmor = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float TempMoveSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float TempDamageMultiplier = 1.f;

	//  永久属性 (局外) 
	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float PermMaxHealth = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float PermMaxArmor = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float PermMovementSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float PermDamageMultiplier = 1.f;

	//  武器
	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	FText WeaponName;
	
};

/**
 * @class UPlayerStatsWidget
 * @brief 玩家属性界面的C++基类
 */

UCLASS()
class CPP1_API UPlayerStatsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Player Stats")
	void OnShowStats(const FPlayerStatsUIData& StatsData);

protected:
	// 供蓝图按钮调用的“返回游戏”函数
	UFUNCTION(BlueprintCallable, Category = "Player Stats")
	void ReturnToGame();
};
