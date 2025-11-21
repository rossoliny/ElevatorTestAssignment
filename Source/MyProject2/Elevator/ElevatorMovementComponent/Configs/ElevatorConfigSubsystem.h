#pragma once

#include "CoreMinimal.h"
#include "MyProject2/Elevator/ElevatorMovementComponent/Types/ElevatorConfig.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ElevatorConfigSubsystem.generated.h"

/**
 * A subsystem for loading elevator's configs from JSON config file
 */
UCLASS(config = Game)
class MYPROJECT2_API UElevatorConfigSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// public methods

	/**
	 * Get loaded and parsed elevator config as FElevatorConfig structure
	 * @return const FElevatorConfig&
	 */
	UFUNCTION(BlueprintPure, Category = "Elevator Config")
	const FElevatorConfig& GetElevatorConfig() const { return CurrentConfig; }

	/**
	 * Check if elevator's config is loaded or not 
	 * @return bool
	 */
	UFUNCTION(BlueprintPure, Category = "Elevator Config")
	bool IsElevatorConfigLoaded() const { return bIsConfigLoaded; }

protected:
	// protected methods
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/**
	 * Read the file with json and parse it to get config's data
	 */
	void LoadConfigFromJson();

public:
	// public fields

	/**
	 * A callback for when config is loaded
	 */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnElevatorConfigLoadedDelegate, const FElevatorConfig&);
	FOnElevatorConfigLoadedDelegate OnElevatorConfigLoadedDelegate;
	
protected:
	// protected fields

	/**
	 * Path to json file with elevator configs
	 */
	UPROPERTY(Config)
	FString ElevatorConfigFilePath;

	/**
	 * Loaded config
	 */
	FElevatorConfig CurrentConfig;
	
	bool bIsConfigLoaded = false;
};
