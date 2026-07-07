// Fill out your copyright notice in the Description page of Project Settings.
//提示Widget
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NotificationWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class FSPGAME_API UNotificationWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "Notification")
	void ShowMessage(const FText& Message);
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MessageText;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	TObjectPtr<UWidgetAnimation> FadeAnim;
 

 
private:
	void RemoveSelf();
};
