// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/RunCompleteWidget.h"

#include "Core/LFGameInstance.h"

void URunCompleteWidget::ReturnToMainMenu()
{
	if (ULFGameInstance* GameInstance = GetGameInstance<ULFGameInstance>())
	{
		GameInstance->ReturnToMainMenu();
	}
}
