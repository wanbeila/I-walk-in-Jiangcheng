#include "IITrafficVehicleAI.h"
#include "Components/SplineComponent.h"

AIITrafficVehicleAI::AIITrafficVehicleAI()
{
	PrimaryActorTick.bCanEverTick = true;
	CruisingSpeed = 40.f;
	SlowdownDistance = 500.f;
}

void AIITrafficVehicleAI::BeginPlay()
{
	Super::BeginPlay();
}

void AIITrafficVehicleAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!TargetSpline.IsValid() || bIsStopped)
	{
		return;
	}

	float DeltaMove = CruisingSpeed * DeltaTime;
	CurrentSplineDistance += DeltaMove;

	if (CurrentSplineDistance >= SplineLength)
	{
		CurrentSplineDistance = FMath::Fmod(CurrentSplineDistance, SplineLength);
	}

	FVector NewLocation = TargetSpline->GetLocationAtDistanceAlongSpline(CurrentSplineDistance, ESplineCoordinateSpace::World);
	FVector NewTangent = TargetSpline->GetTangentAtDistanceAlongSpline(CurrentSplineDistance, ESplineCoordinateSpace::World);
	FRotator NewRotation = NewTangent.Rotation();

	SetActorLocationAndRotation(NewLocation, NewRotation);
}

void AIITrafficVehicleAI::SetTargetSpline(USplineComponent* Spline)
{
	TargetSpline = Spline;
	if (Spline)
	{
		SplineLength = Spline->GetSplineLength();
		CurrentSplineDistance = 0.f;
	}
}

void AIITrafficVehicleAI::StopAtTrafficLight()
{
	bIsStopped = true;
}

void AIITrafficVehicleAI::ResumeFromTrafficLight()
{
	bIsStopped = false;
}
