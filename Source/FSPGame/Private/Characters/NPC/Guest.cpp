// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NPC/Guest.h"
#include "AIController.h"
#include "DataAsset/GuestDA.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/WidgetComponent/TimeBarComponent.h"
#include "Characters/FSPPlayerController.h"
#include "Buildings//WorkPackage/WorkPackage.h"
#include "EngineUtils.h"
#include "GameState/FSPGameState.h"
#include "Widgets/HUD/Remind.h"
#include "Widgets/WidgetComponent/RemindComponent.h"
#include "AttributeComponent/AttributeComponent.h"
AGuest::AGuest()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	TimeBarComponent->SetVisibility(false);
	RemindComponent->SetVisibility(false);
}
void AGuest::BeginPlay()
{
	Super::BeginPlay();
	if (ExitClassToFind)
	{
		ExitTarget = UGameplayStatics::GetActorOfClass(GetWorld(), ExitClassToFind);
        
		if (!ExitTarget)
		{
			UE_LOG(LogTemp, Warning, TEXT("AGuest: 在场景中找不到类为 %s 的出口！"), *ExitClassToFind->GetName());
		}
	}
	if ( TargetClassToFind != nullptr)
	{
		TargetToFollow = UGameplayStatics::GetActorOfClass(GetWorld(), TargetClassToFind);
	}
}



void AGuest::Interactable_Implementation(AActor* Interactor)
{
	AFSPPlayerController* PC = Cast<AFSPPlayerController>(Interactor->GetInstigatorController());
	if (PC && GuestData )
	{
		// 传递数据资产和当前的行索引
		PC->UpdateDialogueUI(GuestData,this);
		
	}
}

bool AGuest::CanInteract_Implementation() const
{
	return !bIsWaiting;
}

void AGuest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	
	if (TargetToFollow && !bIsWaiting)
	{
		AAIController* AIC = Cast<AAIController>(GetController());
		if (AIC)
		{
			AIC->MoveToActor(TargetToFollow, AcceptanceRadius);
		}
	}
}
void AGuest::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AGuest::RejectFinished()
{
	//停止当前的所有跟随逻辑
	TargetToFollow = nullptr; 
	// 走向出口
	if (ExitTarget)
	{
		AAIController* AIC = Cast<AAIController>(GetController());
		if (AIC)
		{
			// 移动到出口
			AIC->MoveToActor(ExitTarget, AcceptanceRadius);
			// 绑定移动请求完成的事件
			UPathFollowingComponent* Pfc = AIC->GetPathFollowingComponent();
			if (Pfc)
			{
				Pfc->OnRequestFinished.AddUObject(this, &AGuest::End);
			}
		}
		
	}
	else
	{
	
		Destroy();
	}
}

void AGuest::UpdateProgressBar()
{
	if (TimeBarComponent && bIsWaiting)
	{
		float Remaining = GetWorldTimerManager().GetTimerRemaining(WaitingTimerHandle);
		float Percent = FMath::Clamp(Remaining / 90.0f, 0.0f, 1.0f);
		TimeBarComponent->SetTimeBarPercent(Percent);
	}
}

void AGuest::OnCountdownFinished()
{	//计时完成
	//bIsWaiting = false; 
	//if (TimeBarComponent) TimeBarComponent->SetVisibility(false);
	GetWorldTimerManager().ClearTimer(UpdateBarHandle);
}

