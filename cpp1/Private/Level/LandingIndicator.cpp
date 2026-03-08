// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/LandingIndicator.h"

#include "Components/DecalComponent.h"

// Sets default values
ALandingIndicator::ALandingIndicator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	// 创建贴花组件并设为根组件
	DecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("DecalComponent"));
	RootComponent = DecalComponent;
}

// Called when the game starts or when spawned
void ALandingIndicator::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALandingIndicator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

