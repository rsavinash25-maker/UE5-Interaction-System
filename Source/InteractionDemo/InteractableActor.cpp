// InteractableActor.cpp

#include "InteractableActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AInteractableActor::AInteractableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	// BlockAll includes the Visibility channel, so the interaction trace can hit it.
	Mesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);

	// Engine cube as a placeholder mesh so the demo works without any art assets.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	// Project material with a "Color" parameter, so each interactable can be tinted from code.
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> InteractableMaterial(TEXT("/Game/Interaction/M_Interactable.M_Interactable"));
	if (InteractableMaterial.Succeeded())
	{
		ColorMaterial = InteractableMaterial.Object;
	}

	InteractionPrompt = NSLOCTEXT("Interaction", "Use", "Use");
}

void AInteractableActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	RefreshColor(); // so the colour is visible in the editor, not only at runtime
}

void AInteractableActor::BeginPlay()
{
	Super::BeginPlay();
	RefreshColor();
}

void AInteractableActor::Interact_Implementation(AActor* Interactor)
{
	OnInteracted.Broadcast(Interactor);
}

FText AInteractableActor::GetInteractionPrompt_Implementation() const
{
	return InteractionPrompt;
}

void AInteractableActor::SetFocused_Implementation(bool bFocused)
{
	bIsFocused = bFocused;
	RefreshColor();
}

void AInteractableActor::RefreshColor()
{
	if (!Mesh || !ColorMaterial)
	{
		return;
	}

	// (Re)create the dynamic material from ColorMaterial, so stale materials saved on
	// placed actors are replaced automatically and changing ColorMaterial takes effect.
	if (!DynamicMaterial || DynamicMaterial->Parent != ColorMaterial)
	{
		DynamicMaterial = UMaterialInstanceDynamic::Create(ColorMaterial, this);
		Mesh->SetMaterial(0, DynamicMaterial);
	}

	FLinearColor Color = GetBaseColor();
	if (bIsFocused)
	{
		// Lighten the colour as simple focus feedback (no post-process setup needed).
		Color = FLinearColor::LerpUsingHSV(Color, FLinearColor::White, 0.5f);
	}
	DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Color);
}
