#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "IJDriveableVehicleBase.generated.h"

UCLASS()
class IWALKINJIANGCHENG_API AIJDriveableVehicleBase : public AWheeledVehiclePawn
{
	GENERATED_BODY()

public:
	AIJDriveableVehicleBase();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	virtual void EnterVehicle(APlayerController* PlayerController);

	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	virtual void ExitVehicle();

	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	bool HasDriver() const;

	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	void ToggleHeadlights(bool bOn);

	UFUNCTION(BlueprintCallable, Category = "Vehicle")
	void Honk();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle")
	class UVehicleSeatComponent* DriverSeat;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	float MaxSpeed = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	float Acceleration = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	float BrakeForce = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	float SteeringSpeed = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
	bool bHeadlightsOn = false;

	UPROPERTY(BlueprintReadOnly, Category = "Vehicle")
	TWeakObjectPtr<APawn> CurrentDriver;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USceneComponent* ExitPointLeft;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USceneComponent* ExitPointRight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UAudioComponent* EngineAudioComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UAudioComponent* HornAudioComponent;

	UPROPERTY(EditAnywhere, Category = "Audio")
	class USoundBase* EngineSound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	class USoundBase* HornSound;
};
