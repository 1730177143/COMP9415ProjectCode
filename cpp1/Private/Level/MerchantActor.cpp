// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/MerchantActor.h"

#include "Component/ShopComponent.h"
#include "Components/SphereComponent.h"
#include "Core/LumenfallPlayerController.h"
#include "HUD/LFHUD.h"
#include "Player/LFPlayerCharacter.h"

// Sets default values
AMerchantActor::AMerchantActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	RootComponent = RootComp;
	MerchantSkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MerchantSkeletalMesh"));
	MerchantSkeletalMesh->SetupAttachment(RootComponent);
	ShopComponent = CreateDefaultSubobject<UShopComponent>(TEXT("ShopComponent"));
	// 创建交互触发器
	InteractionTrigger = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionTrigger"));
	InteractionTrigger->SetupAttachment(RootComponent);
	InteractionTrigger->SetSphereRadius(150.0f); // 设置合适的交互范围
	InteractionTrigger->SetCollisionProfileName(TEXT("Trigger")); // 设置为触发器
}

// Called when the game starts or when spawned
void AMerchantActor::BeginPlay()
{
	Super::BeginPlay();
}

bool AMerchantActor::CanInteract_Implementation(APawn* InteractingPawn)
{
	if (IsValid(this) && IsValid(ShopComponent))
	{
		return true;
	}
	return false;
}

void AMerchantActor::BeginInteract_Implementation(APawn* InteractingPawn)
{
	IInteractableInterface::BeginInteract_Implementation(InteractingPawn);
}

void AMerchantActor::EndInteract_Implementation()
{
	IInteractableInterface::EndInteract_Implementation();
}

void AMerchantActor::OnInteract_Implementation(APawn* InteractingPawn)
{
	IInteractableInterface::OnInteract_Implementation(InteractingPawn);

	UE_LOG(LogTemp, Log, TEXT("AMerchantActor: OnInteract_Implementation called by Pawn: %s"),
	       InteractingPawn ? *InteractingPawn->GetName() : TEXT("None"));
	if (ALumenfallPlayerController* PlayerController = Cast<ALumenfallPlayerController>(InteractingPawn->GetController()))
	{
		if (ALFHUD* HUD = Cast<ALFHUD>(PlayerController->GetHUD<ALFHUD>()))
		{
			//让HUD创建并显示商店UI
			HUD->ShowShopWidget(this);
		}
	}
}

// Called every frame
void AMerchantActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
