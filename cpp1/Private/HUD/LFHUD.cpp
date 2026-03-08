// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/LFHUD.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Player/LFPlayerCharacter.h"
#include "Component/HealthComponent.h"
#include "Component/ArmorComponent.h"
#include "Component/PlayerStatsComponent.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Core/LFGameInstance.h"
#include "Core/LFGameStateBase.h"
#include "HUD/FloatingTextWidget.h"
#include "HUD/MainMenuWidget.h"
#include "HUD/MetaShopWidget.h"
#include "HUD/PauseMenuWidget.h"
#include "HUD/PlayerStatsWidget.h"
#include "HUD/RunCompleteWidget.h"
#include "HUD/ShopWidget.h"
#include "Kismet/GameplayStatics.h"

void ALFHUD::CreateDashboardWidget()
{
	APlayerController* PlayerController = GetOwningPlayerController();
	if (DashboardWidgetClass != nullptr)
	{
		DashboardWidgetInstance = CreateWidget<UDashboardWidget>(PlayerController, DashboardWidgetClass);
		if (DashboardWidgetInstance)
		{
			DashboardWidgetInstance->AddToViewport(); // 添加到视口才能显示
			UE_LOG(LogTemp, Warning, TEXT("The HUD successfully creates the widget and adds it to the viewport"));
			//  Widget创建后，立即绑定玩家组件委托
			BindPlayerDelegates(PlayerController);

			//  获取GameInstance
			GameInstance = GetGameInstance<ULFGameInstance>();
			if (GameInstance)
			{
				//  绑定GameInstance的数据委托
				BindGameInstanceDelegates();
				//  初始化UI显示（加载当前数据）
				DashboardWidgetInstance->UpdateMetaCurrency(GameInstance->MetaCurrency);
				DashboardWidgetInstance->UpdateInGameCurrency(GameInstance->InGameCurrency);
				DashboardWidgetInstance->UpdatePassedLevels(GameInstance->CurrentRunPassedLevels, GameInstance->TotalLevelsInRun);
				DashboardWidgetInstance->UpdateKilledEnemies(GameInstance->KilledEnemies);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("The HUD does not find LFGameInstance and cannot initialize the currency UI"));
			}

			//  注册“角色切换”回调（处理重生等情况）
			PlayerController->OnPossessedPawnChanged.AddDynamic(this, &ALFHUD::OnPossessedPawnChanged);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("HUD creation widget failed! DashboardWidgetClass may not have been assigned a value"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("The HUD's DashboardWidgetClass is empty! Please assign a value in the editor"));
	}
}

void ALFHUD::UpdateHealth(float HealthPercent)
{
	if (DashboardWidgetInstance != nullptr)
	{
		DashboardWidgetInstance->UpdateHealthBar(HealthPercent);
		UE_LOG(LogTemp, Warning, TEXT("HUD Update Health UI:%f"), HealthPercent);
	}
}

void ALFHUD::UpdateArmor(float ArmorPercent)
{
	if (DashboardWidgetInstance != nullptr)
	{
		DashboardWidgetInstance->UpdateArmorBar(ArmorPercent);
		UE_LOG(LogTemp, Warning, TEXT("HUD Update Armor UI:%f"), ArmorPercent);
	}
}

void ALFHUD::ShowShopWidget(AMerchantActor* MerchantActor)
{
	APlayerController* PlayerController = GetOwningPlayerController();
	if (!PlayerController)
	{
		return;
	}
	if (ShopWidgetClass)
	{
		if (ShopWidgetInstance && ShopWidgetInstance->IsInViewport())
		{
			ShopWidgetInstance->RemoveFromParent();
			ShopWidgetInstance = nullptr;

			// 恢复为游戏和UI模式
			UGameplayStatics::SetGamePaused(PlayerController, false);
			UWidgetBlueprintLibrary::SetInputMode_GameOnly(PlayerController);
			PlayerController->bShowMouseCursor = false;
			return;
		}
		ShopWidgetInstance = CreateWidget<UShopWidget>(GetOwningPlayerController(), ShopWidgetClass);
		if (ShopWidgetInstance)
		{
			//初始化UI并添加到视口
			ShopWidgetInstance->InitializeWidget(MerchantActor);
			ShopWidgetInstance->AddToViewport();

			// 设置为仅UI输入模式
			UGameplayStatics::SetGamePaused(PlayerController, true);
			FInputModeGameAndUI InputMode;

			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PlayerController->SetInputMode(InputMode);
			PlayerController->bShowMouseCursor = true;
		}
	}
}

