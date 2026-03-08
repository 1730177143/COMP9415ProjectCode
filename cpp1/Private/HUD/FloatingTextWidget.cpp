// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/FloatingTextWidget.h"

#include "Components/TextBlock.h"

void UFloatingTextWidget::SetTextInfo(int32 InValue, const FLinearColor& InColor)
{
	if (ValueText)
	{
		// 格式化文本，正数显示"+"，负数自带"-"
		const FString TextToShow = FString::Printf(TEXT("%s%d"), InValue > 0 ? TEXT("+") : TEXT(""), InValue);
		ValueText->SetText(FText::FromString(TextToShow));
		ValueText->SetColorAndOpacity(InColor);
	}
}

void UFloatingTextWidget::HandleAnimationFinished()
{
	// 动画播放完毕后，从父控件中移除，实现自动销毁
	RemoveFromParent();
}
