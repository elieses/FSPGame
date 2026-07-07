// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/WidgetComponent/RemindComponent.h"
#include "Widgets/HUD/Remind.h"
#include "Components/TextBlock.h"
// Sets default values for this component's properties
URemindComponent::URemindComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}
void URemindComponent::BeginPlay()
{
	Super::BeginPlay();

	
}

void URemindComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


}

void URemindComponent::SetRemind(const FText&Message)
{
	if (RemindWidget==nullptr)
	{
		RemindWidget=Cast<URemind>(GetUserWidgetObject());
	}
	if (RemindWidget&&RemindWidget->RemindBlock)
	{
		RemindWidget->RemindBlock->SetText(Message);
	}
}

void URemindComponent::CloseRemind()
{
	RemindWidget->RemoveFromParent();
}