void ALFHUD::OpenMetaShopUI()
{
	// 如果主菜单当前可见，则先隐藏主菜单
	if (MainMenuWidgetInstance && MainMenuWidgetInstance->IsVisible())
	{
		MainMenuWidgetInstance->SetVisibility(ESlateVisibility::Hidden);
	}
	// 确保商店UI类已设置且实例未创建或已销毁
	if (MetaShopWidgetClass && !MetaShopWidgetInstance)
	{
		MetaShopWidgetInstance = CreateWidget<UMetaShopWidget>(GetWorld(), MetaShopWidgetClass);
		if (MetaShopWidgetInstance)
		{
			MetaShopWidgetInstance->AddToViewport();

			// 设置输入模式为UI Only，允许鼠标交互
			APlayerController* PlayerController = GetOwningPlayerController();
			if (PlayerController)
			{
				// 设置为仅UI输入模式
				FInputModeUIOnly InputMode;

				InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
				PlayerController->SetInputMode(InputMode);
				PlayerController->bShowMouseCursor = true;
			}
		}
	}
}

void ALFHUD::CloseMetaShopUI()
{
	if (MetaShopWidgetInstance)
	{
		MetaShopWidgetInstance->RemoveFromParent(); // 从视口移除
		MetaShopWidgetInstance = nullptr; // 清空实例引用

		// 恢复输入模式为Game Only，隐藏鼠标光标
		APlayerController* PlayerController = GetOwningPlayerController();
		if (PlayerController)
		{
			// 检查是否需要恢复主菜单
			if (MainMenuWidgetInstance)
			{
				// 如果主菜单实例存在，说明我们应该返回主菜单
				MainMenuWidgetInstance->SetVisibility(ESlateVisibility::Visible);

				// 将输入模式恢复为适用于主菜单的UI Only模式
				FInputModeUIOnly InputMode;
				InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
				PlayerController->SetInputMode(InputMode);
				PlayerController->bShowMouseCursor = true;
			}
			else
			{
				// 如果我们不在主菜单（例如，在游戏关卡内打开了局外商店），则恢复为游戏模式
				UWidgetBlueprintLibrary::SetInputMode_GameOnly(PlayerController);
				PlayerController->bShowMouseCursor = false;
			}
		}
	}
}

void ALFHUD::HandleEscapeAction()
{
	// 检查暂停菜单
	UE_LOG(LogTemp, Warning, TEXT("Checking PauseMenu... Pointer is %s."), PauseMenuWidgetInstance ? TEXT("Valid") : TEXT("Null"));
	if (PauseMenuWidgetInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("    -> IsInViewport(): %s"), PauseMenuWidgetInstance->IsInViewport() ? TEXT("True") : TEXT("False"));
	}

	// 检查局内商店
	UE_LOG(LogTemp, Warning, TEXT("Checking ShopWidget... Pointer is %s."), ShopWidgetInstance ? TEXT("Valid") : TEXT("Null"));
	if (ShopWidgetInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("    -> IsInViewport(): %s"), ShopWidgetInstance->IsInViewport() ? TEXT("True") : TEXT("False"));
	}

	// 检查局外商店
	UE_LOG(LogTemp, Warning, TEXT("Checking MetaShopWidget... Pointer is %s."), MetaShopWidgetInstance ? TEXT("Valid") : TEXT("Null"));
	if (MetaShopWidgetInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("    -> IsInViewport(): %s"), MetaShopWidgetInstance->IsInViewport() ? TEXT("True") : TEXT("False"));
	}

	// 检查属性界面
	UE_LOG(LogTemp, Warning, TEXT("Checking PlayerStatsWidget... Pointer is %s."),
	       PlayerStatsWidgetInstance ? TEXT("Valid") : TEXT("Null"));
	if (PlayerStatsWidgetInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("    -> IsInViewport(): %s"),
		       PlayerStatsWidgetInstance->IsInViewport() ? TEXT("True") : TEXT("False"));
	}

	UE_LOG(LogTemp, Warning, TEXT("Function IsModalUIOpen() returns: %s"), IsModalUIOpen() ? TEXT("True") : TEXT("False"));
	UE_LOG(LogTemp, Warning, TEXT("--- End of Debug Logs ---"));

	//  检查暂停菜单是否已打开
	if (PauseMenuWidgetInstance && PauseMenuWidgetInstance->IsInViewport())
	{
		HandleContinueGame(); // 如果是，则关闭暂停菜单
		return;
	}

	//  检查是否有其他模态UI（如商店）已打开
	if (IsModalUIOpen())
	{
		CloseCurrentModalUI(); // 如果是，则关闭该UI
		return;
	}

	//  如果都没有打开，则打开暂停菜单
	TogglePauseMenu();
}

