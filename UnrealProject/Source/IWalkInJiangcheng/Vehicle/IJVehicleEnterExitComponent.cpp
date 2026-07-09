#include "IJVehicleEnterExitComponent.h"
#include "IJDriveableVehicleBase.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

UVehicleEnterExitComponent::UVehicleEnterExitComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UVehicleEnterExitComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UVehicleEnterExitComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (IsPlayerInVehicle())
	{
		return;
	}

	TimeSinceLastScan += DeltaTime;
	if (TimeSinceLastScan >= ScanInterval)
	{
		TimeSinceLastScan = 0.f;
		ScanForNearbyVehicle();
	}
}

void UVehicleEnterExitComponent::TryEnterVehicle()
{
	if (IsPlayerInVehicle())
	{
		return;
	}

	AIJDriveableVehicleBase* Vehicle = GetNearbyVehicle();
	if (!Vehicle || Vehicle->HasDriver())
	{
		return;
	}

	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController());
	if (!PC)
	{
		return;
	}

	Vehicle->EnterVehicle(PC);
	CurrentVehicle = Vehicle;

	PC->SetViewTargetWithBlend(Vehicle, 0.5f);

	OnInteractionPromptChanged.Broadcast(false, FText::GetEmpty());
}

void UVehicleEnterExitComponent::TryExitVehicle()
{
	if (!IsPlayerInVehicle() || !CurrentVehicle.IsValid())
	{
		return;
	}

	AIJDriveableVehicleBase* Vehicle = CurrentVehicle.Get();
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn)
	{
		return;
	}

	FVector ExitLocation = FindSafeExitLocation();
	if (!ExitLocation.IsNearlyZero())
	{
		OwnerPawn->SetActorLocation(ExitLocation);
	}

	Vehicle->ExitVehicle();

	APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController());
	if (PC)
	{
		PC->SetViewTargetWithBlend(OwnerPawn, 0.5f);
	}

	CurrentVehicle.Reset();
}

AIJDriveableVehicleBase* UVehicleEnterExitComponent::GetNearbyVehicle() const
{
	return CachedNearbyVehicle.Get();
}

bool UVehicleEnterExitComponent::IsPlayerInVehicle() const
{
	return CurrentVehicle.IsValid();
}

AIJDriveableVehicleBase* UVehicleEnterExitComponent::GetCurrentVehicle() const
{
	return CurrentVehicle.Get();
}

void UVehicleEnterExitComponent::ScanForNearbyVehicle()
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	FVector OwnerLocation = Owner->GetActorLocation();
	AIJDriveableVehicleBase* ClosestVehicle = nullptr;
	float ClosestDistance = InteractionRange;

	TArray<AActor*> FoundVehicles;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AIJDriveableVehicleBase::StaticClass(), FoundVehicles);

	for (AActor* Actor : FoundVehicles)
	{
		AIJDriveableVehicleBase* Vehicle = Cast<AIJDriveableVehicleBase>(Actor);
		if (!Vehicle || Vehicle->HasDriver())
		{
			continue;
		}

		float Distance = FVector::Dist(OwnerLocation, Vehicle->GetActorLocation());
		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestVehicle = Vehicle;
		}
	}

	if (ClosestVehicle != CachedNearbyVehicle.Get())
	{
		CachedNearbyVehicle = ClosestVehicle;
		OnInteractionPromptChanged.Broadcast(ClosestVehicle != nullptr,
			ClosestVehicle ? FText::FromString(TEXT("Press E to Enter")) : FText::GetEmpty());
	}
}

bool UVehicleEnterExitComponent::IsExitLocationClear(const FVector& Location) const
{
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetOwner());
	return !GetWorld()->SweepSingleByChannel(
		Hit, Location, Location, FQuat::Identity,
		ECC_WorldStatic, FCollisionShape::MakeCapsule(42.f, 96.f), Params);
}

FVector UVehicleEnterExitComponent::FindSafeExitLocation() const
{
	if (!CurrentVehicle.IsValid())
	{
		return FVector::ZeroVector;
	}

	AIJDriveableVehicleBase* Vehicle = CurrentVehicle.Get();
	FVector LeftExit = Vehicle->GetTransform().TransformPositionNoScale(
		Vehicle->ExitPointLeft->GetRelativeLocation());
	FVector RightExit = Vehicle->GetTransform().TransformPositionNoScale(
		Vehicle->ExitPointRight->GetRelativeLocation());

	if (IsExitLocationClear(LeftExit))
	{
		return LeftExit;
	}
	if (IsExitLocationClear(RightExit))
	{
		return RightExit;
	}

	for (float Offset = 50.f; Offset <= 200.f; Offset += 50.f)
	{
		FVector ForwardLoc = LeftExit + Vehicle->GetActorForwardVector() * Offset;
		FVector BackwardLoc = LeftExit - Vehicle->GetActorForwardVector() * Offset;
		if (IsExitLocationClear(ForwardLoc)) return ForwardLoc;
		if (IsExitLocationClear(BackwardLoc)) return BackwardLoc;

		ForwardLoc = RightExit + Vehicle->GetActorForwardVector() * Offset;
		BackwardLoc = RightExit - Vehicle->GetActorForwardVector() * Offset;
		if (IsExitLocationClear(ForwardLoc)) return ForwardLoc;
		if (IsExitLocationClear(BackwardLoc)) return BackwardLoc;
	}

	return Vehicle->GetActorLocation() + FVector(0.f, 0.f, 100.f);
}
