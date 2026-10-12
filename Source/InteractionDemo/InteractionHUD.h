// InteractionHUD.h
// Draws a crosshair and the interaction prompt for whatever the player is looking at.
// Reads everything through the IInteractable interface, so it works for any interactable
// without knowing about doors, keys or levers.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "InteractionHUD.generated.h"

UCLASS()
class INTERACTIONDEMO_API AInteractionHUD : public AHUD
{
	GENERATED_BODY()

public:
	AInteractionHUD();

	virtual void DrawHUD() override;

protected:
	// Shown before the prompt when interaction is possible, e.g. "[E]  Open Door".
	UPROPERTY(EditDefaultsOnly, Category = "Interaction|HUD")
	FText KeyHint;

	UPROPERTY(EditDefaultsOnly, Category = "Interaction|HUD")
	FLinearColor PromptColor = FLinearColor::White;

	// Used when the target refuses interaction (locked, lever-only, ...).
	UPROPERTY(EditDefaultsOnly, Category = "Interaction|HUD")
	FLinearColor DisabledColor = FLinearColor(0.95f, 0.35f, 0.35f);

	UPROPERTY(EditDefaultsOnly, Category = "Interaction|HUD", meta = (ClampMin = "0.5"))
	float TextScale = 1.5f;

	// Distance below the screen centre where the prompt appears.
	UPROPERTY(EditDefaultsOnly, Category = "Interaction|HUD")
	float VerticalOffset = 60.f;

	UPROPERTY(EditDefaultsOnly, Category = "Interaction|HUD")
	bool bDrawCrosshair = true;

private:
	void DrawCrosshair();
	void DrawPrompt();
};
