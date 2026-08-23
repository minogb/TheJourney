#include "Components/InteractionComponent.h"
#include "GameFramework/GameModeBase.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UInteractionComponent::BeginPlay()
{
	Super::BeginPlay();
}
ECanInteractResult UInteractionComponent::InteractionAllowed(UActionType* by,
	TArray<UManner*> allowedManners, TArray<UManner*> blockedManners,
	TArray<UActionType*> allowedActionTypes, TArray<UActionType*> blockedActionTypes)
{
	for (const  UActionType* action : allowedActionTypes) {
		if (!by->IsA(action->StaticClass())) {
			return ECanInteractResult::BlockedByList;
		}
	}
	for (const  UActionType* action : blockedActionTypes) {
		if (by->IsA(action->StaticClass())) {
			return ECanInteractResult::BlockedByList;
		}
	}
	TSubclassOf<UManner> type = ((UActionType*)by->StaticClass())->Manner;
	for (const  UManner* manner : allowedManners) {
		if (!by->IsA(manner->StaticClass())) {
			return ECanInteractResult::BlockedByList;
		}
	}
	for (const  UManner* manner : blockedManners) {
		if (by->IsA(manner->StaticClass())) {
			return ECanInteractResult::BlockedByList;
		}
	}
	return ECanInteractResult::Yes;
}
void UInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
}

ECanInteractResult UInteractionComponent::CanInteract(AActor* WhoIs, UObject* With, UActionType* By)
{
	if (!WhoIs)
		return ECanInteractResult::No;
	const UActionType* actionType = ((UActionType*)By->StaticClass());
	if (actionType->ItemUsage == EActionItemUse::Required && !With) {
		return ECanInteractResult::MissingItem;
	}
	if (InteractionAllowed(By, AllowedActionManners, BlockedActionManners, AllowedActionTypes, BlockedActionTypes) != ECanInteractResult::Yes) {
		return ECanInteractResult::BlockedByList;
	}
	auto world = GetWorld();
	if (world) {
		auto gm = world->GetAuthGameMode();
		if (gm && gm->Implements<UInteractableInterface>()) {
			
			TArray<UManner*> allowedManners = IInteractableInterface::Execute_AllowedActionManners(gm);
			TArray<UManner*> blockedManners = IInteractableInterface::Execute_BlockedActionManners(gm);
			TArray<UActionType*> allowedActionTypes = IInteractableInterface::Execute_AllowedActionTypes(gm);
			TArray<UActionType*> blockedActionTypes = IInteractableInterface::Execute_BlockedActionTypes(gm);
			if (InteractionAllowed(By,
				allowedManners, blockedManners,
				allowedActionTypes, blockedActionTypes) != ECanInteractResult::Yes) {
				return ECanInteractResult::BlockedByList;
			}
		}
	}
	return ECanInteractResult::Yes;
}

void UInteractionComponent::Interacted(AActor* WhoIs, UObject* With, UActionType* By)
{
	const UActionType* actionType = ((UActionType*)By->StaticClass());
	InteractedEvent.Broadcast(WhoIs, GetOwner(), With, actionType);
	if (actionType->Taunts) {
		//todo broadcast taunt
	}
}

