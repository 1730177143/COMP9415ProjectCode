// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LavaBallManager.generated.h"

class ALavaBall;

UCLASS()
class CPP1_API ALavaBallManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALavaBallManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	// 生成熔岩球的时间间隔
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	float SpawnInterval = 5.0f;

	// 在玩家周围多大半径内生成
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	float SpawnRadius = 3000.f;

	// 熔岩球的生成高度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	float SpawnHeight = 5000.f;

	// 预警提示的持续时间
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	float WarningDuration = 2.0f;

	// 要生成的熔岩球Actor的蓝图类
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	TSubclassOf< ALavaBall> LavaBallClass;

	// 落地预警提示Actor的蓝图类
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	TSubclassOf<AActor> LandingIndicatorClass;

private:
	FTimerHandle SpawnTimerHandle;

	// 完整的生成周期（选择地点 -> 产生预警 -> 生成熔岩球）
	void StartSpawnCycle();

	// 在指定位置生成熔岩球，并关联其预警提示Actor
	void SpawnLavaBall(FVector TargetLocation, AActor* LandingIndicator);
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
