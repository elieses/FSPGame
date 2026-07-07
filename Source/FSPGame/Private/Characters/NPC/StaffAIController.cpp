// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NPC/StaffAIController.h"
#include "Characters/NPC/Staff.h"
#include "GameFramework/Actor.h"

// Sets default values
AStaffAIController::AStaffAIController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AStaffAIController::BeginPlay()
{
	Super::BeginPlay();
	
}
// Called every frame
void AStaffAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
