#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyProject2/Interfaces/InteractableInterface.h"
#include "ElevatorBase.generated.h"

class UElevatorMovementComponent;

UCLASS()
class MYPROJECT2_API AElevatorBase : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	// Public Methods

	AElevatorBase();

protected:
	// Protected Methods

	/**
	 * Initialize elevator's movement logic component
	 */
	virtual void BeginPlay() override;

	virtual void PostInitializeComponents() override;
	
	void ApplyDefaultPlatformMeshLocation() const;

	/**
	 * When Player interact with elevator it will start movement. Player can't stop already moving elevator.
	 */
	virtual void Interact_Implementation(AActor* InstigatorActor) override;

#if WITH_EDITOR
	// must not be const to use as callback
	void OnSelectObjectEvent(UObject* InObject);
	
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
	
public:
	// Public Fields

	/**
	 * Use this property inside editor's actual level to set the target location of the elevator
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elevator", meta = (MakeEditWidget = true))
	FVector EndLocationRelative = FVector(0.0f, 0.0f, 500.0f);

protected:
	// Protected Fields

	/**
	 * The actual moving part of the elevator
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* PlatformMesh;

	/**
	 * An elevator's movement logic
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	UElevatorMovementComponent* MovementComponent;
};
