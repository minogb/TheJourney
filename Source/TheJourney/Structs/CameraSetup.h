// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraSetup.generated.h"

USTRUCT(BlueprintType)
struct THEJOURNEY_API FCameraSetup
{
	GENERATED_BODY();
public:
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (ClampMin = 0, ClampMax = 10000))
	float MinZoomLevel = 1000.0f;
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (ClampMin = 0, ClampMax = 10000))
	float MaxZoomLevel = 2500.0f;
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (ClampMin = 0, ClampMax = 100))
	float ZoomScaling = 100.0f;
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (ClampMin = 0, ClampMax = 1))
	float DragMultiplier = 0.1f;
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (ClampMin = 0, ClampMax = 10000))
	float DefaultZoom;
};