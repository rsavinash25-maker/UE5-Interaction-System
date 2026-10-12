// InteractableLever.cpp

#include "InteractableLever.h"
#include "InteractableDoor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"

AInteractableLever::AInteractableLever()
{
	// Pedestal: a simple block the handle sticks out of. Uses the same cube mesh as the handle.
	Pedestal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pedestal"));
	Pedestal->SetupAttachment(Root);
	Pedestal->SetStaticMesh(Mesh->GetStaticMesh());
	Pedestal->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	Pedestal->SetRelativeLocation(FVector(0.f, 0.f, 30.f));
	Pedestal->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.6f));

	// Handle: the base class Mesh, tilted to show on/off.
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, 85.f));
	Mesh->SetRelativeScale3D(FVector(0.06f, 0.06f, 0.5f));

	BaseColor = FLinearColor(0.8f, 0.1f, 0.1f); // red = off
	InteractionPrompt = NSLOCTEXT("Interaction", "PullLever", "Pull Lever");
}

void AInteractableLever::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UpdateHandle();
}

void AInteractableLever::Interact_Implementation(AActor* Interactor)
{
	bIsOn = !bIsOn;
	UpdateHandle();
	RefreshColor();

	if (TargetDoor)
	{
		TargetDoor->SetOpen(bIsOn);
	}

	Super::Interact_Implementation(Interactor);
}

FText AInteractableLever::GetInteractionPrompt_Implementation() const
{
	return bIsOn
		? NSLOCTEXT("Interaction", "ResetLever", "Reset Lever")
		: NSLOCTEXT("Interaction", "PullLever", "Pull Lever");
}

FLinearColor AInteractableLever::GetBaseColor() const
{
	return bIsOn ? OnColor : BaseColor;
}

void AInteractableLever::UpdateHandle()
{
	Mesh->SetRelativeRotation(FRotator(bIsOn ? -30.f : 30.f, 0.f, 0.f));
}
