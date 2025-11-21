#include "ElevatorConfigSubsystem.h"
#include "JsonObjectConverter.h"

void UElevatorConfigSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadConfigFromJson();
}

void UElevatorConfigSubsystem::LoadConfigFromJson()
{
	const FString LFilePath = FPaths::ProjectContentDir() / ElevatorConfigFilePath;

	IPlatformFile& LPlatformFile = FPlatformFileManager::Get().GetPlatformFile();
	if (!LPlatformFile.FileExists(*LFilePath))
	{
		UE_LOG(LogTemp, Warning, TEXT("Elevator config file not found: %s"), *LFilePath);
	}

	FString LJsonString;
	if (!FFileHelper::LoadFileToString(LJsonString, *LFilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load elevator config from: %s"), *LFilePath);
	}

	bIsConfigLoaded = FJsonObjectConverter::JsonObjectStringToUStruct<FElevatorConfig>(LJsonString, &CurrentConfig);
	if (!bIsConfigLoaded)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to parse elevator config JSON"));
	}
	UE_LOG(LogTemp, Log, TEXT("Elevator config loaded successfully. MovementTime: %f"), CurrentConfig.MovementTime);

	OnElevatorConfigLoadedDelegate.Broadcast(CurrentConfig);
}
