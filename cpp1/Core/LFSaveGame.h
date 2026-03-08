// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Data/PlayerPermanentStats.h"
#include "LFSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class CPP1_API ULFSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	// 保存的局外货币
	UPROPERTY(VisibleAnywhere, Category = "SaveData")
	int32 SavedMetaCurrency = 0;

	//保存的玩家永久属性。当SaveGame对象被序列化时，这个结构体也会被一并写入文件。
	UPROPERTY(VisibleAnywhere, Category = "SaveData")
	FPlayerPermanentStats SavedPlayerPermanentStats;
};
