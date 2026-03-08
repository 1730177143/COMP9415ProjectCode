// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/LFGameStateBase.h"

#include "LFGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Level/TeleportActor.h"


FOnEnemyStateChanged ALFGameStateBase::OnEnemySpawned;
FOnEnemyStateChanged ALFGameStateBase::OnEnemyDied;
FOnAnyHealthChanged ALFGameStateBase::OnAnyHealthChanged;
FOnAnyArmorChanged ALFGameStateBase::OnAnyArmorChanged;

void ALFGameStateBase::BeginPlay()
{
	Super::BeginPlay();

	InitTeleportActorState();


	UE_LOG(LogTemp, Warning, TEXT("ALFGameStateBase::BeginPlay"));


	// 仅战斗关需要检测敌人数量
	if (CurrentLevelType == ELevelType::Combat)
	{
		//  绑定敌人生成/死亡的委托（监听后续动态生成的敌人）
		OnEnemySpawned.AddUObject(this, &ALFGameStateBase::HandleEnemySpawned);
		OnEnemyDied.AddUObject(this, &ALFGameStateBase::HandleEnemyDied);

		//  初始化计数（统计关卡中已存在的敌人）
		InitEnemyCount();

		UE_LOG(LogTemp, Log, TEXT("Battle level initialization: current number of enemies= %d"), CurrentEnemyCount);
	}
}

void ALFGameStateBase::OnLevelCompleted()
{
	// 仅战斗关完成时才更新计数
	if (CurrentLevelType != ELevelType::Combat)
	{
		UE_LOG(LogTemp, Warning, TEXT("The current level is not a combat level, and the clearance count will not be updated"));
		return;
	}


	//  通过标签查找战斗关传送点（需在编辑器给战斗关传送点设置标签"CombatTeleport"）
	ATeleportActor* CombatTeleport = nullptr;
	TArray<AActor*> FoundTeleports;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATeleportActor::StaticClass(), FoundTeleports);

	for (AActor* Actor : FoundTeleports)
	{
		if (Actor->ActorHasTag(FName("CombatTeleport"))) // 标签匹配
		{
			CombatTeleport = Cast<ATeleportActor>(Actor);
			break; // 找到第一个匹配的传送点即可（战斗关建议只放一个传送点）
		}
	}

	//  激活传送点
	if (CombatTeleport)
	{
		CombatTeleport->ActivateTeleport();
		UE_LOG(LogTemp, Log, TEXT("The teleportation point of the battle level has been activated, and you can go to the store level"));
	}
	else
	{
		UE_LOG(LogTemp, Error,
		       TEXT(
			       "The teleportation point with the tag 'CombatTeleport' was not found in the battle level. Please check the configuration!"
		       ));
		return;
	}
	// ---------------------------------------------------------------------------

	// 更新通关计数
	ULFGameInstance* GameInstance = GetWorld()->GetGameInstance<ULFGameInstance>();
	if (GameInstance)
	{
		// 调用SetPassedLevels，触发委托
		int32 NewPassedLevels = GameInstance->CurrentRunPassedLevels + 1;
		GameInstance->SetPassedLevels(NewPassedLevels); // 这里会广播OnPassedLevelsChanged
		UE_LOG(LogTemp, Log, TEXT("Battle level completed, current clearance count:%d"), GameInstance->CurrentRunPassedLevels);
	}
}

void ALFGameStateBase::InitEnemyCount()
{
	TArray<AActor*> AllEnemies;
	// 通过"Enemy"标签查找所有敌人（与ABaseEnmey中添加的标签一致）
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("Enemy"), AllEnemies);

	CurrentEnemyCount = AllEnemies.Num();

	// 特殊情况：如果初始敌人数量为0，直接通关
	if (CurrentEnemyCount == 0 && CurrentLevelType == ELevelType::Combat)
	{
		UE_LOG(LogTemp, Warning, TEXT("The initial number of enemies in the battle level is 0, and the level can be cleared directly"));
		OnLevelCompleted();
	}
}

void ALFGameStateBase::HandleEnemySpawned(AActor* EnemyActor)
{
	if (EnemyActor && EnemyActor->ActorHasTag(FName("Enemy")))
	{
		CurrentEnemyCount++;
		UE_LOG(LogTemp, Log, TEXT("Enemy generation, current quantity= %d"), CurrentEnemyCount);
	}
}

void ALFGameStateBase::HandleEnemyDied(AActor* EnemyActor)
{
	if (EnemyActor && EnemyActor->ActorHasTag(FName("Enemy")))
	{
		CurrentEnemyCount = FMath::Max(0, CurrentEnemyCount - 1); // 避免负数
		UE_LOG(LogTemp, Log, TEXT("Enemy deaths, current quantity= %d"), CurrentEnemyCount);

		// 所有敌人死亡且当前是战斗关 → 触发通关
		if (CurrentEnemyCount == 0 && CurrentLevelType == ELevelType::Combat)
		{
			UE_LOG(LogTemp, Log, TEXT("All enemies have died, trigger clearance"));
			OnLevelCompleted();
		}
	}
}

void ALFGameStateBase::InitTeleportActorState()
{
	UE_LOG(LogTemp, Warning, TEXT("ALFGameStateBase::InitTeleportActorState"));
	// 找到关卡中所有的TeleportActor
	TArray<AActor*> FoundTeleports;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATeleportActor::StaticClass(), FoundTeleports);
	if (FoundTeleports.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("No TeleportActor was found in the current level, please check the scene configuration!"));
		return;
	}

	// 根据当前关卡类型，筛选对应的TeleportActor并设置状态
	FName TargetTag; // 用标签区分商店/战斗关的传送点（避免混淆）
	bool bNeedActivate = false;

	if (CurrentLevelType == ELevelType::Shop)
	{
		TargetTag = FName("ShopTeleport"); // 商店关传送点的标签
		bNeedActivate = true; // 商店关传送点默认激活
	}
	else if (CurrentLevelType == ELevelType::Combat)
	{
		TargetTag = FName("CombatTeleport"); // 战斗关传送点的标签
		bNeedActivate = false; // 战斗关传送点初始不激活（等战斗完成后激活）
	}

	//  遍历找到目标传送点，设置激活状态
	for (AActor* Actor : FoundTeleports)
	{
		if (Actor->ActorHasTag(TargetTag))
		{
			ATeleportActor* TargetTeleport = Cast<ATeleportActor>(Actor);
			if (TargetTeleport)
			{
				// 设置激活状态并更新特效
				TargetTeleport->bIsActive = bNeedActivate;
				TargetTeleport->UpdateParticleSystem();
				UE_LOG(LogTemp, Log, TEXT("GameState initialization teleportation point:%s (level type:%s, activation status:%s）"),
				       *TargetTeleport->GetName(),
				       CurrentLevelType == ELevelType::Shop ? TEXT("Shop") : TEXT("Combat"),
				       bNeedActivate ? TEXT("Active") : TEXT("Unactive"));
			}
		}
	}
}
