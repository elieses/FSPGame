// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AttributeWidget.generated.h"

class UTextBlock;
class UAttributeComponent;
/**
 * 
 */
UCLASS()
class FSPGAME_API UAttributeWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	
	// 初始化时由外部传入组件引用
	UFUNCTION(BlueprintCallable, Category="Attribute")
	void InitializeAttribute(UAttributeComponent* AttributeComp);
	

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock>GoldText;
	
protected:
	// 当前绑定的Component
	UPROPERTY()
	TObjectPtr<UAttributeComponent> BoundAttributeComp;
 
	virtual void NativeConstruct() override;
 
	// 响应金币变化的回调
	UFUNCTION()
	void OnGoldChanged(int32 NewGold);
	UFUNCTION()
	void HandleGoldChanged(int32 NewGold);

};
