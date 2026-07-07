// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h" 

#include "BuildingPawn.generated.h"

class UFloatingPawnMovement;

class UCameraComponent;
class USpringArmComponent;


UCLASS()
class FSPGAME_API ABuildingPawn : public APawn
{
	GENERATED_BODY()

public:
	ABuildingPawn();
	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void Move(const FInputActionValue& Value);
	void Zoom(const FInputActionValue& Value);
	void Rotate(const FInputActionValue& Value);
	
protected:

	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Movement")
	UFloatingPawnMovement* FloatingMovement;
	
	
	// 缩放速度 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float ZoomSpeed = 50.f;
	// 最小缩放距离 (最近看多近) 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MinZoom = 300.f;
	// 最大缩放距离 (最远看多远) 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MaxZoom = 1500.f;
	
	
	
	//旋转速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float RotationSpeed = 100.0f;

	// 地图边界（世界坐标，单位cm）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Limits")
	float MinX = -5000.f;
 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Limits")
	float MaxX = 5000.f;
 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Limits")
	float MinY = -5000.f;
 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Limits")
	float MaxY = 5000.f;
	// 边缘触发的像素宽度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|EdgeScroll")
	float EdgeMargin = 50.f;
 
	// 边缘滚动的速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|EdgeScroll")
	float EdgeScrollSpeed = 800.f;
	// 是否开启边缘滚动
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|EdgeScroll")
	bool bEnableEdgeScroll = true;
	

	
private:
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* Camera;
	float TargetArmYaw;
	//边缘检测
	void HandleEdgeScroll(float DeltaTime);
};
