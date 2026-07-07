// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryManagement/Components/InventoryComponent.h"
#include  "Characters/FSPPlayerController.h"
#include "Widgets/Inventory/InventoryBase/InventoryBase.h"
#include "DataAsset/BaseDataAsset.h"
#include "Widgets/Inventory/Spatial/InventoryGrid.h"
#include "Widgets/Inventory/Spatial/SpatialInventory.h"
UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;


}
//界面开关
void UInventoryComponent::ToggleInventoryMenu()
{
	if (bInventoryMenuOpen)
	{
		CloseInventoryMenu();
	}
	else
	{
		OpenInventorMenu();
	}
}
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	ConstructInventory();
}
//实例化UI
void UInventoryComponent::ConstructInventory()
{
	OwningController=Cast<AFSPPlayerController>(GetOwner());
	if (!OwningController->IsLocalController())return;;
	
	InventoryMenu=CreateWidget<UInventoryBase>(OwningController.Get(),InventoryMenuClass);
	

	USpatialInventory* SpatialWidget = Cast<USpatialInventory>(InventoryMenu);
	if (SpatialWidget)
	{
		SpatialWidget->InitializeInventory(this);
	}
	InventoryMenu->AddToViewport();
	CloseInventoryMenu();
}

void UInventoryComponent::OpenInventorMenu()
{
	if (!IsValid(InventoryMenu))return;
	InventoryMenu->SetVisibility(ESlateVisibility::Visible);
	bInventoryMenuOpen=true;
	FInputModeGameAndUI InputMode;
	OwningController->SetInputMode(InputMode);
	if (!OwningController->bBuilderMode)
	{
		OwningController->SetShowMouseCursor(true);
	}

}

void UInventoryComponent::CloseInventoryMenu()
{
	if (!IsValid(InventoryMenu))return;
	InventoryMenu->SetVisibility(ESlateVisibility::Collapsed);
	bInventoryMenuOpen=false;
	FInputModeGameAndUI InputMode;
	OwningController->SetInputMode(InputMode);
	if (!OwningController->bBuilderMode)
	{
		OwningController->SetShowMouseCursor(true);
	}
}

