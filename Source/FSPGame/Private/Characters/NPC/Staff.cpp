// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NPC/Staff.h"
#include "Widgets/WidgetComponent/TimeBarComponent.h"
#include "DataAsset/EmployeeDataAsset.h"
AStaff::AStaff()
{
	PrimaryActorTick.bCanEverTick = true;
	if (TimeBarComponent) TimeBarComponent->SetVisibility(false);
	IsWorking=true;
	IsResting=true;
}
void AStaff::BeginPlay()
{
	Super::BeginPlay();
	
}

void AStaff::UpdateWorkProgress()
{
	float Now = GetWorld()->GetTimeSeconds();
	float Elapsed = Now - WorkStartTime;
	float Percent = FMath::Clamp(Elapsed / TotalWorkDuration, 0.f, 1.f);
 
	if (TimeBarComponent)
	{
		TimeBarComponent->SetTimeBarPercent(Percent);
	}
}

void AStaff::FinishWork()
{
	// 关闭高频更新
	GetWorldTimerManager().ClearTimer(WorkProgressTimerHandle);
 
	// 最终将进度条填满
	if (TimeBarComponent)
	{
		TimeBarComponent->SetTimeBarPercent(1.f);
		TimeBarComponent->SetVisibility(false); // 如有Hide方法
	}
	IsWorking = false;
	OnWorkStateChanged.Broadcast(IsWorking);
}

void AStaff::FinishRest()
{
	// 关闭高频更新
	GetWorldTimerManager().ClearTimer(WorkProgressTimerHandle);
 
	// 最终将进度条填满
	if (TimeBarComponent)
	{
		TimeBarComponent->SetTimeBarPercent(1.f);
		TimeBarComponent->SetVisibility(false); // 如有Hide方法
	}
	IsResting = false;
}

void AStaff::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void AStaff::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AStaff::StartWork(float WorkDuration)
{
	IsWorking = true;
	
	if (TimeBarComponent == nullptr) return;
	// 记录信息
	TotalWorkDuration = WorkDuration;
	WorkStartTime = GetWorld()->GetTimeSeconds();
	// 显示进度条（如有相关方法），可忽略
	TimeBarComponent->SetVisibility(true);
	// 定时高频率更新进度条（每0.05秒）
	GetWorldTimerManager().SetTimer(
		WorkProgressTimerHandle,
		this, &AStaff::UpdateWorkProgress,
		0.05f, true);
	// 到时间自动调用FinishWork
	GetWorldTimerManager().SetTimer(
		WorkFinishTimerHandle,
		this, &AStaff::FinishWork,
		WorkDuration, false);
}

void AStaff::StartRest(float RestDuration)
{
	IsResting=true;
	if (TimeBarComponent == nullptr) return;
	// 记录信息
	TotalWorkDuration = RestDuration;
	WorkStartTime = GetWorld()->GetTimeSeconds();
	// 显示进度条（如有相关方法），可忽略
	TimeBarComponent->SetVisibility(true);
	// 定时高频率更新进度条（每0.05秒）
	GetWorldTimerManager().SetTimer(
		WorkProgressTimerHandle,
		this, &AStaff::UpdateWorkProgress,
		0.05f, true);
	// 到时间自动调用FinishWork
	GetWorldTimerManager().SetTimer(
		WorkFinishTimerHandle,
		this, &AStaff::FinishRest,
		RestDuration, false);
}

