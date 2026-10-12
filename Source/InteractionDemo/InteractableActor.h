// InteractableActor.h
// Abstract base for simple world interactables (doors, pickups, levers).
// Handles the shared parts: a mesh, a prompt, focus highlighting and an OnInteracted event.
// Subclasses only implement what makes them different.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "InteractableActor.generated.h"

class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class UMaterialInterface;

// Broadcast after a successful interaction, so Blueprints or other systems can react (sounds, quests, etc.).
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteracted, AActor*, Interactor);

UCLASS(Abstract)
class INTERACTIONDEMO_API AInteractableActor : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractableActor();

	// IInteractable
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionPrompt_Implementation() const override;
	virtual void SetFocused_Implementation(bool bFocused) override;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteracted OnInteracted;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	// The colour the mesh should currently show (subclasses override this to reflect state).
	virtual FLinearColor GetBaseColor() const { return BaseColor; }

	// Re-applies the current colour, brightened while the player is looking at it.
	void RefreshColor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	FText InteractionPrompt;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Visuals")
	FLinearColor BaseColor = FLinearColor(0.6f, 0.6f, 0.6f);

	// Material with a "Color" vector parameter that tints the mesh.
	// Defaults to /Game/Interaction/M_Interactable.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Visuals")
	TObjectPtr<UMaterialInterface> ColorMaterial;

private:
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial;

	bool bIsFocused = false;
};
