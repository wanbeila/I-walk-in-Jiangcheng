#include "IJDriveableVehicleBase.h"
#include "IJVehicleSeatComponent.h"
#include "Components/SceneComponent.h"
#include "Components/AudioComponent.h"
#include "GameFramework/PlayerController.h"

AIJDriveableVehicleBase::AIJDriveableVehicleBase()
{
	PrimaryActorTick.bCanEverTick = true;

	DriverSeat = CreateDefaultSubobject<UVehicleSeatComponent>(TEXT("DriverSeat"));
	DriverSeat->SetupAttachment(RootComponent);

	ExitPointLeft = CreateDefaultSubobject<USceneComponent>(TEXT("ExitPointLeft"));
	ExitPointLeft->SetupAttachment(RootComponent);
	ExitPointLeft->SetRelativeLocation(FVector(0.f, -80.f, 0.f));

	ExitPointRight = CreateDefaultSubobject<USceneComponent>(TEXT("ExitPointRight"));
	ExitPointRight->SetupAttachment(RootComponent);
	ExitPointRight->SetRelativeLocation(FVector(0.f, 80.f, 0.f));

	EngineAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("EngineAudio"));
	EngineAudioComponent->SetupAttachment(RootComponent);
	EngineAudioComponent->bAutoActivate = false;

	HornAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("HornAudio"));
	HornAudioComponent->SetupAttachment(RootComponent);
	HornAudioComponent->bAutoActivate = false;
}

void AIJDriveableVehicleBase::BeginPlay()
{
	Super::BeginPlay();
}

void AIJDriveableVehicleBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AIJDriveableVehicleBase::EnterVehicle(APlayerController* PlayerController)
{
	if (!PlayerController || HasDriver())
	{
		return;
	}

	APawn* Pawn = PlayerController->GetPawn();
	if (!Pawn)
	{
		return;
	}

	CurrentDriver = Pawn;
	Pawn->SetActorHiddenInGame(true);
	Pawn->SetActorEnableCollision(false);
	Pawn->SetActorTickEnabled(false);
}

void AIJDriveableVehicleBase::ExitVehicle()
{
	if (!CurrentDriver.IsValid())
	{
		return;
	}

	APawn* Driver = CurrentDriver.Get();
	Driver->SetActorHiddenInGame(false);
	Driver->SetActorEnableCollision(true);
	Driver->SetActorTickEnabled(true);

	CurrentDriver.Reset();
}

bool AIJDriveableVehicleBase::HasDriver() const
{
	return CurrentDriver.IsValid();
}

void AIJDriveableVehicleBase::ToggleHeadlights(bool bOn)
{
	bHeadlightsOn = bOn;
}

void AIJDriveableVehicleBase::Honk()
{
	if (HornSound && HornAudioComponent)
	{
		HornAudioComponent->SetSound(HornSound);
		HornAudioComponent->Play();
	}
}
