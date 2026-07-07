// Fill out your copyright notice in the Description page of Project Settings.
#include "GameState/FSPGameState.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h" 
#include "Characters/FSPPlayerController.h"
#include "AttributeComponent/AttributeComponent.h"
#include "Characters/NPC/Guest.h"
#include "GameFramework/PlayerController.h"
#include "Blueprint/UserWidget.h"
AFSPGameState::AFSPGameState()
{
	PrimaryActorTick.bCanEverTick = false;
}
void AFSPGameState::BeginPlay()
{
	Super::BeginPlay();
	//每日时间循环
	GetWorldTimerManager().SetTimer(DayTimerHandle, this, &AFSPGameState::AdvanceDay, DayDuration, true);
	SpawnDailyGuests();
}
void AFSPGameState::AdvanceDay()
{
	CheckDailyGoal();
	if (ConsecutiveFailures >= 3) return;
	// 发钱
	RewardPlayer();
	// 触发日结委托
	// 新一天
	CurrentDay++;
	OnDayEnd.Broadcast(CurrentDay,TargetGold);
	GuestsCompletedToday = 0;
	OnDayCycleUpdated.Broadcast(GuestsCompletedToday);
	SpawnDailyGuests();
}
void AFSPGameState::NotifyGuestCompleted()
{
	GuestsCompletedToday++;
	//刷新客人
	OnDayCycleUpdated.Broadcast(GuestsCompletedToday);
}
void AFSPGameState::RewardPlayer()
{
	APlayerController* PC = GetMainPlayerController();
	if (!PC) return;
	AFSPPlayerController* FSPPC = Cast<AFSPPlayerController>(PC);
	UAttributeComponent* AttrComp = FSPPC->FindComponentByClass<UAttributeComponent>();
	if (FSPPC && AttrComp)
	{
		const int32 GoldPerGuest = 30;
		int32 TotalGold = GuestsCompletedToday * GoldPerGuest;
		AttrComp->AddGold(TotalGold);
	}
}

void AFSPGameState::CheckDailyGoal()
{
	AFSPPlayerController* FSPPC = Cast<AFSPPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	if (!FSPPC) return;
 
	UAttributeComponent* AttrComp = FSPPC->FindComponentByClass<UAttributeComponent>();
	if (AttrComp)
	{
		// 检查玩家当前金币
		if (AttrComp->GetCurrentGold() >= TargetGold)
		{
			ConsecutiveFailures = 0;
			TargetGold += 150; 
		}
		else
		{
			ConsecutiveFailures++;
		}
	}
 
	// 检查是否触发游戏结束
	if (ConsecutiveFailures >= 3)
	{
		TriggerGameOver();
	}
}

void AFSPGameState::TriggerGameOver()
{
	//暂停游戏
	UGameplayStatics::SetGamePaused(GetWorld(), true);
	//显示鼠标
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC)
	{
		PC->bShowMouseCursor = true;
		FInputModeUIOnly InputMode;
		PC->SetInputMode(InputMode);
	}
	//创建并显示结束菜单
	if (GameOverWidgetClass)
	{
		UUserWidget* GameOverWidget = CreateWidget<UUserWidget>(GetWorld(), GameOverWidgetClass);
		if (GameOverWidget)
		{
			GameOverWidget->AddToViewport();
		}
	}
}

APlayerController* AFSPGameState::GetMainPlayerController()
{
	return UGameplayStatics::GetPlayerController(this, 0);
}
void AFSPGameState::SpawnDailyGuests()
{
	if (GuestClasses.Num() == 0)  return;
	//寻找生成锚点
	AActor* SpawnAnchor = UGameplayStatics::GetActorOfClass(GetWorld(), SpawnAnchorClass);
	if (!SpawnAnchor) return;
	FVector Origin = SpawnAnchor->GetActorLocation();
	TArray<AActor*> ExistingGuests;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGuest::StaticClass(), ExistingGuests);
	int32 CurrentGuestCount = ExistingGuests.Num();
	// 计算本应生成的客人数
	int32 CalculatedCount = FMath::FloorToInt(BaseGuestCount + ((CurrentDay - 1) * GrowthRate));
	int32 DesiredSpawnCount = FMath::Max(1, CalculatedCount + FMath::RandRange(-1, 1));
	int32 RemainingQuota = MaxGuestCount - CurrentGuestCount;
	int32 FinalSpawnCount = FMath::Min(DesiredSpawnCount, FMath::Max(0, RemainingQuota));
	if (FinalSpawnCount <= 0)
	{
		return;
	}
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys) return;
	//循环生成
	for (int32 i = 0; i < FinalSpawnCount; ++i)
	{
		FNavLocation RandomLocation;
		// 在锚点周围 500 单位半径内寻找可到达的随机点
		if (NavSys->GetRandomReachablePointInRadius(Origin, 500.0f, RandomLocation))
		{
			int32 RandomIndex = FMath::RandRange(0, GuestClasses.Num() - 1);
			TSubclassOf<AActor> SelectedClass = GuestClasses[RandomIndex];
			if (SelectedClass)
			{
				FActorSpawnParameters SpawnParams;
				SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
				GetWorld()->SpawnActor<AActor>(SelectedClass, RandomLocation.Location, FRotator::ZeroRotator, SpawnParams);
			}
		}
	}
}