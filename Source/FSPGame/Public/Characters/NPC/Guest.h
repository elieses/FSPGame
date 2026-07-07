// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
#include "NPCBase.h"
#include "Interface/InteractableInterface.h"
#include "Interface/WorkProcessorInterface.h"
#include "Navigation/PathFollowingComponent.h"
#include "Guest.generated.h"


class UWorkPackage;
class UGuestDA;

UCLASS()
class FSPGAME_API AGuest : public ANPCBase, public IInteractableInterface
{
	GENERATED_BODY()

public:

	AGuest();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	//离开的目标点
	UPROPERTY(EditAnywhere, Category = "Exit")
	TSubclassOf<AActor> ExitClassToFind;
	UFUNCTION()
	void RejectFinished();
protected:
	void UpdateProgressBar();
	virtual void BeginPlay() override;

	void End(FAIRequestID RequestID, const FPathFollowingResult& Result);
	UPROPERTY()
	AActor* ExitTarget;
	
	// 时限结束后的回调
	void OnCountdownFinished();
	// 状态变量
	UPROPERTY()
	bool bIsWaiting = false;
	UFUNCTION()
	void HandlePackageFinished();
	// 计时器句柄
	FTimerHandle WaitingTimerHandle;
	FTimerHandle UpdateBarHandle;
	FTimerHandle RetryTimerHandle;
	
	void TryHandoverToFrontDesk();
	UPROPERTY()
	UWorkPackage* PendingPackage;
 
	
	
	void OnExitMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result);

	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI", meta = (ExposeOnSpawn = "true"))
	AActor* TargetToFollow;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI", meta = (ExposeOnSpawn = "true"))
	TSubclassOf<AActor> TargetClassToFind;
	// 到达目标的停止距离
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float AcceptanceRadius = 100.0f;
	// 用于在编辑器中分配不同的对话内容
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UGuestDA* GuestData;
	// 接口实现
	virtual void Interactable_Implementation(AActor* Interactor) override;
	
	virtual bool CanInteract_Implementation() const override;
	// 供审查UI调用：进入等待模式
	void OnReviewPassed();
	//前台
	UPROPERTY(EditAnywhere, Category="Pipeline")
	TSubclassOf<AActor> FrontDeskClass;

};
