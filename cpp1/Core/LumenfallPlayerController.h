// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "LumenfallPlayerController.generated.h"
struct FInputActionValue;
class UInputAction;
class IInteractableInterface;
class ALFHUD;
class UDashboardWidget;
class UInputMappingContext;
class UNiagaraSystem;
/**
 * 
 */
UCLASS()
class CPP1_API ALumenfallPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ALumenfallPlayerController();

protected:
	virtual void BeginPlay() override;
	//Input
	// 声明一个 UInputMappingContext 类型的指针，用于存储输入映射上下文。
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	/** FX Class that we will spawn when clicking */
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UNiagaraSystem> FXCursor;

	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> InteractAction;

	// 关闭UI的输入动作
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> EscapeAction;

	// 打开/关闭属性界面的输入动作
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> ToggleStatsAction;
	/** Initialize input bindings */
	// 初始化输入绑定，设置输入动作的事件处理
	// 这个函数在游戏初始化时被调用，用于设置输入映射
	virtual void SetupInputComponent() override;


	// 当前可交互的对象
	UPROPERTY(BlueprintReadOnly, Category="Interaction")
	TScriptInterface<IInteractableInterface> CurrentInteractable;

private:
	UPROPERTY()
	TObjectPtr<ALFHUD> LFHUD;

	void HandleEscapeAction();

	void HandleToggleStatsAction();

public:
	FORCEINLINE TObjectPtr<ALFHUD> GetLFHUD() { return LFHUD; }

	void SetCurrentInteractable(TScriptInterface<IInteractableInterface> NewInteractable);


	void ClearCurrentInteractable();

	void Interact();

	// 当发现可交互对象时，在蓝图中触发此事件，用于显示UI提示
	UFUNCTION(BlueprintImplementableEvent, Category="Interaction")
	void OnInteractableFound(AActor* FoundInteractableActor);

	// 当失去可交互对象时，在蓝图中触发此事件，用于隐藏UI提示
	UFUNCTION(BlueprintImplementableEvent, Category="Interaction")
	void OnInteractableLost();

	UFUNCTION(BlueprintPure, Category="Interaction")
	FORCEINLINE TScriptInterface<IInteractableInterface> GetCurrentInteractable() { return CurrentInteractable; }
};
