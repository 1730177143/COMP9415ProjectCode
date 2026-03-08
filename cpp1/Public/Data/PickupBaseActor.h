// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "Player/LFPlayerCharacter.h"
#include "GameFramework/Actor.h"
#include "PickupBaseActor.generated.h"

class ULFItemDefinition;

UCLASS(BlueprintType, Blueprintable)
class CPP1_API APickupBaseActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APickupBaseActor();

	// Initializes this pickup with values from the data table
	void InitializePickUp();
	
	UPROPERTY(EditInstanceOnly, Category="Pickup | Item Table")
	FName PickupNameID;

	// DataTable配置：物品ID和数据表引用（用于加载LFItemData）
	UPROPERTY(EditInstanceOnly, Category="Pickup | Item Table")
	TSoftObjectPtr<UDataTable> PickupDataTable;

	// 直接引用DataTable（确保在打包时包含）
	UPROPERTY(VisibleAnywhere, Category="Pickup | Item Table", Transient)
	UDataTable* ResolvedDataTable;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	// 【核心】当前拾取物关联的数据资产（从DataTable加载）
	UPROPERTY(VisibleAnywhere, Category="Pickup | Reference Item")
	TObjectPtr<ULFItemDefinition> ReferenceItem;

	// 拾取物网格（从ReferenceItem->WorldStaticMesh加载）
	UPROPERTY(VisibleAnywhere, Category="Pickup | Mesh")
	TObjectPtr<UStaticMeshComponent> PickupMeshComponent;

	// 碰撞检测组件（始终启用，检测玩家拾取）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup | Components")
	TObjectPtr<USphereComponent> SphereComponent;

	// 发光粒子组件（从ReferenceItem->GlowParticleTemplate创建，始终激活）
	UPROPERTY(VisibleAnywhere, Category="Pickup | Components")
	TObjectPtr<UParticleSystemComponent> GlowParticleComponent;

	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent,
	                          int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup | Respawn")
	bool bShouldRespawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup | Respawn")
	float RespawnTime = 4.f;

	FTimerHandle RespawnTimerHandle;



public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
