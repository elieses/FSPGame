// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeComponent/AttributeComponent.h"

UAttributeComponent::UAttributeComponent()
{

	PrimaryComponentTick.bCanEverTick = true;
}



void UAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

}


// Called every frame
void UAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                        FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UAttributeComponent::SetGold(int32 NewGold)
{
	if (Gold != NewGold)
	{
		Gold = NewGold;
		OnGoldChanged.Broadcast(Gold);
	}
}
 
void UAttributeComponent::AddGold(int32 Delta)
{
	if (Delta != 0)
	{
		SetGold(Gold + Delta);
		OnGoldChanged.Broadcast(Gold);
	}
}

bool UAttributeComponent::SpendGold(int32 Amount)
{
	if (Gold >= Amount)
	{
		Gold -= Amount;
		// 记得广播通知 UI 更新
		OnGoldChanged.Broadcast(Gold);
		return true;
	}
	return false; // 金币不足
}

int32 UAttributeComponent::GetCurrentGold()
{
	return Gold;
}
