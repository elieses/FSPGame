// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"
//动态多播委托声明。参数为最新金币数
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGoldChanged, int32, NewGold);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FSPGAME_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAttributeComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
							   FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	int32 Gold=200;

	UPROPERTY(BlueprintAssignable, Category = "Attribute|Event")
	FOnGoldChanged OnGoldChanged;
	
	// 增减金币/设置金币
	UFUNCTION(BlueprintCallable, Category = "Attribute")
	void SetGold(int32 NewGold);
 
	UFUNCTION(BlueprintCallable, Category = "Attribute")
	void AddGold(int32 Delta);
	
	UFUNCTION(BlueprintCallable, Category = "Attribute")
	bool SpendGold(int32 Delta);
	UFUNCTION(BlueprintCallable, Category = "Attribute")
	int32 GetCurrentGold();
protected:
	virtual void BeginPlay() override;

private:
	
};
