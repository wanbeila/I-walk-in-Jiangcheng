#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "IJVehicleSeatComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class IWALKINJIANGCHENG_API UVehicleSeatComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UVehicleSeatComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Seat")
	bool bIsDriverSeat = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Seat")
	FVector SeatOffset = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Seat")
	TWeakObjectPtr<APawn> Occupant;

	UFUNCTION(BlueprintPure, Category = "Seat")
	bool IsOccupied() const;

	UFUNCTION(BlueprintCallable, Category = "Seat")
	bool Sit(APawn* InOccupant);

	UFUNCTION(BlueprintCallable, Category = "Seat")
	void Leave();
};
