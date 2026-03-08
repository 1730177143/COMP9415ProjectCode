// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BaseEnemyDashboardWidget.generated.h"

class ABaseEnmey;
class UArmorComponent;
class UHealthComponent;
class UProgressBar;
/**
 * 
 */
UCLASS()
class CPP1_API UBaseEnemyDashboardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// 绑定到敌人（核心方法：关联敌人组件+初始化UI）
	UFUNCTION(BlueprintCallable, Category="Enemy UI")
	void BindToEnemy(ABaseEnmey* Enemy);

	// 更新血条（公开方法，供健康组件委托调用）
	UFUNCTION(BlueprintCallable, Category="Enemy UI")
	void UpdateHealthBar(float HealthPercent);

	// 更新护甲条（公开方法，供护甲组件委托调用）
	UFUNCTION(BlueprintCallable, Category="Enemy UI")
	void UpdateArmorBar(float ArmorPercent);

protected:
	// 实时更新血条在屏幕上的位置（跟随敌人）
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// 重写初始化函数：确保控件绑定成功
	virtual void NativeOnInitialized() override;

private:
	// 绑定的敌人（弱引用：避免敌人销毁后Widget导致内存泄漏）
	TWeakObjectPtr<ABaseEnmey> BoundEnemy;

	// 敌人头顶偏移量（调整血条显示位置，比如在头顶150单位）
	UPROPERTY(EditDefaultsOnly, Category="Enemy UI|Position")
	FVector WorldOffset = FVector(0, 0, 150.f);

	// 血条/护甲条控件（蓝图绑定）
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ArmorBar;

	// 缓存敌人的健康/护甲组件（避免每次获取）
	TWeakObjectPtr<UHealthComponent> EnemyHealthComponent;
	TWeakObjectPtr<UArmorComponent> EnemyArmorComponent;
};
