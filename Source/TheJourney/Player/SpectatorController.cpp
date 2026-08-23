#include "Player/SpectatorController.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerController.h"
#include "Materials/Material.h"
#include "Engine/World.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "InputMappingContext.h"
#include "InputActionValue.h"
#include "Engine/CollisionProfile.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"
#include "Engine/OverlapResult.h"
#include "Interfaces/QueueableInterface.h"
#include "Interfaces/ControllableInterface.h"
#include "PlayerSpectator.h"
#include "UI/SpectatorHUD.h"
#include "DrawDebugHelpers.h"
#include "MovementTarget.h"


ASpectatorController::ASpectatorController()
{
	// mouse cursor should always be shown
	bShowMouseCursor = true;
	ControllerState.AddModifier = false;
	ControllerState.AlternateModifier = false;
	ControllerState.ControlModifier = false;
}

void ASpectatorController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			UInputMappingContext* ChosenContext = nullptr;
			ChosenContext = MouseMappingContext;
			Subsystem->AddMappingContext(ChosenContext, 0);
		}
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
		{
			// Camera
			EnhancedInputComponent->BindAction(MoveCameraAction, ETriggerEvent::Triggered, this, &ASpectatorController::MoveCamera);
			EnhancedInputComponent->BindAction(ZoomCameraAction, ETriggerEvent::Triggered, this, &ASpectatorController::ZoomCamera);
			EnhancedInputComponent->BindAction(ResetCameraAction, ETriggerEvent::Triggered, this, &ASpectatorController::ResetCamera);

			EnhancedInputComponent->BindAction(SelectClickAction, ETriggerEvent::Started, this, &ASpectatorController::SelectClickStarted);
			EnhancedInputComponent->BindAction(SelectClickAction, ETriggerEvent::Triggered, this, &ASpectatorController::SelectClickTriggered);
			EnhancedInputComponent->BindAction(SelectClickAction, ETriggerEvent::Completed, this, &ASpectatorController::SelectClickCompleted);

			EnhancedInputComponent->BindAction(AddModifierAction, ETriggerEvent::Triggered, this, &ASpectatorController::AddModifier);
			EnhancedInputComponent->BindAction(AddModifierAction, ETriggerEvent::Completed, this, &ASpectatorController::AddModifier);
			EnhancedInputComponent->BindAction(AddModifierAction, ETriggerEvent::Canceled, this, &ASpectatorController::AddModifier);

			EnhancedInputComponent->BindAction(AlternateModifierAction, ETriggerEvent::Triggered, this, &ASpectatorController::AlternateModifier);
			EnhancedInputComponent->BindAction(AlternateModifierAction, ETriggerEvent::Completed, this, &ASpectatorController::AlternateModifier);
			EnhancedInputComponent->BindAction(AlternateModifierAction, ETriggerEvent::Canceled, this, &ASpectatorController::AlternateModifier);

			EnhancedInputComponent->BindAction(ControlModifierAction, ETriggerEvent::Triggered, this, &ASpectatorController::ControlModifier);
			EnhancedInputComponent->BindAction(ControlModifierAction, ETriggerEvent::Completed, this, &ASpectatorController::ControlModifier);
			EnhancedInputComponent->BindAction(ControlModifierAction, ETriggerEvent::Canceled, this, &ASpectatorController::ControlModifier);

			EnhancedInputComponent->BindAction(LockAction, ETriggerEvent::Triggered, this, &ASpectatorController::LockTriggered);
			EnhancedInputComponent->BindAction(LockAction, ETriggerEvent::Completed, this, &ASpectatorController::LockCompleted);
			EnhancedInputComponent->BindAction(LockAction, ETriggerEvent::Started, this, &ASpectatorController::LockStarted);

			EnhancedInputComponent->BindAction(InteractHoldAction, ETriggerEvent::Started, this, &ASpectatorController::InteractHoldStarted);
			EnhancedInputComponent->BindAction(InteractHoldAction, ETriggerEvent::Triggered, this, &ASpectatorController::InteractHoldTriggered);

			EnhancedInputComponent->BindAction(InteractClickAction, ETriggerEvent::Started, this, &ASpectatorController::InteractClickStarted);
			EnhancedInputComponent->BindAction(InteractClickAction, ETriggerEvent::Completed, this, &ASpectatorController::InteractClickCompleted);

			EnhancedInputComponent->BindAction(PanCameraAction, ETriggerEvent::Started, this, &ASpectatorController::StartPanning);
			EnhancedInputComponent->BindAction(PanCameraAction, ETriggerEvent::Completed, this, &ASpectatorController::StopPanning); 

			EnhancedInputComponent->BindAction(DeselectAction, ETriggerEvent::Completed, this, &ASpectatorController::DeselectAll);

			EnhancedInputComponent->BindAction(MoveMouseAction, ETriggerEvent::Triggered, this, &ASpectatorController::MoveMouse);
		}
	}
}

