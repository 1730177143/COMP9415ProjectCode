// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/LFPlayerCharacter.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Component/ArmorComponent.h"
#include "Component/HealthComponent.h"
#include "Component/PlayerStatsComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Core/LFGameInstance.h"
#include "Core/LumenfallPlayerController.h"
#include "Data/EquipableWeaponBaseActor.h"
#include "Data/InventoryActorComponent.h"
#include "Data/LFEquipableWeaponDefinition.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Interface/InteractableInterface.h"


// Sets default values
ALFPlayerCharacter::ALFPlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	TObjectPtr<UCharacterMovementComponent> CharacterMovementComponent = GetCharacterMovement();
	CharacterMovementComponent->bOrientRotationToMovement = false;
	CharacterMovementComponent->RotationRate = FRotator(0.f, 640.f, 0.f);
	CharacterMovementComponent->bConstrainToPlane = true;
	CharacterMovementComponent->bSnapToPlaneAtStart = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("PlayerCameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 2000.f;
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->SetRelativeRotation(FRotator(-50.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;
	TopDownCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCamera->bUsePawnControlRotation = false;
	TopDownCamera->SetFieldOfView(55.f);

	// Create an inventory component for the owning player
	InventoryActorComponent = CreateDefaultSubobject<UInventoryActorComponent>(TEXT("InventoryComponent"));
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	ArmorComponent = CreateDefaultSubobject<UArmorComponent>(TEXT("ArmorComponent"));
	PlayerStatsComponent = CreateDefaultSubobject<UPlayerStatsComponent>(TEXT("PlayerStatsComponent"));

	InteractionVolume = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionVolume"));
	InteractionVolume->SetupAttachment(RootComponent);
	InteractionVolume->SetSphereRadius(200.f);
	InteractionVolume->SetCollisionProfileName(TEXT("Trigger"));

	InteractionVolume->OnComponentBeginOverlap.AddDynamic(this, &ALFPlayerCharacter::OnInteractionVolumeOverlapBegin);
	InteractionVolume->OnComponentEndOverlap.AddDynamic(this, &ALFPlayerCharacter::OnInteractionVolumeOverlapEnd);
}

// Called when the game starts or when spawned
void ALFPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// 在游戏开始时，获取并存储基础行走速度
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		BaseWalkSpeed = MoveComp->MaxWalkSpeed;
	}

	// 将我们的处理函数绑定到PlayerStatsComponent的委托上
	if (PlayerStatsComponent)
	{
		PlayerStatsComponent->OnMovementSpeedMultiplierChanged.AddDynamic(this, &ALFPlayerCharacter::OnMovementSpeedChanged);
	}
	// 从GameInstance加载玩家状态 
	UGameInstance* GameInstance = GetGameInstance();
	if (ULFGameInstance* LFGameInstance = Cast<ULFGameInstance>(GameInstance))
	{
		LFGameInstance->LoadPlayerStateFromInstance(this);
	}
}

void ALFPlayerCharacter::OnMovementSpeedChanged(float NewMultiplier)
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		// 根据基础速度和新的乘数，计算并设置新的最大行走速度
		MoveComp->MaxWalkSpeed = BaseWalkSpeed * NewMultiplier;
	}
}

void ALFPlayerCharacter::UpdateBestInteractable()
{
	ALumenfallPlayerController* PlayerController = Cast<ALumenfallPlayerController>(GetController());
	if (!PlayerController)
	{
		return;
	}
	AActor* BestInteractable = nullptr;
	float MinDistanceSq = FLT_MAX;

	// 清理数组中的无效对象
	OverlappingInteractables.RemoveAll([](const TObjectPtr<AActor>& Actor)
	{
		return !IsValid(Actor.Get());
	});

	FVector MyLocation = GetActorLocation();

	// 遍历所有重叠的actor
	for (const auto& InteractableActor : OverlappingInteractables)
	{
		// 检查该对象当前是否可以交互
		if (IInteractableInterface::Execute_CanInteract(InteractableActor.Get(), this))
		{
			float DistanceSq = FVector::DistSquared(MyLocation, InteractableActor->GetActorLocation());
			if (DistanceSq < MinDistanceSq)
			{
				MinDistanceSq = DistanceSq;
				BestInteractable = InteractableActor.Get();
			}
		}
	}

	PlayerController->SetCurrentInteractable(BestInteractable);
}

void ALFPlayerCharacter::OnInteractionVolumeOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                                         UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                                         const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("OnInteractionVolumeOverlapEnd: %s"), *OtherActor->GetName());
	// 检查Actor是否实现了交互接口
	if (OtherActor && OtherActor->Implements<UInteractableInterface>())
	{
		// 添加到列表，不在此处做CanInteract检查，因为状态可能后续改变
		OverlappingInteractables.AddUnique(OtherActor);
	}
}

