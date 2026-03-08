// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/DartLauncher.h"
#include "EnhancedInputComponent.h"
#include "Core/LumenfallPlayerController.h"
#include "Component/PlayerStatsComponent.h"
#include "Player/LFPlayerCharacter.h"
#include "Projectile/LFProjectile.h"


ADartLauncher::ADartLauncher()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADartLauncher::StopWeaponUse()
{
	GetWorld()->GetTimerManager().ClearTimer(FireCooldownTimerHandle);
}

void ADartLauncher::OnFireCooldownFinished()
{
}

void ADartLauncher::UseWeapon()
{
	// 检查冷却计时器是否正在运行。如果是，则表示武器正在冷却，不能射击。
	if (GetWorld() && GetWorld()->GetTimerManager().IsTimerActive(FireCooldownTimerHandle))
	{
		return;
	}
	if (ProjectileClass == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Dart Launcher: No ProjectileClass (Bullet Blueprint) configured!"));
		return;
	}

	// 安全检查：确保武器拥有者（玩家角色）有效
	if (!OwingCharacter)
	{
		UE_LOG(LogTemp, Error, TEXT("Dart Launcher: OwingCharacter is empty, the launcher cannot be determined!"));
		return;
	}
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, "Using Dart Launcher");

	//  计算子弹生成位置（枪口Socket + 微小偏移，避免子弹卡在武器模型里）
	FVector SocketLocation = WeaponMeshComponent->GetSocketLocation("Muzzle");
	FRotator SocketRotation = WeaponMeshComponent->GetSocketRotation("Muzzle");
	FVector ForwardVector = SocketRotation.Vector(); // 用枪口朝向，而非武器自身朝向，更精准
	float SpawnDistance = 3.f; // 偏移量，避免碰撞
	FVector SpawnLocation = SocketLocation + ForwardVector * SpawnDistance;

	//  配置子弹生成参数（设置Owner和Instigator，兼容UE原生逻辑）
	FActorSpawnParameters ActorSpawnParams;
	ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
	ActorSpawnParams.Owner = OwingCharacter; // 子弹的Owner设为玩家角色
	ActorSpawnParams.Instigator = Cast<APawn>(OwingCharacter); // Instigator设为玩家（APawn子类）

	// Spawn the projectile at the muzzle
	FTransform SpawnTransform(SocketRotation, SpawnLocation);
	ALFProjectile* SpawnedProjectile = GetWorld()->SpawnActor<ALFProjectile>(ProjectileClass, SpawnTransform, ActorSpawnParams);
	if (SpawnedProjectile)
	{
		//  调用子弹的SetOwnerActor方法，绑定发射者（玩家）
		SpawnedProjectile->SetOwnerActor(OwingCharacter);

		// 伤害计算逻辑
		//  获取玩家角色
		ALFPlayerCharacter* PlayerCharacter = Cast<ALFPlayerCharacter>(OwingCharacter);
		if (PlayerCharacter)
		{
			UPlayerStatsComponent* PlayerStatsComponent = PlayerCharacter->GetPlayerStatsComponent();
			if (PlayerStatsComponent)
			{
				// 获取伤害乘数
				const float DamageMultiplier = PlayerStatsComponent->GetDamageMultiplier();
				const float BaseDamage = SpawnedProjectile->BaseDamage;
				const float FinalDamage = BaseDamage * DamageMultiplier;
				//将最终伤害设置给子弹
				SpawnedProjectile->SetDamage(FinalDamage);

				UE_LOG(LogTemp, Warning, TEXT("Damage calculation: Base=%.2f, Multiplier=%.2f, Final=%.2f"), BaseDamage, DamageMultiplier,
				       FinalDamage);
			}
		}
		UE_LOG(LogTemp, Warning, TEXT("Dart Launcher: Successfully spawns bullets that are fired by:%s"), *OwingCharacter->GetName());
		// 射击成功后，启动冷却计时器。
		// 在计时器完成前，后续对 UseWeapon 的调用将被顶部的检查拦截。
		// UseCooldown 是从父类 AEquipableWeaponBaseActor 继承的属性。
		GetWorld()->GetTimerManager().SetTimer(FireCooldownTimerHandle, this, &ADartLauncher::OnFireCooldownFinished, UseCooldown, false);
	}
	else
	{
		UE_LOG(LogTemp, Error,
		       TEXT(
			       "Dart Launcher: Failed to spawn bullets! It could be that there is a collision in the location or a Blueprint misconfiguration."
		       ));
	}
}


void ADartLauncher::BindInputAction(const UInputAction* ActionToBind)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow,TEXT("Attempting to bind DartLauncher Use to character"));
	// Set up action bindings
	if (ALumenfallPlayerController* PlayerController = Cast<ALumenfallPlayerController>(OwingCharacter->GetController()))
	{
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			// Fire
			EnhancedInputComponent->BindAction(ActionToBind, ETriggerEvent::Triggered, this, &ADartLauncher::UseWeapon);
			EnhancedInputComponent->BindAction(ActionToBind, ETriggerEvent::Completed, this, &ADartLauncher::StopWeaponUse);
		}
	}
}

void ADartLauncher::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
