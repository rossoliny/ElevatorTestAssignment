#include "ElevatorBase.h"

#include "ElevatorMovementComponent/ElevatorMovementComponent.h"
#if WITH_EDITOR
#include "Selection.h"
#endif

AElevatorBase::AElevatorBase()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* LRootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(LRootComponent);

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	if (IsValid(PlatformMesh))
	{
		PlatformMesh->SetupAttachment(LRootComponent);
	}

	MovementComponent = CreateDefaultSubobject<UElevatorMovementComponent>(TEXT("MovementComponent"));

#if WITH_EDITOR
	USelection::SelectObjectEvent.AddUObject(this, &AElevatorBase::OnSelectObjectEvent);
	ApplyDefaultPlatformMeshLocation();
#endif
}

void AElevatorBase::BeginPlay()
{
	Super::BeginPlay();

	// reset mesh location if it was modified in preview
	ApplyDefaultPlatformMeshLocation();
}

void AElevatorBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (IsValid(MovementComponent))
	{
		MovementComponent->InitializeElevator(PlatformMesh, EndLocationRelative);
	}
}

void AElevatorBase::ApplyDefaultPlatformMeshLocation() const
{
	const ThisClass* LDefaultElevator = IsValid(GetClass()) ? GetClass()->GetDefaultObject<ThisClass>() : nullptr;
	if (IsValid(LDefaultElevator) && IsValid(LDefaultElevator->PlatformMesh))
	{
		const FVector LPlatformMeshLDefaultLocation = LDefaultElevator->PlatformMesh->GetRelativeLocation();
		PlatformMesh->SetRelativeLocation(LPlatformMeshLDefaultLocation);
	}
}

void AElevatorBase::Interact_Implementation(AActor* InstigatorActor)
{
	if (IsValid(MovementComponent))
	{
		MovementComponent->StartMovement();
	}
}

void AElevatorBase::OnSelectObjectEvent(UObject* InObject)
{
	if (InObject != this)
	{
		ApplyDefaultPlatformMeshLocation();
	}
}

#if WITH_EDITOR
void AElevatorBase::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	
	if (PropertyChangedEvent.GetPropertyName() == GET_MEMBER_NAME_CHECKED(AElevatorBase, EndLocationRelative))
	{
		if (IsValid(MovementComponent))
		{
			if (IsValid(PlatformMesh) && IsSelectedInEditor())
			{
				PlatformMesh->SetRelativeLocation(EndLocationRelative);
			}
			
			MovementComponent->InitializeElevator(PlatformMesh, EndLocationRelative);
		}
	}
}
#endif