void ALFPlayerCharacter::OnInteractionVolumeOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// 无论如何都从列表中移除
	OverlappingInteractables.Remove(OtherActor);
	// 立即更新最佳交互目标，以确保UI及时更新
	UpdateBestInteractable();
}

void ALFPlayerCharacter::Move(const FInputActionValue& Value)
{
	// UE_LOG(LogTemp, Warning, TEXT("ALFPlayerCharacter::Move"));
	FVector2D MovementVector = Value.Get<FVector2D>();

	DoMove(MovementVector.X, MovementVector.Y);
}

void ALFPlayerCharacter::UpdateCharacterRotationToMouse()
{
	//  安全检查：确保有玩家控制器、摄像机
	APlayerController* PlayerPC = Cast<APlayerController>(GetController());
	if (!PlayerPC || !TopDownCamera)
		return;

	//  获取鼠标屏幕坐标（像素位置）
	FVector2D MouseScreenPos;
	if (!PlayerPC->GetMousePosition(MouseScreenPos.X, MouseScreenPos.Y))
		return;

	// 计算射线的“起点”和“方向”
	// 起点：摄像机位置（确保射线从镜头出发）
	FVector RayStart = TopDownCamera->GetComponentLocation();
	// 方向：从摄像机指向鼠标屏幕位置（通过 Deproject 计算）
	FVector RayDirection;
	if (!PlayerPC->DeprojectScreenPositionToWorld(
		MouseScreenPos.X,
		MouseScreenPos.Y,
		RayStart, 
		RayDirection 
	))
		return;

	// 配置射线检测参数（忽略自身，避免射线命中角色自己）
	FCollisionQueryParams RaycastParams;
	RaycastParams.AddIgnoredActor(this); // 忽略当前角色
	RaycastParams.bTraceComplex = false; // 不检测复杂碰撞（优化性能，俯视角足够用）
	RaycastParams.bReturnPhysicalMaterial = false; // 不需要返回物理材质

	// 执行射线检测（从摄像机向鼠标方向发射射线）
	FHitResult RaycastHit;
	// 射线长度：根据俯视角摄像机距离设置
	float RayLength = 2000.f;
	FVector RayEnd = RayStart + RayDirection * RayLength;

	// 执行射线检测：只检测指定的碰撞通道（如地面、场景）
	bool bRaycastSuccess = GetWorld()->LineTraceSingleByChannel(
		RaycastHit,
		RayStart,
		RayEnd,
		MouseRaycastChannel, 
		RaycastParams
	);

	// 处理射线检测结果，确定鼠标指向位置
	FVector TargetMousePos;
	if (bRaycastSuccess)
	{
		// 射线命中物体：用碰撞点作为鼠标指向位置
		TargetMousePos = RaycastHit.ImpactPoint;
	}
	else
	{
		// 射线未命中（比如鼠标指向天空）： fallback 到“射线终点”（避免角色朝向异常）
		TargetMousePos = RayEnd;
		// 俯视角优化：强制Z轴与角色一致，避免朝向天空/地下
		TargetMousePos.Z = GetActorLocation().Z;
	}

	// 计算角色朝向（与之前逻辑一致，用鼠标指向位置）
	FVector CharacterLocation = GetActorLocation();
	FVector DirectionToMouse = (TargetMousePos - CharacterLocation).GetSafeNormal2D();
	if (DirectionToMouse.IsZero())
		return;

	// 只旋转Yaw（左右），Pitch/Roll保持0（俯视角角色不倾斜）
	FRotator DesiredRotation = DirectionToMouse.Rotation();
	DesiredRotation.Pitch = 0.f;
	DesiredRotation.Roll = 0.f;

	// 平滑旋转（调整速度参数控制流畅度）
	FRotator SmoothRotation = FMath::RInterpTo(
		GetActorRotation(),
		DesiredRotation,
		GetWorld()->GetDeltaSeconds(),
		12.f // 旋转速度：数值越大，转向越快
	);
	SetActorRotation(SmoothRotation);
}

// Called every frame
void ALFPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateCharacterRotationToMouse();
	UpdateBestInteractable(); // 每帧检查最佳交互对象
}

// Called to bind functionality to input
void ALFPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALFPlayerCharacter::Move);
	}
}

bool ALFPlayerCharacter::IsWeaponAlreadyOwned(ULFEquipableWeaponDefinition* WeaponDefinition)
{
	for (ULFEquipableWeaponDefinition* InventoryItem : InventoryActorComponent->WeaponInventory)
	{
		if (WeaponDefinition->ID == InventoryItem->ID)
		{
			return true;
		}
	}
	return false;
}

