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
ECanInteractResult UInteractionComponent::InteractionAllowed(const UActionType* by,
	TArray<TSubclassOf<UManner>> allowedManners, TArray<TSubclassOf<UManner>> blockedManners,
	TArray<TSubclassOf<UActionType>> allowedActionTypes, TArray<TSubclassOf<UActionType>> blockedActionTypes)
{
	for (const  TSubclassOf<UActionType> action : allowedActionTypes) {
		if (!by->IsA(action->StaticClass())) {
			return ECanInteractResult::BlockedByList;
		}
	}
	for (const  TSubclassOf<UActionType> action : blockedActionTypes) {
		if (by->IsA(action->StaticClass())) {
			return ECanInteractResult::BlockedByList;
		}
	}
	TSubclassOf<UManner> type = ((UActionType*)by->StaticClass())->Manner;
	for (const  TSubclassOf<UManner> manner : allowedManners) {
		if (!by->IsA(manner->StaticClass())) {
			return ECanInteractResult::BlockedByList;
		}
	}
	for (const  TSubclassOf<UManner> manner : blockedManners) {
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

ECanInteractResult UInteractionComponent::CanInteract(AActor* WhoIs, UObject* With, const UActionType* By)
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
			
			TArray<TSubclassOf<UManner>> allowedManners = IInteractableInterface::Execute_AllowedActionManners(gm);
			TArray<TSubclassOf<UManner>> blockedManners = IInteractableInterface::Execute_BlockedActionManners(gm);
			TArray<TSubclassOf<UActionType>> allowedActionTypes = IInteractableInterface::Execute_AllowedActionTypes(gm);
			TArray<TSubclassOf<UActionType>> blockedActionTypes = IInteractableInterface::Execute_BlockedActionTypes(gm);
			if (InteractionAllowed(By,
				allowedManners, blockedManners,
				allowedActionTypes, blockedActionTypes) != ECanInteractResult::Yes) {
				return ECanInteractResult::BlockedByList;
			}
		}
	}
	return ECanInteractResult::Yes;
}

void UInteractionComponent::Interacted(AActor* WhoIs, UObject* With, const UActionType* By)
{
	const UActionType* actionType = ((UActionType*)By->StaticClass());
	InteractedEvent.Broadcast(WhoIs, GetOwner(), With, actionType);
	if (actionType->Taunts) {
		//todo broadcast taunt
	}
}

