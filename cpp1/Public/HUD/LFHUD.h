// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DashboardWidget.h"
#include "GameFramework/HUD.h"
#include "LFHUD.generated.h"
class UMainMenuWidget;
class UPlayerStatsWidget;
struct FRunEndSummary;
class URunCompleteWidget;
class UPauseMenuWidget;
class UMetaShopWidget;
class UShopWidget;
class AMerchantActor;
class ULFGameInstance;
class UBaseEnemyDashboardWidget;
class UHealthComponent;
class UArmorComponent;
class ALFPlayerCharacter;
/**
 * 
 */
UCLASS()
class CPP1_API ALFHUD : public AHUD
{
	GENERATED_BODY()

public:
	void CreateDashboardWidget();

	// 供敌人创建血条时使用的Widget蓝图（在编辑器中指定）
	UPROPERTY(EditDefaultsOnly, Category="Widgets")
	TSubclassOf<UBaseEnemyDashboardWidget> EnemyHealthWidgetClass;

	
	UFUNCTION(Category = "HUD|UI Update")
	void UpdateHealth(float HealthPercent);

	UFUNCTION(Category = "HUD|UI Update")
	void UpdateArmor(float ArmorPercent);

	void ShowShopWidget(AMerchantActor* MerchantActor);
	// 打开局外商店UI的函数，可供蓝图调用
	UFUNCTION(BlueprintCallable, Category = "Meta Shop")
	void OpenMetaShopUI();

	// 关闭局外商店UI的函数，可供蓝图调用
	UFUNCTION(BlueprintCallable, Category = "Meta Shop")
	void CloseMetaShopUI();

	// 由PlayerController调用的统一Escape处理函数
	void HandleEscapeAction();

	// 供暂停菜单UI调用的函数
	void HandleContinueGame();
	void HandleRestartLevel();
	void HandleBackToMainMenu();

	// 检查是否有任何模态UI（如商店）正在显示
	UFUNCTION(BlueprintPure, Category = "UI")
	bool IsModalUIOpen() const;

	// 关闭当前打开的模态UI
	UFUNCTION(BlueprintCallable, Category = "UI")
	void CloseCurrentModalUI();

	// 由GameInstance调用的函数，用于显示结算界面
	void ShowRunCompleteScreen(const FRunEndSummary& Summary);

	// 由PlayerController调用的函数，用于打开/关闭属性界面
	void TogglePlayerStatsScreen();

protected:
	virtual void BeginPlay() override;
	// 主菜单UI的蓝图类
	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UMainMenuWidget> MainMenuWidgetClass;

	// 主菜单UI的实例
	UPROPERTY()
	TObjectPtr<UMainMenuWidget> MainMenuWidgetInstance;

	// 暂停菜单的蓝图类
	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UPauseMenuWidget> PauseMenuWidgetClass;

	// 暂停菜单的实例
	UPROPERTY()
	UPauseMenuWidget* PauseMenuWidgetInstance;

	UPROPERTY(EditDefaultsOnly, Category="Widgets")
	TSubclassOf<UDashboardWidget> DashboardWidgetClass;

	UPROPERTY()
	TObjectPtr<UDashboardWidget> DashboardWidgetInstance;

	// 局外商店UI的蓝图类引用
	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UMetaShopWidget> MetaShopWidgetClass;

	// 局外商店UI的实例
	UPROPERTY()
	UMetaShopWidget* MetaShopWidgetInstance;

	// 商店UI的蓝图类引用
	UPROPERTY(EditDefaultsOnly, Category="Widgets")
	TSubclassOf<UShopWidget> ShopWidgetClass;
	// 商店UI实例
	UPROPERTY()
	TObjectPtr<UShopWidget> ShopWidgetInstance;

	// 结算界面的蓝图类
	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<URunCompleteWidget> RunCompleteWidgetClass;

	//结算界面的实例
	UPROPERTY()
	URunCompleteWidget* RunCompleteWidgetInstance;

	// 属性界面的蓝图类
	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UPlayerStatsWidget> PlayerStatsWidgetClass;

	// 属性界面的实例
	UPROPERTY()
	UPlayerStatsWidget* PlayerStatsWidgetInstance;

	// 浮动文字的蓝图类，需要在HUD蓝图中指定
	UPROPERTY(EditDefaultsOnly, Category = "Widgets")
	TSubclassOf<UFloatingTextWidget> FloatingTextWidgetClass;

private:
	UPROPERTY()
	TObjectPtr<ULFGameInstance> GameInstance;

	// 打开/关闭暂停菜单的内部函数
	void TogglePauseMenu();

	UFUNCTION()
	void HandleAnyHealthDelta(AActor* DamagedActor, int32 Delta);
	UFUNCTION()
	void HandleAnyArmorDelta(AActor* DamagedActor, int32 Delta);

	/**
	  * @brief 获取并计算指定Actor的屏幕位置，已处理DPI缩放。
	  * @param InActor 要计算位置的Actor。
	  * @param OutScreenLocation 输出参数，用于接收计算出的屏幕坐标。
	  * @return 如果成功获取位置则返回true，否则返回false。
	  */
	bool GetActorScreenLocation(AActor* InActor, FVector2D& OutScreenLocation);

	// 绑定玩家的健康/护甲组件委托（核心方法）
	void BindPlayerDelegates(APlayerController* PC);
	void BindPlayerHealthDelegates(APlayerController* PC);
	void BindPlayerArmorDelegates(APlayerController* PC);
	// 处理角色切换（如重生）时重新绑定委托
	UFUNCTION()
	void OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

	// GameInstance数据委托的绑定函数
	void BindGameInstanceDelegates();
	// 委托触发时的UI更新回调
	UFUNCTION()
	void OnMetaCurrencyUpdated(int32 NewMetaCurrency);
	UFUNCTION()
	void OnInGameCurrencyUpdated(int32 NewInGameCurrency);
	UFUNCTION()
	void OnPassedLevelsUpdated(int32 NewPassedLevels, int32 TotalLevels);
	UFUNCTION()
	void OnKilledEnemiesUpdated(int32 NewKilledEnemies);
};
