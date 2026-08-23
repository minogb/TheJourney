// Fill out your copyright notice in the Description page of Project Settings.


#include "Structs/Damage.h"

FDamage FDamage::operator-(const FArmor& a) const {
	FDamage ret{};
	const float* amount = a.Armor.Find(DamageType);
	if (amount) {
		ret.Amount -= *amount;
	}
	if (Amount < 0) {
		ret.Amount = 0;
	}
	return ret;
}
FDamage& FDamage::operator=(const FDamage& a) {
	DamageType = a.DamageType;
	Amount = a.Amount;
	return *this;
}