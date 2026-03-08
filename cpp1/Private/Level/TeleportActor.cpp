// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/TeleportActor.h"

#include "Components/BoxComponent.h"
#include "Core/LFGameInstance.h"
#include "Core/LFGameStateBase.h"
#include "Core/LumenfallPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Controller.h"
#include "Particles/ParticleSystemComponent.h"
#include "Player/LFPlayerCharacter.h"

// Sets default values
ATeleportActor::ATeleportActor()
{
	// 不需要每帧更新，关闭Tick提升性能
	PrimaryActorTick.bCanEverTick = false;

	TeleportMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TeleportMesh"));
	RootComponent = TeleportMesh;
	TeleportMesh->SetCollisionProfileName(TEXT("StaticMesh"));

	//  初始化激活特效组件（默认隐藏）
	ActiveParticleSystem = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ActiveParticleSystem"));
	ActiveParticleSystem->SetupAttachment(RootComponent);
	// 默认禁用特效（未激活时不显示）
	ActiveParticleSystem->SetActive(false);
}

// Called when the game starts or when spawned
void ATeleportActor::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("ATeleportActor BeginPlay"));

	// 初始化特效状态（根据初始激活状态）
	UpdateParticleSystem();
}

bool ATeleportActor::CanInteract_Implementation(APawn* InteractingPawn)
{
	return bIsActive;
}

void ATeleportActor::BeginInteract_Implementation(APawn* InteractingPawn)
{
	IInteractableInterface::BeginInteract_Implementation(InteractingPawn);
}

void ATeleportActor::EndInteract_Implementation()
{
	IInteractableInterface::EndInteract_Implementation();
}

void ATeleportActor::OnInteract_Implementation(APawn* InteractingPawn)
{
	IInteractableInterface::OnInteract_Implementation(InteractingPawn);
	OverlappingPlayer = InteractingPawn;
	PerformTeleport();
}

void ATeleportActor::UpdateParticleSystem()
{
	if (ActiveParticleSystem)
	{
		ActiveParticleSystem->SetActive(bIsActive);
	}
}

// Called every frame
void ATeleportActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATeleportActor::ActivateTeleport()
{
	bIsActive = true;
	UpdateParticleSystem(); // 激活后显示特效
}

void ATeleportActor::PerformTeleport()
{
	UE_LOG(LogTemp, Warning, TEXT("ATeleportActor::PerformTeleport"));
	// 检查条件：必须激活、有玩家在范围内、目标关卡有效
	if (!bIsActive || !OverlappingPlayer || TargetLevelName.IsNone())
	{
		return;
	}

	ULFGameInstance* GameInstance = GetWorld()->GetGameInstance<ULFGameInstance>();
	ALFPlayerCharacter* LFPlayerCharacter = Cast<ALFPlayerCharacter>(OverlappingPlayer);
	if (GameInstance && LFPlayerCharacter)
	{
		GameInstance->SavePlayerStateToInstance(LFPlayerCharacter);
	}
	// 加载目标关卡并传送玩家
	UGameplayStatics::OpenLevel(GetWorld(), TargetLevelName);
}
