// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/BaseEnemyDashboardWidget.h"

#include "Component/ArmorComponent.h"
#include "Component/HealthComponent.h"
#include "Components/ProgressBar.h"
#include "Enemy/BaseEnmey.h"
#include "Kismet/GameplayStatics.h"

void UBaseEnemyDashboardWidget::BindToEnemy(ABaseEnmey* Enemy)
{
	if (!Enemy)
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy Health Widget: Bound enemies are empty!"));
		return;
	}

	// 保存敌人弱引用
	BoundEnemy = Enemy;

	// 获取敌人的健康组件并绑定委托
	EnemyHealthComponent = Enemy->HealthComponent;
	if (EnemyHealthComponent.IsValid())
	{
		// 注册血量变化委托（更新血条）
		EnemyHealthComponent->OnHealthChanged.AddDynamic(this, &UBaseEnemyDashboardWidget::UpdateHealthBar);
		// 初始化血条显示
		UpdateHealthBar(EnemyHealthComponent->GetHealthPercent());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy Health Widget: The enemy did not HealthComponent"));
	}

	// 获取敌人的护甲组件并绑定委托
	EnemyArmorComponent = Enemy->ArmorComponent;
	if (EnemyArmorComponent.IsValid())
	{
		// 注册护甲变化委托（更新护甲条）
		EnemyArmorComponent->OnArmorChangedDelegate.AddDynamic(this, &UBaseEnemyDashboardWidget::UpdateArmorBar);
		// 初始化护甲条显示
		UpdateArmorBar(EnemyArmorComponent->GetArmorPercent());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy Health Widget: The enemy did not ArmorComponent"));
		if (ArmorBar) ArmorBar->SetVisibility(ESlateVisibility::Hidden); // 没有护甲组件则隐藏护甲条
	}
}

void UBaseEnemyDashboardWidget::UpdateHealthBar(float HealthPercent)
{
	if (HealthBar)
	{
		HealthBar->SetPercent(FMath::Clamp(HealthPercent, 0.f, 1.f)); // 限制在0-1之间，避免进度条异常
	}
}

void UBaseEnemyDashboardWidget::UpdateArmorBar(float ArmorPercent)
{
	if (ArmorBar)
	{
		ArmorBar->SetPercent(FMath::Clamp(ArmorPercent, 0.f, 1.f));
	}
}

void UBaseEnemyDashboardWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	// 敌人已销毁：隐藏血条（仅保留“敌人不存在”这一隐藏条件）
	if (!BoundEnemy.IsValid())
	{
		SetVisibility(ESlateVisibility::Hidden);
		return;
	}

	// 获取本地玩家控制器（用于坐标转换）
	APlayerController* LocalPC = UGameplayStatics::GetPlayerController(this, 0);
	if (!LocalPC)
	{
		SetVisibility(ESlateVisibility::Hidden);
		return;
	}

	//  计算血条世界坐标（敌人位置+偏移）
	FVector EnemyLocation = BoundEnemy->GetActorLocation();
	FVector WorldPosition = EnemyLocation + WorldOffset;

	//  坐标转换：仅在转换失败时隐藏（如敌人在相机正背面，无法投影到屏幕）
	FVector2D ScreenPosition;
	UGameViewportClient* GameViewportClient = GEngine->GameViewport;
	if (!LocalPC->ProjectWorldLocationToScreen(WorldPosition, ScreenPosition) || !GameViewportClient)
	{
		SetVisibility(ESlateVisibility::Hidden);
		UE_LOG(LogTemp, Log, TEXT("Enemy [%s] health bar: Coordinate conversion failed, hidden"), *BoundEnemy->GetName());
		return;
	}

	//  处理视口边界：超出时锁定到边缘
	FVector2D ViewportSize;
	GameViewportClient->GetViewportSize(ViewportSize);
	// 边界偏移量
	const float EdgeOffset = 10.0f;
	bool bIsLockedToEdge = false;

	// 左边界锁定
	if (ScreenPosition.X < EdgeOffset)
	{
		ScreenPosition.X = EdgeOffset;
		bIsLockedToEdge = true;
	}
	// 右边界锁定
	else if (ScreenPosition.X > ViewportSize.X - EdgeOffset)
	{
		ScreenPosition.X = ViewportSize.X - EdgeOffset;
		bIsLockedToEdge = true;
	}
	// 上边界锁定（Y=0为屏幕顶部）
	if (ScreenPosition.Y < EdgeOffset)
	{
		ScreenPosition.Y = EdgeOffset;
		bIsLockedToEdge = true;
	}
	// 下边界锁定
	else if (ScreenPosition.Y > ViewportSize.Y - EdgeOffset)
	{
		ScreenPosition.Y = ViewportSize.Y - EdgeOffset;
		bIsLockedToEdge = true;
	}

	//  更新位置并显示
	SetPositionInViewport(ScreenPosition);
	SetVisibility(ESlateVisibility::Visible);
	InvalidateLayoutAndVolatility();

}


void UBaseEnemyDashboardWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	// 检查蓝图是否正确绑定了控件
	if (!HealthBar)
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy Health Widget: HealthBarUnbound! Bind the ProgressBar control in the Blueprint"));
	}
	if (!ArmorBar)
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy Health Widget: ArmorBar is not bound! Bind the ProgressBar control in the Blueprint"));
	}
}
