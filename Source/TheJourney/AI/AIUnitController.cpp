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
{
	if (!Pawn) {
		return;
	}
	auto queue = GetQueue();
	if (queue.Num() < 1) {
		return;
	}
	auto action = queue[0];
	if (!action.By->Repeating) {
		IControllableInterface::Execute_DequeueAction(Pawn, action);
		if (action.On && action.On->Implements<UQueueableInterface>()) {
			IQueueableInterface::Execute_Dequeue(action.On);
		}
	}

	if (Success) {
		//todo actually fire off action
	//todo check if can store inventory
		OnEnd(action);//todo if full drop off
	}
}

void AAIUnitController::StartAction_Implementation()
{
	auto queue = GetQueue();
	if (queue.Num() < 1) {
		return;
	}
	auto action = queue[0];
	OnStart(action);
	//todo check if can store inventory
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
AActor* AAIUnitController::GetClosestActor(TSubclassOf<UActionType> TargetAction, float TargetRange, APawn* ControlledPawn)
{
	AActor* cActor = NULL;
	if (TargetAction && GetWorld()) {
		auto world = GetWorld();
		TArray<AActor*> actors;
		UGameplayStatics::GetAllActorsWithInterface(world, UInteractableInterface::StaticClass(), actors);
		float cDistance = MAX_FLT;
		float nDistance = 0.f;
		for (auto actor : actors) {
			if (IsValid(actor)
				&& (!actor->Implements<UControllableInterface>() ||
					IControllableInterface::Execute_GetControllingID(actor) == IControllableInterface::Execute_GetControllingID(ControlledPawn))) {
				auto items = IInteractableInterface::Execute_AllowedActionTypes(actor);
				bool found = false;
				for (auto item : items) {
					if (item->IsChildOf(TargetAction)) {
						found = true;
						break;
					}
				}
				if (found) {
					nDistance = actor->GetDistanceTo(ControlledPawn);
					//todo is visible
					if ((TargetRange < 0 || nDistance <= TargetRange)
						&& nDistance < cDistance) {
						cDistance = nDistance;
						cActor = actor;
					}
				}
			}
		}
	}
	return cActor;
}
bool AAIUnitController::OnStart_Implementation(FAction Action)
{
	return true;//todo
}

bool AAIUnitController::OnTick_Implementation(FAction Action, float Delta)
{
	return true;//todo
}

bool AAIUnitController::OnEnd_Implementation(FAction Action)
{
	AActor* newActor = GetClosestActor(Action.By->GeneratesAction, Action.By->GeneratesActionRange, Action.Who);
	if (newActor) {
		FAction newAction;
		newAction.By = Action.By->GeneratesAction->GetDefaultObject<UActionType>();
		newAction.Range = newAction.By->Range;
		newAction.CastTime = newAction.By->CastTime;
		newAction.Who = Action.Who;
		newAction.With = NULL;//todo with
		newAction.On = newActor;
		if (newActor->Implements<UQueueableInterface>()) {
			IQueueableInterface::Execute_Enqueue(newActor);
		}

		IControllableInterface::Execute_QueueInsertAction(Action.Who, 0, newAction);
	}
	return true;
}
