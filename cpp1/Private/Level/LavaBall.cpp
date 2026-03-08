// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/LavaBall.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Kismet/GameplayStatics.h"
// 定义日志类别
DEFINE_LOG_CATEGORY(LogLavaBall);
// Sets default values
ALavaBall::ALavaBall()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	// 允许Tick，但默认关闭以节省性能，只在需要时（如下沉）开启
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	RootComponent = CollisionComponent;
	CollisionComponent->SetSphereRadius(50.f);
	CollisionComponent->SetCollisionProfileName(TEXT("BlockAllDynamic"));


	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	DestructionMeshComponent = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("DestructionMesh"));
	DestructionMeshComponent->SetupAttachment(RootComponent);
	DestructionMeshComponent->SetVisibility(false);
	DestructionMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = 0.f;
	ProjectileMovement->MaxSpeed = 4000.f;
	ProjectileMovement->ProjectileGravityScale = 1.0f;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->OnProjectileStop.AddDynamic(this, &ALavaBall::OnProjectileStop);

	// 添加日志
	UE_LOG(LogLavaBall, Log, TEXT("ALavaBall '%s' Constructor: OnProjectileStop delegate bound."), *GetName());
}

void ALavaBall::SetLandingIndicator(AActor* Indicator)
{
	LandingIndicator = Indicator;
}

// Called when the game starts or when spawned
void ALavaBall::BeginPlay()
{
	Super::BeginPlay();
	// 在游戏开始时检查重要指针是否已在蓝图中正确配置
	if (!ImpactParticles)
	{
		UE_LOG(LogLavaBall, Warning,
		       TEXT("ALavaBall '%s': ImpactParticles is NOT set in the Blueprint. No impact particle effects will play."), *GetName());
	}

	if (!DestructionMeshComponent->GetRestCollection())
	{
		// 检查GeometryCollection资产本身是否已设置，这比只检查组件指针更可靠
		UE_LOG(LogLavaBall, Error,
		       TEXT(
			       "ALavaBall '%s': The Rest Collection for DestructionMeshComponent is NOT set! The actor will not be able to fracture. Please assign a Geometry Collection asset in the Blueprint."
		       ), *GetName());
	}
	
	// 这条日志至关重要，它会显示 InitialSpeed 是否为 0。
	UE_LOG(LogLavaBall, Log, TEXT("LavaBall '%s' [BEGIN PLAY]: InitialSpeed=%.2f, Gravity=%.2f. Pointer checks complete."), *GetName(),
		   ProjectileMovement->InitialSpeed, ProjectileMovement->ProjectileGravityScale);
}

void ALavaBall::FinalDestroy()
{
	Destroy();
}


