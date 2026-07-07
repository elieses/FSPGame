// Fill out your copyright notice in the Description page of Project Settings.
//分页导航 
#pragma once

#include "CoreMinimal.h"
#include "Widgets/Inventory/InventoryBase/InventoryBase.h"
#include "SpatialInventory.generated.h"

class UWidgetSwitcher;
class UInventoryGrid;
class UButton;
class UInventoryComponent;
UCLASS()
class FSPGAME_API USpatialInventory : public UInventoryBase
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	void InitializeInventory(UInventoryComponent* InComp);
private:
	UPROPERTY()
	TObjectPtr<UInventoryComponent> InventoryComp;
	//切换器
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher>Switcher;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UInventoryGrid>Grid_General;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UInventoryGrid>Grid_Electronic;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UInventoryGrid>Grid_Medicine;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UInventoryGrid>Grid_Employee;
	
	UPROPERTY(meta=(BindWidget)) 
	TObjectPtr<UButton>Button_Medicine;
	UPROPERTY(meta=(BindWidget)) 
	TObjectPtr<UButton>Button_Electronic;
	UPROPERTY(meta=(BindWidget)) 
	TObjectPtr<UButton>Button_General;
	
	UPROPERTY(meta=(BindWidget)) 
	TObjectPtr<UButton>Button_Employee;

	UFUNCTION()
	void ShowGeneral();

	UFUNCTION()
	void ShowElectronic();
	
	UFUNCTION()
	void ShowMedicine();
	
	UFUNCTION()
	void ShowEmployee();
	
	void DisableButton(UButton* Button);

	void SetActiveGrid(UInventoryGrid* Grid,UButton* Button);
};
