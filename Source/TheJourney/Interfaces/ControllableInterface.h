
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Structs/Action.h"
#include "ControllableInterface.generated.h"

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnInteracted, AActor*, Interface, AActor*, Other, bool, Start);
//DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnActivated, AActor*, Interface, AActor*, Other);

// This class does not need to be modified.
UINTERFACE(Blueprintable, MinimalAPI)
class UControllableInterface : public UInterface
{
	GENERATED_BODY()
};
/**
 *
 */
class THEJOURNEY_API IControllableInterface
{
	GENERATED_BODY()
protected:
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	void Select(bool Select);//todo
	virtual void Select_Implementation(bool Select) = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	void Highlight(bool Select);//todo
	virtual void Highlight_Implementation(bool Select) = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	bool SetControllingID(int ID);//todo
	virtual bool SetControllingID_Implementation(int ID) = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	int GetControllingID();//todo
	virtual int GetControllingID_Implementation() { return -1; }
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<UManner*> AvailableActionManners();
	virtual TArray<UManner*> AvailableActionManners_Implementation() = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<UActionType*> AvailableActionTypes();
	virtual TArray<UActionType*> AvailableActionTypes_Implementation() = 0;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<FAction> GetQueue();
	virtual TArray<FAction> GetQueue_Implementation() = 0;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	void DequeueAction(FAction Action);
	virtual void DequeueAction_Implementation(FAction Action) = 0;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	bool QueueAction(FAction Action);
	virtual bool QueueAction_Implementation(FAction Action) = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	bool QueueInsertAction(int Position, FAction Action);
	virtual bool QueueInsertAction_Implementation(int Position, FAction Action) = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	bool ClearActionQueue();
	virtual bool ClearActionQueue_Implementation() = 0;
};
