// Fill out your copyright notice in the Description page of Project Settings.


#include "MovementTarget.h"

// Sets default values
AMovementTarget::AMovementTarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMovementTarget::BeginPlay()
{
	Super::BeginPlay();
	this->SetActorEnableCollision(false);
	
}

// Called every frame
void AMovementTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMovementTarget::ActiveAction_Implementation()
{
}
void AMovementTarget::Dequeue_Implementation() {
	Destroy();
}

void AMovementTarget::CurrentInQueue_Implementation() {
	ActiveAction();
}
