// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/LFItemDefinition.h"

ULFItemDefinition::ULFItemDefinition()
{
}

/** 
*	Creates and returns a copy of this Item Definition.
*	@return	a copy of the item.
*/
ULFItemDefinition* ULFItemDefinition::CreateItemCopy() const
{
	TObjectPtr<ULFItemDefinition> ItemCopy = NewObject<ULFItemDefinition>(StaticClass());
	ItemCopy->ID = this->ID;
	ItemCopy->ItemText = this->ItemText;
	ItemCopy->ItemType = this->ItemType;
	ItemCopy->WorldStaticMesh = this->WorldStaticMesh;
	ItemCopy->PickupEffectTemplate = this->PickupEffectTemplate;
	ItemCopy->GlowParticleTemplate = this->GlowParticleTemplate;
	ItemCopy->PickupSound = this->PickupSound;
	ItemCopy->RotationSpeed = this->RotationSpeed;
	return ItemCopy;
}
