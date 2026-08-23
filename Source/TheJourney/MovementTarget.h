// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Structs/Action.h"
#include "GameFramework/Actor.h"
#include "Interfaces/QueueableInterface.h"
#include "MovementTarget.generated.h"

UCLASS()
class THEJOURNEY_API AMovementTarget : public AActor, public IQueueableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovementTarget();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	FAction Action;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION(BlueprintNativeEvent)
	void ActiveAction();
	virtual void ActiveAction_Implementation();
	virtual void Dequeue_Implementation() override;
	virtual void CurrentInQueue_Implementation() override;
};
