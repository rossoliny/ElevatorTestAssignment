#include "ElevatorMovementComponent.h"
#include "Configs/ElevatorConfigSubsystem.h"

UElevatorMovementComponent::UElevatorMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UElevatorMovementComponent::InitializeElevator(USceneComponent* InElevatorsMovingPart, const FVector& InEndLocationRelative)
{
	ElevatorsMovingPart = InElevatorsMovingPart;
	if (ElevatorsMovingPart.IsValid())
	{
		StartLocationWorld = ElevatorsMovingPart->GetComponentLocation();
		EndLocationWorld = ElevatorsMovingPart->GetComponentTransform().TransformPositionNoScale(InEndLocationRelative);
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("ElevatorMovementComponent: Failed to initialize, ElevatorsMovingPart is invalid"));
	}
}

void UElevatorMovementComponent::StartMovement()
{
	if (!IsElevatorMoving() && ElevatorsMovingPart.IsValid() && IsValid(GetWorld()))
	{
		const EElevatorState LTargetState = (CurrentState == EElevatorState::IdleAtStart)
												? EElevatorState::MovingForward
												: EElevatorState::MovingBackward;

		CurrentProgress = 0.0f;
		MovementElapsedTime = 0.0f;

		StartTimerMovement();
		SetStateAndBroadcast(LTargetState);
	}
}

void UElevatorMovementComponent::StopMovement()
{
	if (ElevatorsMovingPart.IsValid() && IsElevatorMoving())
	{
		ClearTimerMovement();

		CurrentProgress = 1.0f;
		MovementElapsedTime = MovementTime;

		SetStateAndBroadcast(CurrentState == EElevatorState::MovingForward
								 ? EElevatorState::IdleAtEnd
								 : EElevatorState::IdleAtStart);
	}
}

void UElevatorMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!ElevatorsMovingPart.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("ElevatorMovementComponent: No target component found!"));
		return;
	}

	InitializeFromConfig();
	SetStateAndBroadcast(EElevatorState::IdleAtStart);
}

void UElevatorMovementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearTimerMovement();
	Super::EndPlay(EndPlayReason);
}

void UElevatorMovementComponent::OnConfigLoaded(const FElevatorConfig& InConfig)
{
	InitializeFromConfig();
}

void UElevatorMovementComponent::InitializeFromConfig()
{
	if (const UWorld* World = GetWorld(); IsValid(World))
	{
		if (const UGameInstance* GameInstance = World->GetGameInstance(); IsValid(GameInstance))
		{
			UElevatorConfigSubsystem* ConfigSubsystem = GameInstance->GetSubsystem<UElevatorConfigSubsystem>();

			if (IsValid(ConfigSubsystem) && ConfigSubsystem->IsElevatorConfigLoaded())
			{
				const FElevatorConfig& Config = ConfigSubsystem->GetElevatorConfig();

				MovementTime = Config.MovementTime;

				ConfigSubsystem->OnElevatorConfigLoadedDelegate.RemoveAll(this);
				
				UE_LOG(LogTemp, Log, TEXT("Loaded and applied JSON config | MovementTime: %f"), MovementTime);
			}
			else
			{
				ConfigSubsystem->OnElevatorConfigLoadedDelegate.AddUObject(this, &ThisClass::OnConfigLoaded);
			}
			return;
		}
	}
	UE_LOG(LogTemp, Error, TEXT("UElevatorMovementComponent: failed to load elevator config"));
}

void UElevatorMovementComponent::SetStateAndBroadcast(EElevatorState NewState)
{
	if (CurrentState != NewState)
	{
		CurrentState = NewState;
		OnElevatorStateChangedDelegate.Broadcast(CurrentState);
	}
}

void UElevatorMovementComponent::StartTimerMovement()
{
	float LTimerInterval = 1.0f / MovementUpdateFrequency;

	const UWorld* LWorld = GetWorld();
	if (IsValid(LWorld))
	{
		LWorld->GetTimerManager().ClearTimer(MovementTimerHandle);

		LWorld->GetTimerManager().SetTimer(
			MovementTimerHandle,
			this,
			&UElevatorMovementComponent::UpdateMovement,
			LTimerInterval,
			true
		);
	}
}

void UElevatorMovementComponent::UpdateMovement() 
{
	if (ElevatorsMovingPart.IsValid() && IsValid(GetWorld()))
	{
		MovementElapsedTime += 1.0f / MovementUpdateFrequency;
		// const float LCurrentTime = GetWorld()->GetTimeSeconds();
		// const float LElapsedTime = LCurrentTime - MovementElapsedTime;
		CurrentProgress = FMath::Clamp(MovementElapsedTime / MovementTime, 0.0f, 1.0f);
		// CurrentProgress + LElapsedTime;
		
		const FVector& LStartLocation = CurrentState == EElevatorState::MovingForward
											? StartLocationWorld
											: EndLocationWorld;
		const FVector& LEndLocation = CurrentState == EElevatorState::MovingForward
										  ? EndLocationWorld
										  : StartLocationWorld;

		FVector LNewLocation;
		switch (SmoothMovementType)
		{
		case EElevatorSmoothMovementType::None:
			LNewLocation = FMath::Lerp(LStartLocation, LEndLocation, CurrentProgress);
			break;
		case EElevatorSmoothMovementType::SmoothStart:
			LNewLocation = FMath::InterpEaseIn(LStartLocation, LEndLocation, CurrentProgress, EaseExponent);
			break;
		case EElevatorSmoothMovementType::SmoothStartStop:
			LNewLocation = FMath::InterpEaseInOut(LStartLocation, LEndLocation, CurrentProgress, EaseExponent);
			break;
		case EElevatorSmoothMovementType::SmoothStop:
			LNewLocation = FMath::InterpEaseOut(LStartLocation, LEndLocation, CurrentProgress, EaseExponent);
			break;
		default:
			UE_LOG(LogTemp, Log, TEXT("ElevatorMovementComponent: fail to apply movement update, invalid SmoothMovementType"));
			break;
		}

		ElevatorsMovingPart->SetWorldLocation(LNewLocation);
		OnPositionUpdated.Broadcast(LNewLocation);
		
		if (CurrentProgress >= 1.0f)
		{
			StopMovement();
		}
	}
}

void UElevatorMovementComponent::ClearTimerMovement()
{
	if (IsValid(GetWorld()) && MovementTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(MovementTimerHandle);
	}
}

// Getters and Setters

void UElevatorMovementComponent::SetSmoothMovementType(EElevatorSmoothMovementType InType)
{
	if (SmoothMovementType != InType)
	{
		SmoothMovementType = InType;
		OnSmoothMovementTypeChangedDelegate.Broadcast(SmoothMovementType);
	}
}

bool UElevatorMovementComponent::IsElevatorMoving() const
{
	return CurrentState == EElevatorState::MovingForward || CurrentState == EElevatorState::MovingBackward;
}

FVector UElevatorMovementComponent::GetElevatorCurrentLocation() const
{
	return ElevatorsMovingPart.IsValid() ? ElevatorsMovingPart->GetComponentLocation() : FVector::ZeroVector;
}
