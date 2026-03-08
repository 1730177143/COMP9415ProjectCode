// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "GameFramework/Actor.h"
#include "EquipableWeaponBaseActor.generated.h"


class UInputMappingContext;
class ALFPlayerCharacter;
class UInputAction;

UCLASS(BlueprintType, Blueprintable)
class CPP1_API AEquipableWeaponBaseActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEquipableWeaponBaseActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	// Third Person animations
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon | Anim")
	TSubclassOf<UAnimInstance> ThirdPersonWeaponAnimClass;
	// 作为备用，存储动画蓝图引用
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon | Anim", meta=(AllowedClasses="AnimBlueprint"))
	TSoftClassPtr<UAnimInstance> ThirdPersonWeaponAnimSoftClass;
	// Weapon Skeletal Mesh
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon | Mesh")
	TObjectPtr<USkeletalMeshComponent> WeaponMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon | OwingCharactr")
	TObjectPtr<ALFPlayerCharacter> OwingCharacter;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon | InputMappingContext")
	TObjectPtr<UInputMappingContext> WeaponMappingContext;

	UPROPERTY(EditAnywhere, Category="Weapon | UseCooldown")
	float UseCooldown;
	// Use the weapon
	UFUNCTION(BlueprintCallable, Category="Weapon")
	virtual void UseWeapon();
	// Binds the Use function to the owning character
	UFUNCTION()
	virtual void BindInputAction(const UInputAction* ActionToBind);
};
