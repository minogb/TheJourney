#include "AIUnitController.h"
#include "Kismet/GameplayStatics.h"
#include "Interfaces/ControllableInterface.h"
#include "Interfaces/QueueableInterface.h"
#include "Interfaces/InteractableInterface.h"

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

void AAIUnitController::CompleteAction_Implementation(bool Success)
{//todo success
	if (!Pawn) {
		return;
	}
	auto queue = GetQueue();
	if (queue.Num() < 1) {
		return;
	}
	auto action = queue[0];
	if (action.By->GeneratesAction && GetWorld()) {
		auto world = GetWorld();
		TArray<AActor*> actors;
		UGameplayStatics::GetAllActorsWithInterface(world, UInteractableInterface::StaticClass(), actors);
		float cDistance = MAX_FLT;
		float nDistance = 0.f;
		AActor* cActor = NULL;
		for (auto actor : actors) {
			if (IsValid(actor)
				&& (!actor->Implements<UControllableInterface>() || 
						IControllableInterface::Execute_GetControllingID(actor) == GetControllingID())) {
				auto items = IInteractableInterface::Execute_AllowedActionTypes(actor);
				bool found = false;
				for (auto item : items) {
					if (item->IsChildOf(action.By->GeneratesAction)) {
						found = true;
						break;
					}
				}
				if (found) {
					nDistance = actor->GetDistanceTo(Pawn);
					if (nDistance < cDistance) {
						cDistance = nDistance;
						cActor = actor;
					}
				}
			}
		}
		if (cActor) {
			FAction newAction;
			newAction.By = action.By->GeneratesAction->GetDefaultObject<UActionType>();
			newAction.Range = newAction.By->Range;
			newAction.CastTime = newAction.By->CastTime;
			newAction.Who = this;
			newAction.With = NULL;//todo with
			newAction.On = cActor;
			if (cActor->Implements<UQueueableInterface>()) {
				IQueueableInterface::Execute_Enqueue(cActor);
			}

			IControllableInterface::Execute_QueueInsertAction(Pawn, 0, newAction);
		}
	}
	if (!action.By->Repeating) {
		IControllableInterface::Execute_DequeueAction(Pawn, action);
		if (action.On && action.On->Implements<UQueueableInterface>()) {
			IQueueableInterface::Execute_Dequeue(action.On);
		}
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