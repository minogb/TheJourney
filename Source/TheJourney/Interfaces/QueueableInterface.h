

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "QueueableInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UQueueableInterface : public UInterface
{
	GENERATED_BODY()
};

class IQueueableInterface
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	void Select(bool Select);
	virtual void Select_Implementation(bool Select) {}
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void Enqueue();
	virtual void Enqueue_Implementation() {}
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void Dequeue();
	virtual void Dequeue_Implementation() {}
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void CurrentInQueue();
	virtual void CurrentInQueue_Implementation() {}
};