void ALFPlayerCharacter::AttachWeapon(ULFEquipableWeaponDefinition* WeaponDefinition)
{
	//  确保 WeaponDefinition 有效且武器资产已定义
	if (!IsValid(WeaponDefinition) || !WeaponDefinition->WeaponAsset.Get())
	{
		UE_LOG(LogTemp, Error, TEXT("AttachWeapon: Invalid WeaponDefinition or WeaponAsset for ID: %s"),
		       IsValid(WeaponDefinition) ? *WeaponDefinition->ID.ToString() : TEXT("Unknown"));
		return; // 无效定义，直接返回，避免崩溃
	}
	// Only equip this weapon if it isn't already owned
	if (!IsWeaponAlreadyOwned(WeaponDefinition))
	{
		// Spawn a new instance of the weapon to equip
		AEquipableWeaponBaseActor* WeaponToEquip = GetWorld()->SpawnActor<AEquipableWeaponBaseActor>(
			WeaponDefinition->WeaponAsset, this->GetActorTransform());

		//  检查武器是否成功生成
		if (!WeaponToEquip)
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to spawn weapon for WeaponDefinition %s"), *WeaponDefinition->GetName());
			return;
		}
		//  确保角色网格组件有效
		USkeletalMeshComponent* CharacterMesh = GetMesh();
		if (!IsValid(CharacterMesh))
		{
			UE_LOG(LogTemp, Error, TEXT("AttachWeapon: Character mesh is invalid for %s."), *GetName());
			WeaponToEquip->Destroy(); // 销毁未能附着的武器
			return; // 角色网格无效，返回
		}
		// Attach the weapon to the Third Person Character
		FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);

		// Attach the weapon to this character, and then the right hand of their third-person mesh
		WeaponToEquip->AttachToActor(this, AttachmentRules);
		WeaponToEquip->AttachToComponent(GetMesh(), AttachmentRules, FName(TEXT("HandWeapon_R")));

		WeaponToEquip->OwingCharacter = this;

		// Add the tool to this character's inventory
		InventoryActorComponent->WeaponInventory.Add(WeaponDefinition);
		
		
		//  确保 ThirdPersonWeaponAnim 有效
		// if (WeaponToEquip->ThirdPersonWeaponAnimClass && WeaponToEquip->ThirdPersonWeaponAnimClass->GeneratedClass)
		// {
		// 	// Set the animations on the character's meshes.
		// 	GetMesh()->SetAnimInstanceClass(WeaponToEquip->ThirdPersonWeaponAnimClass->GeneratedClass);
		// }
		// else
		// {
		// 	UE_LOG(LogTemp, Warning, TEXT("AttachWeapon: ThirdPersonWeaponAnim is invalid for spawned weapon %s."),
		// 	       *WeaponToEquip->GetName());
		// }
		USkeletalMeshComponent* PlayerMesh = GetMesh();
		// 改进的动画设置 - 处理多种动画类型
		if (WeaponToEquip->ThirdPersonWeaponAnimClass)
		{
			// 直接使用设置的动画类
			PlayerMesh->SetAnimInstanceClass(WeaponToEquip->ThirdPersonWeaponAnimClass);
			UE_LOG(LogTemp, Log, TEXT("Successfully set animation class for weapon: %s"), *WeaponToEquip->GetName());
		}
		else if (WeaponToEquip->ThirdPersonWeaponAnimSoftClass)
		{
			// 尝试从软引用加载
			TSubclassOf<UAnimInstance> LoadedAnimClass = WeaponToEquip->ThirdPersonWeaponAnimSoftClass.Get();
			if (LoadedAnimClass)
			{
				PlayerMesh->SetAnimInstanceClass(LoadedAnimClass);
				UE_LOG(LogTemp, Log, TEXT("Successfully set animation class from soft reference for weapon: %s"), *WeaponToEquip->GetName());
			}
			else
			{
				// 尝试同步加载
				LoadedAnimClass = WeaponToEquip->ThirdPersonWeaponAnimSoftClass.LoadSynchronous();
				if (LoadedAnimClass)
				{
					PlayerMesh->SetAnimInstanceClass(LoadedAnimClass);
					UE_LOG(LogTemp, Log, TEXT("Successfully loaded and set animation class for weapon: %s"), *WeaponToEquip->GetName());
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Failed to load animation class from soft reference for weapon: %s"), *WeaponToEquip->GetName());
				}
			}
		}
		else
		{
			// 没有找到有效的动画设置，尝试从武器组件获取网格的动画蓝图
			// 检查武器本身的网格组件是否有动画类
			if (WeaponToEquip->WeaponMeshComponent && WeaponToEquip->WeaponMeshComponent->GetAnimClass())
			{
				PlayerMesh->SetAnimInstanceClass(WeaponToEquip->WeaponMeshComponent->GetAnimClass());
				UE_LOG(LogTemp, Log, TEXT("Set player animation from weapon mesh component for weapon: %s"), *WeaponToEquip->GetName());
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("No valid animation class found for weapon: %s. Using default character animation."), *WeaponToEquip->GetName());
			}
		}
		
		// 同时设置 Actor 和 Definition
		EquippedWeapon = WeaponToEquip;
		EquippedWeaponDefinition = WeaponDefinition; 

		// Get the player controller for this character
		if (ALumenfallPlayerController* PlayerController = Cast<ALumenfallPlayerController>(GetController()))
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
				PlayerController->GetLocalPlayer()))
			{
				Subsystem->AddMappingContext(WeaponToEquip->WeaponMappingContext, 1);
			}
			WeaponToEquip->BindInputAction(UseWeaponAction);
		}
	}
}

