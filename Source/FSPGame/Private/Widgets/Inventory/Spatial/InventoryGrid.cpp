// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Inventory/Spatial/InventoryGrid.h"
#include "Widgets/Inventory/GridSlots/GridSlots.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Widgets/Uitls/WidgetUtils.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "DataAsset/BaseDataAsset.h"
void UInventoryGrid::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	//ConstructGrid();
	
}

void UInventoryGrid::UpdateGridDisplay(const TArray<UBaseDataAsset*>& TargetedItems)
{
	//if (GridSlots.Num() == 0){return;}
	ClearAllSlots();
	for (int32 i = 0; i < TargetedItems.Num(); ++i)
	{
		UGridSlots* TYSlot = CreateAndAddSlot(TargetedItems[i], i);
	}
}
//清空
void UInventoryGrid::ClearAllSlots()
{
	if (CanvasPanel)
	{
		CanvasPanel->ClearChildren();
	}
	GridSlots.Empty();
}

UGridSlots* UInventoryGrid::CreateAndAddSlot(UBaseDataAsset* Item, int32 Index)
{
	UGridSlots* GridSlot=CreateWidget<UGridSlots>(this,GridSlotClass);
	CanvasPanel->AddChild(GridSlot);
	GridSlots.Add(GridSlot);
	//指向画布子控件
	UCanvasPanelSlot* GridCPS = UWidgetLayoutLibrary::SlotAsCanvasSlot(GridSlot);
	if (GridCPS)
	{
		GridCPS->SetSize(FVector2D(GridSizeWidth, GridSizeHeight));
		
		FVector2D TargetPos(0.0f, Index * GridSizeHeight);
		GridCPS->SetPosition(TargetPos);
	}
	//更新内容
	if (Item){GridSlot->UpdateSlot(Item);}
	return GridSlot;
	
}


