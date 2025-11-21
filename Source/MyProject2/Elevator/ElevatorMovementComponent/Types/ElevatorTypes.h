#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ElevatorTypes.generated.h"

/**
 * NOTE: We could make it agnostic to direction and have only 2 states, but it would be less informative
 */
UENUM(BlueprintType)
enum class EElevatorState : uint8
{
	None = 0 UMETA(DisplayName = "None"),
	IdleAtStart UMETA(DisplayName = "Idle At Start"),
	MovingForward UMETA(DisplayName = "Moving Forward"),
	IdleAtEnd UMETA(DisplayName = "Idle At End"),
	MovingBackward UMETA(DisplayName = "Moving Backwards")
};

/**
 * Smooth movement type of the elevator
 */
UENUM(BlueprintType)
enum class EElevatorSmoothMovementType : uint8
{
	None = 0 UMETA(DisplayName = "None"),
	SmoothStart UMETA(DisplayName = "SmoothStart"),
	SmoothStartStop UMETA(DisplayName = "SmoothStartStop"),
	SmoothStop UMETA(DisplayName = "SmoothStop"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnElevatorStateChangedDelegate, EElevatorState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnElevatorSmoothMovementTypeChangedDelegate, EElevatorSmoothMovementType, NewType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FElevatorPositionUpdatedDelegate, const FVector&, WorldPosition);
