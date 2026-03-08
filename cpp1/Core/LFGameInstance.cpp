// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/LFGameInstance.h"

#include "LFSaveGame.h"
#include "MetaShopManager.h"
#include "Kismet/GameplayStatics.h"
#include "Player/LFPlayerCharacter.h"
#include "Component/HealthComponent.h"
#include "Component/ArmorComponent.h"
#include "Component/PlayerStatsComponent.h"
#include "Data/InventoryActorComponent.h"
#include "GameFramework/GameUserSettings.h"
#include "HUD/LFHUD.h"
#include "HUD/RunCompleteWidget.h"


void ULFGameInstance::Init()
{
	Super::Init();
	// 设置默认显示模式为窗口模式
	if (GEngine && GEngine->GameUserSettings)
	{
		GEngine->GameUserSettings->SetFullscreenMode(EWindowMode::Windowed);
		// 2. 设置窗口分辨率
		GEngine->GameUserSettings->SetScreenResolution(FIntPoint(1280, 720));

		// 应用设置
		GEngine->GameUserSettings->ApplySettings(true);
		GEngine->GameUserSettings->SaveSettings(); // 保存设置到配置文件

		UE_LOG(LogTemp, Log, TEXT("The default display mode is set to windowed mode"));
	}
	// 在游戏实例初始化时，创建并初始化MetaShopManager
	if (MetaShopManagerClass)
	{
		MetaShopManager = NewObject<UMetaShopManager>(this, MetaShopManagerClass);
		MetaShopManager->InitializeMetaShop(this);
	}

	// 加载所有持久化数据
	LoadGameData();
}

void ULFGameInstance::LoadGameData()
{
	// 尝试从磁盘加载存档文件
	ULFSaveGame* SaveGame = Cast<ULFSaveGame>(UGameplayStatics::LoadGameFromSlot("LumenfallSave", 0));
	if (SaveGame)
	{
		// 如果加载成功，则用存档中的数据覆盖运行时的数据
		MetaCurrency = SaveGame->SavedMetaCurrency;
		PlayerPermanentStats = SaveGame->SavedPlayerPermanentStats;
		UE_LOG(LogTemp, Log, TEXT("Game data has been loaded."));
	}
	else
	{
		// 如果加载失败，则使用默认值
		UE_LOG(LogTemp, Warning, TEXT("Archive not found, using default data."));
	}

	// 广播委托，通知UI等系统更新显示
	OnMetaCurrencyChanged.Broadcast(MetaCurrency);
	OnPermanentStatsChanged.Broadcast(PlayerPermanentStats);
}

void ULFGameInstance::SaveGameData()
{
	// 尝试加载现有存档，如果不存在则创建一个新的
	ULFSaveGame* SaveGame = Cast<ULFSaveGame>(UGameplayStatics::LoadGameFromSlot("LumenfallSave", 0));
	if (!SaveGame)
	{
		SaveGame = Cast<ULFSaveGame>(UGameplayStatics::CreateSaveGameObject(ULFSaveGame::StaticClass()));
	}

	if (SaveGame)
	{
		// 将运行时的最新数据写入SaveGame对象
		SaveGame->SavedMetaCurrency = MetaCurrency;
		SaveGame->SavedPlayerPermanentStats = PlayerPermanentStats;

		// 将SaveGame对象序列化到磁盘
		UGameplayStatics::SaveGameToSlot(SaveGame, "LumenfallSave", 0);
		UE_LOG(LogTemp, Log, TEXT("The game data has been saved."));

		// 保存成功后，同样广播委托，确保所有UI显示都是最新的
		OnMetaCurrencyChanged.Broadcast(MetaCurrency);
		OnPermanentStatsChanged.Broadcast(PlayerPermanentStats);
	}
}

