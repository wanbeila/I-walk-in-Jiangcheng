#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "IITrafficVehicleAI.generated.h"

UCLASS()
class IWALKINJIANGCHENG_API AIITrafficVehicleAI : public AWheeledVehiclePawn
{
	GENERATED_BODY()

public:
	AIITrafficVehicleAI();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "TrafficAI")
	void SetTargetSpline(class USplineComponent* Spline);

	UFUNCTION(BlueprintCallable, Category = "TrafficAI")
	void StopAtTrafficLight();

	UFUNCTION(BlueprintCallable, Category = "TrafficAI")
	void ResumeFromTrafficLight();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrafficAI")
	float CruisingSpeed = 40.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrafficAI")
	float SlowdownDistance = 500.f;

	UPROPERTY(BlueprintReadOnly, Category = "TrafficAI")
	float CurrentSplineDistance = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "TrafficAI")
	bool bIsStopped = false;

protected:
	UPROPERTY()
	TWeakObjectPtr<USplineComponent> TargetSpline;

	UPROPERTY()
	float SplineLength = 0.f;
};
