#include "IIWeatherManager.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/ParticleSystemComponent.h"
#include "Kismet/GameplayStatics.h"

	AIIWeatherManager::AIIWeatherManager()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentWeather = EWeatherType::Clear;
	TargetWeather = EWeatherType::Clear;
	CloudDensity = 0.f;
	RainIntensity = 0.f;
	WetnessAmount = 0.f;
}

void AIIWeatherManager::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADirectionalLight::StaticClass(), FoundActors);
	if (FoundActors.Num() > 0)
	{
		ADirectionalLight* SunLightActor = Cast<ADirectionalLight>(FoundActors[0]);
		if (SunLightActor)
		{
			SunLightComponent = SunLightActor->GetLightComponent();
		}
	}

	FoundActors.Empty();
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AExponentialHeightFog::StaticClass(), FoundActors);
	if (FoundActors.Num() > 0)
	{
		HeightFog = Cast<AExponentialHeightFog>(FoundActors[0]);
	}
}

void AIIWeatherManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateWeatherBlend(DeltaTime);
}

void AIIWeatherManager::SetWeather(EWeatherType NewWeather)
{
	CurrentWeather = NewWeather;
	TargetWeather = NewWeather;
	TransitionProgress = 1.f;
	ApplyWeatherSettings(NewWeather, 1.f);

	OnWeatherChanged.Broadcast(CurrentWeather);
}

void AIIWeatherManager::TransitionToWeather(EWeatherType NewWeather, float TransitionTime)
{
	TargetWeather = NewWeather;
	TransitionDuration = TransitionTime;
	TransitionProgress = 0.f;
}

EWeatherType AIIWeatherManager::GetCurrentWeather() const
{
	return CurrentWeather;
}

void AIIWeatherManager::UpdateWeatherBlend(float DeltaTime)
{
	if (TransitionProgress >= 1.f)
	{
		return;
	}

	TransitionProgress += DeltaTime / TransitionDuration;
	TransitionProgress = FMath::Clamp(TransitionProgress, 0.f, 1.f);

	ApplyWeatherSettings(TargetWeather, TransitionProgress);

	if (TransitionProgress >= 1.f)
	{
		CurrentWeather = TargetWeather;
		OnWeatherChanged.Broadcast(CurrentWeather);
	}
}

void AIIWeatherManager::ApplyWeatherSettings(EWeatherType Weather, float Alpha)
{
	switch (Weather)
	{
	case EWeatherType::Clear:
		CloudDensity = FMath::Lerp(CloudDensity, 0.1f, Alpha);
		RainIntensity = FMath::Lerp(RainIntensity, 0.f, Alpha);
		WetnessAmount = FMath::Lerp(WetnessAmount, 0.f, Alpha);
		break;
	case EWeatherType::Cloudy:
		CloudDensity = FMath::Lerp(CloudDensity, 0.6f, Alpha);
		RainIntensity = FMath::Lerp(RainIntensity, 0.f, Alpha);
		WetnessAmount = FMath::Lerp(WetnessAmount, 0.1f, Alpha);
		break;
	case EWeatherType::LightRain:
		CloudDensity = FMath::Lerp(CloudDensity, 0.8f, Alpha);
		RainIntensity = FMath::Lerp(RainIntensity, 0.3f, Alpha);
		WetnessAmount = FMath::Lerp(WetnessAmount, 0.6f, Alpha);
		break;
	case EWeatherType::HeavyRain:
		CloudDensity = FMath::Lerp(CloudDensity, 1.0f, Alpha);
		RainIntensity = FMath::Lerp(RainIntensity, 1.0f, Alpha);
		WetnessAmount = FMath::Lerp(WetnessAmount, 1.0f, Alpha);
		break;
	}
}