void ULFGameInstance::StartGame()
{
	UE_LOG(LogTemp, Log, TEXT("StartGame called - Function entered"));
	UE_LOG(LogTemp, Log, TEXT("FirstLevelName: %s"), *FirstLevelName.ToString());
	UE_LOG(LogTemp, Log, TEXT("Current world: %s"), GetWorld() ? TEXT("Valid") : TEXT("Invalid"));
	UE_LOG(LogTemp, Log, TEXT("Current level: %s"), *UGameplayStatics::GetCurrentLevelName(GetWorld(), true));
	StartNewRun();
	UE_LOG(LogTemp, Log, TEXT("StartNewRun completed"));
	 // 检查第一个关卡的名称是否已有效设置
	 if (!FirstLevelName.IsNone())
	 {
	 	// 加载第一个关卡
	 	UGameplayStatics::OpenLevel(GetWorld(), FirstLevelName);
	 }
	 else
	 {
	 	UE_LOG(LogTemp, Error, TEXT("Error: The name of the first level (FirstLevelName) is not set in GameInstance!"));
	 	UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("ShopMap")));
	 }
}

void ULFGameInstance::StartNewRun()
{
	// 初始化一局游戏的局内数据
	InGameCurrency = 0; // 局内货币归零
	CurrentRunPassedLevels = 0; // 已通关关卡数归零
	KilledEnemies = 0;

	// 重置玩家的即时状态
	CurrentRunPlayerData = FLFPlayerPersistentData(); // 重置为默认值（满血、无装备）

	// 在默认值的基础上，应用永久属性加成
	CurrentRunPlayerData.MaxHealth += PlayerPermanentStats.BonusMaxHealth;
	CurrentRunPlayerData.Health = CurrentRunPlayerData.MaxHealth; // 初始血量等于加成后的最大血量

	CurrentRunPlayerData.MaxArmor += PlayerPermanentStats.BonusMaxArmor;
	// 初始护甲通常为0，所以只提升最大值，当前值保持默认

	CurrentRunPlayerData.MovementSpeedMultiplier += PlayerPermanentStats.BonusMovementSpeedMultiplier;
	CurrentRunPlayerData.DamageMultiplier += PlayerPermanentStats.BonusDamageMultiplier;

	bHasActiveRunData = false;
	BroadAllDelegates();

	UE_LOG(LogTemp, Log, TEXT("A new game begins: Initial maximum health:%f, in-game currency=%d, target level= %d"),
	       CurrentRunPlayerData.MaxHealth, InGameCurrency, TotalLevelsInRun);
}

void ULFGameInstance::EndCurrentRun(bool bIsVictory)
{
	//计算并准备结算数据
	FRunEndSummary Summary;
	Summary.bIsVictory = bIsVictory;
	Summary.LevelsPassed = CurrentRunPassedLevels;
	Summary.EnemiesKilled = KilledEnemies;
	// 整局结束时，根据是否胜利奖励局外货币
	if (bIsVictory)
	{
		// 胜利：根据通过的关卡数奖励局外货币
		int32 Reward = CurrentRunPassedLevels * 5 + KilledEnemies / 2;
		Summary.MetaCurrencyEarned = Reward;
		MetaCurrency += Reward;
		OnMetaCurrencyChanged.Broadcast(MetaCurrency); // 触发委托
		UE_LOG(LogTemp, Log, TEXT("Complete the entire game! Obtained%d external currency (cumulative:%d）"), Reward, MetaCurrency);
	}
	else
	{
		// 失败（死亡）：根据杀敌数奖励局外货币
		int32 FailureReward = KilledEnemies / 3;
		Summary.MetaCurrencyEarned = FailureReward;
		MetaCurrency += FailureReward;
		OnMetaCurrencyChanged.Broadcast(MetaCurrency); // 触发委托
		UE_LOG(LogTemp, Log, TEXT("This game failed and received a kill reward of%d external currency (cumulative:%d）"), FailureReward,
		       MetaCurrency);
	}
	SaveGameData();

	// 获取HUD并调用函数显示结算界面
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (PlayerController)
	{
		if (ALFHUD* HUD = Cast<ALFHUD>(PlayerController->GetHUD()))
		{
			HUD->ShowRunCompleteScreen(Summary);
		}
	}
	// 清空局内数据（无论胜负，局内货币和关卡数归零）
	InGameCurrency = 0;
	CurrentRunPassedLevels = 0;
	KilledEnemies = 0;

	// 清空玩家的即时状态，为下一局做准备
	CurrentRunPlayerData = FLFPlayerPersistentData();
	bHasActiveRunData = false;

	BroadAllDelegates();
}