void ALavaBall::OnProjectileStop(const FHitResult& ImpactResult)
{
	const AActor* HitActor = ImpactResult.GetActor();
	const FString HitActorName = IsValid(HitActor) ? HitActor->GetName() : TEXT("None");
	const UPrimitiveComponent* HitComponent = ImpactResult.GetComponent();
	const FString HitComponentName = IsValid(HitComponent) ? HitComponent->GetName() : TEXT("None");
	
	UE_LOG(LogLavaBall, Log, TEXT("LavaBall '%s' [LANDED]: Projectile stopped at location %s."), *GetName(), *ImpactResult.ImpactPoint.ToString());
	UE_LOG(LogLavaBall, Log, TEXT("    - Hit Actor: %s"), *HitActorName);
	UE_LOG(LogLavaBall, Log, TEXT("    - Hit Component: %s"), *HitComponentName);
	UE_LOG(LogLavaBall, Log, TEXT("    - Impact Normal: %s"), *ImpactResult.ImpactNormal.ToString());
	// 造成范围伤害
	UGameplayStatics::ApplyRadialDamage(this, BaseDamage, GetActorLocation(), DamageRadius, nullptr, {}, this, nullptr, true,
	                                    ECC_Visibility);
	UE_LOG(LogLavaBall, Log, TEXT("Step 1: Applied radial damage (BaseDamage: %.2f, Radius: %.2f)."), BaseDamage, DamageRadius);
	//  播放特效
	if (ImpactParticles)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactParticles, GetActorLocation(), FRotator::ZeroRotator, true);
		UE_LOG(LogLavaBall, Log, TEXT("Step 2: Spawned ImpactParticles."));
	}
	else
	{
		UE_LOG(LogLavaBall, Warning, TEXT("Step 2: ImpactParticles is nullptr!"));
	}

	//  销毁预警提示
	if (LandingIndicator)
	{
		LandingIndicator->Destroy();
		LandingIndicator = nullptr;
		UE_LOG(LogLavaBall, Log, TEXT("Step 3: LandingIndicator destroyed."));
	}
	else
	{
		UE_LOG(LogLavaBall, Warning, TEXT("Step 3: LandingIndicator was already null."));
	}

	//  处理视觉效果
	MeshComponent->SetVisibility(false);
	ProjectileMovement->StopMovementImmediately();
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	UE_LOG(LogLavaBall, Log, TEXT("Step 4: Hid mesh, stopped movement, disabled collision."));
	if (DestructionMeshComponent)
	{
		if (DestructionMeshComponent->GetRestCollection())
		{
			UE_LOG(LogLavaBall, Log, TEXT("Step 4.1 Check: DestructionMeshComponent has a valid Rest Collection. Proceeding with destruction effect."));

			DestructionMeshComponent->SetVisibility(true);
			DestructionMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			// 在启用物理模拟前，将组件从父级脱离，确保物理模拟的可靠性。
			DestructionMeshComponent->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
			
			DestructionMeshComponent->SetSimulatePhysics(true);
			UE_LOG(LogLavaBall, Log, TEXT("Step 4.1 Action: Called SetSimulatePhysics(true)."));

			// 立即检查物理模拟状态
			if (DestructionMeshComponent->IsSimulatingPhysics())
			{
				UE_LOG(LogLavaBall, Log, TEXT("Step 4.1 Verification: IsSimulatingPhysics() returned TRUE."));
			}
			else
			{
				UE_LOG(LogLavaBall, Warning, TEXT("Step 4.1 Verification: IsSimulatingPhysics() returned FALSE immediately after setting it to true. This indicates a potential issue."));
			}
			
			const float ImpulseStrength = 1000.f;
			const float ImpulseRadius = DamageRadius;
			DestructionMeshComponent->AddRadialImpulse(GetActorLocation(), ImpulseRadius, ImpulseStrength,
													   ERadialImpulseFalloff::RIF_Linear, true);
			UE_LOG(LogLavaBall, Log, TEXT("Step 4.1 Action: Called AddRadialImpulse with Strength=%.1f."), ImpulseStrength);
		}
		else
		{
			UE_LOG(LogLavaBall, Error, TEXT("Step 4.1 Check: Cannot activate DestructionMeshComponent because its Rest Collection is NOT set!"));
		}
	}
	else
	{
		UE_LOG(LogLavaBall, Warning, TEXT("Step 4.1 Check: DestructionMeshComponent is nullptr!"));
	}

	//  设置定时器，在延迟后开始下沉并准备销毁
	FTimerHandle SinkAndDestroyTimer;
	GetWorldTimerManager().SetTimer(SinkAndDestroyTimer, this, &ALavaBall::SinkAndDestroy, SinkDelay, false);
	UE_LOG(LogLavaBall, Log, TEXT("Step 5: Set timer for SinkAndDestroy in %.2f seconds."), SinkDelay);
}

void ALavaBall::SinkAndDestroy()
{
	UE_LOG(LogLavaBall, Log, TEXT("ALavaBall '%s' SinkAndDestroy: Starting to sink."), *GetName());
	// 如果破碎组件可见，则隐藏它，避免阻碍下沉
	if (DestructionMeshComponent && DestructionMeshComponent->IsVisible())
	{
		DestructionMeshComponent->SetVisibility(false);
	}

	// 激活Tick来执行下沉动画
	SetActorTickEnabled(true);
	bIsSinking = true;

	// 设置一个最终销毁计时器，确保Actor在下沉动画播放一段时间后一定会被从场景中移除
	GetWorldTimerManager().SetTimer(FinalDestructionTimer, this, &ALavaBall::FinalDestroy, SinkDuration, false);
}

// Called every frame
void ALavaBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// 如果正在下沉，则每帧降低Actor的Z坐标，实现下沉动画
	if (bIsSinking)
	{
		const FVector SinkMovement = FVector::DownVector * SinkSpeed * DeltaTime;
		AddActorWorldOffset(SinkMovement);
	}
}
