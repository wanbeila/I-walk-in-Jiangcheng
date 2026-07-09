#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IIWeatherManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeatherChanged, EWeatherType, NewWeather);

UENUM(BlueprintType)
enum class EWeatherType : uint8
{
	Clear,
	Cloudy,
	LightRain,
	HeavyRain
};

UCLASS()
class IWALKINJIANGCHENG_API AIIWeatherManager : public AActor
{
	GENERATED_BODY()

public:
	AIIWeatherManager();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Weather")
	void SetWeather(EWeatherType NewWeather);

	UFUNCTION(BlueprintCallable, Category = "Weather")
	void TransitionToWeather(EWeatherType NewWeather, float TransitionTime);

	UFUNCTION(BlueprintPure, Category = "Weather")
	EWeatherType GetCurrentWeather() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	EWeatherType CurrentWeather = EWeatherType::Clear;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	float CloudDensity = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	float RainIntensity = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	float WetnessAmount = 0.f;

	UPROPERTY(BlueprintAssignable, Category = "Weather")
	FOnWeatherChanged OnWeatherChanged;

protected:
	UPROPERTY()
	class UDirectionalLightComponent* SunLightComponent;

	UPROPERTY()
	class AExponentialHeightFog* HeightFog;

	UPROPERTY()
	class UParticleSystemComponent* RainComponent;

	EWeatherType TargetWeather = EWeatherType::Clear;
	float TransitionProgress = 1.f;
	float TransitionDuration = 5.f;

	UFUNCTION()
	void UpdateWeatherBlend(float DeltaTime);

	UFUNCTION()
	void ApplyWeatherSettings(EWeatherType Weather, float Alpha);
};
