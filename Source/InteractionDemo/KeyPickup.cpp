// KeyPickup.cpp

#include "KeyPickup.h"
#include "InteractableDoor.h"
#include "Components/StaticMeshComponent.h"

namespace
{
	constexpr float KeyHoverHeight = 60.f;
}

AKeyPickup::AKeyPickup()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh->SetRelativeLocation(FVector(0.f, 0.f, KeyHoverHeight));
	Mesh->SetRelativeScale3D(FVector(0.15f, 0.4f, 0.15f));

	BaseColor = FLinearColor(1.f, 0.75f, 0.1f); // gold
	InteractionPrompt = NSLOCTEXT("Interaction", "PickUpKey", "Pick up Key");
}

void AKeyPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Spin and bob so the key reads as a collectible.
	RunningTime += DeltaTime;
	Mesh->AddLocalRotation(FRotator(0.f, SpinSpeed * DeltaTime, 0.f));
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, KeyHoverHeight + FMath::Sin(RunningTime * 2.f) * BobHeight));
}

void AKeyPickup::Interact_Implementation(AActor* Interactor)
{
	if (DoorToUnlock)
	{
		DoorToUnlock->Unlock();
	}

	Super::Interact_Implementation(Interactor);
	Destroy();
}
