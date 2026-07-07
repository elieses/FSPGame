// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/FSPPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Buildings/BuildingBase.h"
#include "Characters/BuildingPawn.h"
#include "Characters/MainCharacter.h"
#include "Widgets/HUD/HUD_Widget.h"
#include "Kismet/GameplayStatics.h"
#include "InventoryManagement/Components/InventoryComponent.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Drag/BuildingDrag.h"
#include "DataAsset/ItemDataAsset.h"
#include "Blueprint/WidgetBlueprintLibrary.h" 
#include "Blueprint/WidgetLayoutLibrary.h"
#include "AttributeComponent/AttributeComponent.h"
#include "Widgets/HUD/AttributeWidget.h"
#include "Widgets/HUD/NotificationWidget.h"
#include "Blueprint/UserWidget.h"
#include "Characters/NPC/Guest.h"
#include "Characters/NPC/Staff.h"
#include "DataAsset/GuestDA.h"
#include "Widgets/HUD/DialogueWidget.h"
#include "Widgets/HUD/ShowDate.h"
#include"DataAsset/BuildingDataAsset.h"
AFSPPlayerController::AFSPPlayerController()
{
	bShowMouseCursor = false;
	bBuilderMode = false;

    Attributes=CreateDefaultSubobject<UAttributeComponent>(FName("Attributes"));
}



void AFSPPlayerController::BeginPlay()
{
	Super::BeginPlay();
    //找人
    HumanPawnRef = Cast<APawn>(UGameplayStatics::GetActorOfClass(this, AMainCharacter::StaticClass()));
    BuildingPawnRef = Cast<APawn>(UGameplayStatics::GetActorOfClass(this, ABuildingPawn::StaticClass()));
    // 初始映射情景
	SetInputMappingContext(IMC_Default);
    bShowMouseCursor = false;
    InventoryComponent=FindComponentByClass<UInventoryComponent>();

    //CreateHUD_Widget();
    //创建状态栏
    CreateAttributeWidget();
    CreateStopButton();
    CreateDateWidget();
} 
//切换Mode
void AFSPPlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    if (InPawn == BuildingPawnRef)
    {
        SetMode(true);
    }
    else
    {
        SetMode(false);
    }
}
void AFSPPlayerController::SetMode(bool bToBuilder)
{
    
    bBuilderMode = bToBuilder;
    if (bBuilderMode)
    {
        // 切建筑模式
        ClearDialogueUI();
        SetInputMappingContext(IMC_Builder);
        bShowMouseCursor = true;
        FInputModeGameAndUI inputMode;
        inputMode.SetHideCursorDuringCapture(false);
        SetInputMode(inputMode);
    }
    else
    {
        // 切人类模式
        SetInputMappingContext(IMC_Default);
        
        FInputModeGameOnly inputMode;
        SetInputMode(inputMode);
        if (InventoryComponent.IsValid() &&InventoryComponent->bInventoryMenuOpen)
        {
            InventoryComponent->ToggleInventoryMenu();
        }
        bShowMouseCursor = false;
    }
}
void AFSPPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    //绑定操作
    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
    {
        EnhancedInput->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AFSPPlayerController::HandleMove);
        EnhancedInput->BindAction(IA_Zoom, ETriggerEvent::Triggered, this, &AFSPPlayerController::HandleZoom);
        EnhancedInput->BindAction(IA_Rotate, ETriggerEvent::Started, this, &AFSPPlayerController::HandleRotate);
        EnhancedInput->BindAction(IA_Switch, ETriggerEvent::Started, this, &AFSPPlayerController::HandleSwitch);
        EnhancedInput->BindAction(IA_Togglebag, ETriggerEvent::Started, this, &AFSPPlayerController::Togglebag);
        EnhancedInput->BindAction(IA_Interact, ETriggerEvent::Started, this, &AFSPPlayerController::HandleInteract);
        EnhancedInput->BindAction(IA_Demolish,
            ETriggerEvent::Started,
            this,
            &AFSPPlayerController::HandleDemolish);
    }
}
void AFSPPlayerController::HandleDemolish()
{
    if (ABuildingPawn* BP = Cast<ABuildingPawn>(GetPawn()))
    {
        FHitResult Hit;
        if (GetHitResultUnderCursor(ECC_GameTraceChannel2, false, Hit))
        {
            AActor* HitActor = Hit.GetActor();
            // 尝试转换成建筑基类
            ABuildingBase* Building = Cast<ABuildingBase>(HitActor);
            // 获取建筑成本
            if (Building && Building->BuildingData && Attributes)
            {
                float RefundAmount = Building->BuildingData->Price * 0.75f;
                //返还金币到属性组件
                Attributes->AddGold(RefundAmount); 
                //视觉反馈：显示通知
                FText RefundMsg = FText::Format(NSLOCTEXT("UI",
                    "Refund",
                    "已拆除！返还 {0} 金币"), FText::AsNumber(RefundAmount));
                ShowNotification(RefundMsg);
                //正式消除
                Building->Destroy();
            }
            AStaff* Staff = Cast<AStaff>(HitActor);
            if (Staff && Attributes)
            {
                //视觉反馈：显示通知
                FText RefundMsg = NSLOCTEXT("UI", "Refund", "已解雇");
                ShowNotification(RefundMsg);
                //正式消除
                Staff->Destroy();
            }
        }
    }
}
void AFSPPlayerController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
}