void ULFGameInstance::ReturnToMainMenu()
{
	Super::ReturnToMainMenu();
	// 在切换关卡前，确保游戏不是暂停状态
	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::SetGamePaused(World, false);
	}

	// 加载主菜单关卡（假设其名称为 "MainMenu"）
	UGameplayStatics::OpenLevel(GetWorld(), "MainMenu");
}

void ULFGameInstance::RestartCurrentLevel()
{
	// 在重启关卡前，确保游戏不是暂停状态
	if (UWorld* World = GetWorld())
	{
		UGameplayStatics::SetGamePaused(World, false);
	}

	// 获取当前关卡名称并重新加载
	const FName CurrentLevelName = FName(*UGameplayStatics::GetCurrentLevelName(GetWorld()));
	UGameplayStatics::OpenLevel(GetWorld(), CurrentLevelName);
}


void ULFGameInstance::AddInGameCurrency(int32 AddAmount)
{
	InGameCurrency += AddAmount;
	OnInGameCurrencyChanged.Broadcast(InGameCurrency); // 触发委托，通知UI更新
}

void ULFGameInstance::AddKilledEnemies(int32 AddAmount)
{
	KilledEnemies += AddAmount;
	OnKilledEnemiesChanged.Broadcast(KilledEnemies); 
}

void ULFGameInstance::SetPassedLevels(int32 NewPassedLevels)
{
	CurrentRunPassedLevels = NewPassedLevels;
	OnPassedLevelsChanged.Broadcast(CurrentRunPassedLevels, TotalLevelsInRun);

	// 当已通过的关卡数达到或超过总关卡数时，判定为胜利
	if (CurrentRunPassedLevels >= TotalLevelsInRun)
	{
		// 调用EndCurrentRun并传入true，表示玩家胜利
		EndCurrentRun(true);
	}
}

void ULFGameInstance::BroadAllDelegates()
{
	OnInGameCurrencyChanged.Broadcast(InGameCurrency);
	OnPassedLevelsChanged.Broadcast(CurrentRunPassedLevels, TotalLevelsInRun);
	OnKilledEnemiesChanged.Broadcast(KilledEnemies);
}

void ULFGameInstance::SavePlayerStateToInstance(class ALFPlayerCharacter* PlayerCharacter)
{
	if (!PlayerCharacter || !PlayerCharacter->GetHealthComponent() || !PlayerCharacter->GetArmorComponent() || !PlayerCharacter->
		GetInventoryActorComponent() || !PlayerCharacter->GetPlayerStatsComponent())
	{
		UE_LOG(LogTemp, Error, TEXT("SavePlayerState: Invalid player character or its components!"));
		return;
	}


	//  保存生命值和护甲 (包括最大值)
	UHealthComponent* HealthComp = PlayerCharacter->GetHealthComponent();
	CurrentRunPlayerData.Health = HealthComp->GetHealth();
	CurrentRunPlayerData.MaxHealth = HealthComp->GetMaxHealth();

	UArmorComponent* ArmorComp = PlayerCharacter->GetArmorComponent();
	CurrentRunPlayerData.Armor = ArmorComp->GetArmor();
	CurrentRunPlayerData.MaxArmor = ArmorComp->GetMaxArmor();

	//  保存玩家统计属性
	UPlayerStatsComponent* StatsComp = PlayerCharacter->GetPlayerStatsComponent();
	CurrentRunPlayerData.MovementSpeedMultiplier = StatsComp->GetMovementSpeedMultiplier();
	CurrentRunPlayerData.DamageMultiplier = StatsComp->GetDamageMultiplier();

	//  保存物品栏
	CurrentRunPlayerData.WeaponInventory = PlayerCharacter->GetInventoryActorComponent()->WeaponInventory;

	// 保存当前装备的武器（
	//    直接读取 PlayerCharacter 上的新变量
	CurrentRunPlayerData.EquippedWeaponDefinition = PlayerCharacter->EquippedWeaponDefinition;

	
	bHasActiveRunData = true;

	UE_LOG(LogTemp, Log,
	       TEXT("Player status has been saved to GameInstance. Health:%f/%f, Armor:%f/%f, Speed multiplier:%f, Damage multiplier:%f"),
	       CurrentRunPlayerData.Health, CurrentRunPlayerData.MaxHealth,
	       CurrentRunPlayerData.Armor, CurrentRunPlayerData.MaxArmor,
	       CurrentRunPlayerData.MovementSpeedMultiplier,
	       CurrentRunPlayerData.DamageMultiplier);
}

