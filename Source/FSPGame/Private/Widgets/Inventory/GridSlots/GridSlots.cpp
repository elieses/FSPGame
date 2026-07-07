// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Inventory/GridSlots/GridSlots.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "DataAsset/ItemDataAsset.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Drag/BuildingDrag.h"
#include "DataAsset/BaseDataAsset.h"

void UGridSlots::UpdateSlot(UBaseDataAsset* InData)
{
	if (!InData)
	{
		ClearSlot();
		return;
	}
	CurrentItemData = InData;
	if (Image_Icon && InData->Icon)
	{
		Image_Icon->SetBrushFromTexture(InData->Icon);
		Image_Icon->SetVisibility(ESlateVisibility::Visible);
	}
	if (Text_ItemName)
	{
		Text_ItemName->SetText(InData->ItemName);
	}
	if (Text_Price)
	{
		Text_Price->SetText(FText::AsNumber(InData->Price));
	}
}

void UGridSlots::ClearSlot()
{
	CurrentItemData = nullptr;
	if (Image_Icon)
	{
		Image_Icon->SetVisibility(ESlateVisibility::Hidden);
	}
	if (Text_ItemName)
	{
		Text_ItemName->SetText(FText::GetEmpty());
	}
	if (Text_Price)
	{
		Text_Price->SetText(FText::GetEmpty());
	}
}

FReply UGridSlots::NativeOnMouseButtonDown(const FGeometry& InGeometry,
	const FPointerEvent& InMouseEvent)
{
	//判断鼠标左键是否按下
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		// 通知UMG准备拖拽
		return UWidgetBlueprintLibrary::DetectDragIfPressed(
			InMouseEvent,
			this,
			EKeys::LeftMouseButton).NativeReply;
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UGridSlots::NativeOnDragDetected(const FGeometry& InGeometry,
	const FPointerEvent& InMouseEvent,
	UDragDropOperation*& OutOperation)
{
	if (CurrentItemData)
	{
		UBuildingDrag* DragOp = NewObject<UBuildingDrag>();
		// 拖拽时显示Item图标
		DragOp->DefaultDragVisual = Image_Icon; 
		DragOp->ItemData = CurrentItemData;
		OutOperation = DragOp;
	}
}
	