void ALFPlayerCharacter::GiveItem(ULFItemDefinition* ItemDefinition)
{
	// Case based on the type of the item
	switch (ItemDefinition->ItemType)
	{
	case ELFItemType::Weapon:
		{
			// If the item is a weapon, attempt to cast and attach it to the character
			ULFEquipableWeaponDefinition* WeaponDefinition = Cast<ULFEquipableWeaponDefinition>(ItemDefinition);
			if (WeaponDefinition != nullptr)
			{
				AttachWeapon(WeaponDefinition);
			}
			else
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red,TEXT("Cast to Weapon failed"));
			}
			break;
		}
	case ELFItemType::Consumable:
		{
			// TODO
			// Not yet implemented

			if (HealthComponent != nullptr)
			{
				HealthComponent->HealHealth(20.f);
			}
			break;
		}
	case ELFItemType::Currency:
		{
			// TODO
			ULFGameInstance* GameInstance = GetWorld()->GetGameInstance<ULFGameInstance>();
			if (GameInstance)
			{
				GameInstance->AddInGameCurrency(5); // 增加局内货币（如拾取5个）
				UE_LOG(LogTemp, Log, TEXT("Pick up in-house currency, currently accumulated:%d"), GameInstance->InGameCurrency);
			}
			break;
		}
	case ELFItemType::MetaCurrency:
		{
			// TODO
			break;
		}
	default:
		{
			break;
		}
	}
}

void ALFPlayerCharacter::DoMove(float AxisX, float AxisY)
{
	// UE_LOG(LogTemp, Warning, TEXT("ALFPlayerCharacter::DoMove"));
	if (GetController())
	{
		FRotator CameraRot = GetController()->GetControlRotation();
		CameraRot.Pitch = 0.0f;
		CameraRot.Roll = 0.0f;
		FVector CameraForward = FRotationMatrix(CameraRot).GetScaledAxis(EAxis::X);
		FVector CameraRight = FRotationMatrix(CameraRot).GetScaledAxis(EAxis::Y);
		CameraForward.Z = 0.0f;
		CameraRight.Z = 0.0f;
		CameraForward.Normalize();
		CameraRight.Normalize();
		FVector MovementDirection = (CameraForward * AxisX) + (CameraRight * AxisY);
		AddMovementInput(MovementDirection, 1.f);
	}
}


void ALFPlayerCharacter::OnDamage_Implementation()
{
	IHealthInterface::OnDamage_Implementation();
}

void ALFPlayerCharacter::OnHeal_Implementation()
{
	IHealthInterface::OnHeal_Implementation();
}

void ALFPlayerCharacter::OnDeath_Implementation()
{
	IHealthInterface::OnDeath_Implementation();

	ULFGameInstance* GameInstance = GetWorld()->GetGameInstance<ULFGameInstance>();
	if (GameInstance)
	{
		GameInstance->EndCurrentRun(false); // 失败结算，清空局内货币
	}
}

float ALFPlayerCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator,
                                     AActor* DamageCursor)
{
	//  调用父类TakeDamage，保留原生逻辑
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCursor);

	//  让护甲处理伤害（用原生伤害值计算，而非传入的DamageAmount）
	float DamageToHealth = ActualDamage;
	if (ArmorComponent != nullptr)
	{
		DamageToHealth = ArmorComponent->ProcessIncomingDamage(ActualDamage);
	}

	//  剩余伤害扣血（仅当有伤害且组件有效时）
	if (HealthComponent != nullptr && DamageToHealth > 0.f)
	{
		HealthComponent->LoseHealth(DamageToHealth);
	}

	return DamageToHealth;
}