void ASpectatorController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	PlayerSpectator = Cast<APlayerSpectator>(InPawn);
	SpectatorHUD = Cast<ASpectatorHUD>(GetHUD());
}
const TArray<APawn*>& ASpectatorController::GetSelectedUnits()
{
	return ControllerState.SelectedUnits;
}
void ASpectatorController::DoMoveMouseOnTick(float DeltaTime) {

	if (ControllerState.Locked) {
		return;
	}
	if (GEngine->GameViewport)
	{
		FVector2D location;
		if (!GEngine || !GetWorld() || !GetWorld()->GetGameViewport() || !GEngine->GameViewport || !GetWorld()->GetGameViewport()->IsFocused(GEngine->GameViewport->Viewport) || !GEngine->GameViewport->GetMousePosition(location)) {
			return;
		}
		int sizeX, sizeY;
		GetViewportSize(sizeX, sizeY);
		float xMod = 0, yMod = 0;
		if (location.X > (sizeX - EdgeScrollingStart)) {
			xMod = 1;
		}
		else if (location.X < EdgeScrollingStart) {
			xMod = -1;
		}
		if (location.Y > (sizeY - EdgeScrollingStart)) {
			yMod = 1;
		}
		else if (location.Y < EdgeScrollingStart) {
			yMod = -1;//todo percent close to increase/decreese speed
		}
		if (yMod != 0 || xMod != 0) {
			FRotator ForwardRot = PlayerSpectator->GetForwardRotator();
			ForwardRot.Pitch = 0.0f;
			FRotator RightRot = PlayerSpectator->GetForwardRotator();
			ForwardRot.Pitch = 0.0f;
			ForwardRot.Roll = 0.0f;
			if (yMod != 0) {
				if (PlayerSpectator)
					PlayerSpectator->Move(ForwardRot.RotateVector(FVector::ForwardVector), yMod * EdgeScrollingMultiplier * -1);
			}

			if (xMod != 0) {
				if (PlayerSpectator)
					PlayerSpectator->Move(RightRot.RotateVector(FVector::RightVector), xMod * EdgeScrollingMultiplier);
			}
		}
	}
}
void ASpectatorController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	DoMoveMouseOnTick(DeltaTime);
}
void ASpectatorController::MoveCamera(const FInputActionValue& Value)
{
	if (ControllerState.ControlModifier || ControllerState.Locked) {
		return;
	}
	FVector2D InputVector = Value.Get<FVector2D>();
	FRotator ForwardRot = PlayerSpectator->GetForwardRotator();
	ForwardRot.Pitch = 0.0f;
	FRotator RightRot = PlayerSpectator->GetForwardRotator();
	ForwardRot.Pitch = 0.0f;
	ForwardRot.Roll = 0.0f;
	if(PlayerSpectator)
		PlayerSpectator->Move(ForwardRot.RotateVector(FVector::ForwardVector), InputVector.X * MoveCameraMultiplier);
	if(PlayerSpectator)
		PlayerSpectator->Move(RightRot.RotateVector(FVector::RightVector), InputVector.Y* -1 * MoveCameraMultiplier);

}

void ASpectatorController::ZoomCamera(const FInputActionValue& Value)
{
	if(PlayerSpectator)
		PlayerSpectator->Zoom(Value.Get<float>());
}

