// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Structs/CreatureAttributes.h"
#include "CreatureComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class THEJOURNEY_API UCreatureComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCreatureComponent();

protected:
	virtual void BeginPlay() override;
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", meta = (AllowPrivateAccess = "true"))
	FCreatureAttributes CurrentAttributes;

	UPROPERTY(EditDefaultsOnly, Category = "Attributes", meta = (AllowPrivateAccess = "true"))
	FCreatureAttributes BaseAttributes;
public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE int Health() { return FMath::Floor(CurrentAttributes.Health.Health); }
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE int HealthAsPercent() { return Health() == 0 || BaseAttributes.Health.Health == 0 ? 0 : CurrentAttributes.Health.Health / BaseAttributes.Health.Health; }
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE bool IsAlive() { return Health() > 0; }
};
