// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Structs/CameraSetup.h"
#include "GameFramework/PlayerController.h"
#include "SpectatorController.generated.h"

class UNiagaraSystem;
class UInputMappingContext;
class UInputAction;
class UPathFollowingComponent;
struct FInputActionValue;
class APlayerSpectator;
class ASpectatorHUD;
/**
 * 
 */
class AMovementTarget;
USTRUCT(BlueprintType)
struct THEJOURNEY_API FControllerState
{
	GENERATED_BODY();
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool AddModifier = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool AlternateModifier = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool ControlModifier = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool Locked = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector CachedInteraction;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector CachedSelection;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector2D StartingInteractionPosition;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector2D CurrentInteractionPosition;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector2D StartingSelectionPosition;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector2D StartingSecondFingerPosition;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector2D CurrentSecondFingerPosition;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<APawn*> ControlledUnits;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<APawn*> SelectedUnits;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool IsPanning;
};

UCLASS()
class THEJOURNEY_API ASpectatorController : public APlayerController
{
	GENERATED_BODY()

public:

	ASpectatorController();
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn);
	virtual void Tick(float DeltaTime) override;
	void DoMoveMouseOnTick(float DeltaTime);
protected:
	TObjectPtr<APlayerSpectator> PlayerSpectator;
	TObjectPtr<ASpectatorHUD> SpectatorHUD;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FControllerState ControllerState;
	/*------------------------------------------------------------------------------------*/
	/*--------------------------------------Setup-----------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	float FollowTime = 0.0f;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AMovementTarget> TargetActor;
	UPROPERTY(VisibleDefaultsOnly, Category = AI)
	TObjectPtr<UPathFollowingComponent> PathFollowingComponent;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	float ShortPressThreshold;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SetDestinationClickAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* MouseMappingContext;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* MoveCameraAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* ZoomCameraAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* ResetCameraAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* SelectClickAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* InteractClickAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* InteractHoldAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* AddModifierAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* AlternateModifierAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* ControlModifierAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* PanCameraAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* MoveMouseAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* LockAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* DeselectAction;
	UPROPERTY(EditAnywhere, Category = "Selection")
	TEnumAsByte<ETraceTypeQuery> SelectionTraceChannel;
	UPROPERTY(EditAnywhere, Category = "Input", meta = (ClampMin = 0, ClampMax = 10000, Units = "cm"))
	float InteractionRadius = 10.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	float MoveCameraMultiplier = 1.0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	float EdgeScrollingMultiplier = 1.0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	float EdgeScrollingStart = 1.0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	float MinBoxSelectionSize = 50.0;

	/*------------------------------------------------------------------------------------*/
	/*------------------------------------Functions---------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	void MoveCamera(const FInputActionValue& Value);
	void ZoomCamera(const FInputActionValue& Value);
	void ResetCamera(const FInputActionValue& Value);
	void MoveMouse(const FInputActionValue& Value);

	void SelectClickStarted(const FInputActionValue& Value);
	void SelectClickTriggered(const FInputActionValue& Value);
	void SelectClickCompleted(const FInputActionValue& Value);

	void LockStarted(const FInputActionValue& Value);
	void LockTriggered(const FInputActionValue& Value);
	void LockCompleted(const FInputActionValue& Value);

	void AddModifier(const FInputActionValue& Value);
	void AlternateModifier(const FInputActionValue& Value);
	void ControlModifier(const FInputActionValue& Value);

	void InteractHoldStarted(const FInputActionValue& Value);
	void InteractHoldTriggered(const FInputActionValue& Value);
	void InteractClickStarted(const FInputActionValue& Value);
	void InteractClickCompleted(const FInputActionValue& Value);
	void DoSelectionCommand();
	void DoSelectAllOnScreenCommand();
	void SelectUnits(TArray<APawn*> Units, bool Select);
	void SelectUnit(APawn* Unit, bool Select);
	void SelectUnitHelper(APawn* Unit, bool Select);
	void DoDragScrollCommand();
	void DoMoveUnitsCommand();
	void StartPanning();
	void StopPanning();
	void DeselectAll();

	FVector2D GetMouseLocation();
	bool GetLocationUnderCursor(FVector& Location);
	virtual void BeginPlay() override;
public:
	UFUNCTION(BlueprintPure)
	const TArray<APawn*>& GetSelectedUnits();
};
