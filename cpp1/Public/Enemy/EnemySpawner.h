// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawner.generated.h"
class ABaseEnmey;
/**
 * @class AEnemySpawner
 * @brief 一个能根据游戏进度动态生成敌人的Actor。
 */
UCLASS()
class CPP1_API AEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemySpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// 可以在此列表中添加多种敌人蓝图，生成器将从中随机选择。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpawnerConfig", meta = (DisplayName = "Enemies BP List"))
	TArray<TSubclassOf<ABaseEnmey>> EnemyClasses;

	// 敌人生成点以此Actor为中心，在此半径范围内寻找随机位置。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpawnerConfig", meta = (DisplayName = "Spwan Radius"))
	float SpawnRadius = 1000.f;

	// 在第一关（通过关卡数为0）时生成的基础敌人数量。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpawnerConfig", meta = (DisplayName = "Base Amount"))
	int32 BaseEnemyCount = 5;

	// 每通过一个关卡，额外增加的敌人数量。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpawnerConfig", meta = (DisplayName = "Increased Amount"))
	int32 EnemyCountIncreasePerLevel = 2;

	// 如果为false，此生成器将不执行任何操作。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpawnerConfig", meta = (DisplayName = "Is Active"))
	bool bIsActive = true;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 核心的生成逻辑函数
	void SpawnEnemies();
};
