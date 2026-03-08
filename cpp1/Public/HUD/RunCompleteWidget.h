// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RunCompleteWidget.generated.h"

// 定义一个结构体，用于从C++传递单次闯关的结算信息到UI
USTRUCT(BlueprintType)
struct FRunEndSummary
{
	GENERATED_BODY()

	// 是否胜利
	UPROPERTY(BlueprintReadOnly, Category = "Summary")
	bool bIsVictory = false;

	// 通过的关卡数
	UPROPERTY(BlueprintReadOnly, Category = "Summary")
	int32 LevelsPassed = 0;

	// 杀死的敌人数量
	UPROPERTY(BlueprintReadOnly, Category = "Summary")
	int32 EnemiesKilled = 0;

	// 获得的局外货币数量
	UPROPERTY(BlueprintReadOnly, Category = "Summary")
	int32 MetaCurrencyEarned = 0;
};

/**
 * @class URunCompleteWidget
 * @brief 结算界面的C++基类
 */
UCLASS()
class CPP1_API URunCompleteWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// 一个可在蓝图中实现的事件。C++调用此事件，将结算数据传递给蓝图用于显示。
	UFUNCTION(BlueprintImplementableEvent, Category = "Run Complete")
	void OnShowSummary(const FRunEndSummary& Summary);

protected:
	
	UFUNCTION(BlueprintCallable, Category = "Run Complete")
	void ReturnToMainMenu();
};
