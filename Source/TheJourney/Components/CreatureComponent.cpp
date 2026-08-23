#include "Components/CreatureComponent.h"

UCreatureComponent::UCreatureComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}
void UCreatureComponent::BeginPlay()
{
	Super::BeginPlay();
}
void UCreatureComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