void ASpectatorController::ResetCamera(const FInputActionValue& Value)
{
	if(PlayerSpectator)
		PlayerSpectator->ResetZoom();
}

void ASpectatorController::MoveMouse(const FInputActionValue& Value)
{
	if (PlayerSpectator && ControllerState.IsPanning) {
		FVector2d val = Value.Get<FVector2D>();
		PlayerSpectator->Pan(val);
		int sizeX, sizeY;
		GetViewportSize(sizeX, sizeY);
		SetMouseLocation(sizeX / 2, sizeY / 2);
	}

}

void ASpectatorController::SelectClickStarted(const FInputActionValue& Value)
{
	ControllerState.StartingSelectionPosition = GetMouseLocation();
}

void ASpectatorController::SelectClickTriggered(const FInputActionValue& Value)
{
	FVector2D SelectionPosition = GetMouseLocation();
	FVector2D SelectionSize = SelectionPosition - ControllerState.StartingSelectionPosition;
	if (SelectionSize.Length() > MinBoxSelectionSize && SpectatorHUD)
	{
		SpectatorHUD->DragSelectUpdate(ControllerState.StartingSelectionPosition, SelectionSize, SelectionPosition, true);
	}
}

void ASpectatorController::SelectClickCompleted(const FInputActionValue & Value)
{
	FVector2D SelectionPosition = GetMouseLocation();
	FVector2D SelectionSize = SelectionPosition - ControllerState.StartingSelectionPosition;
	if (SelectionSize.Length() > MinBoxSelectionSize && SpectatorHUD)
	{
		SelectUnits(SpectatorHUD->GetHighlightedUnits(), true);
		SpectatorHUD->DragSelectUpdate(FVector2D::ZeroVector, FVector2D::ZeroVector, FVector2D::ZeroVector, false);
	}
	else if (GetLocationUnderCursor(ControllerState.CachedSelection))
	{
		DoSelectionCommand();
	}
	ControllerState.StartingSelectionPosition = FVector2D::Zero();
}

void ASpectatorController::InteractHoldStarted(const FInputActionValue& Value)
{
	ControllerState.StartingInteractionPosition = GetMouseLocation();
}

void ASpectatorController::InteractHoldTriggered(const FInputActionValue& Value)
{
	DoDragScrollCommand();
}

void ASpectatorController::InteractClickStarted(const FInputActionValue& Value)
{
	//ResetInteraction();
}

void ASpectatorController::InteractClickCompleted(const FInputActionValue& Value)
{
	FActorSpawnParameters params;
	params.Owner = this;
	if (TargetActor) {
		FHitResult Hit;
		bool bHitSuccessful = bHitSuccessful = GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, Hit);
		if (bHitSuccessful)
		{
			for (APawn* cPawn : ControllerState.SelectedUnits) {//todo get action
				FAction newAction;
				//todo
				//newAction.By = (UActionType*)UHarvestAction::StaticClass()->GetDefaultObject<UHarvestAction>();
				newAction.By = GetDefault<UHarvestAction>();
				newAction.Range = newAction.By->Range;
				auto val = newAction.By->GeneratesAction;
				newAction.CastTime = newAction.By->CastTime;
				newAction.Who = this;
				newAction.With = NULL;
				newAction.On = GetWorld()->SpawnActor<AActor>(TargetActor, Hit.Location, FRotator::ZeroRotator, params);
				if (cPawn && cPawn->Implements<UControllableInterface>()) {
					if (!ControllerState.AddModifier) {
						for (auto c : IControllableInterface::Execute_GetQueue(cPawn)) {
							if (c.On && c.On->Implements<UQueueableInterface>()) {
								IQueueableInterface::Execute_Dequeue(c.On);
							}
						}
						IControllableInterface::Execute_ClearActionQueue(cPawn);
					}
					IControllableInterface::Execute_QueueAction(cPawn,newAction);
					if (newAction.On && newAction.On->Implements<UQueueableInterface>()) {
						IQueueableInterface::Execute_Enqueue(newAction.On);
						IQueueableInterface::Execute_Select(newAction.On,true);
					}
				}
			}
		}
	}
}
void ASpectatorController::DoSelectionCommand()
{
	FHitResult OutHit;
	const FVector Start = ControllerState.CachedSelection;
	FRotator ForwardRot = PlayerSpectator->GetForwardRotator();
	const FVector End = PlayerSpectator->GetTopDownCameraComponent()->GetComponentLocation();
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(GetPawn());
	QueryParams.bTraceComplex = true;
	GetWorld()->LineTraceSingleByChannel(
		OutHit,
		Start,
		End,
		ECC_Pawn,
		QueryParams
	);
	DrawDebugLine(GetWorld(), Start, End, FColor::Red);
	if (OutHit.bBlockingHit)
	{
		auto TargetUnit = Cast<APawn>(OutHit.GetActor());
		if (TargetUnit)
		{
			SelectUnit(TargetUnit,true);
		}
		
	}
}

