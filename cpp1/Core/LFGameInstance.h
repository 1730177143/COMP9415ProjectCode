// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Data/LFEquipableWeaponDefinition.h"
#include "Data/PlayerPermanentStats.h"
#include "LFGameInstance.generated.h"

class UMetaShopManager;

// 用于在关卡间持久化玩家状态的结构体
USTRUCT(BlueprintType)
struct FLFPlayerPersistentData
{
	GENERATED_BODY()

	// 玩家的即时状态
	UPROPERTY()
	float Health = 100.f;

	UPROPERTY()
	float MaxHealth = 100.f;

	UPROPERTY()
	float Armor = 0.f;

	UPROPERTY()
	float MaxArmor = 0.f;

	// 玩家统计属性
	UPROPERTY()
	float MovementSpeedMultiplier = 1.f;

	UPROPERTY()
	float DamageMultiplier = 1.f;

	// 玩家的物品栏（武器定义列表）
	UPROPERTY()
	TArray<TObjectPtr<ULFEquipableWeaponDefinition>> WeaponInventory;

	// 玩家当前装备的武器（的定义）
	UPROPERTY()
	TObjectPtr<ULFEquipableWeaponDefinition> EquippedWeaponDefinition;

	// 默认构造函数
	FLFPlayerPersistentData()
	{
		Health = 100.f;
		MaxHealth = 100.f;
		Armor = 0.f;
		MaxArmor = 0.f;
		MovementSpeedMultiplier = 1.f;
		DamageMultiplier = 1.f;
		EquippedWeaponDefinition = nullptr;
	}
};

// 数据变化委托声明（参数为变化后的值）
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMetaCurrencyChanged, int32, NewMetaCurrency);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInGameCurrencyChanged, int32, NewInGameCurrency);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPassedLevelsChanged, int32, NewPassedLevels, int32, TotalLevels);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnKilledEnemiesChanged, int32, NewKilledEnemies);

// 当永久属性变化时广播的委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPermanentStatsChanged, const FPlayerPermanentStats&, NewStats);

