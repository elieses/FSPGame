// Fill out your copyright notice in the Description page of Project Settings.
#include "Widgets/WidgetComponent/TimeBarComponent.h"
#include "Widgets/HUD/TimeBar.h"
#include "Components/WidgetComponent.h"


#include "Components/ProgressBar.h"

UTimeBarComponent::UTimeBarComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UTimeBarComponent::BeginPlay()
{
	Super::BeginPlay();

}
void UTimeBarComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                      FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UTimeBarComponent::SetTimeBarPercent(float Percent)
{
	if (TimeBarWidget==nullptr)
	{
		TimeBarWidget=Cast<UTimeBar>(GetUserWidgetObject());
	}
	
	if (TimeBarWidget&&TimeBarWidget->TimeBar)
	{
		TimeBarWidget->TimeBar->SetPercent(Percent);
	}
}