void ASpectatorController::DoSelectAllOnScreenCommand()
{
	TArray<AActor*> FoundActors;
	//todo get class of actual unit selecting
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APawn::StaticClass(), FoundActors);
	for (AActor* CurrentActor : FoundActors)
	{
		if (APawn* CurrentUnit = Cast<APawn>(CurrentActor))
		{
			if (CurrentActor->WasRecentlyRendered(0.2f))
			{
				if (CurrentUnit && CurrentUnit->Implements<UControllableInterface>()) {
					int id = IControllableInterface::Execute_GetControllingID(CurrentUnit);
					if (id == 0) {//todo
						SelectUnit(CurrentUnit, true);
					}
				}
			}
		}
	}
}

void ASpectatorController::SelectUnits(TArray<APawn*> Units, bool Selected)
{
	if (Selected && !ControllerState.AddModifier)
	{
		SelectUnits(ControllerState.SelectedUnits, false);
	}
	for (APawn* CurrentUnit : Units)
	{
		SelectUnitHelper(CurrentUnit, Selected);
	}
}
void ASpectatorController::SelectUnit(APawn* Unit, bool Selected)
{
	if (Selected && !ControllerState.AddModifier)
	{
		SelectUnits(ControllerState.SelectedUnits, false);
	}
	SelectUnitHelper(Unit, Selected);
}
void ASpectatorController::SelectUnitHelper(APawn* Unit, bool Selected)
{
	if (Selected) {
		if (IsValid(Unit) && Unit->Implements<UControllableInterface>())
		{//only allow an non-controlled unit to be selected if no other selected
			int id = IControllableInterface::Execute_GetControllingID(Unit);
			if (id == 0) {//todo
				ControllerState.SelectedUnits.AddUnique(Unit);
				IControllableInterface::Execute_Select(Unit, Selected);
				for (auto c : IControllableInterface::Execute_GetQueue(Unit)) {
					if (c.On && c.On->Implements<UQueueableInterface>()) {
						IQueueableInterface::Execute_Select(c.On, Selected);
					}
				}
			}
			else {
			}
		}
		else {
		}
	}
	else {
		ControllerState.SelectedUnits.Remove(Unit);
		for (auto c : IControllableInterface::Execute_GetQueue(Unit)) {
			if (c.On && c.On->Implements<UQueueableInterface>()) {
				IQueueableInterface::Execute_Select(c.On, Selected);
			}
		}
		if (Unit && Unit->Implements<UControllableInterface>()) {
			IControllableInterface::Execute_Select(Unit, Selected);
		}
	}
}

void ASpectatorController::DoDragScrollCommand()
{
	FVector2D WorkingPosition;

	if (GetMousePosition(WorkingPosition.X, WorkingPosition.Y)) {

		const FVector2D InteractionDelta = ControllerState.StartingInteractionPosition - WorkingPosition;

		const FRotator CameraRot(0.0f, -45.0f, 0.0f);
		const FVector ScrollDelta = CameraRot.RotateVector(FVector(InteractionDelta.X, InteractionDelta.Y, 0.0f)) * 0.1;//todo CameraSetup.DragMultiplier;

		if (PlayerSpectator)//todo move to spectator to move
			PlayerSpectator->AddActorWorldOffset(ScrollDelta);
	}
}

