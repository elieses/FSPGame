// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WorkProcessorInterface.generated.h"

class UWorkPackage;
// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UWorkProcessorInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class FSPGAME_API IWorkProcessorInterface
{
	GENERATED_BODY()

public:
	// 检查建筑是否空闲
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Pipeline")
	bool CheckIsIdle() const;
	// 接收工作包
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Pipeline")
	void ReceivePackage(UWorkPackage* Package);
};
