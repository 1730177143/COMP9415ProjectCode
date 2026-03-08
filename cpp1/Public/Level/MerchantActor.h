// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interface/InteractableInterface.h"
#include "MerchantActor.generated.h"

class USphereComponent;
class UShopComponent;

UCLASS()
class CPP1_API AMerchantActor : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMerchantActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Merchant|Component")
	TObjectPtr<USkeletalMeshComponent> MerchantSkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Merchant|Component")
	TObjectPtr<USceneComponent> RootComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Merchant|Component")
	TObjectPtr<UShopComponent> ShopComponent;
	
	// 添加交互触发器组件
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Merchant|Component")
	TObjectPtr<USphereComponent> InteractionTrigger;
	virtual bool CanInteract_Implementation(APawn* InteractingPawn) override;
	void BeginInteract_Implementation(APawn* InteractingPawn) override;
	void EndInteract_Implementation() override;
	void OnInteract_Implementation(APawn* InteractingPawn) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
};
