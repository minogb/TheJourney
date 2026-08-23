// Fill out your copyright notice in the Description page of Project Settings.
#include "Player/PlayerSpectator.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputAction.h"
#include "Engine/World.h"

// Sets default values
APlayerSpectator::APlayerSpectator() 
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCapsuleComponent()->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldStatic, ECollisionResponse::ECR_Block);
	GetCapsuleComponent()->SetCollisionObjectType(ECollisionChannel::ECC_Pawn);

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	/*------------------------------------------------------------------------------------*/
	/*----------------------------Character Movement--------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	/*------------------------------------------------------------------------------------*/
	/*---------------------------------Camera Boom----------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = CameraSetup.DefaultZoom;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;
	/*------------------------------------------------------------------------------------*/
	/*------------------------------Camera Component--------------------------------------*/
	/*------------------------------------------------------------------------------------*/
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false;
}
void APlayerSpectator::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
	PlayerController = Cast<APlayerController>(GetController());
}
void APlayerSpectator::BeginPlay()
{
	Super::BeginPlay();
	ResetZoom();
	SetActorRotation(FQuat::MakeFromEuler(FVector(0, 0, 0)));
}
void APlayerSpectator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void APlayerSpectator::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void APlayerSpectator::Zoom(float Amount)
{
	float ZoomLevel = CameraBoom->TargetArmLength - (Amount * CameraSetup.ZoomScaling);
	ZoomLevel = FMath::Clamp(ZoomLevel, CameraSetup.MinZoomLevel, CameraSetup.MaxZoomLevel);
	CameraBoom->TargetArmLength = ZoomLevel;
}

void APlayerSpectator::Pan(FVector2D Amount)
{
	FRotator rot = CameraBoom->GetRelativeRotation();
	CameraBoom->SetRelativeRotation(FRotator(FMath::Clamp(rot.Pitch + Amount.Y,-80,0), rot.Yaw + Amount.X, rot.Roll));
}

void APlayerSpectator::ResetZoom()
{
	CameraBoom->TargetArmLength = CameraSetup.DefaultZoom;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
}

void APlayerSpectator::Move(FVector ForwardVector, float Scale)
{
	AddMovementInput(ForwardVector, Scale);
}

FRotator APlayerSpectator::GetForwardRotator()
{
	return CameraBoom->GetComponentRotation();//GetControlRotation();
}
