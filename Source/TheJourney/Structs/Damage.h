// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/DamageType.h"
#include "UObject/Class.h"
#include "Armor.h"
#include "Damage.generated.h"

USTRUCT(BlueprintType)
struct THEJOURNEY_API FDamage
{
	GENERATED_BODY();
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TSubclassOf<UDamageType> DamageType;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Amount;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UClass> Source;
	FDamage operator-(const FArmor& a) const;
	FDamage& operator=(const FDamage& a);
};
UCLASS(const, Blueprintable, BlueprintType)
class THEJOURNEY_API UPhysicalDamageType : public UDamageType
{
	GENERATED_BODY()
public:
};

UCLASS(const, Blueprintable, BlueprintType)
class THEJOURNEY_API UMagicalDamageType : public UDamageType
{
	GENERATED_BODY()
public:
};
UCLASS(const, Blueprintable, BlueprintType)
class THEJOURNEY_API UPiercingPhysicalDamageType : public UPhysicalDamageType
{
	GENERATED_BODY()
public:
};
UCLASS(const, Blueprintable, BlueprintType)
class THEJOURNEY_API UBluntPhysicalDamageType : public UPhysicalDamageType
{
	GENERATED_BODY()
public:
};

UCLASS(const, Blueprintable, BlueprintType)
class THEJOURNEY_API UColdMagicalDamageType : public UMagicalDamageType
{
	GENERATED_BODY()
public:
};
UCLASS(const, Blueprintable, BlueprintType)
class THEJOURNEY_API UHotMagicalDamageType : public UMagicalDamageType
{
	GENERATED_BODY()
public:
};