void ASpectatorController::DoMoveUnitsCommand()
{
	/*
	// set the movement goal
	FVector CurrentMoveGoal;

	// set the cached interaction point as our move goal
	CurrentMoveGoal = ControllerState.CachedInteraction;

	// get the closest selected unit to the move goal. This will be our lead unit
	APawn* Closest = GetClosestSelectedUnitToLocation(CurrentMoveGoal);

	// this will be set to true if any of the move requests fail
	bool bInteractionFailed = false;

	// process each unit in the controlled list
	for (APawn* CurrentUnit : ControlledUnits)
	{
		if (IsValid(CurrentUnit))
		{

			// stop the unit
			CurrentUnit->StopMoving();

			// move the lead unit to the goal, all other units to random navigable points around it
			FVector MoveGoal = CurrentMoveGoal;

			if (CurrentUnit != Closest)
			{

				UNavigationSystemV1::K2_GetRandomLocationInNavigableRadius(GetWorld(), CurrentMoveGoal, MoveGoal, InteractionRadius * 0.66f);
			}

			// subscribe to the unit's move completed delegate
			CurrentUnit->OnMoveCompleted.AddDynamic(this, &ASpectatorController::OnMoveCompleted);

			// set up movement to the goal location
			if (!CurrentUnit->MoveToLocation(MoveGoal, InteractionRadius * 0.66f))
			{
				// the move request failed, so flag it
				bInteractionFailed = true;
			}
		}

	}

	// play the cursor feedback depending on whether our move succeeded or not
	BP_CursorFeedback(CachedInteraction, !bInteractionFailed);
	*/
}

void ASpectatorController::StartPanning()
{
	ControllerState.IsPanning = true;
	bShowMouseCursor = false;
}

void ASpectatorController::StopPanning()
{
	ControllerState.IsPanning = false;
	bShowMouseCursor = true;
}

FVector2D ASpectatorController::GetMouseLocation()
{
	float MouseX, MouseY;
	if (GetMousePosition(MouseX, MouseY))
	{
		return FVector2D(MouseX, MouseY);
	}
	return FVector2D::ZeroVector;
}

bool ASpectatorController::GetLocationUnderCursor(FVector& Location)
{
	FHitResult OutHit;
	GetHitResultUnderCursorByChannel(SelectionTraceChannel, true, OutHit);
	if (OutHit.bBlockingHit)
	{
		Location = OutHit.Location;
		return true;
	}
	return OutHit.bBlockingHit;
}

void ASpectatorController::AddModifier(const FInputActionValue& Value)
{
	ControllerState.AddModifier = Value.Get<bool>();
}

void ASpectatorController::AlternateModifier(const FInputActionValue& Value)
{
	ControllerState.AlternateModifier = Value.Get<bool>();
}

void ASpectatorController::ControlModifier(const FInputActionValue& Value)
{
	ControllerState.ControlModifier = Value.Get<bool>();
}

void ASpectatorController::BeginPlay()
{
	Super::BeginPlay();
	ControllerState.AddModifier = false;
	ControllerState.AlternateModifier = false;
	ControllerState.ControlModifier = false;
	ControllerState.Locked = false;
}
void ASpectatorController::LockStarted(const FInputActionValue& Value) {
	ControllerState.Locked = true;
}
void ASpectatorController::LockCompleted(const FInputActionValue& Value) {
	ControllerState.Locked = false;
}
void ASpectatorController::LockTriggered(const FInputActionValue& Value){
	if (PlayerSpectator && ControllerState.SelectedUnits.Num() > 0) {
		FVector loc = FVector::Zero();
		for (APawn* cPawn : ControllerState.SelectedUnits) {
			loc += cPawn->GetActorLocation();
		}
		loc = loc / ControllerState.SelectedUnits.Num();
		loc.Z = PlayerSpectator->GetActorLocation().Z;
		PlayerSpectator->SetActorLocation(loc,true);
	}
}
void ASpectatorController::DeselectAll() {
	if (ControllerState.ControlModifier) {
		SelectUnits(ControllerState.SelectedUnits, false);
	}
}