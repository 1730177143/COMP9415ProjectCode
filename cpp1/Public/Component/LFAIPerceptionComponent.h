// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LFAIPerceptionComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CPP1_API ULFAIPerceptionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	ULFAIPerceptionComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// 1. 检测范围参数
	UPROPERTY(EditAnywhere, Category="Perception|Range")
	float SightRadius = 1200.f; // 最大感知半径
	UPROPERTY(EditAnywhere, Category="Perception|Range")
	float AttackRange = 300.f; // 攻击范围（可选，也可让角色类自己定义）

	// 2. 视线检测参数
	UPROPERTY(EditAnywhere, Category="Perception|Sight")
	float SightAngle = 45.f; // 视线扇形角度（前方多少度内可检测）
	UPROPERTY(EditAnywhere, Category="Perception|Sight")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility; // 射线检测通道

	// 3. 性能控制参数
	UPROPERTY(EditAnywhere, Category="Perception|Performance")
	float DetectionInterval = 0.15f; // 检测频率（秒）

	// 4. 结果回调：检测到玩家/丢失玩家时通知外部（角色类）
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerPerceived, bool, bIsPerceived, float, DistanceToPlayer);

	UPROPERTY(BlueprintAssignable, Category="Perception|Events")
	FOnPlayerPerceived OnPlayerPerceived;

private:
	// 内部变量：记录上次检测时间（控制频率）
	float LastDetectionTime = 0.f;
	// 内部变量：记录当前是否感知到玩家
	bool bIsCurrentlyPerceived = false;
};
