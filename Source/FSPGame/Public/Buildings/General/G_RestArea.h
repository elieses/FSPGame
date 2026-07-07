// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Buildings/BuildingBase.h"
#include "G_RestArea.generated.h"

UCLASS()
class FSPGAME_API AG_RestArea : public ABuildingBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AG_RestArea();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
