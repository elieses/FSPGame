// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI,Blueprintable)
class UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class FSPGAME_API IInteractableInterface
{
	GENERATED_BODY()
public:
	//逻辑判断函数
	UFUNCTION(BlueprintNativeEvent, Category = "Interaction")
	bool CanInteract() const;
	virtual bool CanInteract_Implementation() const { return true; }
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interactable(AActor* Interactor);
};
