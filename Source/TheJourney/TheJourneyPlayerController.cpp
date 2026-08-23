// Copyright Epic Games, Inc. All Rights Reserved.

#include "TheJourneyPlayerController.h"
#include "GameFramework/Pawn.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "TheJourneyCharacter.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "TheJourney.h"
#include "MovementTarget.h"

ATheJourneyPlayerController::ATheJourneyPlayerController()
{
	bIsTouch = false;
	bMoveToMouseCursor = false;

	// create the path following comp
	PathFollowingComponent = CreateDefaultSubobject<UPathFollowingComponent>(TEXT("Path Following Component"));

	// configure the controller
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	CachedDestination = FVector::ZeroVector;
	FollowTime = 0.f;
}

void ATheJourneyPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (ActionQueue.Num() > 0) {
		APawn* ControlledPawn = GetPawn();
		if (ControlledPawn != nullptr)
		{
			if (ActionQueue[0].On) {
				FVector sub = ActionQueue[0].On->GetActorLocation() - ControlledPawn->GetActorLocation();
				if (CurrentCastAmount < 0 && sub.Length() > ActionQueue[0].Range) {
					FVector WorldDirection = sub.GetSafeNormal();
					ControlledPawn->AddMovementInput(WorldDirection, 1.0, false);
					AMovementTarget* target = (AMovementTarget*)ActionQueue[0].On;
					if (target) {
						target->ActiveAction();
					}
				}
				else {
					if (CurrentCastAmount < 0) {
						CurrentCastAmount = 0;
					}
					CurrentCastAmount += DeltaSeconds;
					if (CurrentCastAmount >= ActionQueue[0].CastTime) {
						//todo cast, trigger, repeat
						if (ActionQueue[0].By->Repeating) {
							//ActionQueue[0].By->RepeatDelayInSeconds

							//ActionQueue[0].By->Taunts
						}
						else {
							if (ActionQueue[0].On.GetClass() == TargetActor) {
								ActionQueue[0].On->Destroy();
							}
							//todo complete action
							ActionQueue.RemoveAt(0);
						}
						CurrentCastAmount = -1;
					}
				}
			}
			else {
				ActionQueue.RemoveAt(0);
				CurrentCastAmount = -1;
			}
		}
		
	}
}

void ATheJourneyPlayerController::ClearActionQueue()
{
	CurrentCastAmount = -1;
	for (int i = 0; i < ActionQueue.Num(); i++) {
		if (ActionQueue[i].On.GetClass() == TargetActor) {
			ActionQueue[i].On->Destroy();
		}
	}
	ActionQueue.Empty();
}

void ATheJourneyPlayerController::SetupInputComponent()
{
	// set up gameplay key bindings
	Super::SetupInputComponent();

	// Only set up input on local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}

		// Set up action bindings
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
		{
			// Setup mouse input events
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Started, this, &ATheJourneyPlayerController::OnInputStarted);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Triggered, this, &ATheJourneyPlayerController::OnSetDestinationTriggered);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Completed, this, &ATheJourneyPlayerController::OnSetDestinationReleased);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Canceled, this, &ATheJourneyPlayerController::OnSetDestinationReleased);

			// Setup touch input events
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Started, this, &ATheJourneyPlayerController::OnInputStarted);
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Triggered, this, &ATheJourneyPlayerController::OnTouchTriggered);
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Completed, this, &ATheJourneyPlayerController::OnTouchReleased);
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Canceled, this, &ATheJourneyPlayerController::OnTouchReleased);
		}
		else
		{
			UE_LOG(LogTheJourney, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
		}
	}
}

void ATheJourneyPlayerController::OnInputStarted()
{
	StopMovement();

	// Update the move destination to wherever the cursor is pointing at
	UpdateCachedDestination();
}

void ATheJourneyPlayerController::OnSetDestinationTriggered()
{
	// We flag that the input is being pressed
	FollowTime += GetWorld()->GetDeltaSeconds();
	
	// Update the move destination to wherever the cursor is pointing at
	UpdateCachedDestination();
}

void ATheJourneyPlayerController::OnSetDestinationReleased()
{
	// If it was a short press
	if (FollowTime <= ShortPressThreshold)
	{
		//todo queueu actionsw
		ClearActionQueue();
		FAction newAction;
		newAction.By = NewObject<UActionType>(UMoveActionType::StaticClass());
		newAction.Range = newAction.By->Range;
		newAction.CastTime = newAction.By->Range;
		newAction.Who = this;
		newAction.With = NULL;
		FActorSpawnParameters params;
		params.Owner = this;
		if (TargetActor) {
			newAction.On = GetWorld()->SpawnActor<AActor>(TargetActor, CachedDestination, FRotator::ZeroRotator, params);
			ActionQueue.Add(newAction);
		}
	}
	else {
		ClearActionQueue();
	}

	FollowTime = 0.f;
}

// Triggered every frame when the input is held down
void ATheJourneyPlayerController::OnTouchTriggered()
{
	bIsTouch = true;
	OnSetDestinationTriggered();
}

void ATheJourneyPlayerController::OnTouchReleased()
{
	bIsTouch = false;
	OnSetDestinationReleased();
}

void ATheJourneyPlayerController::UpdateCachedDestination()
{
	// We look for the location in the world where the player has pressed the input
	FHitResult Hit;
	bool bHitSuccessful = false;
	if (bIsTouch)
	{
		bHitSuccessful = GetHitResultUnderFinger(ETouchIndex::Touch1, ECollisionChannel::ECC_Visibility, true, Hit);
	}
	else
	{
		bHitSuccessful = GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, Hit);
	}

	// If we hit a surface, cache the location
	if (bHitSuccessful)
	{
		CachedDestination = Hit.Location;
	}
}
