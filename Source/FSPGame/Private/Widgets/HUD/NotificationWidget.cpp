// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HUD/NotificationWidget.h"
#include "Components/TextBlock.h"

void UNotificationWidget::ShowMessage(const FText& Message)
{
	if (MessageText)
		MessageText->SetText(Message);
 
	// 播放渐隐动画
	if (FadeAnim)
		PlayAnimation(FadeAnim);
 
	// 延时移除自身，3秒后消失
	GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
	{
		FTimerHandle Handle;
		GetWorld()->GetTimerManager().SetTimer(Handle, [this]()
		{
			RemoveSelf();
		}, 15.0f, false);
	});
}
 
void UNotificationWidget::RemoveSelf()
{
	RemoveFromParent();
}