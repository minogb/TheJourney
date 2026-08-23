// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "Armor.h"
#include "Damage.h"
#include "CreatureAttributes.generated.h"

USTRUCT(BlueprintType)
struct THEJOURNEY_API FHealth
{
	GENERATED_BODY();
public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Health;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float HealthRegen;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float LifeSteal;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Vampirism;

	FHealth& operator=(const FHealth& a);
	FHealth& operator=(const float& a);
	FHealth operator+(const FHealth& a) const;
	FHealth operator-(const FHealth& a) const;
	FHealth operator-(const FDamage& a) const;
	FHealth operator*(const FHealth& a) const;
};

USTRUCT(BlueprintType)
struct THEJOURNEY_API FCreatureAttributes
{
	GENERATED_BODY();
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FArmor Armor;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FHealth Health;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float RotationSpeed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Speed;

	FCreatureAttributes& operator=(const FCreatureAttributes& a);
	FCreatureAttributes& operator=(const float& a);
	FCreatureAttributes operator+(const FCreatureAttributes& a) const;
	FCreatureAttributes operator-(const FCreatureAttributes& a) const;
	FCreatureAttributes operator*(const FCreatureAttributes& a) const;
	FCreatureAttributes operator-(const FDamage& a) const;
};
