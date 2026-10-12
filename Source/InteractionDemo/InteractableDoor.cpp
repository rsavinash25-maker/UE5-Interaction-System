// InteractableDoor.cpp

#include "InteractableDoor.h"
#include "Components/StaticMeshComponent.h"

AInteractableDoor::AInteractableDoor()
{
	// Only tick while the door is actually moving.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Hinge = CreateDefaultSubobject<USceneComponent>(TEXT("Hinge"));
	Hinge->SetupAttachment(Root);
	Mesh->SetupAttachment(Hinge);

	// The cube is 100 units wide, so offset it to put the hinge on its left edge at floor level.
	Mesh->SetRelativeLocation(FVector(0.f, 50.f, 100.f));
	Mesh->SetRelativeScale3D(FVector(0.1f, 1.f, 2.f));

	BaseColor = FLinearColor(0.4f, 0.25f, 0.12f);
	InteractionPrompt = NSLOCTEXT("Interaction", "OpenDoor", "Open Door");
}

void AInteractableDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float TargetAngle = bIsOpen ? OpenAngle : 0.f;
	CurrentAngle = FMath::FInterpTo(CurrentAngle, TargetAngle, DeltaTime, OpenSpeed);

	if (FMath::IsNearlyEqual(CurrentAngle, TargetAngle, 0.1f))
	{
		CurrentAngle = TargetAngle;
		SetActorTickEnabled(false); // finished moving
	}

	Hinge->SetRelativeRotation(FRotator(0.f, CurrentAngle, 0.f));
}

void AInteractableDoor::Interact_Implementation(AActor* Interactor)
{
	if (!CanInteract_Implementation(Interactor))
	{
		return;
	}

	SetOpen(!bIsOpen);
	Super::Interact_Implementation(Interactor);
}

bool AInteractableDoor::CanInteract_Implementation(AActor* Interactor) const
{
	return !bLocked && bPlayerCanOperate;
}

FText AInteractableDoor::GetInteractionPrompt_Implementation() const
{
	if (bLocked)
	{
		return NSLOCTEXT("Interaction", "DoorLocked", "Locked");
	}
	if (!bPlayerCanOperate)
	{
		return NSLOCTEXT("Interaction", "DoorLeverOperated", "Opened by a lever");
	}
	return bIsOpen
		? NSLOCTEXT("Interaction", "CloseDoor", "Close Door")
		: NSLOCTEXT("Interaction", "OpenDoor", "Open Door");
}

void AInteractableDoor::SetOpen(bool bShouldOpen)
{
	bIsOpen = bShouldOpen;
	SetActorTickEnabled(true);
}

void AInteractableDoor::Unlock()
{
	bLocked = false;
	RefreshColor();
}

FLinearColor AInteractableDoor::GetBaseColor() const
{
	return bLocked ? LockedColor : BaseColor;
}
