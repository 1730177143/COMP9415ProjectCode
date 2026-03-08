// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/PickupBaseActor.h"
#include "GameFramework/Character.h"
#include "Interface/HealthInterface.h"
#include "BaseEnmey.generated.h"

class UBaseEnemyDashboardWidget;
class ULFAIPerceptionComponent;
class UHealthComponent;
class UArmorComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyPerceivePlayer, bool, bIsPerceived, float, DistanceToPlayer);

UCLASS()
class CPP1_API ABaseEnmey : public ACharacter, public IHealthInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseEnmey();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	// 2. 新增：创建敌人血条Widget（核心方法，在BeginPlay中调用）
	void CreateEnemyHealthWidget();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void OnDamage_Implementation() override;
	void OnHeal_Implementation() override;
	void OnDeath_Implementation() override;


	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator,
	                         AActor* DamageCursor) override;
	// 暴露感知结果委托（供蓝图监听，替代直接访问感知组件）
	UPROPERTY(BlueprintAssignable, Category = "Enemy|Perception")
	FOnEnemyPerceivePlayer OnEnemyPerceivePlayer;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components|Health")
	TObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components|Armor")
	TObjectPtr<UArmorComponent> ArmorComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components|Perception")
	TObjectPtr<ULFAIPerceptionComponent> LFAIPerceptionComponent;


	// 局内货币拾取物类（指定用APickupBaseActor，可在编辑器选蓝图子类）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|Drop")
	TSubclassOf<APickupBaseActor> CurrencyPickupClass = APickupBaseActor::StaticClass();

	// 敌人死亡时爆出的货币拾取物数量
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|Drop")
	int32 DropCurrencyCount = 1;

	// 拾取物生成位置偏移，避免和敌人尸体重叠，默认向上50单位
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|Drop")
	FVector DropOffset = FVector(0, 0, 50);

	// 死亡特效模板
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|DeathEffect")
	TSoftObjectPtr<UParticleSystem> DeathEffectTemplate;

	// 特效播放后，延迟多久销毁敌人
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|DeathEffect")
	float DestroyDelayAfterEffect = 2.0f;

private:
	// 敌人血条Widget实例
	TObjectPtr<UBaseEnemyDashboardWidget> EnemyHealthWidget;

	UFUNCTION()
	void OnPerceptionUpdated(bool bIsPerceived, float DistanceToPlayer);

	// 延迟销毁的定时器句柄
	FTimerHandle DeathDestroyTimerHandle;
	// 延迟销毁的回调函数
	UFUNCTION()
	void DestroyEnemyAfterEffect();
};
