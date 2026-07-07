// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/WidgetComponent/NameComponent.h"
#include "Widgets/HUD/FSPNameWidget.h"
#include "Buildings/BuildingBase.h"
#include "DataAsset/BuildingDataAsset.h"
#include"Characters/NPC/Guest.h"
#include "Characters/NPC/MyRobot.h"
#include "Characters/NPC/Staff.h"
#include "DataAsset/EmployeeDataAsset.h"
#include "DataAsset/GuestDA.h"
  
// Sets default values for this component's properties
UNameComponent::UNameComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UNameComponent::BeginPlay()
{
	Super::BeginPlay();

	// 获取挂载的Widget实例
	UUserWidget* NewWidget = Cast<UUserWidget>(GetUserWidgetObject());
	NameWidget = Cast<UFSPNameWidget>(NewWidget);
 
	if (NameWidget)
	{
		AActor* OwnerActor = GetOwner();
		if (ABuildingBase* BB=Cast<ABuildingBase>(OwnerActor))
		{
			FText ActorLabel = BB->BuildingData->ItemName;
			NameWidget->SetNameText(ActorLabel);
		}
		if (AStaff* St=Cast<AStaff>(OwnerActor))
		{
			FText ActorLabel = St->StaffData->ItemName;
			NameWidget->SetNameText(ActorLabel);
		}
		if (AGuest* Gt=Cast<AGuest>(OwnerActor))
		{
			FText ActorLabel = Gt->GuestData->ItemName;
			NameWidget->SetNameText(ActorLabel);
		}
		if (AMyRobot* RB=Cast<AMyRobot>(OwnerActor))
		{
			FText ActorLabel = RB->GuestData->ItemName;
			NameWidget->SetNameText(ActorLabel);
		}
	}
}


// Called every frame
void UNameComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

