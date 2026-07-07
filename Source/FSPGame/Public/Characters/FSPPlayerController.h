// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "FSPPlayerController.generated.h"

class UShowDate;
class UBaseDataAsset;
class UUserWidget;
class UNotificationWidget;
class UAttributeWidget;
class UAttributeComponent;
class UBuildingDrag;
class UInputMappingContext;
class UInputAction;
class UHUD_Widget;
class UInventoryComponent;
UCLASS()
class FSPGAME_API AFSPPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	
	AFSPPlayerController();
	bool bBuilderMode;
	//对话框
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> DialogueWidgetClass;
	// UI 实例
	UPROPERTY()
	UUserWidget* DialogueWidgetInstance;
	//更新 UI 内容
	void UpdateDialogueUI(UBaseDataAsset* Data,AActor*Guest);
	// 被调用以移除 UI
	void ClearDialogueUI();
	
	// 需要在编辑器中指派或运行时查找
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Possession")
	APawn* HumanPawnRef;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Possession")
	APawn* BuildingPawnRef;
	//提示信息
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowNotification(const FText& Message);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UNotificationWidget> NotificationWidgetClass;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAttributeComponent> Attributes;
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void Tick(float DeltaTime) override;
	//当控制器成功控制一个 Pawn 时
	virtual void OnPossess(APawn* InPawn) override;
 
	void HandleMove(const FInputActionValue& Value);
	void HandleZoom(const FInputActionValue& Value);
	void HandleRotate(const FInputActionValue& Value);
	void HandleSwitch(const FInputActionValue& Value);
	void HandleInteract(const FInputActionValue& Value);
	void HandleDemolish();
	
	void SetMode(bool bToBuilder); 
	void SetInputMappingContext(UInputMappingContext* Context);
	
	void CreateAttributeWidget();
	void CreateStopButton();
	void CreateDateWidget();
private:

	UFUNCTION(BlueprintCallable)
	void Togglebag();
	TWeakObjectPtr<UInventoryComponent> InventoryComponent;
	UPROPERTY(EditDefaultsOnly, Category="HUD")
	TEnumAsByte<ECollisionChannel> ItemTaceChannel;
	//状态
	
	UPROPERTY(EditDefaultsOnly, Category="AttributeWidget")
	TSubclassOf<UAttributeWidget> AttributeWidgetClass;
	TObjectPtr<UAttributeWidget> AttributeWidget;

	UPROPERTY(EditDefaultsOnly, Category="StopButtonWidget")
	TSubclassOf<UUserWidget> StopButtoncClass;
	TObjectPtr<UUserWidget> StopButton;
	
	UPROPERTY(EditDefaultsOnly, Category="DateWidget")
	TSubclassOf<UShowDate> DateWidgetClass;
	TObjectPtr<UShowDate> DateWidget;
	//拖拽
	TWeakObjectPtr<UBuildingDrag> CurrentBuildingDragOp;
	
	// IMC对应模式输入方案
	UPROPERTY(EditAnywhere, Category="Input")
	UInputMappingContext* IMC_Default;
	UPROPERTY(EditAnywhere, Category="Input")
	UInputMappingContext* IMC_Builder;
	// Input Actions
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* IA_Move;
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* IA_Interact;
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* IA_Zoom;
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* IA_Rotate;
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* IA_Switch;
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* IA_Togglebag;
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_Demolish;
};
