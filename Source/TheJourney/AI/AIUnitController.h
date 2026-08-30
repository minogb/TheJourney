

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Structs/Action.h"
#include "AIUnitController.generated.h"
/**
 * 
 */
UCLASS()
class THEJOURNEY_API AAIUnitController : public AAIController
{
	GENERATED_BODY()

	APawn* Pawn;
public:
	UFUNCTION(BlueprintPure, Category = Interaction)
	TArray<FAction> GetQueue();
	UFUNCTION(BlueprintPure, Category = Interaction)
	int GetControllingID();
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	void CompleteAction(bool Success);
	virtual void CompleteAction_Implementation(bool Success);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	void StartAction();
	virtual void StartAction_Implementation();
	virtual void OnPossess(APawn* InPawn);
	UFUNCTION(BlueprintNativeEvent)
	bool OnStart(FAction Action);
	virtual bool OnStart_Implementation(FAction Action);
	UFUNCTION(BlueprintNativeEvent)
	bool OnTick(FAction Action, float Delta);
	virtual bool OnTick_Implementation(FAction Action, float Delta);
	UFUNCTION(BlueprintNativeEvent)
	bool OnEnd(FAction Action);
	virtual bool OnEnd_Implementation(FAction Action);
	AActor* GetClosestActor(TSubclassOf<UActionType> TargetAction, float TaretRange, APawn* ControlledPawn);
};
