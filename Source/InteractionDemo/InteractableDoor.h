// InteractableDoor.h
// A hinged door that swings open/closed smoothly. It can start locked (unlocked by a key)
// or be marked as lever-operated so the player can't open it directly.

#pragma once

#include "CoreMinimal.h"
#include "InteractableActor.h"
#include "InteractableDoor.generated.h"

UCLASS()
class INTERACTIONDEMO_API AInteractableDoor : public AInteractableActor
{
	GENERATED_BODY()

public:
	AInteractableDoor();

	virtual void Tick(float DeltaTime) override;

	// IInteractable
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractionPrompt_Implementation() const override;

	// Opens or closes the door. Used by the player, levers, or any other system.
	UFUNCTION(BlueprintCallable, Category = "Door")
	void SetOpen(bool bShouldOpen);

	UFUNCTION(BlueprintCallable, Category = "Door")
	void Unlock();

	UFUNCTION(BlueprintPure, Category = "Door")
	bool IsOpen() const { return bIsOpen; }

	UFUNCTION(BlueprintPure, Category = "Door")
	bool IsLocked() const { return bLocked; }

protected:
	virtual FLinearColor GetBaseColor() const override;

	// Pivot the door rotates around (sits on the door's edge, like a real hinge).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Hinge;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	bool bLocked = false;

	// Untick for doors that should only be opened by a lever or other trigger.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	bool bPlayerCanOperate = true;

	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "-170.0", ClampMax = "170.0"))
	float OpenAngle = 90.f;

	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "0.5"))
	float OpenSpeed = 4.f;

	UPROPERTY(EditAnywhere, Category = "Door|Visuals")
	FLinearColor LockedColor = FLinearColor(0.6f, 0.1f, 0.1f);

private:
	bool bIsOpen = false;
	float CurrentAngle = 0.f;
};
