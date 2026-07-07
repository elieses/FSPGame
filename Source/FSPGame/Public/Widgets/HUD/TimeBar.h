// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TimeBar.generated.h"

class UProgressBar;
/**
 * 
 */
UCLASS()
class FSPGAME_API UTimeBar : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta=(BindWidget))
	UProgressBar* TimeBar;
};
