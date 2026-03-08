// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LFProjectile.generated.h"


class UProjectileMovementComponent;
class USphereComponent;

UCLASS(BlueprintType, Blueprintable)
class CPP1_API ALFProjectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALFProjectile();

	// 发射者身份（弱引用：发射者销毁后自动失效，避免内存泄漏）
	UPROPERTY()
	TWeakObjectPtr<AActor> OwnerActor;

	// 子弹伤害值（可在编辑器/蓝图中配置，不同子弹可设不同伤害）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Damage")
	float BaseDamage = 20.f;

	/**
		 * @brief 设置该投射物实例的最终伤害值
		 * @param NewDamage 最终的伤害数值
		 */
	UFUNCTION(BlueprintCallable, Category = "Projectile|Damage")
	void SetDamage(float NewDamage);


	// 阵营标签配置
	// 发射者为“玩家”时的标签（需在编辑器给玩家角色添加此标签）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Faction")
	FName PlayerFactionTag = "Player";
	// 发射者为“敌人”时的标签（需在编辑器给敌人角色添加此标签）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Faction")
	FName EnemyFactionTag = "Enemy";

	// The amount of force this projectile imparts on objects it collides with
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Projectile| Physics")
	float PhysicsForce = 100.f;
	// -------------------------- 新增：发射者设置方法（蓝图/C++通用） --------------------------
	// 蓝图可调用：设置子弹的发射者（发射时必须调用）
	UFUNCTION(BlueprintCallable, Category = "Projectile|Owner")
	void SetOwnerActor(AActor* NewOwner);

	// Mesh of the projectile in the world
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Projectile|Mesh")
	TObjectPtr<UStaticMeshComponent> ProjectileMesh;

	// Despawn after 5 seconds by default
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Projectile|Lifespan")
	float ProjectileLifespan = 5.f;

	// Called when the projectile collides with an object
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse,
	           const FHitResult& Hit);

private:
	// 该投射物实例造成的最终伤害值
	float FinalDamage;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Sphere collision component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Projectile|Components")
	TObjectPtr<USphereComponent> CollisionComponent;

	// Projectile movement component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Projectile|Components")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
