// Fill out your copyright notice in the Description page of Project Settings.


#include "Structs/Armor.h"


FArmor& FArmor::operator=(const FArmor& a) {
	Armor.Empty();
	for (auto armor : a.Armor) {
		Armor.Add(armor.Key, armor.Value);
	}
	return *this;
}
FArmor FArmor::operator+(const FArmor& a) const {
	FArmor ret{};
	for (auto armor : Armor) {
		ret.Armor.Add(armor.Key, armor.Value);
	}
	
	for (auto armor : ret.Armor) {
		const float* amount = a.Armor.Find(armor.Key);
		if (amount) {
			armor.Value += *amount;
		}
	}
	return ret;
}
FArmor FArmor::operator-(const FArmor& a) const {
	FArmor ret{};
	for (auto armor : Armor) {
		ret.Armor.Add(armor.Key, armor.Value);
	}
	for (auto armor : ret.Armor) {
		const float* amount = a.Armor.Find(armor.Key);
		if (amount) {
			armor.Value -= *amount;
		}
	}
	return ret;
}
FArmor FArmor::operator*(const FArmor& a) const {
	FArmor ret{};
	for (auto armor : Armor) {
		ret.Armor.Add(armor.Key, armor.Value);
	}
	for (auto armor : ret.Armor) {
		const float* amount = a.Armor.Find(armor.Key);
		if (amount) {
			armor.Value *= *amount;
		}
	}
	return ret;
}
