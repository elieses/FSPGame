// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NPC/NPCBase.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Components/WidgetComponent.h"
#include "Widgets/WidgetComponent/RemindComponent.h"
#include "Widgets/WidgetComponent/TimeBarComponent.h"
#include "Widgets/WidgetComponent/NameComponent.h"

// Sets default values
ANPCBase::ANPCBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	GetCharacterMovement()->bOrientRotationToMovement=true;
	bUseControllerRotationPitch=false;
	bUseControllerRotationYaw=false;
	bUseControllerRotationRoll=false;
	GetCharacterMovement()->MaxAcceleration = 400.f;
	TimeBarComponent = CreateDefaultSubobject<UTimeBarComponent>(TEXT("TimeBar"));
	TimeBarComponent->SetupAttachment(GetRootComponent());
	RemindComponent=CreateDefaultSubobject<URemindComponent>(TEXT("Remind"));
	RemindComponent->SetupAttachment(GetRootComponent());
	NameComponent=CreateDefaultSubobject<UNameComponent>(TEXT("Name"));
	NameComponent->SetupAttachment(GetRootComponent());
}

// Called when the game starts or when spawned
void ANPCBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ANPCBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ANPCBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

