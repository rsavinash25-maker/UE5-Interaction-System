// KeyPickup.h
// A spinning key that unlocks a linked door when picked up, then removes itself.

#pragma once

#include "CoreMinimal.h"
#include "InteractableActor.h"
#include "KeyPickup.generated.h"

class AInteractableDoor;

UCLASS()
class INTERACTIONDEMO_API AKeyPickup : public AInteractableActor
{
	GENERATED_BODY()

public:
	AKeyPickup();

	virtual void Tick(float DeltaTime) override;

	// IInteractable
	virtual void Interact_Implementation(AActor* Interactor) override;

protected:
	// The door this key unlocks. Pick it in the level with the eyedropper in the Details panel.
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Key")
	TObjectPtr<AInteractableDoor> DoorToUnlock;

	UPROPERTY(EditAnywhere, Category = "Key|Visuals")
	float SpinSpeed = 90.f;

	UPROPERTY(EditAnywhere, Category = "Key|Visuals")
	float BobHeight = 8.f;

private:
	float RunningTime = 0.f;
};
