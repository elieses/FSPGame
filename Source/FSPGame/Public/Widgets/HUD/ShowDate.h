// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShowDate.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class FSPGAME_API UShowDate : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock>DateText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock>GuestText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock>TargetGold;
protected:

	virtual void NativeConstruct() override;
	UFUNCTION()
	void UpdateDateDisplay(int32 CurrentDay,int32 Target);
	UFUNCTION()
	void UpdateGuestsDisplay(int32 GuestsFinished);
};
