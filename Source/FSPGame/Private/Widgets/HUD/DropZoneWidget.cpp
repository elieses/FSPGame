// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HUD/DropZoneWidget.h"
#include "Blueprint/SlateBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Buildings/BuildingBase.h"
#include "DataAsset/BaseDataAsset.h"
#include "Drag/BuildingDrag.h"
#include "GameFramework/PlayerController.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "DrawDebugHelpers.h"
#include "Characters/FSPPlayerController.h"
#include "AttributeComponent/AttributeComponent.h"


bool UDropZoneWidget::NativeOnDrop(const FGeometry& InGeometry,
	const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	//获取当前正在发生的拖拽操作中的拖拽包
	UBuildingDrag* BuildingOp = Cast<UBuildingDrag>(InOperation);
	if (BuildingOp && BuildingOp->ItemData && BuildingOp->ItemData->ClassToSpawn)
	{
		
		//获取自定义的 FSPPlayerController
		AFSPPlayerController* FSPPC = Cast<AFSPPlayerController>(
			GetWorld()->GetFirstPlayerController()
			);
		if (!FSPPC) return false;
		//获取属性组件
		UAttributeComponent* AttrComp = FSPPC->FindComponentByClass<UAttributeComponent>();
		if (!AttrComp) return false;
		//获取价格
		int32 BuildingCost = BuildingOp->ItemData->Price;
		//获取释放时的绝对屏幕坐
		FVector2D AbsolutePosition = InDragDropEvent.GetScreenSpacePosition();
		//输出校准后的本地像素坐标
		FVector2D ViewportPosition;
		FVector2D ViewportSize;
		USlateBlueprintLibrary::AbsoluteToViewport(
			GetWorld(),
			AbsolutePosition,
			ViewportPosition,
			ViewportSize
			);
		FVector WorldOrigin, WorldDirection;
		// 使用转换后的 ViewportPosition
		//将屏幕上的一个 2D 坐标反投影到 3D 世界空间中，得到一条从摄像机位置出发、穿过屏幕上该点的射线
		if (UGameplayStatics::DeprojectScreenToWorld(
		FSPPC, 
		ViewportPosition,
		WorldOrigin,
		WorldDirection))
		{
			FHitResult HitResult;
			FVector Start = WorldOrigin;
			FVector End = Start + WorldDirection * 100000.f;
	
			FCollisionQueryParams QueryParams;
			QueryParams.AddIgnoredActor(FSPPC->GetPawn());
			//射线检测
			//DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 5.f, 0, 2.f);
			if (GetWorld()->LineTraceSingleByChannel(HitResult,
				Start, End, ECC_GameTraceChannel1, QueryParams))
			{
				float CheckRadius = 100.f; // 依据建筑实际尺寸调整
				FCollisionShape DropShape = FCollisionShape::MakeSphere(CheckRadius);
 
				FCollisionQueryParams CollisionParams;
				CollisionParams.AddIgnoredActor(FSPPC->GetPawn()); // 忽略自己
				bool bOverlapping = GetWorld()->OverlapAnyTestByChannel(
					HitResult.Location,
					FQuat::Identity,
					ECC_GameTraceChannel2, // 或ECC_WorldStatic，看你的建筑物碰撞通道
					DropShape,
					CollisionParams
					);
				if (bOverlapping)
				{
					FSPPC->ShowNotification(NSLOCTEXT("Game",
						"SpaceOccupied", "该位置已被占用！"));
					return false;
				}
				//如果扣钱成功
				if (AttrComp->SpendGold(BuildingCost))
				{
					// 生成建筑
					GetWorld()->SpawnActor<AActor>(
						BuildingOp->ItemData->ClassToSpawn,
						HitResult.Location,
						FRotator::ZeroRotator
					);
					return true;
				}
				else
				{
					//失败
					FSPPC->ShowNotification(NSLOCTEXT("Game", "NotEnoughGold",
						"金币不足！"));
					return false;
				}
			}
		}
	}
	return false;
}
