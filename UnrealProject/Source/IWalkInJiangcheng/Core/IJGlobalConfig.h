#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "IJGlobalConfig.generated.h"

USTRUCT(BlueprintType)
struct FInteractionConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float InteractionDistance = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FKey InteractionKey = EKeys::E;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FKey ExitKey = EKeys::F;
};

USTRUCT(BlueprintType)
struct FCameraConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DefaultFOV = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinFOV = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxFOV = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector ThirdPersonOffset = FVector(0.f, 0.f, 60.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ThirdPersonDistance = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CameraLagSpeed = 10.f;
};

UCLASS(BlueprintType)
class IWALKINJIANGCHENG_API UIJGlobalConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	FInteractionConfig InteractionConfig;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	FCameraConfig CameraConfig;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	int32 MaxTrafficVehicles = 40;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	int32 MaxPedestrians = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float TrafficSpawnDistance = 5000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float TrafficDespawnDistance = 8000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float PedestrianSpawnDistance = 3000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	float PedestrianDespawnDistance = 5000.f;
};
