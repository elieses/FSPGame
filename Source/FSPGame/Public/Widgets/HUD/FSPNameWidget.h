// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FSPNameWidget.generated.h"
class UTextBlock;

UCLASS()
class FSPGAME_API UFSPNameWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "Name")
	void SetNameText(const FText& InName);
 
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NameTextBlock;
};
