#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IITrafficLightController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTrafficLightChanged, ETrafficLightState, NewState);

UENUM(BlueprintType)
enum class ETrafficLightState : uint8
{
	Red,
	Green,
	Yellow
};

UCLASS()
class IWALKINJIANGCHENG_API AIITrafficLightController : public AActor
{
	GENERATED_BODY()

public:
	AIITrafficLightController();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "TrafficLight")
	void SetLightState(ETrafficLightState NewState);

	UFUNCTION(BlueprintCallable, Category = "TrafficLight")
	void StartCycle();

	UFUNCTION(BlueprintCallable, Category = "TrafficLight")
	ETrafficLightState GetCurrentState() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrafficLight")
	float RedDuration = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrafficLight")
	float GreenDuration = 25.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrafficLight")
	float YellowDuration = 5.f;

	UPROPERTY(BlueprintReadOnly, Category = "TrafficLight")
	ETrafficLightState CurrentState = ETrafficLightState::Red;

	UPROPERTY(BlueprintAssignable, Category = "TrafficLight")
	FOnTrafficLightChanged OnLightChanged;

protected:
	float StateTimer = 0.f;

	UFUNCTION()
	void AdvanceCycle();
};
