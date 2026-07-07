// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "MainCharacterAnimInstance.generated.h"

class AMainCharacter;
class UCharacterMovementComponent;
UCLASS()
class FSPGAME_API UMainCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

	public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
	UPROPERTY(BlueprintReadOnly)
	AMainCharacter* MainCharacter;
	UPROPERTY(BlueprintReadOnly)
	UCharacterMovementComponent* MovementComponent;
	UPROPERTY(BlueprintReadOnly,Category = "Movement")
	float GroundSpeed;
};