void AGuest::TryHandoverToFrontDesk()
{
	if (!FrontDeskClass || !PendingPackage) return;
 
	bool bHandedOver = false;
 
	// 遍历寻找空闲前台
	for (TActorIterator<AActor> It(GetWorld(), FrontDeskClass); It; ++It)
	{
		AActor* Candidate = *It;
		if (Candidate->GetClass()->ImplementsInterface(UWorkProcessorInterface::StaticClass()))
		{
			if (IWorkProcessorInterface::Execute_CheckIsIdle(Candidate))
			{
				// 成功交付
				IWorkProcessorInterface::Execute_ReceivePackage(Candidate, PendingPackage);
                
				bHandedOver = true;
				PendingPackage = nullptr; // 交出后不再持有引用
				break;
			}
		}
	}
 
	if (bHandedOver)
	{
		// 成功：关闭提醒，清除所有重试计时器
		if (RemindComponent) RemindComponent->SetVisibility(false);
		GetWorldTimerManager().ClearTimer(RetryTimerHandle);
        
		UE_LOG(LogTemp, Log, TEXT("AGuest: 包裹已成功传递，停止寻找。"));
	}
	else
	{
		// 失败：显示提示，并设置5秒后重新执行本函数
		if (RemindComponent)
		{
			RemindComponent->SetRemind(NSLOCTEXT("Game", "Retry", "前台忙碌，正在等待空位..."));
			RemindComponent->SetVisibility(true);
		}
 
		// 5秒后再次尝试执行 TryHandoverToFrontDesk
		GetWorldTimerManager().SetTimer(RetryTimerHandle, this, &AGuest::TryHandoverToFrontDesk, 5.0f, false);
      }
}
void AGuest::OnReviewPassed()
{
	bIsWaiting = true;
    
	//进度条逻辑
	if (TimeBarComponent) TimeBarComponent->SetVisibility(true);
	GetWorldTimerManager().SetTimer(WaitingTimerHandle, this, &AGuest::OnCountdownFinished, 90.0f, false);
	GetWorldTimerManager().SetTimer(UpdateBarHandle, this, &AGuest::UpdateProgressBar, 0.1f, true);
 
	//创建任务包并暂存
	if (!PendingPackage)
	{
		PendingPackage = NewObject<UWorkPackage>(this, UWorkPackage::StaticClass());
		PendingPackage->TaskName = FString::Printf(TEXT("客人 %s 的业务"), *GetName());
		// 绑定HandlePackageFinished
		if (GuestData)
		{
			PendingPackage->ItemType = GuestData->ItemType;
		}
		PendingPackage->OnPackageFinished.AddDynamic(this, &AGuest::HandlePackageFinished);
	}
	// 开始第一次尝试交接
	TryHandoverToFrontDesk();
}

void AGuest::HandlePackageFinished()
{
	bool bIsEarlyFinish = GetWorldTimerManager().IsTimerActive(WaitingTimerHandle);
	if (bIsEarlyFinish)
	{
		// 停止计时器和进度条刷新
		GetWorldTimerManager().ClearTimer(WaitingTimerHandle);
		GetWorldTimerManager().ClearTimer(UpdateBarHandle);
		if (TimeBarComponent) TimeBarComponent->SetVisibility(false);
		// 额外奖励
		AFSPGameState* GS = GetWorld()->GetGameState<AFSPGameState>();
		AFSPPlayerController* FSPPC = Cast<AFSPPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
        
		if (FSPPC && FSPPC->Attributes)
		{
			const float BonusGold = 5.0f; 
			FSPPC->Attributes->AddGold(BonusGold);
		}
	}
	//停止当前的所有跟随逻辑
	TargetToFollow = nullptr; 
	// 走向出口
	if (ExitTarget)
	{
		AAIController* AIC = Cast<AAIController>(GetController());
		if (AIC)
		{
			// 移动到出口
			AIC->MoveToActor(ExitTarget, AcceptanceRadius);
			// 绑定移动请求完成的事件
			UPathFollowingComponent* Pfc = AIC->GetPathFollowingComponent();
			if (Pfc)
			{
				Pfc->OnRequestFinished.AddUObject(this, &AGuest::OnExitMoveCompleted);
			}
		}
	}
	else
	{
	
		Destroy();
	}
}
void AGuest::End(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	if (Result.Code == EPathFollowingResult::Success)
	{
		Destroy();
	}
}
void AGuest::OnExitMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	if (Result.Code == EPathFollowingResult::Success)
	{
		AFSPGameState* GS = GetWorld()->GetGameState<AFSPGameState>();
		if (GS)
		{
			GS->NotifyGuestCompleted();
		}
		UE_LOG(LogTemp, Log, TEXT("Guest: 已到达出口，执行消除。"));
		// 彻底从世界中销毁
		Destroy();
	}
}