void ALFHUD::HandleContinueGame()
{
	APlayerController* PlayerController = GetOwningPlayerController();
	if (!PlayerController) return;

	if (PauseMenuWidgetInstance)
	{
		UGameplayStatics::SetGamePaused(PlayerController, false);
		UWidgetBlueprintLibrary::SetInputMode_GameOnly(PlayerController);
		PlayerController->bShowMouseCursor = false;
		PauseMenuWidgetInstance->RemoveFromParent();
		PauseMenuWidgetInstance = nullptr;
	}
}

void ALFHUD::HandleRestartLevel()
{
	if (GameInstance)
	{
		GameInstance->RestartCurrentLevel();
	}
}

void ALFHUD::HandleBackToMainMenu()
{
	if (GameInstance)
	{
		GameInstance->ReturnToMainMenu();
	}
}

bool ALFHUD::IsModalUIOpen() const
{
	// 检查 MetaShopWidgetInstance 或 ShopWidgetInstance 是否有效且正在视口中显示
	const bool bIsMetaShopOpen = (MetaShopWidgetInstance != nullptr && MetaShopWidgetInstance->IsInViewport());
	const bool bIsShopOpen = (ShopWidgetInstance != nullptr && ShopWidgetInstance->IsInViewport());
	const bool bIsStatsScreenOpen = (PlayerStatsWidgetInstance != nullptr && PlayerStatsWidgetInstance->IsInViewport());

	return bIsMetaShopOpen || bIsShopOpen || bIsStatsScreenOpen;
}

void ALFHUD::CloseCurrentModalUI()
{
	// 根据哪个UI当前是打开的，来调用相应的关闭逻辑

	if (PlayerStatsWidgetInstance != nullptr && PlayerStatsWidgetInstance->IsInViewport())
	{
		TogglePlayerStatsScreen(); // 调用Toggle函数来处理关闭逻辑
	}
	else if (ShopWidgetInstance != nullptr && ShopWidgetInstance->IsInViewport())
	{
		ShowShopWidget(nullptr);
	}
	else if (MetaShopWidgetInstance != nullptr && MetaShopWidgetInstance->IsInViewport())
	{
		// 调用我们之前为局外商店定义的关闭函数
		CloseMetaShopUI();
	}
}

void ALFHUD::ShowRunCompleteScreen(const FRunEndSummary& Summary)
{
	// 确保结算界面类已设置且实例未创建
	if (RunCompleteWidgetClass && !RunCompleteWidgetInstance)
	{
		APlayerController* PlayerController = GetOwningPlayerController();
		if (!PlayerController) return;

		RunCompleteWidgetInstance = CreateWidget<URunCompleteWidget>(PlayerController, RunCompleteWidgetClass);
		if (RunCompleteWidgetInstance)
		{
			RunCompleteWidgetInstance->AddToViewport();

			// 调用蓝图事件，将数据传递给UI
			RunCompleteWidgetInstance->OnShowSummary(Summary);

			// 设置输入模式为UI Only，允许鼠标交互
			FInputModeUIOnly InputMode;
			UGameplayStatics::SetGamePaused(PlayerController, true);
			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PlayerController->SetInputMode(InputMode);
			PlayerController->bShowMouseCursor = true;
		}
	}
}

