// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/LavaBallManager.h"

#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Level/LavaBall.h"

// Sets default values
ALavaBallManager::ALavaBallManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ALavaBallManager::BeginPlay()
{
	Super::BeginPlay();
	StartSpawnCycle();
}

void ALavaBallManager::StartSpawnCycle()
{
	//  获取玩家位置作为生成中心
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		UE_LOG(LogLavaBall, Warning, TEXT("LavaBallManager: PlayerPawn not found. Retrying in %.2f seconds."), SpawnInterval);
		GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &ALavaBallManager::StartSpawnCycle, SpawnInterval, false);
		return;
	}

	//  使用导航系统在玩家周围寻找一个随机的可行走位置
	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(GetWorld());
	if (NavSystem)
	{
		FNavLocation RandomLocation;
		// 在SpawnRadius半径内寻找一个可导航的点
		if (NavSystem->GetRandomPointInNavigableRadius(PlayerPawn->GetActorLocation(), SpawnRadius, RandomLocation))
		{

			UE_LOG(LogLavaBall, Log, TEXT("LavaBallManager: Found navigable target location at %s."), *RandomLocation.Location.ToString());

			AActor* Indicator = nullptr;
			const FVector TargetLocation = RandomLocation.Location;

			//  生成预警 Actor
			if (LandingIndicatorClass)
			{
				Indicator = GetWorld()->SpawnActor<AActor>(LandingIndicatorClass, TargetLocation, FRotator::ZeroRotator);
				
				UE_LOG(LogLavaBall, Log, TEXT("LavaBallManager: Spawned LandingIndicator at %s."), *TargetLocation.ToString());
			}

			//  设置定时器，在预警结束后生成熔岩球
			FTimerHandle LavaBallSpawnTimer;
			FTimerDelegate SpawnDelegate = FTimerDelegate::CreateLambda([this, TargetLocation, Indicator]()
			{
				SpawnLavaBall(TargetLocation, Indicator);
			});
			GetWorldTimerManager().SetTimer(LavaBallSpawnTimer, SpawnDelegate, WarningDuration, false);
			UE_LOG(LogLavaBall, Log, TEXT("LavaBallManager: Set timer to spawn LavaBall in %.2f seconds."), WarningDuration);
		}
		else
		{
			
			UE_LOG(LogLavaBall, Warning, TEXT("LavaBallManager: Failed to find a random point in navigable radius around player."));
		}
	}

	//  安排下一个生成周期的开始
	GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &ALavaBallManager::StartSpawnCycle, SpawnInterval, false);
}

void ALavaBallManager::SpawnLavaBall(FVector TargetLocation, AActor* LandingIndicator)
{
	if (LavaBallClass)
	{
		FVector SpawnLocation = TargetLocation + FVector(0, 0, SpawnHeight);
		
		UE_LOG(LogLavaBall, Log, TEXT("LavaBallManager: Spawning LavaBall at %s to target %s."), *SpawnLocation.ToString(),
		       *TargetLocation.ToString());

		ALavaBall* NewBall = GetWorld()->SpawnActor<ALavaBall>(LavaBallClass, SpawnLocation, FRotator::ZeroRotator);
		if (NewBall)
		{
			NewBall->SetLandingIndicator(LandingIndicator);
		}
		else
		{
			
			UE_LOG(LogLavaBall, Error, TEXT("LavaBallManager: Failed to spawn LavaBall actor!"));
		}
	}
}

// Called every frame
void ALavaBallManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
