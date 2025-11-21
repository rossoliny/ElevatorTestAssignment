#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ElevatorConfig.generated.h"

/**
 * A structure used to store, load and parse json conveniently.
 * Add new fields or remove existing and parser will catch up automatically.
 *
 * NOTE: This must be a USTRUCT and its fields must be UPROPERTY for FJsonObjectConverter to work correctly
 */
USTRUCT(BlueprintType)
struct FElevatorConfig
{
	GENERATED_BODY()

	/**
	 * Config for total movement time spent by the elevator to fully reach its end location
	 */
	UPROPERTY()
	float MovementTime = 5.0f;
};
