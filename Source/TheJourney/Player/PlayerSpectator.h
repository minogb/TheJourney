// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Structs/CameraSetup.h"
#include "PlayerSpectator.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UCreatureComponent;
struct FInputActionValue;

UCLASS()
class THEJOURNEY_API APlayerSpectator : public ACharacter
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void NotifyControllerChanged() override;
	/*------------------------------------------------------------------------------------*/
	/*---------------------------------References-----------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	TObjectPtr<APlayerController> PlayerController;
	/*------------------------------------------------------------------------------------*/
	/*---------------------------------Components-----------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCameraComponent;
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	FCameraSetup CameraSetup;

	/*------------------------------------------------------------------------------------*/
	/*------------------------------------Inputs------------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

public:
	APlayerSpectator();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintPure)
	UCameraComponent* GetTopDownCameraComponent() const { return TopDownCameraComponent.Get(); }
	UFUNCTION(BlueprintPure)
	USpringArmComponent* GetCameraBoom() const { return CameraBoom.Get(); }
	UFUNCTION(BlueprintPure)
	APlayerController* GetPlayerController() const { return PlayerController; }
	UFUNCTION(BlueprintCallable)
	void Zoom(float Amount);
	UFUNCTION(BlueprintCallable)
	void Pan(FVector2D Amount);
	UFUNCTION(BlueprintCallable)
	void ResetZoom();
	UFUNCTION(BlueprintCallable)
	void Move(FVector ForwardVector, float Scale);
	UFUNCTION(BlueprintPure)
	FRotator GetForwardRotator();
};
