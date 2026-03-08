// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile/LFProjectile.h"
#include "Components/SphereComponent.h"
#include "GameFramework//ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ALFProjectile::ALFProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Use a sphere as a simple collision representation
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	check(CollisionComponent!=nullptr);

	// Create this projectile's mesh component
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	check(ProjectileMesh!=nullptr);

	// Use a ProjectileMovementComponent to govern this projectile's movement
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	check(ProjectileMovementComponent!=nullptr);

	// Attach the sphere component to the mesh component
	ProjectileMesh->SetupAttachment(CollisionComponent);

	CollisionComponent->InitSphereRadius(5.f);

	// Set the collision profile to the "Projectile" collision preset
	CollisionComponent->BodyInstance.SetCollisionProfileName("Projectile");

	// Set up a notification for when this component hits something blocking
	// 给碰撞事件绑定加日志，确认绑定是否成功
	if (CollisionComponent)
	{
		CollisionComponent->OnComponentHit.AddDynamic(this, &ALFProjectile::OnHit);
		UE_LOG(LogTemp, Log, TEXT("ALFProjectile：Successfully binded OnComponentHit event"));
	}
	else
	{
		UE_LOG(LogTemp, Fatal, TEXT("ALFProjectile：CollisionComponent is empty, and the collision event cannot be bound!"));
	}

	// Set as root component
	RootComponent = CollisionComponent;


	ProjectileMovementComponent->UpdatedComponent = CollisionComponent;
	ProjectileMovementComponent->InitialSpeed = 3000.f;
	ProjectileMovementComponent->MaxSpeed = 3000.f;
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->bShouldBounce = true;

	InitialLifeSpan = ProjectileLifespan;

	FinalDamage = BaseDamage;
}

void ALFProjectile::SetDamage(float NewDamage)
{
	FinalDamage = NewDamage;
}

void ALFProjectile::SetOwnerActor(AActor* NewOwner)
{
	if (NewOwner)
	{
		OwnerActor = NewOwner;
		UE_LOG(LogTemp, Warning, TEXT("Bullet bound to the launcher:%s"), *NewOwner->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Setting the bullet launcher failed: The launcher is empty!"));
	}
}

void ALFProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse,
                          const FHitResult& Hit)
{
	UE_LOG(LogTemp, Warning, TEXT("ALFProjectile::OnHit"));
	// 安全检查
	if (!OwnerActor.IsValid())
	{
		Destroy();
		return;
	}

	// 排除自我伤害
	if (OtherActor == OwnerActor.Get())
	{
		return;
	}

	// 判断目标是否为“敌对”
	bool bShouldDealDamage = false;
	AActor* Launcher = OwnerActor.Get();

	// 情况A：发射者是“玩家”（有Player标签）→ 目标是“敌人”（有Enemy标签）才伤害
	if (Launcher->ActorHasTag(PlayerFactionTag) && OtherActor->ActorHasTag(EnemyFactionTag))
	{
		bShouldDealDamage = true;
	}
	// 情况B：发射者是“敌人”（有Enemy标签）→ 目标是“玩家”（有Player标签）才伤害
	else if (Launcher->ActorHasTag(EnemyFactionTag) && OtherActor->ActorHasTag(PlayerFactionTag))
	{
		bShouldDealDamage = true;
	}

	// 对敌对目标施加伤害（用UE内置方法，自动触发目标的TakeDamage）
	if (bShouldDealDamage)
	{
		// 施加伤害：参数依次为“目标、伤害值、伤害者控制器、伤害来源（发射者）、伤害类型”
		UGameplayStatics::ApplyDamage(
			OtherActor,
			FinalDamage,
			UGameplayStatics::GetPlayerController(this, 0), // 玩家控制器（敌人伤害时可传敌人AI控制器）
			Launcher,
			this->GetClass()
		);

		UE_LOG(LogTemp, Warning, TEXT("Bullets hit hostile targets: %s, dealing damage:%f"), *OtherActor->GetName(), BaseDamage);
	}

	// 保留原有物理冲量逻辑（目标有物理模拟时，添加撞击力）
	if (OtherComponent && OtherComponent->IsSimulatingPhysics())
	{
		OtherComponent->AddImpulseAtLocation(GetVelocity() * PhysicsForce, Hit.ImpactPoint);
	}

	// 击中后销毁子弹（无论是否造成伤害，避免子弹持续飞行）
	Destroy();
}

// Called when the game starts or when spawned
void ALFProjectile::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ALFProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
