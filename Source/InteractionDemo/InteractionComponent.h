// InteractionComponent.h
// Attach to the player character. Each tick it traces from the camera to find
// an interactable actor, tracks focus changes, and forwards interact input.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionComponent.generated.h"

// Broadcast when the focused actor changes (nullptr = nothing in focus). The UI listens to this.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractionFocusChanged, AActor*, NewFocus);

UCLASS(ClassGroup = (Interaction), meta = (BlueprintSpawnableComponent))
class INTERACTIONDEMO_API UInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractionComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	// Bound to the Interact input action.
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void TryInteract();

	UFUNCTION(BlueprintPure, Category = "Interaction")
	AActor* GetFocusedActor() const { return FocusedActor.Get(); }

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractionFocusChanged OnFocusChanged;

protected:
	// How far the player can reach, in cm.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction", meta = (ClampMin = "50.0"))
	float InteractionDistance = 250.f;

	UPROPERTY(EditAnywhere, Category = "Interaction")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

	UPROPERTY(EditAnywhere, Category = "Interaction|Debug")
	bool bDrawDebugTrace = false;

private:
	void UpdateFocus();
	void SetFocusedActor(AActor* NewActor);

	// Weak pointer so a destroyed actor (e.g. a picked-up key) never leaves a dangling reference.
	TWeakObjectPtr<AActor> FocusedActor;
};
