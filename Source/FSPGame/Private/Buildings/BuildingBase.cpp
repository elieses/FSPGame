// Fill out your copyright notice in the Description page of Project Settings.


#include "Buildings/BuildingBase.h"
#include "DataAsset/BuildingDataAsset.h"
#include "Components/BoxComponent.h"
#include "EngineUtils.h"
#include "Buildings/WorkPackage/WorkPackage.h"
#include "Widgets/WidgetComponent/RemindComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Widgets/WidgetComponent/TimeBarComponent.h"
#include "Components/WidgetComponent.h"
#include "Widgets/WidgetComponent/NameComponent.h"
// Sets default values
ABuildingBase::ABuildingBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PlacementVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("PlacementVolume"));
	RootComponent = PlacementVolume;
	PlacementVolume->SetBoxExtent(PlacementExtent);
 
	PlacementVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PlacementVolume->SetCollisionObjectType(ECC_WorldStatic);
 
	// 设置所有通道忽略，仅阻挡ECC_GameTraceChannel2
	PlacementVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
	PlacementVolume->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
 
	PlacementVolume->SetHiddenInGame(true);      // 游戏中完全不可见
	PlacementVolume->bDrawOnlyIfSelected = true; // 编辑器显示轮廓
    
	PlacementVolume->SetGenerateOverlapEvents(true);
	PlacementVolume->SetCanEverAffectNavigation(false);
	
	TimeBarComponent = CreateDefaultSubobject<UTimeBarComponent>(TEXT("TimeBar"));
	TimeBarComponent->SetupAttachment(GetRootComponent());
	RemindComponent=CreateDefaultSubobject<URemindComponent>(TEXT("Remind"));
	RemindComponent->SetupAttachment(GetRootComponent());
	// 设置初始位置
	TimeBarComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 90.0f));
	RemindComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 95.0f));
	TimeBarComponent->SetWidgetSpace(EWidgetSpace::Screen);
	TimeBarComponent->SetVisibility(false);
	RemindComponent->SetWidgetSpace(EWidgetSpace::Screen);
	RemindComponent->SetVisibility(false);
	NameComponent=CreateDefaultSubobject<UNameComponent>(TEXT("Name"));
	NameComponent->SetupAttachment(GetRootComponent());
}


void ABuildingBase::UpdateWorkProgress()
{
	if (TimeBarComponent && bIsWorking && WorkDuration > 0.0f)
	{
		float Remaining = GetWorldTimerManager().GetTimerRemaining(WorkTimerHandle);
		// 使用 WorkDuration 计算比例
		float Percent = FMath::Clamp(Remaining / WorkDuration, 0.0f, 1.0f);
		TimeBarComponent->SetTimeBarPercent(Percent);
	}
}

void ABuildingBase::BeginPlay()
{
	Super::BeginPlay();
	if (TimeBarComponent)
	{
		TimeBarComponent->RegisterComponent();
	}
	if (RemindComponent)
	{
		RemindComponent->RegisterComponent();
	}
}

void ABuildingBase::OnWorkComplete()
{
	// 停止 UI 刷新
	GetWorldTimerManager().ClearTimer(UpdateUIHandle);
	
	if (RemindComponent)
	{
		RemindComponent->SetRemind(FText::FromString(TEXT("等待移交...")));
	}
	
	TryHandover();
}

void ABuildingBase::TryHandover()
{
	RemindComponent->SetVisibility(false);
	if (TimeBarComponent) TimeBarComponent->SetVisibility(false);
	// 如果没有配置下游类型（比如是结束建筑），则直接完成
	if (!TargetBuildingClass)
	{
		if (CurrentPackage)
		{
			// 通知所有绑定者
			CurrentPackage->OnPackageFinished.Broadcast(); 
		}
		UE_LOG(LogTemp, Warning, TEXT("%s: 流程结束，任务消除。"), *GetName());
		bIsWorking = false;
		CurrentPackage = nullptr; // 移除引用，触发垃圾回收消除任务包
		return;
	}
	bool bFoundTarget = false;
	// 寻找场景中所有属于 TargetBuildingClass 的建筑
	for (TActorIterator<AActor> It(GetWorld(), TargetBuildingClass); It; ++It)
	{
		AActor* Candidate = *It;
		// 检查是否实现了接口并空闲
		if (Candidate->GetClass()->ImplementsInterface(UWorkProcessorInterface::StaticClass()))
		{
			if (IWorkProcessorInterface::Execute_CheckIsIdle(Candidate))
			{
				// 成功交接
				IWorkProcessorInterface::Execute_ReceivePackage(Candidate, CurrentPackage);
				bIsWorking = false;
				CurrentPackage = nullptr;
				bFoundTarget = true;
				// 清除重试计时器
				GetWorldTimerManager().ClearTimer(RetryTimerHandle);
				break;
			}
		}
	}
	// 如果没找到空闲建筑，1秒后重试
	if (!bFoundTarget)
	{	RemindComponent->SetVisibility(true);
		RemindComponent->SetRemind(FText::FromString(TEXT("请建造相应建筑")));
		GetWorldTimerManager().SetTimer(RetryTimerHandle, this,
			&ABuildingBase::TryHandover, 1.0f, false);
	}
}


void ABuildingBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABuildingBase::ReceivePackage_Implementation(UWorkPackage* Package)
{
	IWorkProcessorInterface::ReceivePackage_Implementation(Package);
	if (bIsWorking || !Package) return;
 
	bIsWorking = true;
	CurrentPackage = Package;
	// 显示 UI 组件
	if (TimeBarComponent) TimeBarComponent->SetVisibility(true);
	if (RemindComponent) 
	{
		RemindComponent->SetVisibility(true);
		RemindComponent->SetRemind(FText::FromString(TEXT("正在加工中...")));
	}
	GetWorldTimerManager().SetTimer(WorkTimerHandle, this, &ABuildingBase::OnWorkComplete, WorkDuration, false);
	GetWorldTimerManager().SetTimer(UpdateUIHandle, this, &ABuildingBase::UpdateWorkProgress, 0.1f, true);
	RefreshWorkTimerState();
}

void ABuildingBase::SetStaffAtPost(bool bAtPost)
{
	if (bIsStaffAtPost != bAtPost)
	{
		bIsStaffAtPost = bAtPost;
		RefreshWorkTimerState();
	}
}

void ABuildingBase::RefreshWorkTimerState()
{
	// 如果当前正在工作中，根据员工是否在岗决定是否暂停
	if (bIsWorking)
	{
		if (bIsStaffAtPost)
		{
			// 恢复计时
			GetWorldTimerManager().UnPauseTimer(WorkTimerHandle);
			GetWorldTimerManager().UnPauseTimer(UpdateUIHandle);
			
			if (RemindComponent) RemindComponent->SetRemind(FText::FromString(TEXT("正在加工中...")));
		}
		else
		{
			// 暂停计时
			GetWorldTimerManager().PauseTimer(WorkTimerHandle);
			GetWorldTimerManager().PauseTimer(UpdateUIHandle);
			
			if (RemindComponent)
			{
				RemindComponent->SetVisibility(true);
				RemindComponent->SetRemind(FText::FromString(TEXT("员工离岗，工作暂停")));
			}
		}
	}
}
