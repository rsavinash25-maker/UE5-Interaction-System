// InteractionComponent.cpp

#include "InteractionComponent.h"
#include "Interactable.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Controller.h"
#include "DrawDebugHelpers.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	// 20 checks per second is responsive enough and cheaper than every frame.
	PrimaryComponentTick.TickInterval = 0.05f;
}

void UInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateFocus();
}

void UInteractionComponent::UpdateFocus()
{
	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn || !OwnerPawn->IsLocallyControlled())
	{
		return;
	}

	const AController* Controller = OwnerPawn->GetController();
	if (!Controller)
	{
		return;
	}

	// Trace from the camera so the player interacts with whatever is under the crosshair.
	FVector ViewLocation;
	FRotator ViewRotation;
	Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
	const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * InteractionDistance;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(InteractionTrace), false, OwnerPawn);
	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, TraceChannel, Params);

	AActor* HitActor = bHit ? Hit.GetActor() : nullptr;
	if (HitActor && !HitActor->Implements<UInteractable>())
	{
		HitActor = nullptr;
	}

	if (bDrawDebugTrace)
	{
		// The trace starts at the camera, so the line itself is seen end-on in first person.
		// A sphere at the impact point is what's actually visible: green = interactable, red = anything else.
		const FColor DebugColor = HitActor ? FColor::Green : FColor::Red;
		DrawDebugLine(GetWorld(), ViewLocation, TraceEnd, DebugColor, false, PrimaryComponentTick.TickInterval);
		if (bHit)
		{
			DrawDebugSphere(GetWorld(), Hit.ImpactPoint, 6.f, 8, DebugColor, false, PrimaryComponentTick.TickInterval);
		}
	}

	SetFocusedActor(HitActor);
}

void UInteractionComponent::SetFocusedActor(AActor* NewActor)
{
	if (FocusedActor.Get() == NewActor)
	{
		return; // No change, so don't spam focus events.
	}

	if (AActor* OldActor = FocusedActor.Get())
	{
		IInteractable::Execute_SetFocused(OldActor, false);
	}

	FocusedActor = NewActor;

	if (NewActor)
	{
		IInteractable::Execute_SetFocused(NewActor, true);
	}

	OnFocusChanged.Broadcast(NewActor);
}

void UInteractionComponent::TryInteract()
{
	AActor* Target = FocusedActor.Get();
	if (!Target)
	{
		return;
	}

	// Execute_ calls work for both C++ and Blueprint implementations of the interface.
	if (IInteractable::Execute_CanInteract(Target, GetOwner()))
	{
		IInteractable::Execute_Interact(Target, GetOwner());
	}
}
