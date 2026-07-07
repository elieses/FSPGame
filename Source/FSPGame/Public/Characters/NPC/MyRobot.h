// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPCBase.h"
#include "Interface/InteractableInterface.h"
#include "MyRobot.generated.h"

class UGuestDA;

UCLASS()
class FSPGAME_API AMyRobot : public ANPCBase, public IInteractableInterface
{
	GENERATED_BODY()

public:
	AMyRobot();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UGuestDA* GuestData;
	// 接口实现
	virtual void Interactable_Implementation(AActor* Interactor) override;

protected:
	virtual void BeginPlay() override;
};
