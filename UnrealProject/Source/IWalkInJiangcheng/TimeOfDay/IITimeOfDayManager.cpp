#include "IITimeOfDayManager.h"
#include "Components/DirectionalLightComponent.h"
#include "Kismet/GameplayStatics.h"

AIITimeOfDayManager::AIITimeOfDayManager()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentHour = 12.f;
	TimeSpeed = 1.f;
	DayLengthMinutes = 60.f;
	CurrentPeriod = ETimeOfDay::Day;
}

void AIITimeOfDayManager::BeginPlay()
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
}

void AIITimeOfDayManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float HoursPerSecond = 24.f / (DayLengthMinutes * 60.f) * TimeSpeed;
	CurrentHour += HoursPerSecond * DeltaTime;

	if (CurrentHour >= 24.f)
	{
		CurrentHour -= 24.f;
	}

	UpdateSunPosition();
	UpdatePeriod();
}

void AIITimeOfDayManager::SetTimeOfDay(float Hour)
{
	CurrentHour = FMath::Fmod(Hour, 24.f);
	UpdateSunPosition();
	UpdatePeriod();
}

void AIITimeOfDayManager::SetTimeSpeed(float Speed)
{
	TimeSpeed = Speed;
}

float AIITimeOfDayManager::GetCurrentHour() const
{
	return CurrentHour;
}

ETimeOfDay AIITimeOfDayManager::GetCurrentPeriod() const
{
	return CurrentPeriod;
}

void AIITimeOfDayManager::UpdateSunPosition()
{
	if (!SunLightComponent) return;

	float SunAngle = (CurrentHour / 24.f) * 360.f - 90.f;
	FRotator SunRotation(SunAngle, 0.f, 0.f);
	SunLightComponent->SetWorldRotation(SunRotation);
}

void AIITimeOfDayManager::UpdatePeriod()
{
	ETimeOfDay NewPeriod = CalculatePeriod(CurrentHour);
	if (NewPeriod != CurrentPeriod)
	{
		CurrentPeriod = NewPeriod;
		OnPeriodChanged.Broadcast(CurrentPeriod);
	}
}

ETimeOfDay AIITimeOfDayManager::CalculatePeriod(float Hour) const
{
	if (Hour >= 5.f && Hour < 10.f) return ETimeOfDay::Morning;
	if (Hour >= 10.f && Hour < 17.f) return ETimeOfDay::Day;
	if (Hour >= 17.f && Hour < 20.f) return ETimeOfDay::Evening;
	return ETimeOfDay::Night;
}
