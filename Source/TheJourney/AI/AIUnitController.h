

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
	void CompleteAction();
	virtual void CompleteAction_Implementation();
	virtual void OnPossess(APawn* InPawn);
};
