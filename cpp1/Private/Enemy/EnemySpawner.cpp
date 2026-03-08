// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/EnemySpawner.h"

#include "NavigationSystem.h"
#include "Core/LFGameInstance.h"
#include "Enemy/BaseEnmey.h"

// Sets default values
AEnemySpawner::AEnemySpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
}

// Called when the game starts or when spawned
void AEnemySpawner::BeginPlay()
{
	Super::BeginPlay();
	if (bIsActive)
	{
		SpawnEnemies();
	}
}

// Called every frame
void AEnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemySpawner::SpawnEnemies()
{
	// 安全检查：确保敌人蓝图列表不为空
	if (EnemyClasses.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemySpawner: The list of enemy blueprints (EnemyClasses) is empty and enemies cannot be spawned."));
		return;
	}

	//  获取GameInstance以查询游戏进度
	ULFGameInstance* GameInstance = GetGameInstance<ULFGameInstance>();
	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("EnemySpawner: Not available LFGameInstance!"));
		return;
	}

	//  根据游戏进度计算本次需要生成的敌人总数
	const int32 LevelsPassed = GameInstance->CurrentRunPassedLevels;
	const int32 TotalEnemiesToSpawn = BaseEnemyCount + (LevelsPassed * EnemyCountIncreasePerLevel);

	//  获取导航系统，用于寻找可用的生成点
	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSystem)
	{
		UE_LOG(LogTemp, Error, TEXT("EnemySpawner: Unable to get a navigation system (NavigationSystemV1)!"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("Prepare to spawn %d enemies..."), TotalEnemiesToSpawn);

	//  循环生成每一个敌人
	for (int32 i = 0; i < TotalEnemiesToSpawn; ++i)
	{
		//  从列表中随机选择一个敌人类型
		const int32 RandomIndex = FMath::RandRange(0, EnemyClasses.Num() - 1);
		TSubclassOf<ABaseEnmey> EnemyClassToSpawn = EnemyClasses[RandomIndex];

		if (!EnemyClassToSpawn) continue;

		// 在生成半径内寻找一个随机的可导航位置
		FNavLocation RandomSpawnLocation;
		const bool bFoundLocation = NavSystem->GetRandomPointInNavigableRadius(GetActorLocation(), SpawnRadius, RandomSpawnLocation);

		if (bFoundLocation)
		{
			//  在找到的位置生成敌人
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

			GetWorld()->SpawnActor<ABaseEnmey>(EnemyClassToSpawn, RandomSpawnLocation.Location, GetActorRotation(), SpawnParams);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("EnemySpawner: No navigable spawn points are found within the radius %.f."), SpawnRadius);
		}
	}
}
