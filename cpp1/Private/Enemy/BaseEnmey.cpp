// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/BaseEnmey.h"

#include "AIController.h"
#include "Component/ArmorComponent.h"
#include "Component/HealthComponent.h"
#include "Component/LFAIPerceptionComponent.h"
#include "Components/CapsuleComponent.h"
#include "Core/LFGameInstance.h"
#include "Core/LFGameStateBase.h"
#include "HUD/BaseEnemyDashboardWidget.h"
#include "HUD/LFHUD.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Particles/ParticleSystem.h"

// Sets default values
ABaseEnmey::ABaseEnmey()
{
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	ArmorComponent = CreateDefaultSubobject<UArmorComponent>(TEXT("ArmorComponent"));
	LFAIPerceptionComponent = CreateDefaultSubobject<ULFAIPerceptionComponent>(TEXT("LFAIPerceptionComponent"));

	//  AI敌人基础配置（移动相关）
	PrimaryActorTick.bCanEverTick = true;
	// 启用AI控制器（敌人需要AI控制移动）
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}


// Called when the game starts or when spawned
void ABaseEnmey::BeginPlay()
{
	Super::BeginPlay();
	const FName EnemyTag = TEXT("Enemy");
	// 先判断是否已有标签，避免重复添加（比如敌人重生时）
	if (!this->ActorHasTag(EnemyTag))
	{
		this->Tags.Add(EnemyTag); // 给当前敌人添加 "Enemy" 标签
		UE_LOG(LogTemp, Warning, TEXT("Enemy [%s] automatically adds Enemy tag"), *this->GetName());
	}

	// 敌人生成后，广播“生成”事件（通知GameState计数+1）
	ALFGameStateBase::OnEnemySpawned.Broadcast(this);

	// 绑定感知组件的委托：感知结果变化时，触发基类的OnPerceptionUpdated
	if (LFAIPerceptionComponent)
	{
		LFAIPerceptionComponent->OnPlayerPerceived.AddDynamic(this, &ABaseEnmey::OnPerceptionUpdated);
		UE_LOG(LogTemp, Warning, TEXT("Enemy [%s]: Successfully bound LFAIPerceptionComponent delegate"), *this->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy [%s]: LFAIPerceptionComponent is empty, unable to bind delegation"), *this->GetName());
	}

	// 初始化护甲为最大值
	if (ArmorComponent)
	{
		ArmorComponent->SetArmor(ArmorComponent->GetMaxArmor());
	}
	CreateEnemyHealthWidget();
}

void ABaseEnmey::CreateEnemyHealthWidget()
{
	// 获取本地玩家控制器
	APlayerController* LocalPlayerPC = UGameplayStatics::GetPlayerController(this, 0);
	if (!LocalPlayerPC)
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy [%s]: No local player controller found, unable to create a health bar"), *GetName());
		return;
	}

	// 获取玩家的LFHUD
	ALFHUD* PlayerHUD = Cast<ALFHUD>(LocalPlayerPC->GetHUD());
	if (!PlayerHUD || !PlayerHUD->EnemyHealthWidgetClass)
	{
		UE_LOG(LogTemp, Error,
		       TEXT(
			       "Enemy [%s]: LFHUD does not have EnemyHealthWidgetClass configured, please specify the health bar blueprint in the editor"
		       ), *GetName());
		return;
	}

	// 创建血条Widget
	EnemyHealthWidget = CreateWidget<UBaseEnemyDashboardWidget>(LocalPlayerPC, PlayerHUD->EnemyHealthWidgetClass);
	if (!EnemyHealthWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy [%s]: Failed to create a health bar widget"), *GetName());
		return;
	}

	// Widget内部绑定
	EnemyHealthWidget->BindToEnemy(this);
	// 将血条添加到视口
	EnemyHealthWidget->AddToViewport();

	UE_LOG(LogTemp, Warning, TEXT("Enemy [%s]: Successfully created a health bar widget"), *GetName());
}

// Called every frame
void ABaseEnmey::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseEnmey::OnDamage_Implementation()
{
	IHealthInterface::OnDamage_Implementation();
}

void ABaseEnmey::OnHeal_Implementation()
{
	IHealthInterface::OnHeal_Implementation();
}

