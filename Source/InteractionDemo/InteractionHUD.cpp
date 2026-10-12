// InteractionHUD.cpp

#include "InteractionHUD.h"
#include "InteractionComponent.h"
#include "Interactable.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "GameFramework/Pawn.h"

AInteractionHUD::AInteractionHUD()
{
	KeyHint = NSLOCTEXT("Interaction", "KeyHint", "[E]");
}

void AInteractionHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas)
	{
		return;
	}

	if (bDrawCrosshair)
	{
		DrawCrosshair();
	}
	DrawPrompt();
}

void AInteractionHUD::DrawCrosshair()
{
	const float CenterX = Canvas->ClipX * 0.5f;
	const float CenterY = Canvas->ClipY * 0.5f;
	const float Size = 8.f;

	DrawLine(CenterX - Size, CenterY, CenterX + Size, CenterY, FLinearColor::White, 2.f);
	DrawLine(CenterX, CenterY - Size, CenterX, CenterY + Size, FLinearColor::White, 2.f);
}

void AInteractionHUD::DrawPrompt()
{
	APawn* Pawn = GetOwningPawn();
	if (!Pawn)
	{
		return;
	}

	const UInteractionComponent* Interaction = Pawn->FindComponentByClass<UInteractionComponent>();
	if (!Interaction)
	{
		return;
	}

	AActor* Focused = Interaction->GetFocusedActor();
	if (!Focused || !Focused->Implements<UInteractable>())
	{
		return;
	}

	// Ask the target through the interface: can we use it, and what should we call it?
	const bool bCanInteract = IInteractable::Execute_CanInteract(Focused, Pawn);
	const FText Prompt = IInteractable::Execute_GetInteractionPrompt(Focused);

	const FString Text = bCanInteract
		? FString::Printf(TEXT("%s  %s"), *KeyHint.ToString(), *Prompt.ToString())
		: Prompt.ToString();

	UFont* Font = GEngine ? GEngine->GetLargeFont() : nullptr;

	float TextWidth = 0.f;
	float TextHeight = 0.f;
	GetTextSize(Text, TextWidth, TextHeight, Font, TextScale);

	const float X = (Canvas->ClipX - TextWidth) * 0.5f;
	const float Y = Canvas->ClipY * 0.5f + VerticalOffset;

	// Semi-transparent backing so the text stays readable on any background.
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.5f), X - 14.f, Y - 8.f, TextWidth + 28.f, TextHeight + 16.f);
	DrawText(Text, bCanInteract ? PromptColor : DisabledColor, X, Y, Font, TextScale);
}
