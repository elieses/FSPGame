// Fill out your copyright notice in the Description page of Project Settings.
//背包管理组件挂在FSPPC
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"
class UBaseDataAsset;

class UInventoryBase;
class AFSPPlayerController;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent),Blueprintable)
class FSPGAME_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	
	UInventoryComponent();
	//界面开关
	void ToggleInventoryMenu();
	//可放置建筑表
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	TArray<TObjectPtr<UBaseDataAsset>> G_AllItems;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	TArray<TObjectPtr<UBaseDataAsset>> E_AllItems;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	TArray<TObjectPtr<UBaseDataAsset>> M_AllItems;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	TArray<TObjectPtr<UBaseDataAsset>> Employee;
	bool bInventoryMenuOpen;
protected:
	
	virtual void BeginPlay() override;
private:
	
	//防止非法访问
	TWeakObjectPtr<AFSPPlayerController> OwningController;
	
	void ConstructInventory();
	UPROPERTY()
	TObjectPtr<UInventoryBase> InventoryMenu;
	
	UPROPERTY(EditAnywhere,category = "Inventory")
	TSubclassOf<UInventoryBase>InventoryMenuClass;

	
	void OpenInventorMenu();
	void CloseInventoryMenu();
};
