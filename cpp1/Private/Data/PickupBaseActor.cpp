// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/PickupBaseActor.h"
#include "Data/LFItemDefinition.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"
// Sets default values
APickupBaseActor::APickupBaseActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create this pickup's mesh component
	PickupMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMeshComponent"));
	check(PickupMeshComponent!=nullptr);

	// Create this pickup's sphere component, then attach it to the mesh component
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	check(SphereComponent!=nullptr);

	// Attach the sphere component to the mesh component
	SphereComponent->SetupAttachment(PickupMeshComponent);

	// Set the sphere's collision radius
	SphereComponent->SetSphereRadius(50.f);

	// 初始化发光特效组件（未拾取时显示）
	GlowParticleComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("GlowParticleComponent"));
	GlowParticleComponent->SetupAttachment(PickupMeshComponent);
	GlowParticleComponent->bAutoActivate = false; // 先不激活，等加载数据后再激活
}

void APickupBaseActor::InitializePickUp()
{
	// 确保DataTable被正确加载
	if (PickupDataTable.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("PickupDataTable is null for %s"), *GetName());
		return;
	}

	// 同步加载DataTable
	if (!ResolvedDataTable)
	{
		ResolvedDataTable = PickupDataTable.LoadSynchronous();
	}

	// if (PickupDataTable && !PickupNameID.IsNone())
	if (ResolvedDataTable && !PickupNameID.IsNone())
	{
		const FLFItemData* ItemDataRow = PickupDataTable->FindRow<FLFItemData>(PickupNameID, PickupNameID.ToString());
		if (!ItemDataRow)
		{
			UE_LOG(LogTemp, Warning, TEXT("Could not find row %s in DataTable for %s"), *PickupNameID.ToString(), *GetName());
			return;
		}
		ULFItemDefinition* TempLFItemDefinition = ItemDataRow->ItemBase.Get();
		if (!TempLFItemDefinition)
		{
			UE_LOG(LogTemp, Warning, TEXT("ItemBase is null for row %s in %s"), *PickupNameID.ToString(), *GetName());
			return;
		}
		// Create a copy of the item with the class type
		ReferenceItem = TempLFItemDefinition->CreateItemCopy();

		// Check if the mesh is currently loaded by calling IsValid().
		if (TempLFItemDefinition->WorldStaticMesh.IsValid())
		{
			// Set the pickup's mesh to the associated item's mesh
			PickupMeshComponent->SetStaticMesh(TempLFItemDefinition->WorldStaticMesh.Get());
		}
		else
		{
			// If the mesh isn't loaded, load it by calling LoadSynchronous().
			UStaticMesh* WorldStaticMesh = TempLFItemDefinition->WorldStaticMesh.LoadSynchronous();
			if (WorldStaticMesh)
			{
				PickupMeshComponent->SetStaticMesh(WorldStaticMesh);
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Failed to load WorldStaticMesh for %s"), *GetName());
			}
		}
		// Set the mesh to visible and collidable.
		PickupMeshComponent->SetVisibility(true);
		SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &APickupBaseActor::OnSphereBeginOverlap);
		//  应用发光粒子（从数据资产模板创建）
		if (ReferenceItem->GlowParticleTemplate.IsValid())
		{
			UParticleSystem* LoadedGlow = ReferenceItem->GlowParticleTemplate.LoadSynchronous();
			if (LoadedGlow)
			{
				GlowParticleComponent->SetTemplate(LoadedGlow);
				GlowParticleComponent->Activate(true); // 激活发光（始终显示）
			}
		}
	}
}

// Called when the game starts or when spawned
void APickupBaseActor::BeginPlay()
{
	Super::BeginPlay();
	// 预加载DataTable以确保资源可用
	if (!PickupDataTable.IsNull())
	{
		// 异步加载DataTable
		UDataTable* DataTablePtr = PickupDataTable.Get();
		if (!DataTablePtr)
		{
			// 如果还没有加载，则触发加载
			DataTablePtr = PickupDataTable.LoadSynchronous();
		}
		ResolvedDataTable = DataTablePtr;
	}
	InitializePickUp();
}

void APickupBaseActor::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                            UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
                                            const FHitResult& SweepResult)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow,TEXT("Attempting a pickup collision"));

	// Checking if it is Player Character overlapping
	ALFPlayerCharacter* LFPlayerCharacter = Cast<ALFPlayerCharacter>(OtherActor);
	if (LFPlayerCharacter != nullptr)
	{
		LFPlayerCharacter->GiveItem(ReferenceItem);

		if (ReferenceItem->PickupEffectTemplate.IsValid())
		{
			UParticleSystem* LoadedEffect = ReferenceItem->PickupEffectTemplate.LoadSynchronous();
			if (LoadedEffect)
			{
				UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), LoadedEffect, GetActorTransform());
			}
		}

		//  播放拾取音效（从数据资产读取）
		if (ReferenceItem->PickupSound.IsValid())
		{
			USoundBase* LoadedSound = ReferenceItem->PickupSound.LoadSynchronous();
			if (LoadedSound)
			{
				UGameplayStatics::PlaySoundAtLocation(this, LoadedSound, GetActorLocation());
			}
		}
		// Unregister from the Overlap Event so it is no longer triggered
		SphereComponent->OnComponentBeginOverlap.RemoveAll(this);

		// Set this pickup to be invisible and disable collision
		PickupMeshComponent->SetVisibility(false);
		PickupMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GlowParticleComponent->Deactivate();

		// If the pickup should respawn, wait an fRespawnTime amount of seconds before calling InitializePickup() to respawn it
		if (bShouldRespawn)
		{
			GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &APickupBaseActor::InitializePickUp, RespawnTime, false);
		}
	}
}

// Called every frame
void APickupBaseActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// 从数据资产获取旋转速度，更新网格旋转
	if (ReferenceItem && PickupMeshComponent && PickupMeshComponent->IsVisible())
	{
		PickupMeshComponent->AddLocalRotation(ReferenceItem->RotationSpeed * DeltaTime);
	}
}
