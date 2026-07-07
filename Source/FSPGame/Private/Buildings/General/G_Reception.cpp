// Fill out your copyright notice in the Description page of Project Settings.


#include "Buildings/General/G_Reception.h"
#include "DataAsset/GuestDA.h"
#include"Buildings/WorkPackage/WorkPackage.h"
// Sets default values
AG_Reception::AG_Reception()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AG_Reception::BeginPlay()
{
	Super::BeginPlay();
	
}

void AG_Reception::TryHandover()
{
	if (CurrentPackage)
	{
		if (RoutingTable.Contains(CurrentPackage->ItemType))
		{
			TargetBuildingClass = RoutingTable[CurrentPackage->ItemType];
		}
		else
		{
			TargetBuildingClass = nullptr;
		}
	}
	
	Super::TryHandover();
}

// Called every frame
void AG_Reception::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

