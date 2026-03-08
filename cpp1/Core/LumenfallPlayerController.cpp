// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/LumenfallPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "HUD/LFHUD.h"
#include "Interface/InteractableInterface.h"

ALumenfallPlayerController::ALumenfallPlayerController()
{
}

void ALumenfallPlayerController::BeginPlay()
{
	Super::BeginPlay();

	LFHUD = Cast<ALFHUD>(GetHUD());
	// 检查当前关卡类型
	FString CurrentLevelName = GetWorld()->GetMapName();
	CurrentLevelName = CurrentLevelName.Right(CurrentLevelName.Len() - CurrentLevelName.Find(TEXT("/")) - 1);

	// 如果当前是主菜单关卡，则显示鼠标并设置为UI模式
	if (CurrentLevelName == "MainMenu")
	{
		bShowMouseCursor = true;

		FInputModeUIOnly InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(InputMode);
	}
	else
	{
		// 其他关卡（游戏关卡）仍然隐藏鼠标并设置为游戏模式
		bShowMouseCursor = false;

		FInputModeGameOnly InputMode;
		SetInputMode(InputMode);
	}
}

void ALumenfallPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UE_LOG(LogTemp, Warning, TEXT("ALumenfallPlayerController::SetupInputComponent"));


	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent))
	{
		if (InteractAction)
		{
			EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ALumenfallPlayerController::Interact);
		}
		if (EscapeAction)
		{
			EnhancedInputComponent->BindAction(EscapeAction, ETriggerEvent::Started, this, &ALumenfallPlayerController::HandleEscapeAction);
		}
		if (ToggleStatsAction)
		{
			EnhancedInputComponent->BindAction(ToggleStatsAction, ETriggerEvent::Started, this,
			                                   &ALumenfallPlayerController::HandleToggleStatsAction);
		}
	}
}

void ALumenfallPlayerController::HandleEscapeAction()
{
	if (LFHUD)
	{
		LFHUD->HandleEscapeAction();
	}
}

void ALumenfallPlayerController::HandleToggleStatsAction()
{
	if (LFHUD)
	{
		LFHUD->TogglePlayerStatsScreen();
	}
}

void ALumenfallPlayerController::SetCurrentInteractable(TScriptInterface<IInteractableInterface> NewInteractable)
{
	// 获取新旧交互对象底层的 AActor 指针
	AActor* NewActor = NewInteractable.GetObject() ? Cast<AActor>(NewInteractable.GetObject()) : nullptr;
	AActor* OldActor = CurrentInteractable.GetObject() ? Cast<AActor>(CurrentInteractable.GetObject()) : nullptr;
	// 只有当新的交互对象和旧的不同时，才处理状态变化
	CurrentInteractable = NewInteractable;
	if (NewActor != OldActor)
	{
		// 更新当前交互对象
		CurrentInteractable = NewInteractable;

		// 如果新的Actor有效，则广播“发现”事件
		if (NewActor)
		{
			OnInteractableFound(NewActor);
		}
		else // 否则，广播“丢失”事件
		{
			OnInteractableLost();
		}
	}
}

void ALumenfallPlayerController::ClearCurrentInteractable()
{
	// 为保持接口一致性，此函数现在只是调用SetCurrentInteractable并传入nullptr
	SetCurrentInteractable(nullptr);
}

void ALumenfallPlayerController::Interact()
{
	if (CurrentInteractable)
	{
		CurrentInteractable->Execute_OnInteract(CurrentInteractable.GetObject(), GetPawn());
	}
}
