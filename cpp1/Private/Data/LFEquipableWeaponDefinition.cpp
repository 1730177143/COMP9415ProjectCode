// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/LFEquipableWeaponDefinition.h"

ULFEquipableWeaponDefinition* ULFEquipableWeaponDefinition::CreateItemCopy() const
{
	TObjectPtr<ULFEquipableWeaponDefinition> ItemCopy = NewObject<ULFEquipableWeaponDefinition>(StaticClass());
	ItemCopy->ID = this->ID;
	ItemCopy->ItemText = this->ItemText;
	ItemCopy->ItemType = this->ItemType;
	ItemCopy->WorldStaticMesh = this->WorldStaticMesh;
	ItemCopy->WeaponAsset = this->WeaponAsset;
	ItemCopy->PickupEffectTemplate = this->PickupEffectTemplate;
	ItemCopy->GlowParticleTemplate = this->GlowParticleTemplate;
	ItemCopy->PickupSound = this->PickupSound;
	ItemCopy->RotationSpeed = this->RotationSpeed;
	return ItemCopy;
}
