// InteractableLever.h
// A two-state lever that opens/closes a linked door. Shows how interactables can drive each other.

#pragma once

#include "CoreMinimal.h"
#include "InteractableActor.h"
#include "InteractableLever.generated.h"

class AInteractableDoor;

UCLASS()
class INTERACTIONDEMO_API AInteractableLever : public AInteractableActor
{
	GENERATED_BODY()

public:
	AInteractableLever();

	// IInteractable
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionPrompt_Implementation() const override;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual FLinearColor GetBaseColor() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Pedestal;

	// The door this lever controls. Pick it in the level with the eyedropper in the Details panel.
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Lever")
	TObjectPtr<AInteractableDoor> TargetDoor;

	UPROPERTY(EditAnywhere, Category = "Lever|Visuals")
	FLinearColor OnColor = FLinearColor(0.1f, 0.8f, 0.2f);

private:
	void UpdateHandle();

	bool bIsOn = false;
};
