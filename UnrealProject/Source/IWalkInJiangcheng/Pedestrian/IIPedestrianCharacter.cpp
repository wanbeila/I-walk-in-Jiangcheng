#include "IIPedestrianCharacter.h"
#include "Components/SplineComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

AIIPedestrianCharacter::AIIPedestrianCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	WalkSpeed = 100.f;
	MaxIdleTime = 5.f;
	CurrentState = EPedestrianState::Idle;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AIIPedestrianCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AIIPedestrianCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	switch (CurrentState)
	{
	case EPedestrianState::Walking:
		UpdateWalking(DeltaTime);
		break;
	case EPedestrianState::Idle:
		UpdateIdle(DeltaTime);
		break;
	default:
		break;
	}
}

void AIIPedestrianCharacter::SetWalkPath(USplineComponent* Path)
{
	WalkSpline = Path;
	if (Path)
	{
		SplineLength = Path->GetSplineLength();
		CurrentSplineDistance = 0.f;
	}
}

void AIIPedestrianCharacter::StartWalking()
{
	CurrentState = EPedestrianState::Walking;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AIIPedestrianCharacter::StopAndWait()
{
	CurrentState = EPedestrianState::Waiting;
	IdleTimer = 0.f;
}

void AIIPedestrianCharacter::RandomIdle()
{
	CurrentState = EPedestrianState::Idle;
	IdleTimer = 0.f;
	MaxIdleTime = FMath::FRandRange(2.f, 8.f);
}

void AIIPedestrianCharacter::UpdateWalking(float DeltaTime)
{
	if (!WalkSpline.IsValid())
	{
		CurrentState = EPedestrianState::Idle;
		return;
	}

	CurrentSplineDistance += WalkSpeed * DeltaTime;
	if (CurrentSplineDistance >= SplineLength)
	{
		CurrentSplineDistance = FMath::Fmod(CurrentSplineDistance, SplineLength);
	}

	FVector NewLocation = WalkSpline->GetLocationAtDistanceAlongSpline(CurrentSplineDistance, ESplineCoordinateSpace::World);
	FVector NewTangent = WalkSpline->GetTangentAtDistanceAlongSpline(CurrentSplineDistance, ESplineCoordinateSpace::World);
	FRotator NewRotation = NewTangent.Rotation();

	SetActorLocationAndRotation(NewLocation, NewRotation);
}

void AIIPedestrianCharacter::UpdateIdle(float DeltaTime)
{
	IdleTimer += DeltaTime;
	if (IdleTimer >= MaxIdleTime)
	{
		if (WalkSpline.IsValid())
		{
			StartWalking();
		}
		else
		{
			MaxIdleTime = FMath::FRandRange(2.f, 8.f);
			IdleTimer = 0.f;
		}
	}
}
