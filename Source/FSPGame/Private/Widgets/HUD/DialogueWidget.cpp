// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HUD/DialogueWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "DataAsset/GuestDA.h"
#include "Characters/FSPPlayerController.h"
#include "Characters/NPC/Guest.h"


void UDialogueWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	FSPPC = Cast<AFSPPlayerController>(GetWorld()->GetFirstPlayerController());
	Next->OnClicked.AddDynamic(this, &ThisClass::NextPressed);
	Previous->OnClicked.AddDynamic(this, &ThisClass::PreviousPressed);
	AcceptButton->OnClicked.AddDynamic(this, &UDialogueWidget::OnAccept);
	RejectButton->OnClicked.AddDynamic(this, &UDialogueWidget::OnReject);
}
void UDialogueWidget::SetupDialogue(const UGuestDA* InData)
{
	DataAsset = InData;
	CurrentIndex = 0;   // 默认显示第一句
	RefreshDialogue();
	
}

void UDialogueWidget::NextPressed()
{
	if (DataAsset && DataAsset->DialogueLines.IsValidIndex(CurrentIndex + 1))
	{
		++CurrentIndex;
		RefreshDialogue();
	}
}

void UDialogueWidget::PreviousPressed()
{
	if (DataAsset && CurrentIndex > 0)
	{
		--CurrentIndex;
		RefreshDialogue();
	}
}

void UDialogueWidget::RefreshDialogue()
{
	if (!DataAsset)
		return;
 
	// 姓名
	if (Name)
		Name->SetText(DataAsset->ItemName);
	// 对话内容
	if (Dialogue && DataAsset->DialogueLines.IsValidIndex(CurrentIndex))
		Dialogue->SetText(DataAsset->DialogueLines[CurrentIndex]);
	else if (Dialogue)
		Dialogue->SetText(FText::GetEmpty());
	// 头像
	if (GuestIcon && DataAsset->Icon)
		GuestIcon->SetBrushFromTexture(DataAsset->Icon);
	// 按钮可用性
	if (Previous)
		Previous->SetIsEnabled(CurrentIndex > 0);
	if (Next)
		Next->SetIsEnabled(DataAsset->DialogueLines.IsValidIndex(CurrentIndex + 1));
}

void UDialogueWidget::OnAccept()
{
	if (DataAsset)
	{
		if (DataAsset->CorrectAnswer == EGuestReviewAnswer::Accept)
		{
			if (TargetGuest)
			{
				TargetGuest->OnReviewPassed();
			}
			this->RemoveFromParent();
			FSPPC->ShowNotification(NSLOCTEXT("Game", "ReviewPassed", "审查通过！"));

		}
		else
		{
			FSPPC->ShowNotification(NSLOCTEXT("Game", "Review failed: This content should be accepted!", "审查失败：本条内容应被拒绝！"));}
		}
}

void UDialogueWidget::OnReject()
{
	if (DataAsset)
	{
		if (DataAsset->CorrectAnswer == EGuestReviewAnswer::Reject)
		{
			TargetGuest->RejectFinished();
			this->RemoveFromParent();
			FSPPC->ShowNotification(NSLOCTEXT("Game", "ReviewPassed", "审查通过！"));
		}
		else
		{
			FSPPC->ShowNotification(NSLOCTEXT("Game", "Review failed: This content should be Reject!", "审查失败：本条内容应被接受！"));
		}
	}
}


