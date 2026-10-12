# UE5 Interaction System (C++)

A reusable first-person interaction system for Unreal Engine 5, written in C++. Look at an object, see a prompt, press **E** to use it. Includes a door, a key that unlocks a door, and a lever that opens a door elsewhere.

**🎬 Demo video:** [Watch on YouTube](VIDEO_LINK_HERE)

<!-- Optional: add a short GIF here, e.g. ![Demo](Docs/demo.gif) -->

## Features

- **Interface-driven design.** Any actor becomes interactable by implementing `IInteractable`. No shared base class is required.
- **Focus detection.** A line trace from the camera runs at 20 Hz (not every frame) and tracks focus changes with a weak pointer, so destroyed actors never leave dangling references.
- **Contextual prompts.** The HUD reads the prompt text and availability through the interface, showing `[E] Open Door` or a red `Locked` with no knowledge of specific actor types.
- **Focus highlighting.** Interactables lighten while looked at, using a dynamic material instance.
- **Three example interactables:**
  - **Door.** Swings smoothly on a hinge and only ticks while moving. Can start locked or be lever-only.
  - **Key pickup.** Spins and bobs, unlocks its linked door on pickup, then destroys itself.
  - **Lever.** Toggles a linked door and shows its on/off state through color and handle angle.
- **Blueprint-friendly.** Interface functions are `BlueprintNativeEvent`s, and every interactable broadcasts an `OnInteracted` delegate for designers to hook sounds or effects onto.
- **Enhanced Input.** The interact action is bound through UE5's Enhanced Input system, following the template's `DoJump` / `DoMove` pattern with a matching `DoInteract`.

## Architecture

| Class | Responsibility |
|---|---|
| `IInteractable` | Interface: `Interact`, `CanInteract`, `GetInteractionPrompt`, `SetFocused` |
| `UInteractionComponent` | Lives on the player. Traces from the camera, tracks the focused actor, broadcasts `OnFocusChanged`, forwards interact input |
| `AInteractableActor` | Abstract base implementing the interface once: mesh, prompt text, focus highlight, `OnInteracted` event |
| `AInteractableDoor` | Hinged door with lock state, lever-only mode and smooth interpolated rotation |
| `AKeyPickup` | Collectible that unlocks a linked door |
| `AInteractableLever` | Two-state switch driving a linked door |
| `AInteractionHUD` | Draws the crosshair and prompt by querying the focused actor through the interface |

```
Player presses E
  → AInteractionDemoCharacter::DoInteract()
    → UInteractionComponent::TryInteract()
      → IInteractable::Execute_CanInteract(Target)
      → IInteractable::Execute_Interact(Target)
          → e.g. AKeyPickup unlocks its door, then destroys itself
```

## Design decisions

- **Interface over inheritance for the contract.** Doors, pickups and levers share `AInteractableActor` for convenience, but the interaction component and HUD only depend on `IInteractable`. An NPC or any other actor could become interactable without changing its class hierarchy.
- **Component on the player, not logic in the character.** All interaction logic lives in `UInteractionComponent`, so it can be added to any pawn. The character only binds input to it.
- **`Execute_` calls everywhere.** These work whether an interactable is implemented in C++ or Blueprint.
- **Throttled trace and on-demand ticking.** The trace runs at 20 Hz, and doors only tick while animating, so idle interactables cost nothing per frame.
- **`CanInteract` separate from `Interact`.** This lets the UI explain why something can't be used ("Locked") instead of failing silently.

## Running the project

**Requirements:** Unreal Engine **5.8**. On macOS this also needs Xcode with the Metal Toolchain; on Windows, Visual Studio 2022 with the C++ game development workload.

1. Clone the repository.
2. Right-click `InteractionDemo.uproject` and generate project files (Xcode on Mac, Visual Studio on Windows).
3. Open `InteractionDemo.uproject` and choose **Yes** when asked to rebuild modules.
4. Open the `Lvl_FirstPerson` level and press **Play**.

**Controls:** WASD to move, mouse to look, **E** to interact, Space to jump.

## Project structure

```
Source/InteractionDemo/
├── Interactable.h                     # IInteractable interface
├── InteractionComponent.h/.cpp        # Focus trace + interact forwarding
├── InteractableActor.h/.cpp           # Shared base for world interactables
├── InteractableDoor.h/.cpp
├── KeyPickup.h/.cpp
├── InteractableLever.h/.cpp
├── InteractionHUD.h/.cpp              # Crosshair + prompt
└── InteractionDemoCharacter.h/.cpp    # Template character + DoInteract binding
Content/Interaction/M_Interactable     # Material with a "Color" parameter
```

Built on top of Unreal Engine's First Person C++ template.

## Possible extensions

- Replace the Canvas HUD with a UMG widget bound to `OnFocusChanged`
- Hold-to-interact (e.g. hold E for 1 second) using Enhanced Input triggers
- Multiplayer support with server-authoritative interaction
- An inventory component so keys can be carried and used on any matching door

## License

MIT