void ALFHUD::TogglePlayerStatsScreen()
{
	APlayerController* PlayerController = GetOwningPlayerController();
	if (!PlayerController) return;

	// 如果UI已打开，则关闭它
	if (PlayerStatsWidgetInstance && PlayerStatsWidgetInstance->IsInViewport())
	{
		PlayerStatsWidgetInstance->RemoveFromParent();
		PlayerStatsWidgetInstance = nullptr;

		UGameplayStatics::SetGamePaused(PlayerController, false);
		UWidgetBlueprintLibrary::SetInputMode_GameOnly(PlayerController);
		PlayerController->bShowMouseCursor = false;
		return;
	}

	// 如果UI未打开，则创建并显示它
	if (PlayerStatsWidgetClass)
	{
		//  聚合数据
		FPlayerStatsUIData StatsData;
		ALFPlayerCharacter* PlayerCharacter = Cast<ALFPlayerCharacter>(PlayerController->GetPawn());

		if (GameInstance)
		{
			StatsData.InGameCurrency = GameInstance->InGameCurrency;
			StatsData.MetaCurrency = GameInstance->MetaCurrency;
			StatsData.PermMaxHealth = GameInstance->PlayerPermanentStats.BonusMaxHealth;
			StatsData.PermMaxArmor = GameInstance->PlayerPermanentStats.BonusMaxArmor;
			StatsData.PermMovementSpeed = GameInstance->PlayerPermanentStats.BonusMovementSpeedMultiplier;
			StatsData.PermDamageMultiplier = GameInstance->PlayerPermanentStats.BonusDamageMultiplier;
		}

		if (PlayerCharacter)
		{
			if (UPlayerStatsComponent* PlayerStats = PlayerCharacter->FindComponentByClass<UPlayerStatsComponent>())
			{
				StatsData.TempMoveSpeed = PlayerStats->GetMovementSpeedMultiplier();
				StatsData.TempDamageMultiplier = PlayerStats->GetDamageMultiplier();
			}
			if (UHealthComponent* HealthComponent = PlayerCharacter->FindComponentByClass<UHealthComponent>())
			{
				StatsData.TempMaxHealth = HealthComponent->GetMaxHealth();
			}
			if (UArmorComponent* ArmorComponent = PlayerCharacter->FindComponentByClass<UArmorComponent>())
			{
				StatsData.TempMaxArmor = ArmorComponent->GetMaxArmor();
			}
			if (ULFEquipableWeaponDefinition* WeaponDef = PlayerCharacter->EquippedWeaponDefinition)
			{
				StatsData.WeaponName = WeaponDef->ItemText.Name;
			}
		}
		//  创建UI并显示
		PlayerStatsWidgetInstance = CreateWidget<UPlayerStatsWidget>(PlayerController, PlayerStatsWidgetClass);
		if (PlayerStatsWidgetInstance)
		{
			PlayerStatsWidgetInstance->AddToViewport();
			PlayerStatsWidgetInstance->OnShowStats(StatsData); // 传递数据

			UGameplayStatics::SetGamePaused(PlayerController, true);
			FInputModeGameAndUI InputMode;

			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PlayerController->SetInputMode(InputMode);
			PlayerController->bShowMouseCursor = true;
		}
	}
}

void ALFHUD::BeginPlay()
{
	Super::BeginPlay();

	const FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());

	// 假设主菜单关卡的名称是 "MainMenu"
	if (CurrentLevelName == "MainMenu")
	{
		// 如果当前是主菜单关卡，则显示主菜单UI
		if (MainMenuWidgetClass)
		{
			APlayerController* PlayerController = GetOwningPlayerController();
			if (PlayerController)
			{
				// 创建主菜单控件实例
				MainMenuWidgetInstance = CreateWidget<UMainMenuWidget>(PlayerController, MainMenuWidgetClass);
				if (MainMenuWidgetInstance)
				{
					MainMenuWidgetInstance->AddToViewport();
					
					// 设置输入模式为“仅UI”，并显示鼠标
					FInputModeUIOnly InputMode;
					InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
					PlayerController->SetInputMode(InputMode);
					PlayerController->bShowMouseCursor = true;
				}
			}
		}
	}
	else
	{
		// 如果是其他关卡（游戏关卡），则显示游戏主界面 (Dashboard)
		CreateDashboardWidget();
	}

	ALFGameStateBase::OnAnyHealthChanged.AddUObject(this, &ALFHUD::HandleAnyHealthDelta);
	ALFGameStateBase::OnAnyArmorChanged.AddUObject(this, &ALFHUD::HandleAnyArmorDelta);
}

void ALFHUD::TogglePauseMenu()
{
	APlayerController* PlayerController = GetOwningPlayerController();
	if (!PlayerController) return;

	if (PauseMenuWidgetClass)
	{
		PauseMenuWidgetInstance = CreateWidget<UPauseMenuWidget>(PlayerController, PauseMenuWidgetClass);
		if (PauseMenuWidgetInstance)
		{
			PauseMenuWidgetInstance->AddToViewport();
			UGameplayStatics::SetGamePaused(PlayerController, true);
			FInputModeGameAndUI InputMode;

			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PlayerController->SetInputMode(InputMode);
			PlayerController->bShowMouseCursor = true;
		}
	}
}


