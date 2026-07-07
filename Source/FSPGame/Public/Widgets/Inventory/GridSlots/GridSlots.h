// Fill out your copyright notice in the Description page of Project Settings.
//格子单元
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GridSlots.generated.h"

class UBaseDataAsset;
class UItemDataAsset;
class UImage;
class UTextBlock; 
UCLASS()
class FSPGAME_API UGridSlots : public UUserWidget
{
	GENERATED_BODY()

public:
	// 更新格子
	void UpdateSlot(UBaseDataAsset* InData);
	// 清空格子
	void ClearSlot();
	void SetTileIndex(int32 Index){TileIndex=Index;}
	int32 GetTileIndex()const{return TileIndex;}
	//鼠标按下
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	//拖拽操作
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
private:
	int32 TileIndex;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage>Image_Icon;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ItemName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Price;

	// 保存当前格子的数据引用
	UPROPERTY()
	TObjectPtr<UBaseDataAsset> CurrentItemData;
	
};
