// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "BuildingDrag.generated.h"

class UBaseDataAsset;

/**
 * 
 */
UCLASS()
class FSPGAME_API UBuildingDrag : public UDragDropOperation
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UBaseDataAsset> ItemData;
};
