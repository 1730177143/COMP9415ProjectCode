// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LavaBall.generated.h"


// 声明一个新的日志类别，方便过滤和调试
DECLARE_LOG_CATEGORY_EXTERN(LogLavaBall, Log, All);

class UProjectileMovementComponent;
class USphereComponent;

UCLASS()
class CPP1_API ALavaBall : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALavaBall();
	// 用于给Manager设置预警提示Actor的函数
	void SetLandingIndicator(AActor* Indicator);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> CollisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;


	void FinalDestroy();
	// 碰撞事件处理
	UFUNCTION()
	void OnProjectileStop(const FHitResult& ImpactResult);
	// 销毁前的下沉动画
	UFUNCTION()
	void SinkAndDestroy();

	// 落地时的视觉特效
	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<UParticleSystem> ImpactParticles;

	// 落地时的物理破碎效果 (需要项目中有可用的 Geometry Collection)
	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<UGeometryCollectionComponent> DestructionMeshComponent;

	// 伤害数值
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float BaseDamage = 30.f;

	// 伤害半径
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float DamageRadius = 250.f;
	// 落地后多久开始下沉
	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	float SinkDelay = 3.0f;

	// 下沉速度
	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	float SinkSpeed = 50.f;

	// 下沉持续时间，之后Actor将被销毁
	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	float SinkDuration = 2.0f;
private:
	// 是否正在下沉
	bool bIsSinking = false;

	// 最终销毁的计时器句柄
	FTimerHandle FinalDestructionTimer;

	// 用于存储其对应的预警提示Actor
	UPROPERTY()
	TObjectPtr<AActor> LandingIndicator;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
