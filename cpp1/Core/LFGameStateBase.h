// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "LFGameStateBase.generated.h"

/**
 * 
 */

// 关卡类型枚举
UENUM(BlueprintType)
enum class ELevelType : uint8
{
	Combat, // 战斗关（算入通关计数）
	Shop // 商店关（不算入通关计数）
};

// 敌人事件委托（供敌人发送生成/死亡通知）
DECLARE_MULTICAST_DELEGATE_OneParam(FOnEnemyStateChanged, AActor*);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAnyHealthChanged, AActor*, int32);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAnyArmorChanged, AActor*, int32);


UCLASS()
class CPP1_API ALFGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	// 当前关卡类型（在关卡蓝图/编辑器中手动设置）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level|LevelConfig")
	ELevelType CurrentLevelType = ELevelType::Combat;

	// 战斗关完成时调用（如所有敌人被消灭）
	UFUNCTION(BlueprintCallable, Category = "Level|LevelLogic")
	void OnLevelCompleted();

	// 敌人状态变化委托（敌人生成/死亡时广播）
	static FOnEnemyStateChanged OnEnemySpawned; // 敌人生成时触发
	static FOnEnemyStateChanged OnEnemyDied; // 敌人死亡时触发

	static FOnAnyHealthChanged OnAnyHealthChanged;
	static FOnAnyArmorChanged OnAnyArmorChanged;

private:
	// 当前关卡存活的敌人数量
	UPROPERTY()
	int32 CurrentEnemyCount = 0;

	// 初始化敌人计数（统计已存在的敌人）
	void InitEnemyCount();

	// 处理敌人生成的回调
	void HandleEnemySpawned(AActor* EnemyActor);

	// 处理敌人死亡的回调
	void HandleEnemyDied(AActor* EnemyActor);

	// GameState生成后，初始化传送点状态（商店关激活，战斗关初始不激活）
	void InitTeleportActorState();
};
