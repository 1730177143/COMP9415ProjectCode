// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/MainMenuWidget.h"

#include "Core/LFGameInstance.h"
#include "HUD/LFHUD.h"
#include "Kismet/KismetSystemLibrary.h"


void UMainMenuWidget::StartGame()
{
	if (ULFGameInstance* GameInstance = GetGameInstance<ULFGameInstance>())
	{
		GameInstance->StartGame();
	}
}

void UMainMenuWidget::OpenMetaShop()
{
	if (APlayerController* PC = GetOwningPlayer())
	{
		// 调用HUD的函数来打开局外商店
		if (ALFHUD* HUD = PC->GetHUD<ALFHUD>())
		{
			HUD->OpenMetaShopUI();
		}
	}
}

void UMainMenuWidget::ExitGame()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
}
