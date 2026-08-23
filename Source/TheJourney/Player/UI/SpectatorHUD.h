// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SpectatorHUD.generated.h"

/**
 * 
 */
UCLASS(abstract)
class THEJOURNEY_API ASpectatorHUD : public AHUD
{
	GENERATED_BODY()


protected:
	//UPROPERTY()
	//TObjectPtr<UStrategyUI> UIWidget;
	//UPROPERTY(EditAnywhere, Category = "UI")
	//TSubclassOf<UStrategyUI> UIWidgetClass;
	bool bDrawBox = false;
	FVector2D BoxStart;
	FVector2D BoxSize;
	FVector2D BoxCurrentPosition;
	UPROPERTY(EditAnywhere, Category = "UI")
	FLinearColor SelectionBoxColor;
	TArray<APawn*> HighlightedUnits;
	void HighlightUnits(TArray<APawn*> Units, bool Highlight);
	virtual void DrawHUD() override;
public:
	virtual void BeginPlay() override;
	void DragSelectUpdate(FVector2D Start, FVector2D WidthAndHeight, FVector2D CurrentPosition, bool bDraw);
	UFUNCTION(BlueprintPure)
	const TArray<APawn*>& GetHighlightedUnits();
};
