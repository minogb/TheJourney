// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "Armor.generated.h"

USTRUCT(BlueprintType)
struct THEJOURNEY_API FArmor
{
	GENERATED_BODY();
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TMap<TSubclassOf<UDamageType>, float> Armor;
	FArmor& operator=(const FArmor& a);
	FArmor operator+(const FArmor& a) const;
	FArmor operator-(const FArmor& a) const;
	FArmor operator*(const FArmor& a) const;
};