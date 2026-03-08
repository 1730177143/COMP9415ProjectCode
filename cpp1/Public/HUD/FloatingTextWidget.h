// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FloatingTextWidget.generated.h"

class UTextBlock;
/**
 * @class UFloatingTextWidget
 * @brief 用于显示浮动战斗文字（如伤害/治疗数值）的UI控件。
 * 这个控件设计为在播放完动画后自动从父控件中移除。
 */
UCLASS()
class CPP1_API UFloatingTextWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/**
	 * @brief 设置要显示的数值和样式。
	 * @param InValue 要显示的数值。正数通常表示增益，负数表示减益。
	 * @param InColor 文字的颜色。
	 */
	UFUNCTION(BlueprintCallable, Category = "FloatingText")
	void SetTextInfo(int32 InValue, const FLinearColor& InColor);

	/**
	 * @brief 播放预设的浮动动画。此函数应在蓝图中实现。
	 * 动画播放完毕后，应调用 AnimationFinished 函数。
	 */
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "FloatingText")
	void PlayFloatingAnimation();

protected:
	// 绑定的文本块，用于显示数值。需要在蓝图中指定。
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ValueText;

	/**
	 * @brief 当浮动动画播放完成时由蓝图调用。
	 * 这个函数负责将控件从其父控件中移除，实现自动销毁。
	 */
	UFUNCTION(BlueprintCallable, Category = "FloatingText")
	void HandleAnimationFinished();
};