void AFSPPlayerController::SetInputMappingContext(UInputMappingContext* Context)
{
    //告诉子系统用哪个输入映射情景
    if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        Subsystem->ClearAllMappings();
        if (Context)
        {
            Subsystem->AddMappingContext(Context, 0);
        }
    }
}
void AFSPPlayerController::HandleMove(const FInputActionValue& Value)
{
    if (ABuildingPawn* BP = Cast<ABuildingPawn>(GetPawn()))
    {
        BP->Move(Value);
    }
    else if (AMainCharacter* MC = Cast<AMainCharacter>(GetPawn()))
    {
        MC->Move(Value);
    }
}
 
void AFSPPlayerController::HandleZoom(const FInputActionValue& Value)
{
    if (ABuildingPawn* BP = Cast<ABuildingPawn>(GetPawn()))
    {
        BP->Zoom(Value);
    }
    else if (AMainCharacter* MC = Cast<AMainCharacter>(GetPawn()))
    {
        MC->Zoom(Value);
    }
}
 
void AFSPPlayerController::HandleRotate(const FInputActionValue& Value)
{
    if (ABuildingPawn* BP = Cast<ABuildingPawn>(GetPawn()))
    {
        BP->Rotate(Value);
    }
}
 
void AFSPPlayerController::HandleSwitch(const FInputActionValue& Value)
{
    APawn* CurrentPawn = GetPawn();
    APawn* TargetPawn = nullptr;
    if (CurrentPawn == HumanPawnRef && BuildingPawnRef)
    {
        TargetPawn = BuildingPawnRef;
    }
    else if (CurrentPawn == BuildingPawnRef && HumanPawnRef)
    {
        TargetPawn = HumanPawnRef;
    }
 
    if (TargetPawn)
    {
        SetViewTargetWithBlend(TargetPawn, 0.5f, VTBlend_Cubic, 1.0f, true);
        Possess(TargetPawn);
    }
}

void AFSPPlayerController::HandleInteract(const FInputActionValue& Value)
{
    if (AMainCharacter* MC = Cast<AMainCharacter>(GetPawn()))
    {
        UE_LOG(LogTemp, Warning, TEXT("222"));
        MC->Interact(Value);
    }
}


void AFSPPlayerController::Togglebag()
{
    if (!InventoryComponent.IsValid())
    {
        return;
    }
    InventoryComponent->ToggleInventoryMenu();
}


void AFSPPlayerController::CreateAttributeWidget()
{
    if (AttributeWidgetClass)
    {
        AttributeWidget=CreateWidget<UAttributeWidget>(this,AttributeWidgetClass);
        if (IsValid(AttributeWidget))
        {
            AttributeWidget->AddToViewport();
            AttributeWidget->InitializeAttribute(Attributes);
        }
    }
}

void AFSPPlayerController::CreateStopButton()
{
    if (StopButtoncClass)
    {
        StopButton=CreateWidget<UUserWidget>(this,StopButtoncClass);
        if (IsValid(StopButton))
        {
            StopButton->AddToViewport();
        }
    }
}

void AFSPPlayerController::CreateDateWidget()
{
    if (DateWidgetClass)
    {
        DateWidget=CreateWidget<UShowDate>(this,DateWidgetClass);
        if (IsValid(DateWidget))
        {
            DateWidget->AddToViewport();
        }
    }
}


void AFSPPlayerController::ShowNotification(const FText& Message)
{
    if (!NotificationWidgetClass) return;
    UNotificationWidget* Widget = CreateWidget<UNotificationWidget>(this, NotificationWidgetClass);
    if (Widget)
    {
        Widget->AddToViewport();
        Widget->ShowMessage(Message);
    }
}
void AFSPPlayerController::UpdateDialogueUI(UBaseDataAsset* Data,AActor*Guest)
{
    if (!Data || !DialogueWidgetClass) return;
    if (!DialogueWidgetInstance)
    {
        DialogueWidgetInstance = CreateWidget<UUserWidget>(this, DialogueWidgetClass);
        DialogueWidgetInstance->AddToViewport();
        if (UDialogueWidget* GuestDialogue=Cast<UDialogueWidget>(DialogueWidgetInstance))
        {
            if (AGuest*Gt=Cast<AGuest>(Guest))
            {
                GuestDialogue->TargetGuest=Gt;
            }
        }  
        this->bShowMouseCursor = true;
        FInputModeGameAndUI InputMode;
        InputMode.SetWidgetToFocus(DialogueWidgetInstance->TakeWidget());
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock); 
        SetInputMode(InputMode);
    }
    if (UDialogueWidget* TypedWidget = Cast<UDialogueWidget>(DialogueWidgetInstance))
    {
        if (const UGuestDA* GuestData = Cast<UGuestDA>(Data))
        {
            TypedWidget->SetupDialogue(GuestData);
        }
    }
    
}

void AFSPPlayerController::ClearDialogueUI()
{
    if (DialogueWidgetInstance)
    {
        DialogueWidgetInstance->RemoveFromParent();
        DialogueWidgetInstance = nullptr; 
    }
}