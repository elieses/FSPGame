// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPCBase.h"
#include "Staff.generated.h"

class UEmployeeDataAsset;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWorkStateChanged, int32, NewState);
UCLASS()
class FSPGAME_API AStaff : public ANPCBase
{
	GENERATED_BODY()

public:

	AStaff();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	// 启动工作状态
	UFUNCTION(BlueprintCallable)
	void StartWork(float WorkDuration);
	UFUNCTION(BlueprintCallable)
	void StartRest(float RestDuration);
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsWorking;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsResting;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UEmployeeDataAsset* StaffData;
	UPROPERTY(BlueprintAssignable, Category = "Work")
	FOnWorkStateChanged OnWorkStateChanged;
protected:
	virtual void BeginPlay() override;
	
	// 工作期间每隔一小段时间更新进度条
	void UpdateWorkProgress();
	// 工作完成时调用此方法
	void FinishWork();

	void FinishRest();
	// 工作总时长
	float TotalWorkDuration = 0.f;
	// 工作开始时的世界时间
	float WorkStartTime = 0.f;
	// 计时器句柄
	FTimerHandle WorkProgressTimerHandle;
	FTimerHandle WorkFinishTimerHandle;
};
