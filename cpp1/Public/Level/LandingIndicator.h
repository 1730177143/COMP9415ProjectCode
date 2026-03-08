// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LandingIndicator.generated.h"
class UDecalComponent;
UCLASS()
class CPP1_API ALandingIndicator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALandingIndicator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// 用于显示预警范围的贴花组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UDecalComponent> DecalComponent;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
