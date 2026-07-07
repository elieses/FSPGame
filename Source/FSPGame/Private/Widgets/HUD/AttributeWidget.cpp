// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HUD/AttributeWidget.h"
#include "Components/TextBlock.h"
#include "AttributeComponent/AttributeComponent.h"

void UAttributeWidget::InitializeAttribute(UAttributeComponent* AttributeComp)
{
	if (AttributeComp)
	{
		BoundAttributeComp = AttributeComp;
 
		// 解绑——防止重复绑定
		if (BoundAttributeComp->OnGoldChanged.IsAlreadyBound(this, &UAttributeWidget::OnGoldChanged))
		{
			BoundAttributeComp->OnGoldChanged.RemoveDynamic(this, &UAttributeWidget::OnGoldChanged);
		}
		//绑定委托
		BoundAttributeComp->OnGoldChanged.AddDynamic(this, &UAttributeWidget::OnGoldChanged);
 
		// 首次显示刷新
		OnGoldChanged(BoundAttributeComp->Gold);
	}
}

void UAttributeWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
}
void UAttributeWidget::OnGoldChanged(int32 NewGold)
{
	HandleGoldChanged(NewGold);
}

void UAttributeWidget::HandleGoldChanged(int32 NewGold)
{
	if (GoldText)
	{
		GoldText->SetText(FText::AsNumber(NewGold));
	}
}
