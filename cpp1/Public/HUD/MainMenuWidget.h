// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuWidget.generated.h"

/**
 * @class UMainMenuWidget
 * @brief 主菜单UI的C++基类，处理所有按钮的逻辑。
 */
UCLASS()
class CPP1_API UMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	// 供蓝图按钮调用的“开始游戏”函数
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void StartGame();

	// 供蓝图按钮调用的“打开局外商店”函数
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void OpenMetaShop();

	// 供蓝图按钮调用的“退出游戏”函数
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void ExitGame();
};
