#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IITimeOfDayManager.generated.h"

UENUM(BlueprintType)
enum class ETimeOfDay : uint8
{
	Morning,
	Day,
	Evening,
	Night
};

UCLASS()
class IWALKINJIANGCHENG_API AIITimeOfDayManager : public AActor
{
	GENERATED_BODY()

public:
	AIITimeOfDayManager();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "TimeOfDay")
	void SetTimeOfDay(float Hour);

	UFUNCTION(BlueprintCallable, Category = "TimeOfDay")
	void SetTimeSpeed(float Speed);

	UFUNCTION(BlueprintCallable, Category = "TimeOfDay")
	float GetCurrentHour() const;

	UFUNCTION(BlueprintPure, Category = "TimeOfDay")
	ETimeOfDay GetCurrentPeriod() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TimeOfDay")
	float CurrentHour = 12.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TimeOfDay")
	float TimeSpeed = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TimeOfDay")
	float DayLengthMinutes = 60.f;

	UPROPERTY(BlueprintReadOnly, Category = "TimeOfDay")
	ETimeOfDay CurrentPeriod = ETimeOfDay::Day;

	UPROPERTY(BlueprintAssignable, Category = "TimeOfDay")
	FOnTimeOfDayChanged OnPeriodChanged;

protected:
	UPROPERTY()
	class UDirectionalLightComponent* SunLightComponent;

	UPROPERTY()
	class AExponentialHeightFog* HeightFog;

	UFUNCTION()
	void UpdateSunPosition();

	UFUNCTION()
	void UpdatePeriod();

	UFUNCTION()
	ETimeOfDay CalculatePeriod(float Hour) const;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimeOfDayChanged, ETimeOfDay, NewPeriod);
