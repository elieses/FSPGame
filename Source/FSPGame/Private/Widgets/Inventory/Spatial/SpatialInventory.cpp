// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Inventory/Spatial/SpatialInventory.h"

#include "Components/Button.h"
#include "Widgets/Inventory/Spatial/InventoryGrid.h"
#include "Components/WidgetSwitcher.h"
#include "InventoryManagement/Components/InventoryComponent.h"
#include "Components/Button.h"
void USpatialInventory::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	Button_Electronic->OnClicked.AddDynamic(this,&ThisClass::ShowElectronic);
	Button_General->OnClicked.AddDynamic(this,&ThisClass::ShowGeneral);
	Button_Medicine->OnClicked.AddDynamic(this,&ThisClass::ShowMedicine);
	Button_Employee->OnClicked.AddDynamic(this,&ThisClass::ShowEmployee);
	//默认网格
	ShowGeneral();
	
}

void USpatialInventory::InitializeInventory(UInventoryComponent* InComp)
{
	InventoryComp = InComp;
	//初始化
	ShowGeneral();
}

void USpatialInventory::ShowGeneral()
{
	if (InventoryComp && Grid_General)
	{
		Grid_General->UpdateGridDisplay(InventoryComp->G_AllItems);
	}
	SetActiveGrid(Grid_General,Button_General);
	
}

void USpatialInventory::ShowElectronic()
{
	if (InventoryComp && Grid_Electronic)
	{
		Grid_Electronic->UpdateGridDisplay(InventoryComp->E_AllItems);
	}
	SetActiveGrid(Grid_Electronic,Button_Electronic);
	
}

void USpatialInventory::ShowMedicine()
{
	if (InventoryComp && Grid_Medicine)
	{
		Grid_Medicine->UpdateGridDisplay(InventoryComp->M_AllItems);
	}
	SetActiveGrid(Grid_Medicine,Button_Medicine);
	
}

void USpatialInventory::ShowEmployee()
{
	if (InventoryComp && Grid_Employee)
	{
		Grid_Employee->UpdateGridDisplay(InventoryComp->Employee);
	}
	SetActiveGrid(Grid_Employee,Button_Employee);
	
}

void USpatialInventory::DisableButton(UButton* Button)
{
	Button_Electronic->SetIsEnabled(true);
	Button_General->SetIsEnabled(true);
	Button_Medicine->SetIsEnabled(true);
	Button_Employee->SetIsEnabled(true);
	Button->SetIsEnabled(false);
}

void USpatialInventory::SetActiveGrid(UInventoryGrid* Grid, UButton* Button)
{
	
	DisableButton(Button);
	//切换网格
	Switcher->SetActiveWidget(Grid);
	
}


