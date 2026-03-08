// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class CPP1_API IInteractableInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	
	// 查询Actor当前是否可交互
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	bool CanInteract(APawn* InteractingPawn);
	virtual bool CanInteract_Implementation(APawn* InteractingPawn);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	void BeginInteract(APawn* InteractingPawn);
	virtual void BeginInteract_Implementation(APawn* InteractingPawn);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	void EndInteract();
	virtual void EndInteract_Implementation();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	void OnInteract(APawn* InteractingPawn);
	virtual void OnInteract_Implementation(APawn* InteractingPawn);
};