void ABaseEnmey::OnDeath_Implementation()
{
	IHealthInterface::OnDeath_Implementation();

	// 敌人死亡后，广播“死亡”事件（通知GameState计数-1）
	ALFGameStateBase::OnEnemyDied.Broadcast(this);

	// 停止AI移动和焦点
	AAIController* EnemyAIC = Cast<AAIController>(GetController());
	if (EnemyAIC)
	{
		EnemyAIC->StopMovement();
		EnemyAIC->ClearFocus(EAIFocusPriority::Gameplay);
		EnemyAIC->UnPossess(); // 解除AI控制
	}
	// 关闭碰撞（避免阻挡玩家/其他物体）
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// -------------------------- 2. 播放死亡特效（核心） --------------------------
	if (DeathEffectTemplate.IsValid())
	{
		// 同步加载特效模板（确保播放时特效已加载）
		UParticleSystem* LoadedEffect = DeathEffectTemplate.LoadSynchronous();
		if (LoadedEffect)
		{
			// 在敌人当前位置播放特效（旋转和敌人一致）
			UGameplayStatics::SpawnEmitterAtLocation(
				GetWorld(),
				LoadedEffect,
				GetActorTransform(),
				true // 特效播放完后自动销毁
			);
			UE_LOG(LogTemp, Log, TEXT("Enemies [%s] play death effects"), *GetName());
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Enemy [%s]: Death effect failed to load!"), *GetName());
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy [%s]: No death effect template configured"), *GetName());
	}

	// -------------------------- 3. 延迟销毁敌人（等特效播完） --------------------------
	GetWorldTimerManager().SetTimer(
		DeathDestroyTimerHandle,
		this,
		&ABaseEnmey::DestroyEnemyAfterEffect,
		DestroyDelayAfterEffect,
		false // 只执行一次
	);

	// 获取全局GameInstance
	ULFGameInstance* GameInstance = Cast<ULFGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (GameInstance)
	{
		GameInstance->AddKilledEnemies(1); // 杀敌数+1（触发UI更新）
		UE_LOG(LogTemp, Log, TEXT("Enemy [%s] dies, current number of enemies killed: %d"), *GetName(), GameInstance->KilledEnemies);
	}
	else
	{
		UE_LOG(LogTemp, Error,
		       TEXT("Enemy [%s] Death: LFGameInstance cannot be found, and the number of enemies killed cannot be increased"), *GetName());
	}

	// 检查拾取物类是否有效（避免空指针）
	if (!CurrencyPickupClass)
	{
		UE_LOG(LogTemp, Error, TEXT("Enemy [%s] Death: CurrencyPickupClass is not configured and cannot generate currency pickups"),
		       *GetName());
		return;
	}

	// 循环生成指定数量的货币拾取物（默认1个，可在编辑器调整）
	for (int32 i = 0; i < DropCurrencyCount; i++)
	{
		// 生成位置：敌人死亡位置 + 配置偏移 + 微小随机偏移（避免多个拾取物重叠）
		FVector SpawnLocation = GetActorLocation() + DropOffset;
		// 添加小范围随机偏移（如X/Y轴±20单位）
		SpawnLocation.X += UKismetMathLibrary::RandomFloatInRange(-20, 20);
		SpawnLocation.Y += UKismetMathLibrary::RandomFloatInRange(-20, 20);

		// 生成拾取物实例
		APickupBaseActor* CurrencyPickup = GetWorld()->SpawnActor<APickupBaseActor>(
			CurrencyPickupClass,
			SpawnLocation,
			GetActorRotation() // 拾取物旋转和敌人一致
		);

		if (CurrencyPickup)
		{
			// 设置局内货币的PickupNameID（固定为pickup_001）
			CurrencyPickup->PickupNameID = TEXT("pickup_001");

			//  设置PickupDataTable（项目中数据表的实际路径）
			CurrencyPickup->PickupDataTable = TSoftObjectPtr<UDataTable>(
				FSoftObjectPath(TEXT("/Script/Engine.DataTable'/Game/_Game/Data/DT_Pickup.DT_Pickup'")) 
			);

			//  初始化拾取物
			CurrencyPickup->InitializePickUp();

			UE_LOG(LogTemp, Log, TEXT("Enemy [%s] Spawn Currency Pickup: %s, Location:%s"),
			       *GetName(),
			       *CurrencyPickup->GetName(),
			       *SpawnLocation.ToString());
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Enemy [%s] failed to generate currency pickups!"), *GetName());
		}
	}

	// 销毁血条Widget
	if (EnemyHealthWidget)
	{
		EnemyHealthWidget->RemoveFromParent(); // 从视口移除
		EnemyHealthWidget = nullptr; // 置空，避免野指针
		UE_LOG(LogTemp, Warning, TEXT("Enemy [%s]: Die, destroy the health bar widget"), *GetName());
	}
}

float ABaseEnmey::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCursor)
{
	UE_LOG(LogTemp, Warning, TEXT("ABaseEnmey::TakeDamage"))
	// 调用父类TakeDamage，保留引擎原生逻辑（如击退）
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCursor);

	// 护甲处理伤害（减伤+消耗护甲）
	float DamageToHealth = ActualDamage;
	if (ArmorComponent)
	{
		DamageToHealth = ArmorComponent->ProcessIncomingDamage(ActualDamage);
	}

	// 剩余伤害扣血（触发接口OnDamage/OnDeath）
	if (HealthComponent && DamageToHealth > 0.f)
	{
		HealthComponent->LoseHealth(DamageToHealth);
	}

	// 返回最终扣血值
	return DamageToHealth;
}

void ABaseEnmey::OnPerceptionUpdated(bool bIsPerceived, float DistanceToPlayer)
{

	OnEnemyPerceivePlayer.Broadcast(bIsPerceived, DistanceToPlayer);

}

void ABaseEnmey::DestroyEnemyAfterEffect()
{
	// 彻底销毁敌人
	Destroy();
	UE_LOG(LogTemp, Log, TEXT("The enemy [%s] effect has been played and destroyed"), *GetName());
}
