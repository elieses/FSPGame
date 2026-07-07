// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HUD/FSPNameWidget.h"
#include "Components/TextBlock.h"

void UFSPNameWidget::SetNameText(const FText& InName)
{
	if (NameTextBlock)
	{
		NameTextBlock->SetText(InName);
	}
}
