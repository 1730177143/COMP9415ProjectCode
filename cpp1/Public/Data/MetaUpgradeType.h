// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MetaUpgradeType.generated.h"


// 定义一个蓝图可用的枚举，用于标识不同的永久性升级类型
UENUM(BlueprintType)
enum class EMetaUpgradeType : uint8
{
	// UMETA宏用于在编辑器中提供更友好的显示名称
	BonusMaxHealth			UMETA(DisplayName = "Bonus Max Health"),
	BonusMaxArmor			UMETA(DisplayName = "Bonus Max Armor"),
	BonusMovementSpeed		UMETA(DisplayName = "Bonus Movement Speed"),
	BonusDamage				UMETA(DisplayName = "Bonus Damage"),
	// 一个隐藏的枚举成员，常用于方便地获取枚举的总数
	Count					UMETA(Hidden)
};