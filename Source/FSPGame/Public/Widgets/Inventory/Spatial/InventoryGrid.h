// Fill out your copyright notice in the Description page of Project Settings.
//分类数据容器
#pragma once
//类别
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Types/GridTypes.h"
#include "InventoryGrid.generated.h"

class UBaseDataAsset;
class UGridSlots;
class UCanvasPanel;

UCLASS(Blueprintable)
class FSPGAME_API UInventoryGrid : public UUserWidget
{
	GENERATED_BODY()
public:
	EBuildTypes GetBuildType() const {return BuildCategory; }

	void NativeOnInitialized() override;
	//选出匹配本网格分类的物品并显示
	
	void UpdateGridDisplay(const TArray<UBaseDataAsset*>& Items);
	//清除
	void ClearAllSlots();
	//
private:	
	//创建格子
	UGridSlots* CreateAndAddSlot(UBaseDataAsset* Item, int32 Index);
	//建筑类型
	UPROPERTY(EditAnywhere, BlueprintReadOnly,meta=(AllowPrivateAccess="true"),Category = "Inventory")
	EBuildTypes BuildCategory;

	
	
	UPROPERTY(EditAnywhere, Category="Inventory")
	TSubclassOf<UGridSlots> GridSlotClass;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCanvasPanel>CanvasPanel;
	UPROPERTY()
	TArray<TObjectPtr<UGridSlots>> GridSlots;
	UPROPERTY(EditAnywhere, Category="Inventory")
	float GridSizeWidth;
	UPROPERTY(EditAnywhere, Category="Inventory")
	float GridSizeHeight;
};