void ALFHUD::HandleAnyHealthDelta(AActor* DamagedActor, int32 Delta)
{
	if (Delta == 0 || !DamagedActor || !FloatingTextWidgetClass || !DashboardWidgetInstance || !DashboardWidgetInstance->FloatingTextCanvas)
	{
		return;
	}

	FVector2D ScreenLocation;
	if (!GetActorScreenLocation(DamagedActor, ScreenLocation))
	{
		return;
	}

	// 判断颜色：如果是玩家且是治疗，则为绿色，否则为红色
	const bool bIsPlayer = (DamagedActor == GetOwningPawn());
	const FLinearColor Color = (bIsPlayer && Delta > 0) ? FLinearColor::Green : FLinearColor::Red;

	UFloatingTextWidget* FloatingText = CreateWidget<UFloatingTextWidget>(GetOwningPlayerController(), FloatingTextWidgetClass);
	if (FloatingText)
	{
		FloatingText->SetTextInfo(Delta, Color);

		UCanvasPanelSlot* CanvasSlot = DashboardWidgetInstance->FloatingTextCanvas->AddChildToCanvas(FloatingText);
		if (CanvasSlot)
		{
			CanvasSlot->SetPosition(ScreenLocation);
			CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			CanvasSlot->SetAutoSize(true);
			FloatingText->PlayFloatingAnimation();
		}
	}
}

void ALFHUD::HandleAnyArmorDelta(AActor* DamagedActor, int32 Delta)
{
	if (Delta == 0 || !DamagedActor || !FloatingTextWidgetClass || !DashboardWidgetInstance || !DashboardWidgetInstance->FloatingTextCanvas)
	{
		return;
	}

	FVector2D ScreenLocation;
	if (!GetActorScreenLocation(DamagedActor, ScreenLocation))
	{
		return;
	}

	// 护甲统一使用蓝色
	const FLinearColor Color = FLinearColor(0.3f, 0.5f, 1.0f);

	UFloatingTextWidget* FloatingText = CreateWidget<UFloatingTextWidget>(GetOwningPlayerController(), FloatingTextWidgetClass);
	if (FloatingText)
	{
		FloatingText->SetTextInfo(Delta, Color);

		UCanvasPanelSlot* CanvasSlot = DashboardWidgetInstance->FloatingTextCanvas->AddChildToCanvas(FloatingText);
		if (CanvasSlot)
		{
			CanvasSlot->SetPosition(ScreenLocation);
			CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			CanvasSlot->SetAutoSize(true);
			FloatingText->PlayFloatingAnimation();
		}
	}
}

bool ALFHUD::GetActorScreenLocation(AActor* InActor, FVector2D& OutScreenLocation)
{
	if (!InActor) return false;

	APlayerController* PC = GetOwningPlayerController();
	if (!PC) return false;

	PC->ProjectWorldLocationToScreen(InActor->GetActorLocation(), OutScreenLocation, true);
	// 处理DPI缩放
	const float ViewportScale = UWidgetLayoutLibrary::GetViewportScale(this);
	if (ViewportScale > 0.f)
	{
		OutScreenLocation /= ViewportScale;
	}

	return true;
}


void ALFHUD::BindPlayerDelegates(APlayerController* PC)
{
	if (!PC || !DashboardWidgetInstance) return;

	// 获取玩家角色（从Controller控制的Pawn转换）
	ALFPlayerCharacter* PlayerChar = Cast<ALFPlayerCharacter>(PC->GetPawn());
	if (!PlayerChar)
	{
		UE_LOG(LogTemp, Warning, TEXT("The HUD does not find the player character and cannot bind component commissions"));
		return;
	}
	BindPlayerHealthDelegates(PC);
	BindPlayerArmorDelegates(PC);
}

