#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Types/ElevatorTypes.h"
#include "ElevatorMovementComponent.generated.h"

struct FElevatorConfig;


/**
 * An elevator movement component class.
 * Use it to implement simple elevator's movement.
 */
UCLASS()
class MYPROJECT2_API UElevatorMovementComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Public Methods
	
	UElevatorMovementComponent();

	/**
	 * Setup moving part of your elevator actor and target location
	 * @param InElevatorsMovingPart Moving part of the elevator
	 * @param InEndLocationRelative Target end location of the elevator
	 */
	UFUNCTION(BlueprintCallable, Category = "Elevator")
	void InitializeElevator(USceneComponent* InElevatorsMovingPart, const FVector& InEndLocationRelative);

	/**
	 * Starts movement of the elevator in both directions
	 */
	UFUNCTION(BlueprintCallable, Category = "Elevator")
	void StartMovement();

	/**
	 * Immediately stop the elevator
	 */
	UFUNCTION(BlueprintCallable, Category = "Elevator")
	void StopMovement();

	
	// Public Getters and Setters
	
	/**
	 * Get current state of the elevator
	 * @return EElevatorState 
	 */
	UFUNCTION(BlueprintPure, Category = "Elevator")
	EElevatorState GetCurrentState() const { return CurrentState; }

	/**
	 * Get current progress of the elevator in range 0 to 1.
	 * @return float in range 0 to 1 representing current progress
	 */
	UFUNCTION(BlueprintPure, Category = "Elevator")
	float GetCurrentProgress() const { return CurrentProgress; }

	/**
	 * Get currently used smoothing type for elevator's movement
	 * @return EElevatorSmoothMovementType 
	 */
	UFUNCTION(BlueprintPure, Category = "Elevator")
	EElevatorSmoothMovementType GetSmoothMovementType() const { return SmoothMovementType; }

	/**
	 * Set new smoothing type for elevator's movement
	 * @param InType EElevatorSmoothMovementType 
	 */
	UFUNCTION(BlueprintCallable, Category = "Elevator")
	void SetSmoothMovementType(EElevatorSmoothMovementType InType);

	/**
	 * Check if elevator is moving right now
	 */
	UFUNCTION(BlueprintPure, Category = "Elevator")
	bool IsElevatorMoving() const;

	/**
	 * Get current location of the elevator's moving part
	 * @return FVector with current location
	 */
	UFUNCTION(BlueprintPure, Category = "Elevator")
	FVector GetElevatorCurrentLocation() const;

protected:
	// Protected Methods
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	/**
	 * Callback for when UElevatorConfigSubsystem done loading configs
	 */
	void OnConfigLoaded(const FElevatorConfig& InConfig);

	/**
	 * Applies loaded config from UElevatorConfigSubsystem
	 */
	void InitializeFromConfig();

	/**
	 * Internal new state setter that also triggers OnStateChanged delegate
	 * @param NewState EElevatorState 
	 */
	void SetStateAndBroadcast(EElevatorState NewState);

	/**
	 * Called by StartMovement to set up the movement timer
	 */
	void StartTimerMovement();

	/**
	 * Performs actual elevator's movement using selected smoothing type, called by movement timer
	 */
	void UpdateMovement();

	/**
	 * Clears movement timer which immediately stops any movement. Called by StopMovement and EndPlay
	 */
	void ClearTimerMovement();

public:
	// Public Fields
	
	// Delegates
	
	UPROPERTY(BlueprintAssignable, Category = "Elevator")
	FOnElevatorStateChangedDelegate OnElevatorStateChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "Elevator")
	FOnElevatorSmoothMovementTypeChangedDelegate OnSmoothMovementTypeChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "Elevator")
	FElevatorPositionUpdatedDelegate OnPositionUpdated;
	
protected:
	// Protected Fields

	/**
	 * A smoothing method for elevator's movement, see EElevatorSmoothMovementType for all possible types
	 */
	UPROPERTY(EditAnywhere, Category = "Elevator Settings")
	EElevatorSmoothMovementType SmoothMovementType = EElevatorSmoothMovementType::SmoothStart;

	/**
	 * Controls the power of interpolation for smooth movement. Does not affect elevator's total movement time
	 */
	UPROPERTY(EditAnywhere, Category = "Elevator Settings", meta = (EditCondition = "SmoothMovementType != EElevatorSmoothMovementType::None"))
	float EaseExponent = 5.0f;

	/**
	 * Total time allocated for elevator to finish its path. Affects elevator's speed.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elevator Settings", meta = (ClampMin = "0.1"))
	float MovementTime = 5.0f;

	/**
	 * Frequency of elevator's movement update, default 60 times per second. 
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elevator Settings", meta = (ClampMin = "1", ClampMax = "120"))
	float MovementUpdateFrequency = 60.0f;
	
	/**
	* A pointer to elevator's moving part
	*/
	TWeakObjectPtr<USceneComponent> ElevatorsMovingPart = nullptr;

	/**
	 * Stores initial world location of the elevator's moving part e.g. its start position
	 * NOTE: Initialized inside InitializeElevator from ElevatorsMovingPart->GetComponentLocation() 
	 */
	FVector StartLocationWorld = FVector::Zero();

	/**
	 * Store target end world location for elevator's moving part to move to
	 */
	FVector EndLocationWorld = FVector::Zero();

	/**
	 * Used to calculate delta time between movement updates
	 */
	float MovementElapsedTime = 0.0f;

	/**
	 * Movement timer handle
	 */
	FTimerHandle MovementTimerHandle;
	
	/**
	 * Current state of the elevator, see EElevatorState for all states
	 */
	EElevatorState CurrentState = EElevatorState::None;

	/**
	 * Current progress of the elevator's movement in range [0, 1]
	 * Used as alpha for interpolation in UpdateMovement.
	 */
	float CurrentProgress = 0.0f;
};
