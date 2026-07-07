// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "StaffAIController.generated.h"

UCLASS()
class FSPGAME_API AStaffAIController : public AAIController
{
	GENERATED_BODY()

public:

	AStaffAIController();
	virtual void Tick(float DeltaTime) override;
protected:
	virtual void BeginPlay() override;
};
