// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenuWidget.generated.h"

/**
 * @class UPauseMenuWidget
 * @brief 暂停菜单UI的基类，提供与PlayerController交互的接口。
 */
UCLASS()
class CPP1_API UPauseMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	// 蓝图中的“继续游戏”按钮将调用此函数
	UFUNCTION(BlueprintCallable, Category = "Pause Menu")
	void ContinueGame();

	// 蓝图中的“重新开始”按钮将调用此函数
	UFUNCTION(BlueprintCallable, Category = "Pause Menu")
	void RestartLevel();

	// 蓝图中的“返回主菜单”按钮将调用此函数
	UFUNCTION(BlueprintCallable, Category = "Pause Menu")
	void BackToMainMenu();
};
