// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FSPGameState.generated.h"

// 日结委托，供 UI 蓝图绑定
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDayEnd, int32, Day,int32,TargetGold);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDayUpdated, int32, GuestsFinished);
UCLASS()
class FSPGAME_API AFSPGameState : public AGameStateBase
{
	GENERATED_BODY()
public:
	AFSPGameState();
 
	// 当前天数
	UPROPERTY(BlueprintReadOnly, Category="DayCycle")
	int32 CurrentDay = 1;
	// 该天完成客人数量
	UPROPERTY(BlueprintReadOnly, Category="DayCycle")
	int32 GuestsCompletedToday = 0;
	// 日结委托
	UPROPERTY(BlueprintAssignable, Category="DayCycle")
	FOnDayEnd OnDayEnd;
	//客人更新
	UPROPERTY(BlueprintAssignable, Category = "GameCycle")
	FOnDayUpdated OnDayCycleUpdated;
	// 计时器周期，默认1分钟
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DayCycle")
	float DayDuration = 60.0f;
	// 通知系统有客人完成
	UFUNCTION(BlueprintCallable, Category="DayCycle")
	void NotifyGuestCompleted();
	UFUNCTION()
	APlayerController*  GetMainPlayerController();
	//生成客人
	void SpawnDailyGuests();
protected:
	virtual void BeginPlay() override;
	// 定时器句柄
	FTimerHandle DayTimerHandle;
	// 天数推进
	void AdvanceDay();
	// 日结金钱发放
	void RewardPlayer();
	// 客人蓝图类
	UPROPERTY(EditAnywhere, Category = "Spawning")
	TArray<TSubclassOf<AActor>> GuestClasses;
	// 生成位置的标记类
	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AActor> SpawnAnchorClass;
	// 难度曲线配置
	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 BaseGuestCount = 3; // 第一天的基础人数
	UPROPERTY(EditAnywhere, Category = "Spawning")
	float GrowthRate = 1.2f;
	//最大客人总数
	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 MaxGuestCount = 10;
	//每日目标
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRules")
	int32 TargetGold = 500;
	//失败天数
	UPROPERTY(VisibleAnywhere, Category = "GameRules")
	int32 ConsecutiveFailures = 0;
	//结束UI
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class UUserWidget> GameOverWidgetClass;
private:
	//检查金币是否达标
	void CheckDailyGoal();
 
	//结束
	void TriggerGameOver();
};
