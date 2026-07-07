// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NPC/MyRobot.h"
#include "Characters/FSPPlayerController.h"
#include "DataAsset/GuestDA.h"
// Sets default values
AMyRobot::AMyRobot()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMyRobot::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyRobot::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AMyRobot::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AMyRobot::Interactable_Implementation(AActor* Interactor)
{
	AFSPPlayerController* PC = Cast<AFSPPlayerController>(Interactor->GetInstigatorController());
	if (PC && GuestData )
	{
		// 传递数据资产和当前的行索引
		PC->UpdateDialogueUI(GuestData,this);
		
	}
}


