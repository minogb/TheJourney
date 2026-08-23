// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Structs/Action.h"
#include <Interfaces/InteractableInterface.h>
#include "InteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FInteractedEventDelegate, const AActor*, Who, const AActor*, On, const UObject*, With, const UActionType*, By);

UENUM(BlueprintType)
enum class ECanInteractResult : uint8
{
	Yes = 0		UMETA(DisplayName = "Allowed"),
	MissingItem = 1		UMETA(DisplayName = "Must use an item"),
	BlockedByList = 2		UMETA(DisplayName = "Blocked by list"),
	No = 255	UMETA(DisplayName = "Not allowed"),
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class THEJOURNEY_API UInteractionComponent : public UActorComponent, public IInteractableInterface
{
	GENERATED_BODY()
	//todo start action, cast time, end cast, cooldown, loop
protected:
	virtual void BeginPlay() override;
	ECanInteractResult InteractionAllowed(const UActionType* by,
		TArray<TSubclassOf<UManner>> allowedManners, TArray<TSubclassOf<UManner>> blockedManners,
		TArray<TSubclassOf<UActionType>> allowedActionTypes, TArray<TSubclassOf<UActionType>> blockedActionTypes);
public:
	UPROPERTY(BlueprintReadOnly, Category = "Interaction")
	FInteractedEventDelegate InteractedEvent;

	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	TArray <TSubclassOf<UManner>> AllowedActionManners;
	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	TArray <TSubclassOf<UManner>> BlockedActionManners;
	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	TArray <TSubclassOf<UActionType>> AllowedActionTypes;
	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	TArray <TSubclassOf<UActionType>> BlockedActionTypes;
	UInteractionComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UFUNCTION(BlueprintCallable)
	ECanInteractResult CanInteract(AActor* WhoIs, UObject* With, const UActionType* By);
	UFUNCTION(BlueprintCallable)
	ECanInteractResult CanInteractFromAction(FAction Action) { return CanInteract(Action.Who, Action.With.IsValid() ? Action.With.Get() : nullptr, Action.By); }

	UFUNCTION(BlueprintCallable)
	void Interacted(AActor* WhoIs, UObject* With, const UActionType* By);
	UFUNCTION(BlueprintCallable)
	void InteractedFromAction(FAction Action) { Interacted(Action.Who, Action.With.IsValid() ? Action.With.Get() : nullptr, Action.By); }
	TArray<TSubclassOf<UManner>> AllowedActionManners_Implementation() override { return AllowedActionManners; }
	TArray<TSubclassOf<UManner>> BlockedActionManners_Implementation() override { return BlockedActionManners; }
	TArray<TSubclassOf<UActionType>> AllowedActionTypes_Implementation() override { return AllowedActionTypes; }
	TArray<TSubclassOf<UActionType>> BlockedActionTypes_Implementation() override { return BlockedActionTypes; }

};
