// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Remind.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class FSPGAME_API URemind : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta=(BindWidget))
	UTextBlock* RemindBlock;

};
