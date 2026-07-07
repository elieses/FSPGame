// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interface/WorkProcessorInterface.h"

#include "BuildingBase.generated.h"

class UBuildingDataAsset;
class UTimeBarComponent;
class URemindComponent;
class UWorkPackage;
class UBoxComponent;
class UItemDataAsset;
class UNameComponent;
UCLASS()
class FSPGAME_API ABuildingBase : public AActor,public IWorkProcessorInterface
{
	GENERATED_BODY()

public:

	ABuildingBase();
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
	TSoftObjectPtr<UBuildingDataAsset> BuildingData;

	// 接口实现
	virtual bool CheckIsIdle_Implementation() const override { return !bIsWorking; }
	virtual void ReceivePackage_Implementation(UWorkPackage* Package) override;

	UPROPERTY(VisibleAnywhere)
	URemindComponent* RemindComponent;
	UPROPERTY(VisibleAnywhere)
	UTimeBarComponent* TimeBarComponent;
	UPROPERTY(VisibleAnywhere)
	UNameComponent* NameComponent;
	void UpdateWorkProgress();
	
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Work Configuration")
	float WorkDuration = 30.0f;
	virtual void BeginPlay() override;
	//建筑占位检测
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Collision")
	UBoxComponent* PlacementVolume;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Collision")
	FVector PlacementExtent = FVector(100.f, 100.f, 30.f);
	
	UPROPERTY(VisibleAnywhere, Category = "Work State")
	bool bIsWorking = false;
	UPROPERTY()
	UWorkPackage* CurrentPackage;
	// 在编辑器中设置下一个环节的建筑类型
	UPROPERTY(EditAnywhere, Category = "Pipeline")
	TSubclassOf<AActor> TargetBuildingClass;
 
	FTimerHandle WorkTimerHandle;
	FTimerHandle RetryTimerHandle;
	FTimerHandle UpdateUIHandle;
	// 工作结束后的回调
	void OnWorkComplete();
	// 尝试寻找下游建筑并传递
	virtual void TryHandover();


	// 员工是否在岗，蓝图决定
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Work")
	bool bIsStaffAtPost = false;
	// 供蓝图在逻辑改变时调用，用于更新暂停状态
	UFUNCTION(BlueprintCallable, Category = "Work")
	void SetStaffAtPost(bool bAtPost);
private:
	// 内部统一处理暂停/恢复
	void RefreshWorkTimerState();
};
