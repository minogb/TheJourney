#include "AIUnitController.h"
#include "Interfaces/ControllableInterface.h"
#include "Interfaces/QueueableInterface.h"

TArray<FAction> AAIUnitController::GetQueue()
{
	if (Pawn)
	{
		return IControllableInterface::Execute_GetQueue(Pawn);
	}
	return TArray<FAction>();
}

int AAIUnitController::GetControllingID()
{
	if (Pawn)
	{
		return IControllableInterface::Execute_GetControllingID(Pawn);
	}
	return 0;
}

void AAIUnitController::CompleteAction_Implementation()
{
	if (!Pawn) {
		return;
	}
	auto queue = GetQueue();
	if (queue.Num() < 1) {
		return;
	}
	auto action = queue[0];
	//todo do action event
	if (!action.By->Repeating) {
		IControllableInterface::Execute_DequeueAction(Pawn, action);
		IQueueableInterface::Execute_Dequeue(action.On);
	}

}

void AAIUnitController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (InPawn && InPawn->Implements<UControllableInterface>()) {
		Pawn = InPawn;
	}
	else {
		Pawn = NULL;
	}
}