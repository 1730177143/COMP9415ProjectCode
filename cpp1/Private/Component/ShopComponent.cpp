// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/ShopComponent.h"

#include "Component/ArmorComponent.h"
#include "Component/HealthComponent.h"
#include "Component/PlayerStatsComponent.h"
#include "Core/LFGameInstance.h"
#include "Data/UpgradeItem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Player/LFPlayerCharacter.h"

// Sets default values for this component's properties
UShopComponent::UShopComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UShopComponent::BeginPlay()
{
	Super::BeginPlay();
	GameInstance = GetWorld() ? GetWorld()->GetGameInstance<ULFGameInstance>() : nullptr;

	InitializeShopInventory();
}


// Called every frame
void UShopComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UShopComponent::PurchaseUpgrade(APlayerController* PurchasingPlayer, UUpgradeItem* UpgradeItem)
{
	// 检查物品和游戏实例是否有效
	if (!PurchasingPlayer || !UpgradeItem || !GameInstance)
	{
		OnPurchaseResult.Broadcast(false, FText::FromString("Purchase failed: Invalid item or game instance."));
		return false;
	}

	// 检查玩家货币是否足够
	if (GameInstance->GetInGameCurrency() >= UpgradeItem->GetItemPrice())
	{
		// 获取玩家角色
		ALFPlayerCharacter* PlayerCharacter = Cast<ALFPlayerCharacter>(PurchasingPlayer->GetPawn());
		if (!PlayerCharacter)
		{
			OnPurchaseResult.Broadcast(false, FText::FromString("Purchase failed: unable to find player character."));
			return false;
		}
		//  应用升级效果
		bool bAppliedUpgrade = ApplyUpgradeToCharacter(PlayerCharacter, UpgradeItem);
		if (bAppliedUpgrade)
		{
			// 扣除货币
			GameInstance->SetInGameCurrency(GameInstance->GetInGameCurrency() - UpgradeItem->GetItemPrice());

			OnPurchaseResult.Broadcast(true, FText::FromString("Purchase successful!"));
			//如果是一次性购买，可以从商店移除该物品
			// UpgradeItemsArray.Remove(UpgradeItem);

			return true;
		}
		else
		{
			OnPurchaseResult.Broadcast(false, FText::FromString("Purchase failed: unable to apply upgrade."));
			return false;
		}
	}
	else
	{
		OnPurchaseResult.Broadcast(false, FText::FromString("Currency shortage."));
		return false;
	}
}

/**
 * @brief 将升级效果应用到玩家角色上
 * @param PlayerCharacter 玩家角色指针
 * @param UpgradeItem 要应用的升级项目
 * @return 是否成功应用
 */
bool UShopComponent::ApplyUpgradeToCharacter(ALFPlayerCharacter* PlayerCharacter, UUpgradeItem* UpgradeItem)
{
	if (!PlayerCharacter || !UpgradeItem)
	{
		return false;
	}
	EUpgradeType UpgradeType = UpgradeItem->GetUpgradeType();
	float UpgradeValue = UpgradeItem->GetUpgradeValue();
	switch (UpgradeType)
	{
	case EUpgradeType::Health:
		{
			UHealthComponent* HealthComponent = PlayerCharacter->GetHealthComponent();
			if (HealthComponent)
			{
				HealthComponent->UpgradeMaxHealth(UpgradeValue);
				return true;
			}
			break;
		}
	case EUpgradeType::Armor:
		{
			UArmorComponent* ArmComponent = PlayerCharacter->GetArmorComponent();
			if (ArmComponent)
			{
				ArmComponent->UpgradeMaxArmor(UpgradeValue);
			}
			break;
		}
	case EUpgradeType::MovementSpeed:
		{
			UPlayerStatsComponent* PlayerStatsComponent = PlayerCharacter->GetPlayerStatsComponent();
			if (PlayerStatsComponent)
			{
				PlayerStatsComponent->UpdateMovementSpeedMultiplier(UpgradeValue);
				return true;
			}
			break;
		}
	case EUpgradeType::Damage:
		{
			UPlayerStatsComponent* PlayerStatsComponent = PlayerCharacter->GetPlayerStatsComponent();
			if (PlayerStatsComponent)
			{
				PlayerStatsComponent->UpdateDamageMultiplier(UpgradeValue);
				return true;
			}
			break;
		}
	default:
		{
			return false;
		}
	}
	return false;
}


TArray<UUpgradeItem*> UShopComponent::GetAvailableUpgrades() const
{
	return UpgradeItemsArray;
}

void UShopComponent::InitializeShopInventory()
{
	for (TSubclassOf<UUpgradeItem> UpgradeClass : AvailableUpgradeClasses)
	{
		if (UpgradeClass)
		{
			UUpgradeItem* UpgradeItem = NewObject<UUpgradeItem>(this, UpgradeClass);
			UpgradeItemsArray.Add(UpgradeItem);
		}
	}
}