void ALFHUD::BindPlayerHealthDelegates(APlayerController* PC)
{
	if (!PC || !DashboardWidgetInstance) return;

	// 获取玩家角色（从Controller控制的Pawn转换）
	ALFPlayerCharacter* PlayerChar = Cast<ALFPlayerCharacter>(PC->GetPawn());
	if (!PlayerChar)
	{
		UE_LOG(LogTemp, Warning, TEXT("The HUD does not find the player character and cannot bind component commissions"));
		return;
	}


	if (UHealthComponent* HealthComp = PlayerChar->GetHealthComponent())
	{
		// 先解绑再绑定（避免重复绑定导致多次更新）
		HealthComp->OnHealthChanged.RemoveDynamic(this, &ALFHUD::UpdateHealth);
		HealthComp->OnHealthChanged.AddDynamic(this, &ALFHUD::UpdateHealth);
		// 主动触发一次委托（确保UI初始显示正确，而非等待第一次变化）
		UpdateHealth(HealthComp->GetHealthPercent());
		UE_LOG(LogTemp, Warning, TEXT("The HUD successfully binds the Player Health component delegation"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("The HUD did not find the player's HealthComponent"));
	}
}

void ALFHUD::BindPlayerArmorDelegates(APlayerController* PC)
{
	if (!PC || !DashboardWidgetInstance) return;

	// 获取玩家角色（从Controller控制的Pawn转换）
	ALFPlayerCharacter* PlayerChar = Cast<ALFPlayerCharacter>(PC->GetPawn());
	if (!PlayerChar)
	{
		UE_LOG(LogTemp, Warning, TEXT("The HUD does not find the player character and cannot bind component commissions"));
		return;
	}
	if (UArmorComponent* ArmorComp = PlayerChar->GetArmorComponent())
	{
		// 先解绑再绑定（避免重复绑定）
		ArmorComp->OnArmorChangedDelegate.RemoveDynamic(this, &ALFHUD::UpdateArmor);
		ArmorComp->OnArmorChangedDelegate.AddDynamic(this, &ALFHUD::UpdateArmor);
		// 主动触发一次委托（初始化护甲UI）
		UpdateArmor(ArmorComp->GetArmorPercent());
		UE_LOG(LogTemp, Warning, TEXT("The HUD successfully binds the Player Armor Component Commission"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("The HUD did not find the player's ArmorComponent"));
	}
}

void ALFHUD::OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	// 当Controller控制的Pawn变化（如角色重生、切换角色）时，重新绑定委托
	if (APlayerController* PC = Cast<APlayerController>(GetOwningPlayerController()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Player role switching, HUD rebinding component commission"));
		BindPlayerDelegates(PC);

		// 新增：重新绑定GameInstance委托
		if (GameInstance)
		{
			BindGameInstanceDelegates();
		}
	}
}

void ALFHUD::BindGameInstanceDelegates()
{
	if (!GameInstance || !DashboardWidgetInstance) return;

	// 先解绑再绑定（避免重复绑定导致多次更新）
	GameInstance->OnMetaCurrencyChanged.RemoveDynamic(this, &ALFHUD::OnMetaCurrencyUpdated);
	GameInstance->OnInGameCurrencyChanged.RemoveDynamic(this, &ALFHUD::OnInGameCurrencyUpdated);
	GameInstance->OnPassedLevelsChanged.RemoveDynamic(this, &ALFHUD::OnPassedLevelsUpdated);
	GameInstance->OnKilledEnemiesChanged.RemoveDynamic(this, &ALFHUD::OnKilledEnemiesUpdated);

	// 绑定委托（数据变化时触发UI更新）
	GameInstance->OnMetaCurrencyChanged.AddDynamic(this, &ALFHUD::OnMetaCurrencyUpdated);
	GameInstance->OnInGameCurrencyChanged.AddDynamic(this, &ALFHUD::OnInGameCurrencyUpdated);
	GameInstance->OnPassedLevelsChanged.AddDynamic(this, &ALFHUD::OnPassedLevelsUpdated);
	GameInstance->OnKilledEnemiesChanged.AddDynamic(this, &ALFHUD::OnKilledEnemiesUpdated);
}

void ALFHUD::OnMetaCurrencyUpdated(int32 NewMetaCurrency)
{
	if (DashboardWidgetInstance)
	{
		DashboardWidgetInstance->UpdateMetaCurrency(NewMetaCurrency);
	}
}

void ALFHUD::OnInGameCurrencyUpdated(int32 NewInGameCurrency)
{
	if (DashboardWidgetInstance)
	{
		DashboardWidgetInstance->UpdateInGameCurrency(NewInGameCurrency);
	}
}

void ALFHUD::OnPassedLevelsUpdated(int32 NewPassedLevels, int32 TotalLevels)
{
	if (DashboardWidgetInstance)
	{
		DashboardWidgetInstance->UpdatePassedLevels(NewPassedLevels, TotalLevels);
	}
}

void ALFHUD::OnKilledEnemiesUpdated(int32 NewKilledEnemies)
{
	if (DashboardWidgetInstance)
	{
		DashboardWidgetInstance->UpdateKilledEnemies(NewKilledEnemies);
	}
}
