// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Uitls/WidgetUtils.h"

int32 UWidgetUtils::GetIndexFromPosion(const FIntPoint& Position, const int32 Columns)
{
	return Position.X+Position.Y*Columns;
}
