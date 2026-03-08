// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerPermanentStats.generated.h"

/**
 * @brief 存储玩家的永久性（局外）升级属性。
 * 这些数据将被保存到磁盘，并在每次游戏启动时加载。
 * 这个结构体将被包含在SaveGame对象中
 */
USTRUCT(BlueprintType)
struct FPlayerPermanentStats
{
	GENERATED_BODY()

	// 永久增加的最大生命值
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Permanent Stats")
	float BonusMaxHealth = 0.f;

	// 永久增加的最大护甲值
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Permanent Stats")
	float BonusMaxArmor = 0.f;

	// 永久增加的基础移动速度乘数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Permanent Stats")
	float BonusMovementSpeedMultiplier = 0.f;

	// 永久增加的基础伤害乘数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Permanent Stats")
	float BonusDamageMultiplier = 0.f;

	// 默认构造函数，确保所有值在创建时都有一个确定的初始状态
	FPlayerPermanentStats() = default;
};
