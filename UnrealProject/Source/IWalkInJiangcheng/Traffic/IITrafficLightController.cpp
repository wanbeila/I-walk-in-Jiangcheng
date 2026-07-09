#include "IITrafficLightController.h"

AIITrafficLightController::AIITrafficLightController()
{
	PrimaryActorTick.bCanEverTick = true;
	RedDuration = 30.f;
	GreenDuration = 25.f;
	YellowDuration = 5.f;
	CurrentState = ETrafficLightState::Red;
}

void AIITrafficLightController::BeginPlay()
{
	Super::BeginPlay();
}

void AIITrafficLightController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	StateTimer += DeltaTime;

	switch (CurrentState)
	{
	case ETrafficLightState::Red:
		if (StateTimer >= RedDuration) AdvanceCycle();
		break;
	case ETrafficLightState::Green:
		if (StateTimer >= GreenDuration) AdvanceCycle();
		break;
	case ETrafficLightState::Yellow:
		if (StateTimer >= YellowDuration) AdvanceCycle();
		break;
	}
}

void AIITrafficLightController::SetLightState(ETrafficLightState NewState)
{
	CurrentState = NewState;
	StateTimer = 0.f;

	OnLightChanged.Broadcast(CurrentState);
}

void AIITrafficLightController::StartCycle()
{
	CurrentState = ETrafficLightState::Green;
	StateTimer = 0.f;
}

ETrafficLightState AIITrafficLightController::GetCurrentState() const
{
	return CurrentState;
}

void AIITrafficLightController::AdvanceCycle()
{
	StateTimer = 0.f;

	switch (CurrentState)
	{
	case ETrafficLightState::Red:
		CurrentState = ETrafficLightState::Green;
		break;
	case ETrafficLightState::Green:
		CurrentState = ETrafficLightState::Yellow;
		break;
	case ETrafficLightState::Yellow:
		CurrentState = ETrafficLightState::Red;
		break;
	}

	OnLightChanged.Broadcast(CurrentState);
}
