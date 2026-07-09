#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IJVehicleEnterExitComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleInteraction, bool, bShowPrompt, const FText&, PromptText);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class IWALKINJIANGCHENG_API UVehicleEnterExitComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UVehicleEnterExitComponent();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	UFUNCTION(BlueprintCallable, Category = "VehicleInteraction")
	void TryEnterVehicle();

	UFUNCTION(BlueprintCallable, Category = "VehicleInteraction")
	void TryExitVehicle();

	UFUNCTION(BlueprintCallable, Category = "VehicleInteraction")
	AIJDriveableVehicleBase* GetNearbyVehicle() const;

	UFUNCTION(BlueprintPure, Category = "VehicleInteraction")
	bool IsPlayerInVehicle() const;

	UFUNCTION(BlueprintPure, Category = "VehicleInteraction")
	AIJDriveableVehicleBase* GetCurrentVehicle() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehicleInteraction")
	float InteractionRange = 250.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VehicleInteraction")
	float ExitSafeDistance = 100.f;

	UPROPERTY(BlueprintReadOnly, Category = "VehicleInteraction")
	TWeakObjectPtr<AIJDriveableVehicleBase> CurrentVehicle;

	UPROPERTY(BlueprintAssignable, Category = "VehicleInteraction")
	FOnVehicleInteraction OnInteractionPromptChanged;

protected:
	UFUNCTION()
	void ScanForNearbyVehicle();

	UFUNCTION()
	bool IsExitLocationClear(const FVector& Location) const;

	UFUNCTION()
	FVector FindSafeExitLocation() const;

private:
	float ScanInterval = 0.2f;
	float TimeSinceLastScan = 0.f;
	TWeakObjectPtr<AIJDriveableVehicleBase> CachedNearbyVehicle;
};
