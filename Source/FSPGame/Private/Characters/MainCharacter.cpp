// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/MainCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Characters/FSPPlayerController.h"
#include "Components/SphereComponent.h"
#include"Interface/InteractableInterface.h"
#include"Characters/NPC/Guest.h"
AMainCharacter::AMainCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	// 创建并附加弹簧臂（Spring Arm）
	SpringArm=CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(GetRootComponent());
	//弹簧臂起点
	SpringArm->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	//长度
	SpringArm->TargetArmLength = 800.f;
	//旋转
	SpringArm->SetRelativeRotation(FRotator(-70.f, 0.f, 0.f));
	// 不跟随Pawn旋转
	SpringArm->bUsePawnControlRotation = false;
	// 不继承Yaw，镜头不会随着角色扭头旋转
	SpringArm->bInheritYaw = false;
	//无碰撞
	SpringArm->bDoCollisionTest = false;
	//摄像机组件
	Camera=CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	// 摄像机本身不需要做任何旋转控制
	Camera->bUsePawnControlRotation = false;
	//启用：让角色朝向运动方向旋转
	GetCharacterMovement()->bOrientRotationToMovement = true;
	//旋转方向
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	// 创建并初始化球体组件
	InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
	InteractionSphere->SetupAttachment(RootComponent);
	InteractionSphere->SetSphereRadius(200.f);
	InteractionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// 绑定重叠事件
	InteractionSphere->OnComponentBeginOverlap.AddDynamic(this, &AMainCharacter::OnSphereBeginOverlap);
	InteractionSphere->OnComponentEndOverlap.AddDynamic(this, &AMainCharacter::OnSphereEndOverlap);
	CurrentGuest = nullptr;
}

void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();

}

void AMainCharacter::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this && OtherActor->GetClass()->ImplementsInterface(UInteractableInterface::StaticClass()))
	{
		CurrentGuest = OtherActor;
	}
}

void AMainCharacter::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor == CurrentGuest)
	{
		UE_LOG(LogTemp, Log, TEXT("离开球体范围：%s"), *OtherActor->GetName());
		CurrentGuest = nullptr;
		if (AFSPPlayerController* PC = Cast<AFSPPlayerController>(GetController()))
		{
			PC->ClearDialogueUI();
		}
	}
}


void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//获取速度
	/*GroundSpeed=GetVelocity().Size2D();*/
}


void AMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AMainCharacter::Move(const FInputActionValue& Value)
{
	// 获取输入向量 (X 和 Y)
	FVector2D MovementVector = Value.Get<FVector2D>();
 
	if (Controller != nullptr)
	{
		// 找出前进方向
		float Rotation = SpringArm->GetRelativeRotation().Yaw;
		const FRotator YawRotation(0, Rotation, 0);
		// 获取前向向量 (X轴) 和 右向向量 (Y轴)
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		// 添加移动
		AddMovementInput(ForwardDirection, MovementVector.Y); // W/S 对应向量的 Y
		AddMovementInput(RightDirection, MovementVector.X);  // A/D 对应向量的 X
	}
}

void AMainCharacter::Zoom(const FInputActionValue& Value)
{
	//获取滚轮的输入值。滚轮向上滚动是正数，向下是负数。
	float ZoomDelta = Value.Get<float>();
 
	if (SpringArm && Controller)
	{
		//计算新的目标长度
		float NewTargetLength = SpringArm->TargetArmLength - (ZoomDelta * ZoomSpeed);
 
		//使用 FMath::Clamp 限制范围 
		SpringArm->TargetArmLength = FMath::Clamp(NewTargetLength, MinZoom, MaxZoom);
	}
}

void AMainCharacter::Interact(const FInputActionValue& Value)
{
	if (CurrentGuest&& CurrentGuest->Implements<UInteractableInterface>())
	{
		//使用接口的 Execute_调用检查函数
		bool bCanInteract = IInteractableInterface::Execute_CanInteract(CurrentGuest);

		if (bCanInteract)
		{// 调用接口
			IInteractableInterface::Execute_Interactable(CurrentGuest, this);
		}
	}
}