void ULFGameInstance::LoadPlayerStateFromInstance(class ALFPlayerCharacter* PlayerCharacter)
{
	// 检查条件：玩家有效、组件有效、且GameInstance中确实有数据
	if (!PlayerCharacter || !PlayerCharacter->GetHealthComponent() || !PlayerCharacter->GetArmorComponent() || !PlayerCharacter->
		GetInventoryActorComponent() || !PlayerCharacter->GetPlayerStatsComponent() || !bHasActiveRunData)
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadPlayerState: Condition not met, load default state."));
		// bHasActiveRunData 为 false 时，StartNewRun 已经设置了默认值，所以这里什么都不用做
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("从 GameInstance Load player status..."));

	//  恢复最大生命值和最大护甲值 (必须先设置最大值，再设置当前值)
	UHealthComponent* HealthComp = PlayerCharacter->GetHealthComponent();
	HealthComp->SetMaxHealth(CurrentRunPlayerData.MaxHealth);
	HealthComp->SetHealth(FMath::Min(CurrentRunPlayerData.Health, CurrentRunPlayerData.MaxHealth));

	UArmorComponent* ArmorComp = PlayerCharacter->GetArmorComponent();
	ArmorComp->SetMaxArmor(CurrentRunPlayerData.MaxArmor);
	ArmorComp->SetArmor(FMath::Min(CurrentRunPlayerData.Armor, CurrentRunPlayerData.MaxArmor));


	//  恢复玩家统计属性
	UPlayerStatsComponent* StatsComp = PlayerCharacter->GetPlayerStatsComponent();
	if (StatsComp)
	{
		StatsComp->SetMovementSpeedMultiplier(CurrentRunPlayerData.MovementSpeedMultiplier);
		StatsComp->SetDamageMultiplier(CurrentRunPlayerData.DamageMultiplier);
	}

	// 恢复物品栏和装备
	// (清空新角色可能有的默认武器)
	PlayerCharacter->GetInventoryActorComponent()->WeaponInventory.Empty();
	PlayerCharacter->EquippedWeapon = nullptr;

	//  重新添加所有武器，但把“已装备”的武器留到最后
	
	TArray<TObjectPtr<ULFEquipableWeaponDefinition>> AllWeapons = CurrentRunPlayerData.WeaponInventory;
	ULFEquipableWeaponDefinition* EquippedDef = CurrentRunPlayerData.EquippedWeaponDefinition;

	for (ULFEquipableWeaponDefinition* WeaponDef : AllWeapons)
	{
		if (WeaponDef && WeaponDef != EquippedDef)
		{
			// 直接调用 AttachWeapon，它会处理添加和设置
			PlayerCharacter->AttachWeapon(WeaponDef);
		}
	}

	//  最后，添加玩家之前装备的武器
	if (EquippedDef)
	{
		PlayerCharacter->AttachWeapon(EquippedDef);
	}
}

void ULFGameInstance::SetInGameCurrency(int32 Amount)
{
	InGameCurrency = FMath::Max(Amount, 0);
	OnInGameCurrencyChanged.Broadcast(InGameCurrency);
}
