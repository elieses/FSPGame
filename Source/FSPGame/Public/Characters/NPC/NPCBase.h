// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NPCBase.generated.h"


class UNameComponent;
class URemindComponent;
class UTimeBarComponent;
UCLASS()
class FSPGAME_API ANPCBase : public ACharacter
{
	GENERATED_BODY()

public:
	ANPCBase();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	UPROPERTY(VisibleAnywhere)
	UTimeBarComponent* TimeBarComponent;
	UPROPERTY(VisibleAnywhere)
	URemindComponent* RemindComponent;
	UPROPERTY(VisibleAnywhere)
	UNameComponent* NameComponent;
protected:
	virtual void BeginPlay() override;
private:
	

};
