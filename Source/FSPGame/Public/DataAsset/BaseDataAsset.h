// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BaseDataAsset.generated.h"

enum class EBuildTypes : uint8;
/**
 * 
 */
UCLASS()
class FSPGAME_API UBaseDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	// 名字
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText ItemName;
 
	// 图片
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	UTexture2D* Icon;
 
	// 价格
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	int32 Price;
 
	// 分类
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	EBuildTypes ItemCategory;
	//对应建筑
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	TSubclassOf<AActor> ClassToSpawn;
};
