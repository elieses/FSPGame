// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "RemindComponent.generated.h"


class URemind;


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FSPGAME_API URemindComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:

	URemindComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
								   FActorComponentTickFunction* ThisTickFunction) override;
	
	void SetRemind(const FText&);
	void CloseRemind();
protected:

	virtual void BeginPlay() override;
private:
	UPROPERTY()
    	URemind* RemindWidget;
};
