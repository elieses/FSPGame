// Fill out your copyright notice in the Description page of Project Settings.
//拖拽区域
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DropZoneWidget.generated.h"

/**
 * 
 */
UCLASS()
class FSPGAME_API UDropZoneWidget : public UUserWidget
{
	GENERATED_BODY()
public:

	// Native event for when Widget receives a drop
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

};