UCLASS()
class CPP1_API ULFGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	// 局外货币（永久保留，跨多局游戏）
	UPROPERTY(BlueprintReadWrite, Category = "Currency")
	int32 MetaCurrency = 0;

	// 运行时持有的玩家永久属性
	UPROPERTY(BlueprintReadOnly, Category = "PlayerState|Permanent")
	FPlayerPermanentStats PlayerPermanentStats;

	// 局外商店管理器实例
	UPROPERTY(BlueprintReadOnly, Category = "MetaShop")
	TObjectPtr<UMetaShopManager> MetaShopManager;

	UPROPERTY(BlueprintAssignable, Category = "Data Delegate")
	FOnPermanentStatsChanged OnPermanentStatsChanged;


	// 提供一个统一的加载/保存函数，管理所有需要持久化的数据
	void LoadGameData();
	void SaveGameData();


	// 局内货币
	UPROPERTY(BlueprintReadWrite, Category = "Currency")
	int32 InGameCurrency = 0;

	// 当前局已通过的关卡数
	UPROPERTY(BlueprintReadWrite, Category = "GameProgress")
	int32 CurrentRunPassedLevels = 0;

	//累计杀敌数
	UPROPERTY(BlueprintReadWrite, Category = "GameProgress")
	int32 KilledEnemies = 0;

	// 一局游戏的总关卡数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GameConfig")
	int32 TotalLevelsInRun = 15;

	//第一个游戏关卡的名称，可在蓝图中配置
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameConfig")
	FName FirstLevelName = FName(TEXT("ShopMap"));;

	/** 存储玩家在关卡切换时的即时状态（血量、装备等） */
	UPROPERTY(BlueprintReadOnly, Category = "PlayerState")
	FLFPlayerPersistentData CurrentRunPlayerData;

	/** 标记当前是否有一局正在进行的游戏数据（用于BeginPlay加载） */
	UPROPERTY(BlueprintReadOnly, Category = "PlayerState")
	bool bHasActiveRunData = false;

	;

	// 数据变化委托（供HUD绑定，触发UI更新）
	UPROPERTY(BlueprintAssignable, Category = "Data Delegate")
	FOnMetaCurrencyChanged OnMetaCurrencyChanged;
	UPROPERTY(BlueprintAssignable, Category = "Data Delegate")
	FOnInGameCurrencyChanged OnInGameCurrencyChanged;
	UPROPERTY(BlueprintAssignable, Category = "Data Delegate")
	FOnPassedLevelsChanged OnPassedLevelsChanged;
	UPROPERTY(BlueprintAssignable, Category = "Data Delegate")
	FOnKilledEnemiesChanged OnKilledEnemiesChanged;


	// 开始新游戏并加载第一个关卡
	UFUNCTION(BlueprintCallable, Category = "GameLogic")
	void StartGame();

	// 开始新的一局游戏（初始化局内数据）
	UFUNCTION(BlueprintCallable, Category = "GameLogic")
	void StartNewRun();

	// 结束当前一局游戏（清空局内数据，根据结果奖励局外货币）
	UFUNCTION(BlueprintCallable, Category = "GameLogic")
	void EndCurrentRun(bool bIsVictory);

	// 供全局调用的函数，用于返回主菜单
	UFUNCTION(BlueprintCallable, Category = "Game Flow")
	void ReturnToMainMenu();
	// 供全局调用的函数，用于重启当前关卡
	UFUNCTION(BlueprintCallable, Category = "Game Flow")
	void RestartCurrentLevel();

	// 修改数据的封装函数（避免直接赋值导致委托不触发）
	UFUNCTION(BlueprintCallable, Category = "Data Update")
	void AddInGameCurrency(int32 AddAmount);
	UFUNCTION(BlueprintCallable, Category = "Data Update")
	void AddKilledEnemies(int32 AddAmount);
	UFUNCTION(BlueprintCallable, Category = "Data Update")
	void SetPassedLevels(int32 NewPassedLevels);

	void BroadAllDelegates();


	/**
	 * @brief (由 TeleportActor 调用) 在切换关卡前，保存玩家的即时状态。
	 * @param PlayerCharacter 正在传送的玩家角色
	 */
	UFUNCTION(BlueprintCallable, Category = "PlayerState")
	void SavePlayerStateToInstance(class ALFPlayerCharacter* PlayerCharacter);

	/**
	 * @brief (由 ALFPlayerCharacter::BeginPlay 调用) 在新关卡生成时，加载玩家状态。
	 * @param PlayerCharacter 新生成的玩家角色
	 */
	UFUNCTION(BlueprintCallable, Category = "PlayerState")
	void LoadPlayerStateFromInstance(ALFPlayerCharacter* PlayerCharacter);
	UFUNCTION(BlueprintPure, Category = "PlayerState")
	FORCEINLINE int32 GetInGameCurrency() const { return InGameCurrency; }

	UFUNCTION(BlueprintCallable, Category = "PlayerState")
	void SetInGameCurrency(int32 Amount);

	// 用于强制烘焙所有ULFItemDefinition资产的列表
	UPROPERTY(EditAnywhere, Category = "Game Data | Item Definitions", Meta = (DisplayName = "All items define assets"))
	TArray<TSoftObjectPtr<ULFItemDefinition>> AllItemDefinitionsToCook;

	UPROPERTY(EditAnywhere, Category = "Game Data | DataTables", Meta = (DisplayName = "All DataTables"))
	TArray<TSoftObjectPtr<UDataTable>> AllDataTablesToCook;
	
	UPROPERTY(EditAnywhere, Category = "Game Data | AEquipableWeaponBaseActors", Meta = (DisplayName = "All AEquipableWeaponBaseActors"))
	TArray<TSubclassOf<AEquipableWeaponBaseActor>> AllAEquipableWeaponBaseActorToCook;

	UPROPERTY(EditAnywhere, Category = "Game Data | Anims", Meta = (DisplayName = "All Anims"))
	TArray<TSubclassOf<UAnimInstance>> AllAnimToCook;
protected:
	// 用于创建MetaShopManager的类，可以在蓝图中指定，增加了灵活性
	UPROPERTY(EditDefaultsOnly, Category = "MetaShop")
	TSubclassOf<UMetaShopManager> MetaShopManagerClass;
};
