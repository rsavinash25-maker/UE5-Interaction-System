// Interactable.h
// Any actor that implements this interface can be focused and used by the player.
// Using an interface (instead of a base class) means doors, pickups, NPCs, etc.
// can all be interactable without sharing an inheritance chain.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class INTERACTIONDEMO_API IInteractable
{
	GENERATED_BODY()

public:
	// Called when the player presses the interact key while looking at this actor.
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(AActor* Interactor);

	// Lets an actor refuse interaction (e.g. a locked door without a key).
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	bool CanInteract(AActor* Interactor) const;

	// Text shown on screen, e.g. "Open Door".
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	FText GetInteractionPrompt() const;

	// Called when the player starts/stops looking at this actor (for highlighting).
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void SetFocused(bool bFocused);

	// Sensible defaults so implementers only override what they need.
	virtual void Interact_Implementation(AActor* Interactor) {}
	virtual bool CanInteract_Implementation(AActor* Interactor) const { return true; }
	virtual FText GetInteractionPrompt_Implementation() const { return NSLOCTEXT("Interaction", "DefaultPrompt", "Interact"); }
	virtual void SetFocused_Implementation(bool bFocused) {}
};
