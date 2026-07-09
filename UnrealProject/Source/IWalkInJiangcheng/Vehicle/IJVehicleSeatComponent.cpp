#include "IJVehicleSeatComponent.h"
#include "GameFramework/Pawn.h"

UVehicleSeatComponent::UVehicleSeatComponent()
{
	bIsDriverSeat = true;
}

bool UVehicleSeatComponent::IsOccupied() const
{
	return Occupant.IsValid();
}

bool UVehicleSeatComponent::Sit(APawn* InOccupant)
{
	if (IsOccupied() || !InOccupant)
	{
		return false;
	}
	Occupant = InOccupant;
	return true;
}

void UVehicleSeatComponent::Leave()
{
	Occupant.Reset();
}
