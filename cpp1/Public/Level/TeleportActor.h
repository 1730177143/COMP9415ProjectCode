// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interface/InteractableInterface.h"
#include "TeleportActor.generated.h"

class UBoxComponent;

UCLASS()
class CPP1_API ATeleportActor : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATeleportActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// 目标关卡名称（要传送去的关卡）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Teleport|Level")
	FName TargetLevelName;
	
	// 玩家在目标关卡中的生成旋转
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Teleport|Level")
	FRotator TargetSpawnRotation = FRotator::ZeroRotator;



	// 激活后的特效
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Teleport|Effects")
	TObjectPtr<UParticleSystemComponent> ActiveParticleSystem;
	

	// 当前在范围内的玩家（用于后续传送）
	UPROPERTY(Transient)
	TObjectPtr<APawn> OverlappingPlayer;
	
	bool CanInteract_Implementation(APawn* InteractingPawn) override;
	void BeginInteract_Implementation(APawn* InteractingPawn) override;
	void EndInteract_Implementation() override;
	void OnInteract_Implementation(APawn* InteractingPawn) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 更新出口的特效 （根据激活状态）
	void UpdateParticleSystem();

	// 传送点视觉网格
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Teleport|Mesh")
	TObjectPtr<UStaticMeshComponent> TeleportMesh;

	// 是否激活（激活后可交互且显示特效）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Teleport|State")
	bool bIsActive = false; // 默认未激活


	// 激活出口（由关卡管理器调用）
	UFUNCTION(BlueprintCallable, Category = "Teleport|Control")
	void ActivateTeleport();

	// 执行传送逻辑
	UFUNCTION(BlueprintCallable, Category = "Teleport|Logic")
	void PerformTeleport();
	
};
