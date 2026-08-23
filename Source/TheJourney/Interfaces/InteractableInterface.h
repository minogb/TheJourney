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
	TArray<TSubclassOf<UManner>> AllowedActionManners();
	virtual TArray<TSubclassOf<UManner>> AllowedActionManners_Implementation() = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<TSubclassOf<UManner>> BlockedActionManners();
	virtual TArray<TSubclassOf<UManner>> BlockedActionManners_Implementation() = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<TSubclassOf<UActionType>> AllowedActionTypes();
	virtual TArray<TSubclassOf<UActionType>> AllowedActionTypes_Implementation() = 0;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = Interaction)
	TArray<TSubclassOf<UActionType>> BlockedActionTypes();
	virtual TArray<TSubclassOf<UActionType>> BlockedActionTypes_Implementation() = 0;
};