// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/EquipableWeaponBaseActor.h"
#include "Player/LFPlayerCharacter.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
AEquipableWeaponBaseActor::AEquipableWeaponBaseActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	// Create this weapon's mesh component
	WeaponMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	check(WeaponMeshComponent!=nullptr);

	
}

// Called when the game starts or when spawned
void AEquipableWeaponBaseActor::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AEquipableWeaponBaseActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void AEquipableWeaponBaseActor::UseWeapon()
{
}

void AEquipableWeaponBaseActor::BindInputAction(const UInputAction* ActionToBind)
{
}
