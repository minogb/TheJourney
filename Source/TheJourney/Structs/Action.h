// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "Action.generated.h"

/*
UENUM(BlueprintType)
enum class EActionType : uint8
{
	Follow = 0	UMETA(DisplayName = “Down”),
	Left = 1	UMETA(DisplayName = “Left”),
	Up = 2		UMETA(DisplayName = “Up”),
	Right = 3	UMETA(DisplayName = “Right”)
};*/
UENUM(BlueprintType)
enum class EActionItemUse : uint8
{
	None = 0	UMETA(DisplayName = "Doesn't use an item"),
	May = 1	UMETA(DisplayName = "May use an item"),
	Required = 2		UMETA(DisplayName = "Must use an item"),
};
UENUM(BlueprintType)
enum class EActionInputPriority : uint8
{
	No = 0		UMETA(DisplayName = "No Priority"),
	Low = 1		UMETA(DisplayName = "Low Priority"),
	Normal = 2	UMETA(DisplayName = "Normal Priority"),
	High = 3	UMETA(DisplayName = "High Priority"),
	Max = 4		UMETA(DisplayName = "Max Priority"),
};
USTRUCT(BlueprintType)
struct THEJOURNEY_API FAction
{
	GENERATED_BODY();
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Range;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CastTime;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<APawn> Who;//TObjectPtr TWeakObjectPtr
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<AActor> On;
	//can these values be enabled/disabled by action type?
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TWeakObjectPtr <UObject> With;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	const class UActionType* By;
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType, HideDropdown)
class UManner : public UObject
{
	GENERATED_BODY()
public:
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UNeutralManner : public UManner
{
	GENERATED_BODY()
public:
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UFriendlyManner : public UManner
{
	GENERATED_BODY()
public:
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UAggressiveManner : public UManner
{
	GENERATED_BODY()
public:
};

UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UActionType : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool CancelOutOfRange = false;//todo cancel when other actor moves out of range
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool Taunts = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UManner> Manner = UNeutralManner::StaticClass();
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (InlineEditConditionToggle))
	bool Repeating = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Range = 100.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float CastTime = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EActionItemUse ItemUsage = EActionItemUse::None;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EActionInputPriority ActionInputPriority = EActionInputPriority::Normal;
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TSubclassOf<UActionType> GeneratesAction = NULL;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float GeneratesActionRange = -1.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UActionType> SeeksAction = NULL;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float SeeksActionRange = -1.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UObject> InventoryObject = NULL;//todo
	//todo this needs to be overriden by attack delay? 
};//todo how long an action takes to complete & how to override it

UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UExamineAction : public UActionType
{
	GENERATED_BODY()
public:
	UExamineAction() {
		ActionInputPriority = EActionInputPriority::No;
	}
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UMoveActionType : public UActionType
{
	GENERATED_BODY()
public:
	UMoveActionType() {
		ActionInputPriority = EActionInputPriority::No;
	}
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UDepositAction : public UMoveActionType
{
	GENERATED_BODY()
public:
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UHarvestActionType : public UMoveActionType
{
	GENERATED_BODY()
public:
	UHarvestActionType() {
		GeneratesAction = UDepositAction::StaticClass();
		SeeksAction = UHarvestActionType::StaticClass();
		SeeksActionRange = 1000.f;
		ActionInputPriority = EActionInputPriority::Max;
	}
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UFollowActionType : public UMoveActionType
{
	GENERATED_BODY()
public:
	UFollowActionType() {
		Repeating = true;
	}
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UUseActionType : public UMoveActionType
{
	GENERATED_BODY()
public:
	UUseActionType() {
		ActionInputPriority = EActionInputPriority::Normal;
		SeeksAction = UHarvestActionType::StaticClass();
		SeeksActionRange = 1000.f;
	}
};
UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UUseWithActionType : public UUseActionType
{
	GENERATED_BODY()
public:
	UUseWithActionType() {
		ItemUsage = EActionItemUse::Required;
		ActionInputPriority = EActionInputPriority::No;
	}
};

UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UAttackActionType : public UFollowActionType
{
	GENERATED_BODY()
public:
	UAttackActionType() {
		Manner = UAggressiveManner::StaticClass();
		Repeating = true;
		Taunts = true;
		ActionInputPriority = EActionInputPriority::High;
	}
};

UCLASS(MinimalAPI, const, Blueprintable, BlueprintType)
class UCastAttackActionType : public UAttackActionType
{
	GENERATED_BODY()
public:
	UCastAttackActionType() {
		ActionInputPriority = EActionInputPriority::No;
	}
};