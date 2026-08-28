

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
	virtual void OnPossess(APawn* InPawn);
};
