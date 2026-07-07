// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NPC/NPCbaseAnimInstance.h"
#include "Characters/NPC/NPCBase.h"
#include "GameFramework/CharacterMovementComponent.h"

void UNPCbaseAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	NPCCharacter=Cast<ANPCBase>(TryGetPawnOwner());
	if (NPCCharacter)
	{
		MovementComponent=NPCCharacter->GetCharacterMovement();
		
	}
}

void UNPCbaseAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (NPCCharacter || MovementComponent)
	{
		const FVector Velocity = MovementComponent->Velocity;
		GroundSpeed = Velocity.Size2D();
	}
}
