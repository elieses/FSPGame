// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseDataAsset.h"
#include "GuestDA.generated.h"

UENUM(BlueprintType)
enum class EGuestReviewAnswer : uint8
{
	Accept,
	Reject
};
UENUM(BlueprintType)
enum class EItemType : uint8
{
	None,
	ElectronicData,
	Trace,
	Medicine,
};
UCLASS()
class FSPGAME_API UGuestDA : public UBaseDataAsset
{
	GENERATED_BODY()

	public:
	//对话
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue", meta = (MultiLine = true))
	TArray<FText> DialogueLines;

	// 正确答案（Accept/Reject）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "审查")
	EGuestReviewAnswer CorrectAnswer;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "鉴定项目")
	EItemType ItemType;
};
