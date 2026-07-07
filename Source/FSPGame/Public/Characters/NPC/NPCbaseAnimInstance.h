// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "NPCbaseAnimInstance.generated.h"

class UCharacterMovementComponent;
class ANPCBase;

UCLASS()
class FSPGAME_API UNPCbaseAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	UPROPERTY(BlueprintReadOnly)
	ANPCBase* NPCCharacter;
	UPROPERTY(BlueprintReadOnly)
	UCharacterMovementComponent* MovementComponent;
	UPROPERTY(BlueprintReadOnly,Category = "Movement")
	float GroundSpeed;
};
