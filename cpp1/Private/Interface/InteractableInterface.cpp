// Fill out your copyright notice in the Description page of Project Settings.


#include "Interface/InteractableInterface.h"

bool IInteractableInterface::CanInteract_Implementation(APawn* InteractingPawn)
{
	return true;
}

void IInteractableInterface::BeginInteract_Implementation(APawn* InteractingPawn)
{
}

void IInteractableInterface::EndInteract_Implementation()
{
}

// Add default functionality here for any IInteractableInterface functions that are not pure virtual.
void IInteractableInterface::OnInteract_Implementation(APawn* InteractingPawn)
{
}
