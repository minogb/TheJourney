// Fill out your copyright notice in the Description page of Project Settings.


#include "Structs/CreatureAttributes.h"


FHealth& FHealth::operator=(const FHealth& a) {
	Health = a.Health;
	HealthRegen = a.HealthRegen;
	LifeSteal = a.LifeSteal;
	Vampirism = a.Vampirism;
	return *this;
}
FHealth& FHealth::operator=(const float& a) {
	Health = a;
	HealthRegen = a;
	LifeSteal = a;
	Vampirism = a;
	return *this;
}
FHealth FHealth::operator+(const FHealth& a) const {
	FHealth ret{};
	ret.Health = Health + a.Health;
	ret.HealthRegen = HealthRegen + a.HealthRegen;
	ret.LifeSteal = LifeSteal + a.LifeSteal;
	ret.Vampirism = Vampirism + a.Vampirism;
	return ret;
}
FHealth FHealth::operator-(const FHealth& a) const {
	FHealth ret{};
	ret.Health = Health - a.Health;
	ret.HealthRegen = HealthRegen - a.HealthRegen;
	ret.LifeSteal = LifeSteal - a.LifeSteal;
	ret.Vampirism = Vampirism - a.Vampirism;
	return ret;
}
FHealth FHealth::operator*(const FHealth& a) const {
	FHealth ret{};
	ret.Health = Health * a.Health;
	ret.HealthRegen = HealthRegen * a.HealthRegen;
	ret.LifeSteal = LifeSteal * a.LifeSteal;
	ret.Vampirism = Vampirism * a.Vampirism;
	return ret;
}
FHealth FHealth::operator-(const FDamage& a) const {
	FHealth ret = *this;
	ret.Health = Health - a.Amount;
	if (ret.Health < 0) {
		ret.Health = 0;
	}
	return ret;
}


FCreatureAttributes& FCreatureAttributes::operator=(const FCreatureAttributes& a) {
	Armor = a.Armor;
	Health = a.Health;
	RotationSpeed = a.RotationSpeed;
	Speed = a.Speed;
	return *this;
}
FCreatureAttributes& FCreatureAttributes::operator=(const float& a) {
	Health = a;
	RotationSpeed = a;
	Speed = a;
	return *this;
}
FCreatureAttributes FCreatureAttributes::operator+(const FCreatureAttributes& a) const {
	FCreatureAttributes ret{};
	ret.Armor = Armor + a.Armor;
	ret.Health = Health + a.Health;
	ret.RotationSpeed = RotationSpeed + a.RotationSpeed;
	ret.Speed = Speed + a.Speed;
	return ret;
}
FCreatureAttributes FCreatureAttributes::operator-(const FCreatureAttributes& a) const {
	FCreatureAttributes ret{};
	ret.Armor = Armor - a.Armor;
	ret.Health = Health - a.Health;
	ret.RotationSpeed = RotationSpeed - a.RotationSpeed;
	ret.Speed = Speed - a.Speed;
	return ret;
}
FCreatureAttributes FCreatureAttributes::operator*(const FCreatureAttributes& a) const {
	FCreatureAttributes ret{};
	ret.Armor = Armor * a.Armor;
	ret.Health = Health * a.Health;
	ret.RotationSpeed = RotationSpeed * a.RotationSpeed;
	ret.Speed = Speed * a.Speed;
	return ret;
}

FCreatureAttributes FCreatureAttributes::operator-(const FDamage& a) const {
	FCreatureAttributes ret = *this;
	ret.Health = ret.Health - (a - Armor);
	return ret;
}