// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "WorkPackage.generated.h"

enum class EItemType : uint8;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPackageFinished);

UCLASS()
class FSPGAME_API UWorkPackage : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Work")
	FString TaskName;
	UPROPERTY(BlueprintReadWrite, Category="包裹")
	EItemType ItemType;
	// Guest绑定
	UPROPERTY(BlueprintAssignable)
	FOnPackageFinished OnPackageFinished;
};
