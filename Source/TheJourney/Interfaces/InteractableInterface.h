// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "InteractableInterface.generated.h"
class UManner;
class UActionType;
UINTERFACE(MinimalAPI, Blueprintable)
class UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

class IInteractableInterface
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<UManner*> AllowedActionManners();
	virtual TArray<UManner*> AllowedActionManners_Implementation() = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<UManner*> BlockedActionManners();
	virtual TArray<UManner*> BlockedActionManners_Implementation() = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<UActionType*> AllowedActionTypes();
	virtual TArray<UActionType*> AllowedActionTypes_Implementation() = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<UActionType*> BlockedActionTypes();
	virtual TArray<UActionType*> BlockedActionTypes_Implementation() = 0;
};