// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/LFAIPerceptionComponent.h"

// Sets default values for this component's properties
ULFAIPerceptionComponent::ULFAIPerceptionComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void ULFAIPerceptionComponent::BeginPlay()
{
	Super::BeginPlay();

	// 初始化日志：组件启动时输出所有者信息，确认组件正确挂载
	if (GetOwner())
	{
		UE_LOG(LogTemp, Log, TEXT("[LFAIPerception] Perception component started, owner:%s, perception radius:%f, line of sight angle:%f degrees"),
		       *GetOwner()->GetName(), SightRadius, SightAngle);
	}
}


// Called every frame
void ULFAIPerceptionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!GetOwner() || !GetWorld())
	{
		UE_LOG(LogTemp, Error, TEXT("[LFAIPerception] Owner or world is empty, stop detection"));
		return;
	}
	AActor* OwnerActor = GetOwner();
	FString OwnerName = OwnerActor->GetName(); // 缓存所有者名称，减少重复调用
	//  控制检测频率：避免每帧检测，优化性能
	LastDetectionTime += DeltaTime;
	if (LastDetectionTime < DetectionInterval) return;
	LastDetectionTime = 0.f;
	UE_LOG(LogTemp, Verbose, TEXT("[%s] Start a new round of perception detection"), *OwnerName);
	//  获取玩家
	APlayerController* LocalPC = GetWorld()->GetFirstPlayerController();
	APawn* PlayerPawn = LocalPC ? LocalPC->GetPawn() : nullptr;
	if (!PlayerPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Player Pawn not found, unable to detect"), *OwnerName);
		// 没找到玩家，通知外部“丢失目标”
		if (bIsCurrentlyPerceived)
		{
			bIsCurrentlyPerceived = false;
			OnPlayerPerceived.Broadcast(false, 0.f);
			UE_LOG(LogTemp, Log, TEXT("[%s] Player lost (player not found), broadcast: not perceived"), *OwnerName);
		}
		return;
	}

	//  检测距离是否在感知半径内
	FVector OwnerLocation = GetOwner()->GetActorLocation();
	FVector PlayerLocation = PlayerPawn->GetActorLocation();
	float DistanceToPlayer = FVector::Dist(OwnerLocation, PlayerLocation);
	UE_LOG(LogTemp, Verbose, TEXT("[%s] Player distance:%f, perceived radius:%f"), *OwnerName, DistanceToPlayer, SightRadius);

	if (DistanceToPlayer > SightRadius)
	{
		// UE_LOG(LogTemp, Warning, TEXT("[%s] 玩家超出感知半径（距离：%f > %f）"), *OwnerName, DistanceToPlayer, SightRadius);
		// 超出半径，通知外部“丢失目标”
		if (bIsCurrentlyPerceived)
		{
			bIsCurrentlyPerceived = false;
			OnPlayerPerceived.Broadcast(false, DistanceToPlayer);
		}
		return;
	}

	//  第二步：检测是否在视线扇形内（前方角度）
	FVector ToPlayerDir = (PlayerLocation - OwnerLocation).GetSafeNormal();
	FVector OwnerForward = GetOwner()->GetActorForwardVector();
	float DotProduct = FVector::DotProduct(ToPlayerDir, OwnerForward);
	float AngleThreshold = FMath::Cos(FMath::DegreesToRadians(SightAngle));
	bool bInSightAngle = (DotProduct >= AngleThreshold);
	float CurrentAngle = FMath::RadiansToDegrees(FMath::Acos(DotProduct)); // 计算实际角度（度）
	UE_LOG(LogTemp, Verbose, TEXT("[%s] Player's relative angle:%f degrees, line of sight threshold:%f degrees (within range:%s)"),
	       *OwnerName, CurrentAngle, SightAngle, bInSightAngle ? TEXT("True") : TEXT("False"));
	if (!bInSightAngle)
	{
		// UE_LOG(LogTemp, Warning, TEXT("[%s] 玩家不在视线角度内（当前：%f度 > 阈值：%f度）"), *OwnerName, CurrentAngle, SightAngle);

		// 不在视线角度，通知外部“丢失目标”
		if (bIsCurrentlyPerceived)
		{
			bIsCurrentlyPerceived = false;
			OnPlayerPerceived.Broadcast(false, DistanceToPlayer);
			// UE_LOG(LogTemp, Log, TEXT("[%s] 玩家丢失（角度超限），广播：未感知，距离：%f"), *OwnerName, DistanceToPlayer);
		}
		return;
	}

	// 射线检测是否有遮挡（无遮挡才算“看到”）
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(GetOwner()); // 忽略自身
	TraceParams.AddIgnoredActor(PlayerPawn); // 忽略玩家自身（避免射线被玩家碰撞体挡住）
	FHitResult HitResult;
	bool bTraceSuccess = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		OwnerLocation + FVector(0, 0, 50), // 射线起点：角色胸口位置，避免地面遮挡
		PlayerLocation + FVector(0, 0, 50), // 射线终点：玩家胸口位置
		TraceChannel,
		TraceParams
	);
	FString HitActorName = HitResult.bBlockingHit ? HitResult.GetActor()->GetName() : TEXT("无");
	UE_LOG(LogTemp, Verbose, TEXT("[%s] Radiographic inspection result:%s (hit object:%s）"),
	       *OwnerName, bTraceSuccess ? TEXT("hit") : TEXT("miss"), *HitActorName);
	bool bIsPerceived = false;
	if (bTraceSuccess)
	{
		// 射线命中物体：若命中的是玩家的父级（或玩家本身），则无遮挡
		AActor* HitActor = HitResult.GetActor();
		bIsPerceived = (HitActor == PlayerPawn || HitActor->IsOwnedBy(PlayerPawn));
		if (!bIsPerceived)
		{
			// UE_LOG(LogTemp, Warning, TEXT("[%s] 玩家被遮挡（遮挡物：%s）"), *OwnerName, *HitActorName);
		}
	}
	else
	{
		// 射线未命中任何物体 = 无遮挡，成功感知
		bIsPerceived = true;
		// UE_LOG(LogTemp, Log, TEXT("[%s] 射线无遮挡，成功感知玩家"), *OwnerName);
	}

	//  通知外部感知结果（只在状态变化时通知，减少冗余回调）
	if (bIsPerceived != bIsCurrentlyPerceived)
	{
		bIsCurrentlyPerceived = bIsPerceived;
		OnPlayerPerceived.Broadcast(bIsPerceived, DistanceToPlayer);
		UE_LOG(LogTemp, Log, TEXT("[%s] Perceived state change, new state:% s, distance:% f, broadcast notification"), 
		   *OwnerName, bIsPerceived ? TEXT("Perceived") : TEXT("Not perceived"), DistanceToPlayer);
	}
}
