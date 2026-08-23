// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/SpectatorHUD.h"
#include "Interfaces/ControllableInterface.h"
#include "Player/SpectatorController.h"

void ASpectatorHUD::BeginPlay()
{
	Super::BeginPlay();

	// spawn the UI widget
	//UIWidget = CreateWidget<UStrategyUI>(GetOwningPlayerController(), UIWidgetClass);
	//check(UIWidget);

	// add the UI widget to the screen
	//UIWidget->AddToViewport(0);
}

void ASpectatorHUD::DragSelectUpdate(FVector2D Start, FVector2D WidthAndHeight, FVector2D CurrentPosition, bool bDraw)
{
	// copy the selection box data
	bDrawBox = bDraw;
	BoxStart = Start;
	BoxSize = WidthAndHeight;
	BoxCurrentPosition = CurrentPosition;

}
void ASpectatorHUD::HighlightUnits(TArray<APawn*> Units, bool Highlight) {
	if (Highlight) {
		TArray<APawn*> removeUnits;
		for (APawn* cPawn : HighlightedUnits)
		{
			if (!Units.Contains(cPawn)) {
				removeUnits.AddUnique(cPawn);
			}
		}
		for (APawn* cPawn : removeUnits) {
			HighlightedUnits.Remove(cPawn);
			if (cPawn && cPawn->Implements<UControllableInterface>()) {
				IControllableInterface::Execute_Highlight(cPawn, false);
			}
		}
	}
	for (APawn* cPawn : Units)
	{
		if (cPawn && cPawn->Implements<UControllableInterface>()) {
			IControllableInterface::Execute_Highlight(cPawn, Highlight);

			if (Highlight) {
				HighlightedUnits.AddUnique(cPawn);
			}
			else {
				HighlightedUnits.Remove(cPawn);
			}
		}
	}
}
const TArray<APawn*>& ASpectatorHUD::GetHighlightedUnits()
{
	return HighlightedUnits;
}
void ASpectatorHUD::DrawHUD()
{
	Super::DrawHUD();
	if (bDrawBox)
	{
		//todo draw edge outline
		DrawRect(SelectionBoxColor, BoxStart.X, BoxStart.Y, BoxSize.X, BoxSize.Y);
		TArray<APawn*> BoxedUnits;
		//todo improve selection
		GetActorsInSelectionRectangle(BoxStart, BoxCurrentPosition, BoxedUnits, false,false);
		HighlightUnits(BoxedUnits,true);
	}
	else{
		HighlightUnits(HighlightedUnits, false);
	}
	if (ASpectatorController* PC = Cast<ASpectatorController>(GetOwningPlayerController()))
	{
		TArray<APawn*> SelectedUnits = PC->GetSelectedUnits();
		//UIWidget->SetSelectedUnitsCount(SelectedUnits.Num());
		// process each selected unit
		for (APawn* CurrentUnit : SelectedUnits)
		{
			if (IsValid(CurrentUnit))
			{
				FVector2D ScreenCoords;
				if (PC->ProjectWorldLocationToScreen(CurrentUnit->GetActorLocation(), ScreenCoords, true))
				{
					// draw a selection string near the unit
					const FString SelectionString = "Selected";
					DrawText(SelectionString, FColor::White, ScreenCoords.X - 25.0f, ScreenCoords.Y + 25.0f, nullptr, 1.5f);
				}
			}

		}
	}

}
