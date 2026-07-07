// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Buildings/BuildingBase.h"
#include "G_Reception.generated.h"

enum class EItemType : uint8;

UCLASS()
class FSPGAME_API AG_Reception : public ABuildingBase
{
	GENERATED_BODY()

public:

	AG_Reception();
	virtual void Tick(float DeltaTime) override;

protected:

	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, Category = "分流配置")
	TMap<EItemType, TSubclassOf<ABuildingBase>> RoutingTable;
	virtual void TryHandover() override;
};
