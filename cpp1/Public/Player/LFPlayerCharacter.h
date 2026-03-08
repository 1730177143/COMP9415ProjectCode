// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/HealthInterface.h"
#include "LFPlayerCharacter.generated.h"

class USphereComponent;
class UPlayerStatsComponent;
class ATeleportActor;
class UArmorComponent;
class UHealthComponent;
class ULFItemDefinition;
struct FInputActionValue;
class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class AEquipableWeaponBaseActor;
class ULFEquipableWeaponDefinition;
class UInventoryActorComponent;

UCLASS()
class CPP1_API ALFPlayerCharacter : public ACharacter, public IHealthInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALFPlayerCharacter();

private:
	/** 俯视角摄像机组件 - 用于渲染俯视视角画面 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCamera;

	/** 摄像机吊臂组件 - 控制摄像机与角色的距离和高度 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// 用于存储角色基础行走速度的变量
	float BaseWalkSpeed;

	// 当PlayerStatsComponent的移速乘数变化时调用的函数
	UFUNCTION()
	void OnMovementSpeedChanged(float NewMultiplier);

	// 存储所有重叠的可交互对象
	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TArray<TObjectPtr<AActor>> OverlappingInteractables;

	// 每帧更新最佳交互目标
	void UpdateBestInteractable();
	// 交互感知区
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
	TObjectPtr<USphereComponent> InteractionVolume;

	// 处理进入交互范围的函数
	UFUNCTION()
	void OnInteractionVolumeOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
										 int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	// 处理离开交互范围的函数
	UFUNCTION()
	void OnInteractionVolumeOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
									   int32 OtherBodyIndex);
	// 声明一个 UInputAction 类型的指针，用于存储移动输入动作。
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> UseWeaponAction;

	void Move(const FInputActionValue& Value);
	void UpdateCharacterRotationToMouse();

	UPROPERTY(EditAnywhere, Category="Input")
	TEnumAsByte<ECollisionChannel> MouseRaycastChannel = ECC_Visibility;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// The currently-equipped weapon
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapons")
	TObjectPtr<AEquipableWeaponBaseActor> EquippedWeapon;

	// The Definition of the currently-equipped weapon
	// 追踪当前装备的是哪个数据资产
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapons")
	TObjectPtr<ULFEquipableWeaponDefinition> EquippedWeaponDefinition;

	// Inventory Component
	UPROPERTY(VisibleAnywhere, Category="Components|Inventory")
	TObjectPtr<UInventoryActorComponent> InventoryActorComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components|Health")
	TObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components|Armor")
	TObjectPtr<UArmorComponent> ArmorComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Components|PlayerStats")
	TObjectPtr<UPlayerStatsComponent> PlayerStatsComponent;

	// Returns whether or not the player already owns this weapon
	UFUNCTION()
	bool IsWeaponAlreadyOwned(ULFEquipableWeaponDefinition* WeaponDefinition);

	// Attaches and equips a weapon to the player
	UFUNCTION()
	void AttachWeapon(ULFEquipableWeaponDefinition* WeaponDefinition);

	// Public function that other classes can call to attempt to give an item to the player
	UFUNCTION()
	void GiveItem(ULFItemDefinition* ItemDefinition);

	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float AxisX, float AxisY);

	void OnDamage_Implementation() override;
	void OnHeal_Implementation() override;
	void OnDeath_Implementation() override;

	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator,
	                         AActor* DamageCursor) override;

	//获取俯视角摄像机组件
	FORCEINLINE TObjectPtr<UCameraComponent> GetTopDownCamera() const { return TopDownCamera; }

	// 在蓝图中可动态修改吊臂属性
	FORCEINLINE TObjectPtr<USpringArmComponent> GetCameraBoom() const { return CameraBoom; }

	// 提供HealthComponent的公开访问
	FORCEINLINE TObjectPtr<UHealthComponent> GetHealthComponent() const { return HealthComponent; }
	// 提供ArmorComponent的公开访问
	FORCEINLINE TObjectPtr<UArmorComponent> GetArmorComponent() const { return ArmorComponent; }

	FORCEINLINE TObjectPtr<UInventoryActorComponent> GetInventoryActorComponent() const { return InventoryActorComponent; }

	FORCEINLINE TObjectPtr<UPlayerStatsComponent> GetPlayerStatsComponent() const { return PlayerStatsComponent; }
};
