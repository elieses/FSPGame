// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DialogueWidget.generated.h"

class AGuest;
class AFSPPlayerController;
class UButton;
class UGuestDA;
class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS()
class FSPGAME_API UDialogueWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Name;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Dialogue;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> GuestIcon;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Next;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Previous;

	UPROPERTY(meta = (BindWidget))
	UButton* AcceptButton;
	UPROPERTY(meta = (BindWidget))
	UButton* RejectButton;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* HintText;
	
	UPROPERTY()
	AGuest* TargetGuest;
	
	AFSPPlayerController* FSPPC;
	void SetupDialogue(const UGuestDA* InData);
protected:
	
	virtual void NativeOnInitialized() override;
	UPROPERTY()
	const UGuestDA* DataAsset;
	
	int32 CurrentIndex = 0;
	UFUNCTION()
	void NextPressed();
 
	UFUNCTION()
	void PreviousPressed();
 
	void RefreshDialogue();
	
	UFUNCTION()
	void OnAccept();
 
	UFUNCTION()
	void OnReject();
};
