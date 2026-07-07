// Fill out your copyright notice in the Description page of Project Settings.
//小工具
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "WidgetUtils.generated.h"

UCLASS()
class FSPGAME_API UWidgetUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	public:
	static  int32 GetIndexFromPosion(const FIntPoint& Position,const int32 Columns);
};
