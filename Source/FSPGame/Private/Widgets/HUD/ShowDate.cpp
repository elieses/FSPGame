// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HUD/ShowDate.h"
#include "GameState/FSPGameState.h"
#include "Components/TextBlock.h"
void UShowDate::NativeConstruct()
{
	Super::NativeConstruct();
	if (AFSPGameState* GS = GetWorld()->GetGameState<AFSPGameState>())
	{
		GS->OnDayEnd.AddDynamic(this, &UShowDate::UpdateDateDisplay);
		GS->OnDayCycleUpdated.AddDynamic(this, &UShowDate::UpdateGuestsDisplay);
	}
} 

void UShowDate::UpdateDateDisplay(int32 CurrentDay,int32 Target)
{
	if (DateText)
	{
		FText DayFormatted = FText::Format(NSLOCTEXT("UI", "DayFormat", "第 {0} 天"), FText::AsNumber(CurrentDay));
		DateText->SetText(DayFormatted);
	}
 
	if (TargetGold)
	{
		FText GoldFormatted = FText::Format(NSLOCTEXT("UI", "GoldFormatt", "今天的目标是{0}"), FText::AsNumber(Target));
		TargetGold->SetText(GoldFormatted);
	}
}

void UShowDate::UpdateGuestsDisplay(int32 GuestsFinished)
{
	if (GuestText)
	{
		FText GuestFormatted = FText::Format(NSLOCTEXT("UI", "GuestFormat", "今日完成: {0}"), FText::AsNumber(GuestsFinished));
		GuestText->SetText(GuestFormatted);
	}
}
